#pragma once

#include <ankerl/unordered_dense.h>
#include <unordered_map>
#include <map>
#include <vector>
#include "loadable.h"
#include "io/stream.h"

namespace Impacto {
struct VoiceMeta {
  uint16_t DataIndex;
  uint16_t VoiceLengthSecTimes6;
};

class VoiceTable : public Loadable<VoiceTable, bool, uint32_t> {
  friend class Loadable<VoiceTable, bool, uint32_t>;

 public:
  uint8_t GetVoiceData(uint32_t id, size_t index) {
    auto it = TableOfContents.find(id);
    if (it == TableOfContents.end()) return 0;
    size_t pos = it->second.DataIndex * 4 + index;
    return pos < LipSyncData.size() ? LipSyncData[pos] : 0;
  }

 protected:
  bool LoadSync(uint32_t id);
  void UnloadSync();
  void MainThreadOnLoad(bool result);

 private:
  size_t VoiceFileCount = 0;
  std::map<size_t, VoiceMeta> TableOfContents;
  std::vector<uint8_t> LipSyncData;
};

inline VoiceTable VoiceTableData;
}  // namespace Impacto