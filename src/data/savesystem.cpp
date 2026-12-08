#include "../debugtools.h"
#include "savesystem.h"

#include "../profile/data/savesystem.h"
#include "../profile/scriptvars.h"
#include "../profile/vm.h"
#include "../mem.h"

#include <SDL3/SDL_events.h>

#include <algorithm>
#include <cstdint>
#include <ctime>
#include <deque>
#include <ranges>
#include <stdexcept>
#include <type_traits>

namespace Impacto {
namespace SaveSystem {

using namespace Impacto::Profile::SaveSystem;
using namespace Impacto::Profile::ScriptVars;

#ifndef IMPACTO_SHINKI_EMU
static bool SDLCALL OnAppEvent(void*, SDL_Event* event) {
  if (event->type == SDL_EVENT_WILL_ENTER_BACKGROUND) WriteSystemDataNow();
  return true;
}
#endif

void Init() {
  Impacto::Profile::SaveSystem::Configure();
#ifndef IMPACTO_SHINKI_EMU
  // SDL calls event watches of the application lifecycle on the main thread (the game is between frames)
  if (WriteSystemDataOnBackground) SDL_AddEventWatch(OnAppEvent, nullptr);
#endif
}

// Let's not report errors until we finalize the implementation. The PC release
// of MO6TW has a complete implementation and its scripts rely on the error
// codes (not found -> create the save file).
static bool ReportsSaveErrors() {
  switch (Profile::Vm::GameInstructionSet) {
    case Vm::InstructionSet::CC:
    case Vm::InstructionSet::CHLCC:
    case Vm::InstructionSet::MO6TWPC:
      return true;
    default:
      return false;
  }
}

class SaveFileLoader : public Loadable<SaveFileLoader, SaveError> {
  friend Loadable<SaveFileLoader, SaveError>;

 protected:
  void UnloadSync() {}
  SaveError LoadSync() {
    return Implementation ? Implementation->MountSaveFile(QueuedTextures)
                          : SaveError::Failed;
  }

  void MainThreadOnLoad(SaveError result) {
    // Texture submission has to happen on the main thread
    for (QueuedTexture& texture : QueuedTextures) {
      texture.Id.get() = texture.Tex.Submit();
    }

    QueuedTextures.clear();

    if (!ReportsSaveErrors()) {
      result = SaveError::OK;
    }

    ScrWork[SW_SAVEERRORCODE] = (int)result;
  }

 private:
  std::vector<QueuedTexture> QueuedTextures;
};

class SaveFileChecker : public Loadable<SaveFileChecker, SaveError> {
  friend Loadable<SaveFileChecker, SaveError>;

 protected:
  void UnloadSync() {}
  SaveError LoadSync() {
    return Implementation ? Implementation->CheckSaveFile() : SaveError::Failed;
  }

  void MainThreadOnLoad(SaveError result) {
    if (!ReportsSaveErrors()) {
      result = SaveError::OK;
    }

    ScrWork[SW_SAVEERRORCODE] = (int)result;
  }
};

class SaveFileWriter : public Loadable<SaveFileWriter, SaveError> {
  friend Loadable<SaveFileWriter, SaveError>;

 protected:
  void UnloadSync() {}
  SaveError LoadSync() {
    return Implementation ? Implementation->WriteSaveFile() : SaveError::Failed;
  }

  void MainThreadOnLoad(SaveError result) {
    if (!ReportsSaveErrors()) {
      result = SaveError::OK;
    }

    ScrWork[SW_SAVEERRORCODE] = (int)result;
  }
};

class QuickSaveFileWriter : public Loadable<QuickSaveFileWriter, SaveError> {
  friend Loadable<QuickSaveFileWriter, SaveError>;

 protected:
  void UnloadSync() {}
  SaveError LoadSync() {
    return Implementation ? Implementation->WriteQuickSaveFile()
                          : SaveError::Failed;
  }

