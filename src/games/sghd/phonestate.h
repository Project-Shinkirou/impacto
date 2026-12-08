#pragma once

#include <array>
#include <cstdint>
#include <vector>

#include "../../mem.h"

namespace Impacto {
namespace SGHD {
namespace Phone {

// Limits of the original's tables.
constexpr uint32_t MaxMails = 700;        // DAT_018ec768, 0x34 bytes each
constexpr uint32_t MailStateCount = 0xdb0;  // DAT_018eb998: 5 state bytes per mail
constexpr uint32_t MaxContacts = 12;
constexpr uint32_t MaxAttach = 64;        // DAT_018f6f60, 12 words each
constexpr uint32_t MaxRingtones = 32;     // DAT_018f6860, 4 words each
constexpr uint32_t MaxWallpapers = 64;    // DAT_018f6ac0, 3 words each

// Fields of a mail record (original order, 4 bytes each from DAT_018ec768).
enum MailField { MailKind = 0, MailDateHi = 1, MailDateLo = 2, MailAttach = 3, MailText = 4, MailReply = 5 };

struct State {
  std::array<uint8_t, 500> Bits{};                 // DAT_018eb7a0, saved: mail * 5 + bit, contacts at 0xdac
  std::array<uint8_t, MailStateCount> MailState{};  // DAT_018eb998, byte per bit (0 exists, 1 read, 2 can answer,
                                                    // 3 ends the phone, 4 answered)
  uint32_t ScriptBuffer = 0, StrBaseA = 0, StrBaseB = 0;  // DAT_018ec754 / 758 / 75c (contact names at StrBaseB)
  uint32_t MailCount = 0;                                 // DAT_018ec760
  std::array<std::array<uint32_t, 13>, MaxMails> Mails{};
  std::array<uint32_t, 600> Inbox{}, Sent{};  // DAT_018f5ef8, DAT_018f5598
  uint32_t InboxCount = 0, SentCount = 0;     // DAT_018f6858, DAT_018ec764
  std::array<uint32_t, MaxContacts> Contacts{};  // DAT_018f6e98: registered contacts in address book order
  uint32_t ContactCount = 0;                     // DAT_018f6ec8
  std::array<uint8_t, MaxContacts> CanCall{}, CanMail{};  // DAT_018f6ed0 / ed4
  // address book order and dialling keys, constants of the original (0x52e9d8, 0x52ea08)
  std::array<uint32_t, MaxContacts> ContactOrder{8, 3, 9, 4, 2, 1, 10, 0, 5, 6, 11, 7};
  std::array<uint32_t, 12> DialDigits{1, 2, 3, 4, 5, 6, 7, 8, 9, 11, 0, 10};
  std::array<uint32_t, 4> Dial{};  // DAT_018f6f30

  std::array<std::array<uint32_t, 12>, MaxAttach> Attach{};  // DAT_018f6f60: type, label, data
  uint32_t AttachCount = 0;                                  // DAT_018f76e0
  std::array<std::array<uint32_t, 4>, MaxRingtones> Ringtones{};  // DAT_018f6860: call id, mail id, ?, flag
  uint32_t RingtoneCount = 0;                                     // DAT_018f6a40
  std::array<uint32_t, MaxRingtones> RingtoneList{};              // DAT_018f6a48: unlocked
  uint32_t RingtoneListCount = 0;                                 // DAT_018f6a44
  std::array<std::array<uint32_t, 3>, MaxWallpapers> Wallpapers{};  // DAT_018f6ac0: picture, ?, flag
  uint32_t WallpaperCount = 0;                                      // DAT_018f6d90
  std::array<uint32_t, MaxWallpapers> WallpaperList{};              // DAT_018f6d98
  uint32_t WallpaperListCount = 0;                                  // DAT_018f6d94

  uint32_t WpSel = 0, WpPage = 0, WpPages = 0, WpPrev = 0;  // DAT_018f6e88 / 8c / 90 / 94
  uint32_t LinkSel = 0xff;     // DAT_018f6ecc: chosen word of the phone trigger
  uint32_t ReturnMode = 0;     // DAT_018f6f40
  uint32_t HasUnread = 0;      // DAT_018f6f44
  uint32_t PlayTime = 0, PlayingId = 0, PlayingIdx = 0, Unk_6f54 = 0, Unk_6f58 = 0;  // DAT_018f6f48..58
  uint32_t AttachIdx = 0;      // DAT_018f6f5c
  uint32_t SavedFlag9c6 = 0, SavedFlagA38 = 0;  // DAT_018f76e4 / e8
  uint32_t AttachToggle = 0, AttachPos = 0, PageLines = 0;  // DAT_018f76ec / f0 / f8
  uint32_t ArrowHover = 0, ScrollHover = 0;     // DAT_018f7700 / 7704
  uint32_t NoticeTimer = 0;    // DAT_018f685c
  uint32_t Hover = 0;          // DAT_018eab50
  uint32_t Unk_eb994 = 0;
  struct LinkArea {
    int Word;
    float X, Y, W, H;  // screen pixels
  };
  std::vector<LinkArea> LinkAreas;  // hit areas of the underlined words (DAT_0052f064), from the last drawn mail
  bool ParticlesInit = false;  // 0x45b6f0
  uint32_t TextPageBuffer = 0, TextPageTable = 0;  // DAT_018eb088 / 08c: attachment text pages (10:38:00)
};

extern State S;

// Script variables by their byte offset in the original (ScrWork + offset), as the routines address them.
inline int& SW(int byteOffset) { return ScrWork[byteOffset / 4]; }

}  // namespace Phone
}  // namespace SGHD
}  // namespace Impacto
