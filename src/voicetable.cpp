#include "voicetable.h"

#include "io/io.h"
#include "io/vfs.h"
#include "log.h"
#include "profile/game.h"

namespace Impacto {
bool VoiceTable::LoadSync(uint32_t id) {
  Io::Stream* stream;
  int64_t err = Io::VfsOpen("system", id, &stream);
  if (err != IoError_OK) return false;

  const bool littleEndian = Profile::Game::VoiceTableLittleEndian;
  VoiceFileCount = littleEndian ? Io::ReadLE<uint16_t>(stream)
                                : Io::ReadBE<uint16_t>(stream);
  // Padding word, read with the table's own endianness
  (void)(littleEndian ? Io::ReadLE<uint16_t>(stream)
                      : Io::ReadBE<uint16_t>(stream));

  const int64_t tocEnd = 4 + 4 * static_cast<int64_t>(VoiceFileCount);
  if (tocEnd > stream->Meta.Size) {
    ImpLog(LogLevel::Error, LogChannel::IO,
           "Voice table {:d} is truncated: {:d} entries do not fit in {:d} "
           "bytes\n",
           id, VoiceFileCount, stream->Meta.Size);
    VoiceFileCount = 0;
    delete stream;
    return false;
  }

  for (size_t i = 0; i < VoiceFileCount; ++i) {
    uint16_t dataIndex = littleEndian ? Io::ReadLE<uint16_t>(stream)
                                      : Io::ReadBE<uint16_t>(stream);
    uint16_t voiceLengthSecTimes6 = Io::ReadLE<uint16_t>(stream);
    VoiceMeta voiceMeta{dataIndex, voiceLengthSecTimes6};
    TableOfContents[i] = voiceMeta;
  }

  [[maybe_unused]] const size_t endToc = 4 * VoiceFileCount + 4;
  assert((size_t)stream->Position == endToc);

  if (stream->Position > stream->Meta.Size) {
    delete stream;
    return false;
  }
  LipSyncData.resize(stream->Meta.Size - stream->Position);
  stream->Read(LipSyncData.data(), LipSyncData.size());

  delete stream;
  return true;
}

void VoiceTable::UnloadSync() {
  VoiceFileCount = 0;
  TableOfContents.clear();
  LipSyncData.resize(0);
}

void VoiceTable::MainThreadOnLoad(bool result) {}

}  // namespace Impacto