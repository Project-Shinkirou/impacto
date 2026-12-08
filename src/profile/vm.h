#pragma once

#include "../impacto.h"
#include "../vm/vm.h"

namespace Impacto {
namespace Profile {
namespace Vm {

enum class StringUnitEncoding : uint8_t {
  Uint16,
  Uint32,
};

inline uint32_t StartScript;
inline uint32_t StartScriptBuffer;

inline Impacto::Vm::InstructionSet GameInstructionSet =
    Impacto::Vm::InstructionSet::RNE;

inline bool UseReturnIds = true;
inline bool UseMsbStrings = false;
inline bool UseSeparateMsbArchive = false;
inline bool RestartMaskUsesThreadAlpha = false;

inline int ScrWorkChaStructSize = 0;
inline int ScrWorkChaOffsetStructSize = 0;
inline int ScrWorkBgStructSize = 0;
inline int ScrWorkBgOffsetStructSize = 0;
inline int ScrWorkCaptureStructSize = 0;
inline int ScrWorkCaptureOffsetStructSize = 0;
inline int ScrWorkCaptureEffectInfoStructSize = 0;
inline int ScrWorkBgEffStructSize = 0;
// Screen fills (SW_MASK1...): how many, how far apart in ScrWork, and the
// distance from SW_MASK1PRI to a second layer field (0: none).
inline int ScrWorkMaskCount = 2;
inline int ScrWorkMaskStructSize = 7;
inline int ScrWorkMaskPri2Offset = 0;
inline int ScrWorkBgEffOffsetStructSize = 0;
inline int ScrWorkMesStructSize = 0;

inline int MaxLinkedBgBuffers = 1;
inline int SystemScriptBuffer = 1;

inline int SpeakerPortraitsScrWorkOffset = 8;

inline StringUnitEncoding StringEncodingType = StringUnitEncoding::Uint16;
inline uint8_t StringIdSize = 2;

void Configure();

}  // namespace Vm
}  // namespace Profile
}  // namespace Impacto