  void MainThreadOnLoad(SaveError result) {
    if (!ReportsSaveErrors()) {
      result = SaveError::OK;
    }

    ScrWork[SW_SAVEERRORCODE] = (int)result;
  }
};

static std::variant<SaveFileLoader, SaveFileChecker, SaveFileWriter,
                    QuickSaveFileWriter>
    Loader;

// A save file task runs on a worker thread through Loadable, which can neither
// cancel a task nor survive being destroyed while the task runs. Replacing the
// loader while one is still running would hand the worker a dangling object,
// so a request that arrives in that state waits in this queue and is started
// by Update() once the running task has finished. GetLoadStatus() reports
// Loading for as long as a request is queued, so a script that waits for its
// task keeps waiting for it.
using StartTask = void (*)();
static std::deque<StartTask> QueuedTasks;

#ifdef IMPACTO_SHINKI_EMU
void ResetSession() {
  QueuedTasks.clear();
  Loader.emplace<SaveFileLoader>();
  delete Implementation;
  Implementation = nullptr;
  WriteSystemDataOnBackground = false;
}
#endif

static LoadStatus RunningLoadStatus() {
  return std::visit([](auto& loader) -> LoadStatus { return loader.Status; },
                    Loader);
}

template <typename TLoader>
static constexpr bool WritesSaveFile =
    std::is_same_v<TLoader, SaveFileWriter> ||
    std::is_same_v<TLoader, QuickSaveFileWriter>;

template <typename TLoader>
void StartLoader() {
  // The worker thread writes from a copy taken here, not from live state
  if constexpr (WritesSaveFile<TLoader>) {
    if (Implementation) Implementation->PrepareSaveFileWrite();
  }

  SaveError result = Loader.emplace<TLoader>().LoadAsync()
                         ? SaveError::InProgress
                         : SaveError::Failed;

  ScrWork[SW_SAVEERRORCODE] = (int)result;
}

template <typename TLoader>
void ExecuteLoader() {
  if (RunningLoadStatus() == LoadStatus::Loading || !QueuedTasks.empty()) {
    // A write persists everything as it is when it starts, so a write of the
    // same kind that is already waiting covers this request too
    const bool covered = WritesSaveFile<TLoader> && !QueuedTasks.empty() &&
                         QueuedTasks.back() == &StartLoader<TLoader>;
    if (!covered) QueuedTasks.push_back(&StartLoader<TLoader>);
    ScrWork[SW_SAVEERRORCODE] = (int)SaveError::InProgress;
    return;
  }
  StartLoader<TLoader>();
}

void Update() {
  if (QueuedTasks.empty() || RunningLoadStatus() == LoadStatus::Loading) return;
  const StartTask start = QueuedTasks.front();
  QueuedTasks.pop_front();
  start();
}

LoadStatus GetLoadStatus() {
  if (!QueuedTasks.empty()) return LoadStatus::Loading;
  return RunningLoadStatus();
}

void MountSaveFile() { ExecuteLoader<SaveFileLoader>(); }
void CheckSaveFile() { ExecuteLoader<SaveFileChecker>(); }
void WriteSaveFile() {
#ifdef IMPACTO_SHINKI_EMU
  if (!Implementation) throw std::runtime_error("Native CC save requested, but the CC save backend is not implemented");
#endif
  ExecuteLoader<SaveFileWriter>();
}
void WriteQuickSaveFile() {
#ifdef IMPACTO_SHINKI_EMU
  if (!Implementation) throw std::runtime_error("Native CC quick save requested, but the CC save backend is not implemented");
#endif
  ExecuteLoader<QuickSaveFileWriter>();
}

void InitializeSystemData() {
  if (Implementation) Implementation->InitializeSystemData();
}

// Synchronous, and only while no save file task runs (a running write keeps its own copy; a queued one would not
// start before the app is back). Nothing is written before the save file's system data has been applied.
void WriteSystemDataNow() {
  if (!Implementation || !Implementation->SystemDataApplied()) return;
  if (RunningLoadStatus() == LoadStatus::Loading || !QueuedTasks.empty()) return;
  Implementation->SaveSystemData();
  Implementation->PrepareSaveFileWrite();
  const SaveError result = Implementation->WriteSaveFile();
  ImpLog(LogLevel::Info, LogChannel::IO, "System data written on going to the background: {:d}\n",
         static_cast<int>(result));
}

void SaveSystemData() {
  if (Implementation) Implementation->SaveSystemData();
}

SaveError LoadSystemData() {
  if (Implementation) return Implementation->LoadSystemData();
  // STEINS;GATE (Steam) has no save implementation yet: its startup script treats Failed as fatal ("It failed to load
  // system data"), so report a fresh install instead.
  return Profile::Vm::GameInstructionSet == Vm::InstructionSet::SGHD ||
                 Profile::Vm::GameInstructionSet == Vm::InstructionSet::SG0
             ? SaveError::OK
             : SaveError::Failed;
}

void SaveThumbnailData() {
  if (Implementation) Implementation->SaveThumbnailData();
}

void SaveMemory() {
  if (Implementation) Implementation->SaveMemory();
}

void LoadEntry(SaveType type, int id) {
#ifdef IMPACTO_SHINKI_EMU
  if (!Implementation) throw std::runtime_error("Native CC load requested, but the CC save/restore backend is not implemented");
#endif
  if (Implementation) Implementation->LoadEntry(type, id);
}

void LoadMemoryNew(LoadProcess load) {
#ifdef IMPACTO_SHINKI_EMU
  if (!Implementation) throw std::runtime_error("Native CC restore requested, but the CC save/restore backend is not implemented");
#endif
  if (Implementation) Implementation->LoadMemoryNew(load);
}

void FlushWorkingSaveEntry(SaveType type, int id, int autoSaveType) {
  if (Implementation)
    Implementation->FlushWorkingSaveEntry(type, id, autoSaveType);
}

uint32_t GetSavePlayTime(SaveType type, int id) {
  if (Implementation) return Implementation->GetSavePlayTime(type, id);
  ImpLog(LogLevel::Warning, LogChannel::VMStub,
         "{:s}: save system not implemented, returning 0\n", __func__);
  return 0;
}

uint8_t GetSaveFlags(SaveType type, int id) {
  if (Implementation) return Implementation->GetSaveFlags(type, id);
  ImpLog(LogLevel::Warning, LogChannel::VMStub,
         "{:s}: save system not implemented, returning 0\n", __func__);
  return 0;
}

void SetSaveFlags(SaveType type, int id, uint8_t flags) {
  if (Implementation) return Implementation->SetSaveFlags(type, id, flags);
  ImpLog(LogLevel::Warning, LogChannel::VMStub,
         "{:s}: save system not implemented, returning 0\n", __func__);
}

tm const& GetSaveDate(SaveType type, int id) {
  const static tm t = [] {
    tm tmStruct{};
    tmStruct.tm_mday = 1;
    return tmStruct;
  }();

  if (Implementation) return Implementation->GetSaveDate(type, id);
  ImpLog(LogLevel::Warning, LogChannel::VMStub,
         "{:s}: save system not implemented, returning dummy time\n", __func__);
  return t;
}

uint8_t GetSaveStatus(SaveType type, int id) {
  if (Implementation) return Implementation->GetSaveStatus(type, id);
  ImpLog(LogLevel::Warning, LogChannel::VMStub,
         "{:s}: save system not implemented, returning 0\n", __func__);
  return 0;
}

int GetSaveTitle(SaveType type, int id) {
  if (Implementation) return Implementation->GetSaveTitle(type, id);
  ImpLog(LogLevel::Warning, LogChannel::VMStub,
         "{:s}: save system not implemented, returning 0\n", __func__);
  return 0;
}

uint32_t GetTipStatus(size_t tipId) {
  if (Implementation) return Implementation->GetTipStatus(tipId);
  ImpLog(LogLevel::Warning, LogChannel::VMStub,
         "{:s}: save system not implemented, returning 0\n", __func__);
  return 0;
}

void SetTipStatus(size_t tipId, bool isLocked, bool isUnread, bool isNew) {
  if (Implementation)
    return Implementation->SetTipStatus(tipId, isLocked, isUnread, isNew);
  ImpLog(LogLevel::Warning, LogChannel::VMStub,
         "{:s}: save system not implemented\n", __func__);
}

std::optional<size_t> GetLineBitOffset(const size_t scriptId,
                                       const size_t lineId) {
  if (ScriptMessageData.size() < scriptId) {
    ImpLog(LogLevel::Error, LogChannel::General, "Script ID {:d} out of bounds",
           scriptId);
    return std::nullopt;
  }

  const bool isAdded = lineId >= ScriptMessageData[scriptId].LineCount;
  if (isAdded && !AddedLinesData.has_value()) {
    ImpLog(LogLevel::Warning, LogChannel::General,
           "Encountered an added line without AddedLineData being supplied in "
           "the profile.");
    return std::nullopt;
  }

  return isAdded ? AddedLinesData->BitFieldOffset +
                       AddedLinesData->AddedLinesPerScript * scriptId +
                       (lineId - ScriptMessageData[scriptId].LineCount)
                 : ScriptMessageData[scriptId].SaveDataOffset + lineId;
}

void SetLineRead(const size_t scriptId, const size_t lineId) {
  if (Implementation == nullptr) {
    ImpLog(LogLevel::Warning, LogChannel::VMStub,
           "{:s}: save system not implemented\n", __func__);
    return;
  }

  const std::vector<std::pair<size_t, size_t>> equivalentLines =
      GetEquivalentLines(scriptId, lineId);
  for (const auto& [curScriptId, curLineId] : equivalentLines) {
    Implementation->SetLineRead(curScriptId, curLineId);
  }
}

bool IsLineRead(const size_t scriptId, const size_t lineId) {
  if (Implementation == nullptr) {
    ImpLog(LogLevel::Warning, LogChannel::VMStub,
           "{:s}: save system not implemented, returning false\n", __func__);
    return false;
  }

  const std::vector<std::pair<size_t, size_t>> equivalentLines =
      GetEquivalentLines(scriptId, lineId);
  return std::ranges::any_of(
      equivalentLines, [](std::pair<size_t, size_t> line) {
        return Implementation->IsLineRead(line.first, line.second);
      });
}

void GetReadMessagesCount(int* totalMessageCount, int* readMessageCount) {
  if (Implementation)
    return Implementation->GetReadMessagesCount(totalMessageCount,
                                                readMessageCount);
  ImpLog(LogLevel::Warning, LogChannel::VMStub,
         "{:s}: save system not implemented, returning 0\n", __func__);
  *totalMessageCount = 0;
  *readMessageCount = 0;
}

void GetViewedEVsCount(int* totalEVCount, int* viewedEVCount) {
  if (Implementation)
    return Implementation->GetViewedEVsCount(totalEVCount, viewedEVCount);
  ImpLog(LogLevel::Warning, LogChannel::VMStub,
         "{:s}: save system not implemented, returning 0\n", __func__);
  *totalEVCount = 0;
  *viewedEVCount = 0;
}

void GetEVStatus(int evId, int* totalVariations, int* viewedVariations) {
  if (Implementation)
    return Implementation->GetEVStatus(evId, totalVariations, viewedVariations);
  ImpLog(LogLevel::Warning, LogChannel::VMStub,
         "{:s}: save system not implemented, returning 0\n", __func__);
  *totalVariations = 0;
  *viewedVariations = 0;
}

void SetEVStatus(int id) {
  if (Implementation) return Implementation->SetEVStatus(id);
  ImpLog(LogLevel::Warning, LogChannel::VMStub,
         "{:s}: save system not implemented\n", __func__);
}

bool GetEVVariationIsUnlocked(size_t evId, size_t variationIdx) {
  if (Implementation)
    return Implementation->GetEVVariationIsUnlocked(evId, variationIdx);
  ImpLog(LogLevel::Warning, LogChannel::VMStub,
         "{:s}: save system not implemented, returing false\n", __func__);
  return false;
}

bool GetBgmFlag(int id) {
  if (Implementation) return Implementation->GetBgmFlag(id);
  ImpLog(LogLevel::Warning, LogChannel::VMStub,
         "{:s}: save system not implemented, returing false\n", __func__);
  return false;
}

void SetBgmFlag(int id, bool flag) {
  if (Implementation) {
    Implementation->SetBgmFlag(id, flag);
    return;
  }
  ImpLog(LogLevel::Warning, LogChannel::VMStub,
         "{:s}: save system not implemented\n", __func__);
}

void SetCheckpointId(int id) {
  if (Implementation) Implementation->SetCheckpointId(id);
  DebugTools::OnCheckpoint(id);
}

std::optional<uint8_t> GetQuickSaveOpenSlot() {
  if (Implementation) return Implementation->GetQuickSaveOpenSlot();
  ImpLog(LogLevel::Warning, LogChannel::VMStub,
         "{:s}: save system not implemented, returning nullopt\n", __func__);
  return std::nullopt;
}

int GetNewestSaveId(SaveType type) {
  if (Implementation) return Implementation->GetNewestSaveId(type);
  ImpLog(LogLevel::Warning, LogChannel::VMStub,
         "{:s}: save system not implemented, returning 0\n", __func__);
  return 0;
}

void UpdateQuickSaveRecentSortedId(int openSlot) {
  if (Implementation)
    return Implementation->UpdateQuickSaveRecentSortedId(openSlot);
}

Sprite& GetSaveThumbnail(SaveType type, int id) {
  if (Implementation) return Implementation->GetSaveThumbnail(type, id);
  ImpLog(LogLevel::Warning, LogChannel::VMStub,
         "{:s}: save system not implemented, returning dummy sprite\n",
         __func__);
  static Sprite dummy;
  return dummy;
}

Sprite& GetWorkingSaveThumbnail() {
  if (Implementation) return Implementation->GetWorkingSaveThumbnail();
  ImpLog(LogLevel::Warning, LogChannel::VMStub,
         "{:s}: save system not implemented, returning dummy sprite\n",
         __func__);
  static Sprite dummy;
  return dummy;
}

bool HasQSavedOnCurrentLine() {
  if (Implementation) return Implementation->HasQSavedOnCurrentLine();
  ImpLog(LogLevel::Warning, LogChannel::VMStub,
         "{:s}: save system not implemented, returning -1\n", __func__);
  return false;
}

void SetQSavedOnCurrentLine(bool value) {
  if (Implementation) Implementation->SetQSavedOnCurrentLine(value);
}

int SaveSystemBase::GetLockedQuickSaveCount() const {
  return LockedQuickSaveCount;
}

void SaveSystemBase::SetLockedQuickSaveCount(int value) {
  LockedQuickSaveCount = value;
}

bool SaveSystemBase::HasQSavedOnCurrentLine() const {
  return QuickSavedOnCurrentLine;
}

void SaveSystemBase::SetQSavedOnCurrentLine(bool value) {
  QuickSavedOnCurrentLine = value;
}

std::optional<uint8_t> SaveSystemBase::GetQuickSaveOpenSlot() const {
  // First unsaved slot
  for (int i = 0; i < MaxSaveEntries; i++) {
    if (QuickSaveEntries[QuickSaveRecentSortedId[i]]->Status == 0) {
      return i;
    };
  }

  // Oldest unlocked slot,
  for (int i = MaxSaveEntries - 1; i >= 0; --i) {
    if ((QuickSaveEntries[QuickSaveRecentSortedId[i]]->Flags & WriteProtect) ==
        0) {
      return i;
    }
  }

  return std::nullopt;
}

int SaveSystemBase::GetNewestSaveId(SaveType type) const {
  const auto ids = std::views::iota(0, MaxSaveEntries);
  return *std::ranges::min_element(
      ids, SaveRecencyComparator(), [&](int id) -> SaveFileEntryBase const& {
        return *GetSaveEntry<SaveFileEntryBase>(type, id);
      });
}

void SaveSystemBase::UpdateQuickSaveRecentSortedId(int replacementSlot) {
  auto replacementSlotId = QuickSaveRecentSortedId[replacementSlot];
  std::shift_right(QuickSaveRecentSortedId.begin(),
                   QuickSaveRecentSortedId.begin() + replacementSlot + 1, 1);
  QuickSaveRecentSortedId[0] = replacementSlotId;
}

}  // namespace SaveSystem
}  // namespace Impacto