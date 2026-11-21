#include "phone.h"

#include <algorithm>
#include <array>
#include <cstring>
#include <ctime>

#include "phonestate.h"
#include "phonerender.h"
#include "../../audio/audiosystem.h"
#include "../../audio/audiochannel.h"
#include "../../inputsystem.h"
#include <glm/glm.hpp>
#include "../../log.h"
#include "../../mem.h"
#include "../../vm/expression.h"
#include "../../vm/interface/input.h"
#include "../../vm/thread.h"
#include "../../vm/vm.h"

namespace Impacto {
namespace SGHD {
namespace Phone {

using namespace Impacto::Vm;
using namespace Impacto::Vm::Interface;

State S;

// ------------------------------------------------------------------------------------------------ helpers

namespace {

// Input bits of the original (0x44ce30); the phone reads "went down" and "repeat" masks.
constexpr uint32_t BtnDecide = 0x1000, BtnCancel = 0x2000, BtnUp = 0x10000, BtnDown = 0x20000,
                   BtnLeft = 0x40000, BtnRight = 0x80000;
uint32_t InDown = 0, InRepeat = 0;
void ReadInput() {
  InDown = InRepeat = 0;
  const uint32_t wentDown = PADinputButtonWentDown | PADinputMouseWentDown,
                 repeat = PADinputButtonRepeatDown | PADinputButtonWentDown;
  auto map = [](uint32_t pad, uint32_t& out) {
    if (pad & PAD1A) out |= BtnDecide;
    if (pad & PAD1B) out |= BtnCancel;
    if (pad & PAD1UP) out |= BtnUp;
    if (pad & PAD1DOWN) out |= BtnDown;
    if (pad & PAD1LEFT) out |= BtnLeft;
    if (pad & PAD1RIGHT) out |= BtnRight;
  };
  map(wentDown, InDown);
  map(repeat, InRepeat);
}

bool Decide() { return InDown & BtnDecide; }
bool Cancel() { return InDown & BtnCancel; }
bool Up() { return InRepeat & BtnUp; }
bool Down() { return InRepeat & BtnDown; }
bool Left() { return InRepeat & BtnLeft; }
bool Right() { return InRepeat & BtnRight; }
void ClickDecide() { InDown |= BtnDecide; }

}  // namespace

// Mouse mode of the original (DAT_0052e6b0): no keyboard cursor, the entries follow the pointer; touch counts as the
// mouse. Hit areas of the phone (table 0x52ea58, group 0x14): id, parent (1 = relative to the phone screen), x, y, w,
// h in screen pixels; the underlined words of the phone trigger get theirs from the text layout (ids 48 + 20 * word).
bool MouseMode() {
  return Input::CurrentInputDevice == Input::Device::Mouse || Input::CurrentInputDevice == Input::Device::Touch;
}

namespace {
struct HitArea {
  int Id, Parent, X, Y, W, H;
};
constexpr HitArea HitAreas[] = {
    {0, 0xffff, 0, 0, 1920, 1080},  {1, 0xffff, 1360, 217, 414, 476}, {2, 1, 85, 71, 88, 88},
    {3, 1, 241, 71, 88, 88},        {4, 1, 241, 199, 88, 88},          {5, 1, 0, 90, 414, 36},
    {6, 1, 0, 126, 414, 36},        {7, 1, 0, 162, 414, 36},           {8, 1, 0, 198, 414, 36},
    {9, 1, 0, 234, 414, 36},        {10, 1, 30, 179, 353, 36},         {11, 1, 30, 215, 353, 36},
    {12, 1, 0, 43, 414, 36},        {13, 1, 0, 79, 414, 36},           {14, 1, 0, 115, 414, 36},
    {15, 1, 0, 151, 414, 36},       {16, 1, 0, 187, 414, 36},          {17, 1, 0, 223, 414, 36},
    {18, 1, 0, 259, 414, 36},       {19, 1, 0, 295, 414, 36},          {20, 1, 0, 331, 414, 36},
    {21, 1, 0, 367, 414, 36},       {22, 1, 0, 403, 414, 36},          {23, 1, 0, 439, 414, 36},
    {24, 1, 0, 0, 207, 43},         {25, 1, 207, 0, 207, 43},          {26, 0xffff, 546, 66, 828, 32},
    {27, 0xffff, 546, 986, 828, 32}, {28, 1, 0, 43, 414, 72},          {29, 1, 0, 115, 414, 72},
    {30, 1, 0, 187, 414, 72},       {31, 1, 0, 259, 414, 72},          {32, 1, 0, 331, 414, 72},
    {33, 1, 0, 403, 414, 72},       {34, 0xffff, 775, 414, 124, 70},   {35, 0xffff, 900, 414, 118, 70},
    {36, 0xffff, 1018, 414, 124, 70}, {37, 0xffff, 775, 484, 124, 70}, {38, 0xffff, 900, 484, 118, 70},
    {39, 0xffff, 1018, 484, 124, 70}, {40, 0xffff, 775, 555, 124, 70}, {41, 0xffff, 900, 555, 118, 70},
    {42, 0xffff, 1018, 555, 124, 70}, {43, 0xffff, 775, 625, 124, 70}, {44, 0xffff, 900, 625, 118, 70},
    {45, 0xffff, 1018, 625, 124, 70}, {46, 1, 0, 39, 414, 28},         {47, 1, 0, 452, 414, 28},
};

bool Inside(float x, float y, float w, float h) {
  const glm::vec2 p = Input::CurMousePos;
  return p.x >= x && p.x < x + w && p.y >= y && p.y < y + h;
}
}  // namespace

// 0x433040: kind 1 = the pointer is over the area, 8 = clicked / tapped in it, 0x200 / 0x400 = wheel up / down
bool Hit(int id, int kind) {
  if (!MouseMode()) return false;
  if (kind == 0x200) return id == 0 && Input::MouseWheelDeltaY > 0;
  if (kind == 0x400) return id == 0 && Input::MouseWheelDeltaY < 0;
  const bool click = (PADinputMouseWentDown & PAD1A) != 0;
  if (kind == 8 && !click) return false;
  if (id >= 48) {  // a word of the phone trigger
    const int word = (id - 48) / 20;
    for (const auto& r : S.LinkAreas)
      if (r.Word == word && Inside(r.X, r.Y, r.W, r.H)) return true;
    return false;
  }
  for (const HitArea& a : HitAreas) {
    if (a.Id != id) continue;
    float x = a.X, y = a.Y;
    if (a.Parent == 1) x += 1360, y += 217;
    return Inside(x, y, a.W, a.H);
  }
  return false;
}

void PlaySe(int id) { Audio::PlayInGroup(Audio::ACG_SE, "se", id, false, 0.0f); }

void Achievement(int /*id*/) {}  // Steam achievements (0x45c790, 0x45c7b0)

// Background music requests of the mail attachments (DAT_026da670.. in the original).
void PlayBgm(uint32_t id, bool loop) {
  if (id == 0xffffffff) {
    Audio::Channels[Audio::AC_BGM0]->Stop(0.0f);
    return;
  }
  Audio::Channels[Audio::AC_BGM0]->Play("bgm", id, loop, 0.0f);
}
bool BgmPlaying(uint32_t /*id*/) { return Audio::Channels[Audio::AC_BGM0]->GetState() == Audio::ACS_Playing; }

const uint8_t* ScriptString(uint32_t strNo) {
  return &ScriptBuffers[S.ScriptBuffer][ScriptGetStrAddress(S.ScriptBuffer, strNo)];
}

// Number of lines of a script string wrapped to width (0x442790), with the phone text layout.
int LineCount(uint32_t strNo, int width, int size) { return LineCountOf(ScriptString(strNo), width, size); }

// Mail state bit (mail * 5 + bit) in the saved bit field and in the byte mirror.
void SetMailBit(int mail, int bit, bool value) {
  const uint32_t i = mail * 5 + bit;
  S.MailState[i] = value;
  if (value)
    S.Bits[i >> 3] |= 1 << (i & 7);
  else
    S.Bits[i >> 3] &= ~(1 << (i & 7));
}
bool MailBit(int mail, int bit) { return S.MailState[mail * 5 + bit] != 0; }

bool ContactBit(int contact) {
  const uint32_t i = contact + 0xdac;
  return (S.Bits[i >> 3] >> (i & 7)) & 1;
}
void SetContactBit(int contact, bool value) {
  const uint32_t i = contact + 0xdac;
  if (value)
    S.Bits[i >> 3] |= 1 << (i & 7);
  else
    S.Bits[i >> 3] &= ~(1 << (i & 7));
}

// Lines of a mail (header + text), for the scroll range (as in 0x457ca0 and others).
uint32_t MailLines(int mail) {
  int n = LineCount(S.Mails[mail][MailText] + 2, 0x116, 0x18) + 2;
  int t = LineCount(S.Mails[mail][MailText], 0xfe, 0x18);
  return n + (t == 0 ? 1 : t);
}

// ------------------------------------------------------------------------------------------------ data

// 0x45bcf0 (10:37:04): the mail table and the attachment, ringtone and wallpaper tables from six script labels.
void MailInit(int scriptBufferId, const uint16_t* mails, uint16_t strA, uint16_t strB, const uint16_t* attach,
              const uint16_t* ringtones, const uint16_t* wallpapers) {
  S.ScriptBuffer = scriptBufferId;
  S.StrBaseA = strA;
  S.StrBaseB = strB;
  S.MailCount = 0;
  while (mails[0] != 0xff && S.MailCount < MaxMails) {
    auto& m = S.Mails[S.MailCount++];
    m[MailKind] = mails[0];
    m[MailDateHi] = mails[1];
    m[MailDateLo] = mails[2];
    m[MailAttach] = mails[3];
    for (int i = 0; i < 8; i++) m[MailReply + i] = mails[4 + i];
    m[MailText] = mails[12];
    mails += 15;
  }
  S.AttachCount = 0;
  for (; attach[0] != 0xff && S.AttachCount < MaxAttach; attach += 2) {
    auto& a = S.Attach[S.AttachCount];
    a.fill(0);
    a[0] = attach[0];
    a[1] = attach[1];
    const uint16_t* d = (const uint16_t*)&ScriptBuffers[scriptBufferId][ScriptGetLabelAddress(scriptBufferId, attach[1])];
    if (a[0] == 1 || a[0] == 5 || a[0] == 2) {
      const int last = a[0] == 2 ? 7 : 12;
      for (int i = 2; i < last; i++) {
        a[i] = d[i - 2];
        if (d[i - 2] == 0xff) break;
      }
    } else if (a[0] == 3) {
      for (int i = 0; i < 5; i++) {  // (entry, value, flag) triples
        a[2 + i * 3] = d[i * 3];
        if (d[i * 3] == 0xff) break;
        a[3 + i * 3] = d[i * 3 + 1];
        a[4 + i * 3] = d[i * 3 + 2];
      }
    }
    S.AttachCount++;
  }
  S.RingtoneCount = 0;
  for (; ringtones[0] != 0xffff && S.RingtoneCount < MaxRingtones; ringtones += 4) {
    for (int i = 0; i < 4; i++) S.Ringtones[S.RingtoneCount][i] = ringtones[i];
    S.RingtoneCount++;
  }
  S.WallpaperCount = 0;
  for (; wallpapers[0] != 0xffff && S.WallpaperCount < MaxWallpapers; wallpapers += 3) {
    for (int i = 0; i < 3; i++) S.Wallpapers[S.WallpaperCount][i] = wallpapers[i];
    S.WallpaperCount++;
  }
}

// 0x459f60: ringtones and wallpapers that are unlocked (no flag or the flag set).
void BuildUnlocked() {
  S.RingtoneListCount = 0;
  for (uint32_t i = 0; i < S.RingtoneCount; i++)
    if (S.Ringtones[i][3] == 0 || GetFlag(S.Ringtones[i][3])) S.RingtoneList[S.RingtoneListCount++] = i;
  S.WallpaperListCount = 0;
  for (uint32_t i = 0; i < S.WallpaperCount; i++)
    if (S.Wallpapers[i][2] == 0 || GetFlag(S.Wallpapers[i][2])) S.WallpaperList[S.WallpaperListCount++] = i;
}

bool MailNewer(uint32_t a, uint32_t b) {  // sort key of 0x4544e0 (date, time), newest first
  return S.Mails[a][MailDateHi] > S.Mails[b][MailDateHi] ||
         (S.Mails[a][MailDateHi] == S.Mails[b][MailDateHi] && S.Mails[a][MailDateLo] > S.Mails[b][MailDateLo]);
}

// 0x4544e0 (10:37:05): inbox / sent lists, address book, who can be called / mailed.
void BuildLists() {
  SW(0x2eec) = SW(0x1f68);
  S.SentCount = S.InboxCount = 0;
  bool allRead = true;
  for (uint32_t i = 0; i < S.MailCount; i++) {
    if (!MailBit(i, 0)) continue;
    if ((S.Mails[i][MailKind] & 1) == 0) {
      if (!MailBit(i, 1)) allRead = false;
      S.Inbox[S.InboxCount++] = i;
    } else {
      S.Sent[S.SentCount++] = i;
    }
  }
  SetFlag(0xa3b, allRead);
  std::stable_sort(S.Inbox.begin(), S.Inbox.begin() + S.InboxCount, MailNewer);
  std::stable_sort(S.Sent.begin(), S.Sent.begin() + S.SentCount, MailNewer);
  SW(0x6a60) = S.SentCount;
  SW(0x6a64) = S.InboxCount;

  S.ContactCount = 0;
  for (uint32_t c = 0; c < MaxContacts; c++)
    if (ContactBit(c)) S.Contacts[S.ContactCount++] = c;
  std::stable_sort(S.Contacts.begin(), S.Contacts.begin() + S.ContactCount,
                   [](uint32_t a, uint32_t b) { return S.ContactOrder[a] < S.ContactOrder[b]; });
  SW(0x6a90) = S.ContactCount;

  // the four bytes of GlobalVars[6830] / [6848] name the contacts that can be called / mailed (0x459ca0)
  S.CanCall.fill(0);
  S.CanMail.fill(0);
  for (int i = 0; i < 4; i++) {
    const uint32_t a = (SW(0x6ab8) >> (i * 8)) & 0xff, b = (SW(0x6b00) >> (i * 8)) & 0xff;
    if (a < MaxContacts) S.CanCall[a] = 1;
    if (b < MaxContacts) S.CanMail[b] = 1;
  }
  BuildUnlocked();
}

// 0x45b9a0: answered mail
void MarkReplied(int mail) {
  for (uint32_t i = 0; i < S.InboxCount; i++)
    if (S.Inbox[i] == (uint32_t)mail) {
      SetMailBit(mail, 4, true);
      return;
    }
}

// 0x44d460: a sent mail goes to the top of the sent list
void PushSent(int mail) {
  for (uint32_t i = S.SentCount; i > 0; i--) S.Sent[i] = S.Sent[i - 1];
  S.Sent[0] = mail;
  S.SentCount++;
}

// 0x44d850: is there an unread mail in the inbox?
void CheckUnread() {
  S.HasUnread = 0;
  for (uint32_t i = 0; i < S.MailCount; i++)
    if ((S.Mails[i][MailKind] & 1) == 0 && MailBit(i, 0) && !MailBit(i, 1)) {
      S.HasUnread = 1;
      return;
    }
}

void ClearLinkHitAreas() { S.LinkAreas.clear(); }  // 0x45a950

// ------------------------------------------------------------------------------------------------ modes

namespace {

void SetMode(int mode) { SW(0x6a48) = mode; }

void MailEnterRead(int mail) {  // shared by the inbox and sent lists
  SW(0x6a74) = 0;
  SW(0x6a78) = MailLines(mail);
}

// 0x4548d0 mode 0: home screen
void ModeHome() {
  S.Hover = 0;
  if (MouseMode() && Hit(0, 8)) ClickDecide();
  if (Cancel()) {
    SetFlag(0xa30, 1);
    SetFlag(0xa31, 1);
    return;
  }
  if (!Decide()) return;
  if (GetFlag(0xa2d)) {
    SetFlag(0xa2f, 1);
    SetFlag(0xa33, 1);
    SetFlag(0xa31, 1);
    return;
  }
  if (!GetFlag(0xa2c)) {
    SetMode(0x14);
    SW(0x6a70) = 0;
    if (GetFlag(0xa3c) && GetFlag(800) && (GetFlag(0xa2b) || GetFlag(0xa2a))) SW(0x6a70) = 1;
    if (MouseMode()) SW(0x6a70) = 0xff;
    SW(0x6a7c) = 0;
    return;
  }
  // a new mail arrived: straight into the inbox
  SetFlag(0xa2c, 0);
  SetFlag(0x643, 1);
  S.Unk_eb994 = 0;
  PlaySe(0x9c);
  SetMode(3);
  SW(0x6a54) = 0;
  SW(0x6a58) = 0;
  SW(0x6a4c) = 0;
  if (MailBit(S.Inbox[SW(0x6a58) + SW(0x6a54) * 12], 1)) SW(0x6a58) = 1;
  if (MouseMode()) SW(0x6a58) = 0xff;
}

// 0x455ae0 mode 1: mail menu (inbox / sent)
void ModeMailMenu() {
  if (Cancel()) {
    SW(0x6a70) = 0;
    SetMode(0x14);
    return;
  }
  S.Hover = 0;
  if (MouseMode()) {
    SW(0x6a4c) = 0xff;
    for (int i = 0; i < 2; i++)
      if (Hit(i + 5, 1)) S.Hover = 1, SW(0x6a4c) = i;
    for (int i = 0; i < 2; i++)
      if (Hit(i + 5, 8)) ClickDecide();
  }
  if (!Decide()) {
    if (Up()) SW(0x6a4c) = SW(0x6a4c) == 0xff ? 0 : SW(0x6a4c) ^ 1;
    if (Down()) SW(0x6a4c) = SW(0x6a4c) == 0xff ? 0 : SW(0x6a4c) ^ 1;
  } else if (SW(0x6a4c) != 0xff) {
    SW(0x6a54) = 0;
    SW(0x6a58) = 0;
    if (SW(0x6a4c) == 0) {
      SetMode(3);
    } else {
      SetMode(2);
      Achievement(0x18);
    }
    if (MouseMode()) SW(0x6a58) = 0xff;
  }
}

// paging of a 12 entry list (shared by 0x457ca0 and 0x4587f0)
void ListPrevPage() { SW(0x6a54) = SW(0x6a54) == 0 ? SW(0x6a50) : SW(0x6a54) - 1; }
void ListNextPage() {
  if ((uint32_t)SW(0x6a54) < (uint32_t)SW(0x6a50))
    SW(0x6a54)++;
  else
    SW(0x6a54) = 0;
}

void ListMouse(uint32_t count) {
  SW(0x6a58) = 0xff;
  S.ArrowHover = 0;
  if (Hit(0, 0x200)) ListPrevPage();
  if (Hit(0, 0x400)) ListNextPage();
  if (Hit(0x18, 1)) S.Hover = 1, S.ArrowHover = 1;
  if (Hit(0x19, 1)) S.Hover = 1, S.ArrowHover = 2;
  if (Hit(0x18, 8)) ListPrevPage();
  if (Hit(0x19, 8)) ListNextPage();
  for (uint32_t i = 0; i < 12; i++)
    if (Hit(i + 0xc, 1) && i + SW(0x6a54) * 12 < count) S.Hover = 1, SW(0x6a58) = i;
  for (uint32_t i = 0; i < 12; i++)
    if (Hit(i + 0xc, 8) && i + SW(0x6a54) * 12 < count) ClickDecide();
}

// keyboard movement in a 12 entry list (0x457ca0 / 0x4587f0)
void ListKeys(uint32_t count, bool resetRowOnDownWrap) {
  if (Up()) {
    const int row = SW(0x6a58);
    if (row == 0xff) {
      SW(0x6a58) = 0;
    } else if (row == 0) {
      if (SW(0x6a54) == 0) {
        SW(0x6a54) = SW(0x6a50);
        SW(0x6a58) = count - SW(0x6a54) * 12 - 1;
      } else {
        SW(0x6a54)--;
        SW(0x6a58) = 0xb;
      }
    } else {
      SW(0x6a58) = row - 1;
    }
  }
  if (Down()) {
    const uint32_t row = SW(0x6a58);
    if (row == 0xff) {
      SW(0x6a58) = 0;
    } else if (row < 0xb && row + SW(0x6a54) * 12 < count - 1) {
      SW(0x6a58) = row + 1;
    } else {
      ListNextPage();
      SW(0x6a58) = 0;
    }
  }
  (void)resetRowOnDownWrap;
  if (Left()) {
    SW(0x6a58) = 0;
    ListPrevPage();
  }
  if (Right()) {
    SW(0x6a58) = 0;
    ListNextPage();
  }
}

// 0x457ca0 mode 2: sent mails
void ModeSentList() {
  if (S.SentCount == 0) {
    if (Cancel()) {
      SetMode(1);
      if (MouseMode()) SW(0x6a4c) = 0xff;
    }
    if (!Decide()) return;
    SetMode(1);
    if (MouseMode()) SW(0x6a4c) = 0xff;
    return;
  }
  SW(0x6a50) = (S.SentCount - 1) / 12;
  if (Cancel()) {
    SetMode(1);
    if (MouseMode()) SW(0x6a4c) = 0xff;
    return;
  }
  S.Hover = 0;
  if (MouseMode()) ListMouse(S.SentCount);
  if (Decide()) {
    if (SW(0x6a58) == 0xff) return;
    MailEnterRead(SW(0x6a5c));
    SetMode(4);
    return;
  }
  ListKeys(S.SentCount, true);
  if (SW(0x6a58) == 0xff) return;
  SW(0x6a5c) = S.Sent[SW(0x6a58) + SW(0x6a54) * 12];
}

// 0x4587f0 mode 3: inbox
void ModeInbox() {
  if (S.InboxCount == 0) {
    if (Cancel()) {
      SetMode(1);
      if (MouseMode()) SW(0x6a4c) = 0xff;
    }
    if (!Decide()) return;
    SetMode(1);
    if (MouseMode()) SW(0x6a4c) = 0xff;
    return;
  }
  SW(0x6a50) = (S.InboxCount - 1) / 12;
  if (Cancel()) {
    SetMode(1);
    if (MouseMode()) SW(0x6a4c) = 0xff;
    return;
  }
  S.Hover = 0;
  if (MouseMode()) ListMouse(S.InboxCount);
  int shown = -1;
  if (SW(0x6a58) != 0xff) shown = SW(0x6a5c);
  if (!Decide()) {
    ListKeys(S.InboxCount, false);
    if (SW(0x6a58) == 0xff) return;
    SW(0x6a5c) = S.Inbox[SW(0x6a58) + SW(0x6a54) * 12];
    return;
  }
  if (SW(0x6a58) == 0xff) return;
  const int mail = SW(0x6a5c);
  MailEnterRead(mail);
  Achievement(0x19);
  if (GetFlag(0xa35) && mail == SW(0x6aa0) && S.Mails[mail][MailReply] != 999) {
    S.LinkSel = 0xff;
    ClearLinkHitAreas();
    SetMode(0x1b);  // the phone trigger: choose a word to answer
  } else {
    SetMode(5);
  }
  if (shown >= 0) SetMailBit(shown, 1, true);  // read
}

void MailScroll(int linesVar, int countVar, int topVar) {
  (void)linesVar;
  S.ScrollHover = 0;
  if (MouseMode()) {
    if (Hit(0, 0x200) && SW(topVar) != 0) SW(topVar)--;
    if (Hit(0, 0x400) && (uint32_t)SW(countVar) > 0xc && (uint32_t)SW(topVar) < (uint32_t)SW(countVar) - 0xc)
      SW(topVar)++;
    if (Hit(0x2e, 1)) S.Hover = 1, S.ScrollHover = 1;
    if (Hit(0x2f, 1)) S.Hover = 1, S.ScrollHover = 2;
    if (Hit(0x2e, 8)) {
      if (SW(topVar) != 0) SW(topVar)--;
    } else if (Hit(0x2f, 8)) {
      if ((uint32_t)SW(countVar) > 0xc && (uint32_t)SW(topVar) < (uint32_t)SW(countVar) - 0xc) SW(topVar)++;
    } else if (Hit(0, 8)) {
      ClickDecide();
    }
  }
}

void MailScrollKeys(int countVar, int topVar) {
  if (Up() && SW(topVar) != 0) SW(topVar)--;
  if (Down() && (uint32_t)SW(countVar) > 0xc && (uint32_t)SW(topVar) < (uint32_t)SW(countVar) - 0xc) SW(topVar)++;
}

// 0x458f90 mode 4: a sent mail
void ModeReadSent() {
  const int mail = SW(0x6a5c);
  if (Cancel()) {
    SetMode(2);
    if (MouseMode()) SW(0x6a58) = 0xff;
    return;
  }
  S.Hover = 0;
  MailScroll(0, 0x6a78, 0x6a74);
  if (!Decide()) {
    MailScrollKeys(0x6a78, 0x6a74);
    return;
  }
  if (S.Mails[mail][MailAttach] != 999) {
    SW(0x6a80) = MouseMode() ? 0xff : 0;
    SetMode(0x13);
    return;
  }
  SetMode(2);
  if (MouseMode()) SW(0x6a58) = 0xff;
}

void Finished() {  // the script closes the phone after this mail (a "phone trigger" mail)
  SetFlag(0xa31, 1);
  SetFlag(0xa2e, 1);
  SetFlag(0xa33, 1);
}

// 0x4591e0 mode 5: a received mail
void ModeReadInbox() {
  const int mail = SW(0x6a5c);
  if (Cancel()) {
    if (MailBit(mail, 3) && !MailBit(mail, 2)) {
      Finished();
      return;
    }
    SetMode(3);
    if (MouseMode()) SW(0x6a58) = 0xff;
    return;
  }
  S.Hover = 0;
  MailScroll(0, 0x6a78, 0x6a74);
  if (!Decide()) {
    MailScrollKeys(0x6a78, 0x6a74);
    return;
  }
  if (MailBit(mail, 3) && !MailBit(mail, 2)) {
    Finished();
    return;
  }
  if (S.Mails[mail][MailAttach] == 999) {
    if (!GetFlag(0xa29) || !MailBit(mail, 2) || MailBit(mail, 4) || S.Mails[mail][MailReply] == 999) {
      SetMode(3);
      if (MouseMode()) SW(0x6a58) = 0xff;
      return;
    }
  }
  SW(0x6a80) = MouseMode() ? 0xff : 0;
  SetMode(0x13);
}

// 0x459520 mode 6: address book
void ModeAddressBook() {
  if (Cancel()) {
    if (!GetFlag(0x65f)) {
      SW(0x6a70) = MouseMode() ? 0xff : 1;
      SetMode(0x14);
    }
    return;
  }
  S.Hover = 0;
  if (MouseMode()) {
    SW(0x6a94) = 0xff;
    for (uint32_t i = 0; i < S.ContactCount; i++)
      if (Hit(i + 0xc, 1)) S.Hover = 1, SW(0x6a94) = i;
    for (uint32_t i = 0; i < S.ContactCount; i++)
      if (Hit(i + 0xc, 8)) ClickDecide();
  }
  if (Decide() && SW(0x6a94) != 0xff) {
    SW(0x6b04) = 0;
    if (GetFlag(0xa29)) {
      const uint32_t c = S.Contacts[SW(0x6a94)];
      if ((GetFlag(0xa2a) && S.CanMail[c]) || (GetFlag(0xa2b) && S.CanCall[c])) {
        SetMode(7);
        if (MouseMode()) SW(0x6b04) = 0xff;
        return;
      }
    }
  }
  if (Up()) {
    const uint32_t row = SW(0x6a94);
    SW(0x6a94) = row == 0xff ? 0 : (row == 0 ? S.ContactCount : row) - 1;
  }
  if (Down()) {
    const uint32_t row = SW(0x6a94);
    SW(0x6a94) = (row != 0xff && row < S.ContactCount - 1) ? row + 1 : 0;
  }
}

// 0x459760 mode 7: call or mail the chosen contact
void ModeContact() {
  const uint32_t c = S.Contacts[SW(0x6a94)];
  const bool canMail = GetFlag(0xa2a) && S.CanMail[c];
  const bool canCall = GetFlag(0xa2b) && S.CanCall[c];
  if (Cancel()) {
    SetMode(6);
    if (MouseMode()) SW(0x6a94) = 0xff;
    return;
  }
  S.Hover = 0;
  if (MouseMode()) {
    SW(0x6b04) = 0xff;
    if (Hit(10, 1)) S.Hover = 1, SW(0x6b04) = 0;
    if (Hit(0xb, 1) && canMail && canCall) S.Hover = 1, SW(0x6b04) = 1;
    if (Hit(10, 8)) ClickDecide();
    if (Hit(0xb, 8) && canMail && canCall) ClickDecide();
  }
  if (!Decide()) {
    for (bool pressed : {Up(), Down()}) {
      if (!pressed) continue;
      if ((uint32_t)SW(0x6b04) == 0xff)
        SW(0x6b04) = 0;
      else if (canMail && canCall)
        SW(0x6b04) ^= 1;
    }
    return;
  }
  if (SW(0x6b04) == 0xff) return;
  SW(0x6a98) = S.Contacts[SW(0x6a94)];
  SetFlag(SW(0x6b04) == 0 && canCall ? 0xa36 : 0xa37, 1);
  SetFlag(0xa33, 1);
  SetFlag(0xa31, 1);
}

// 0x4599c0 mode 9: "sent" notice
void ModeSentNotice() {
  if (S.NoticeTimer == 0) {
    PlaySe(0xa2);
    SetMode(0x18);
    return;
  }
  S.NoticeTimer--;
}

// 0x454b20 mode 13: settings menu (wallpaper, ringtone, ...)
void ModeSettings() {
  if (Cancel()) {
    SW(0x6a70) = 3;
    SetMode(0x14);
    return;
  }
  S.Hover = 0;
  if (MouseMode()) {
    SW(0x6aec) = 0xff;
    for (int i = 0; i < 3; i++)
      if (Hit(i + 5, 1)) S.Hover = 1, SW(0x6aec) = i;
    for (int i = 0; i < 3; i++)
      if (Hit(i + 5, 8)) ClickDecide();
  }
  if (!Decide()) {
    if (Up()) SW(0x6aec) = SW(0x6aec) == 0xff ? 0 : (SW(0x6aec) == 0 ? 2 : SW(0x6aec) - 1);
    if (Down()) {
      const uint32_t v = SW(0x6aec);
      SW(0x6aec) = (v == 0xff || v > 1) ? 0 : v + 1;
    }
    return;
  }
  switch (SW(0x6aec)) {
    case 0: {  // wallpapers
      uint32_t i = 0;
      for (; i < S.WallpaperListCount; i++)
        if ((uint32_t)SW(0x1f68) == S.WallpaperList[i]) break;
      if (i == S.WallpaperListCount) i = S.WpSel;
      S.WpPages = (S.WallpaperListCount + 5) / 6;
      S.WpPage = i / 6;
      S.WpSel = i % 6;
      SetMode(0xe);
      if (MouseMode()) S.WpSel = 0xff;
      S.WpPrev = SW(0x1f68);
      return;
    }
    case 1:
    case 2: {  // ringtones for calls (1) and mails (2)
      const int var = SW(0x6aec) == 1 ? 0x1f6c : 0x1f74;
      SW(0x6af0) = 0;
      if (SW(var) != 0xffff)
        for (uint32_t i = 0; i < S.RingtoneListCount; i++)
          if ((uint32_t)SW(var) == S.Ringtones[S.RingtoneList[i]][SW(0x6aec) == 1 ? 0 : 1]) {
            SW(0x6af0) = i + 1;
            break;
          }
      SW(0x6af4) = S.RingtoneListCount + 1;
      SetMode(SW(0x6aec) == 1 ? 0xf : 0x10);
      break;
    }
    case 3:
      SW(0x6af0) = SW(0x1f70) == 0xffff ? 0 : SW(0x1f70) + 1;
      SetMode(0x11);
      break;
    case 4:
      SW(0x6af0) = SW(0x1f78) == 0xffff ? 0 : SW(0x1f78) + 1;
      SetMode(0x12);
      break;
    default:
      return;
  }
  if (MouseMode()) SW(0x6af0) = 0xff;
}

void WpPrevPage() { S.WpPage = (S.WpPage == 0 ? S.WpPages : S.WpPage) - 1; }
void WpNextPage() { S.WpPage = S.WpPage < S.WpPages - 1 ? S.WpPage + 1 : 0; }

// 0x454e90 mode 14: wallpapers
void ModeWallpapers() {
  if (Cancel()) {
    SetMode(0xd);
    SW(0x2eec) = SW(0x1f68);
    if (MouseMode()) SW(0x6aec) = 0xff;
    return;
  }
  S.Hover = 0;
  if (MouseMode()) {
    S.WpSel = 0xff;
    S.ArrowHover = 0;
    if (Hit(0, 0x200)) WpPrevPage();
    if (Hit(0, 0x400)) WpNextPage();
    if (Hit(0x18, 1)) S.Hover = 1, S.ArrowHover = 1;
    if (Hit(0x19, 1)) S.Hover = 1, S.ArrowHover = 2;
    if (Hit(0x18, 8)) WpPrevPage();
    if (Hit(0x19, 8)) WpNextPage();
    for (uint32_t i = 0; i < 6; i++)
      if (Hit(i + 0x1c, 1) && S.WpPage * 6 + 1 + i <= S.WallpaperListCount) S.Hover = 1, S.WpSel = i;
    for (uint32_t i = 0; i < 6; i++)
      if (Hit(i + 0x1c, 8) && S.WpPage * 6 + 1 + i <= S.WallpaperListCount) ClickDecide();
  }
  if (Decide() && S.WpSel != 0xff) {
    SW(0x6af8) = MouseMode() ? 0xff : 0;
    SetMode(0x23);
  }
  if (Up()) {
    if (S.WpSel == 0xff) {
      S.WpSel = 0;
    } else if (S.WpSel == 0) {
      if (S.WpPage != 0) {
        S.WpPage--;
        S.WpSel = 5;
      } else {
        S.WpPage = S.WpPages - 1;
        S.WpSel = S.WallpaperListCount - S.WpPage * 6 - 1;
      }
    } else {
      S.WpSel--;
    }
  }
  if (Down()) {
    if (S.WpSel == 0xff) {
      S.WpSel = 0;
    } else if (S.WpPage * 6 + 1 + S.WpSel == S.WallpaperListCount) {
      S.WpPage = 0;
      S.WpSel = 0;
    } else if (S.WpSel < 5) {
      S.WpSel++;
    } else {
      S.WpPage++;
      S.WpSel = 0;
    }
  }
  if (Left()) {
    S.WpSel = 0;
    WpPrevPage();
  }
  if (Right()) {
    S.WpSel = 0;
    WpNextPage();
  }
}

// 0x455200 modes 15/16: ringtone list
void ModeRingtones() {
  if (Cancel()) {
    SetMode(0xd);
    if (MouseMode()) SW(0x6aec) = 0xff;
    return;
  }
  S.Hover = 0;
  if (MouseMode()) {
    SW(0x6af0) = 0xff;
    for (uint32_t i = 0; i < 12; i++)
      if (Hit(i + 0xc, 1) && i < (uint32_t)SW(0x6af4)) S.Hover = 1, SW(0x6af0) = i;
    for (uint32_t i = 0; i < 12; i++)
      if (Hit(i + 0xc, 8) && i < (uint32_t)SW(0x6af4)) ClickDecide();
  }
  if (Decide() && SW(0x6af0) != 0xff) {
    SW(0x6af8) = MouseMode() ? 0xff : 0;
    SetMode(0x1d);
  }
  if (Up()) SW(0x6af0) = SW(0x6af0) == 0xff ? 0 : (SW(0x6af0) == 0 ? SW(0x6af4) : SW(0x6af0)) - 1;
  if (Down()) {
    const uint32_t v = SW(0x6af0);
    SW(0x6af0) = (v != 0xff && v < (uint32_t)SW(0x6af4) - 1) ? v + 1 : 0;
  }
}

// 0x4553b0 modes 17/18: four entry lists (vibration, ...)
void ModeFour() {
  if (Cancel()) {
    SetMode(0xd);
    if (MouseMode()) SW(0x6aec) = 0xff;
    return;
  }
  if (Decide()) {
    SW(0x6af8) = 0;
    SetMode(0x20);
  }
  if (Up()) SW(0x6af0) = SW(0x6af0) == 0 ? 3 : SW(0x6af0) - 1;
  if (Down()) SW(0x6af0) = (uint32_t)SW(0x6af0) < 3 ? SW(0x6af0) + 1 : 0;
}

// what an attachment does, shared by 0x455470 (mode 19) and 0x457310 (mode 28)
void OpenAttachment(int returnMode) {
  const auto& a = S.Attach[S.AttachIdx];
  if (a[0] == 5 && returnMode == 0x1b) return;  // not offered after a word was chosen (0x457310)
  switch (a[0]) {
    case 0:
    case 4:  // picture
      SetFlag(0xa3a, a[0] == 4);
      SetMode(200);
      SW(0x62e8) = SW(0x6ae8);
      S.ReturnMode = returnMode;
      S.SavedFlag9c6 = GetFlag(0x9c6);
      S.SavedFlagA38 = GetFlag(0xa38);
      SetFlag(0xa38, 0);
      SetFlag(0x9c6, 0);
      return;
    case 1:  // a conversation with pictures
      SetMode(0xca);
      S.ReturnMode = returnMode;
      break;
    case 2: {  // music
      SetMode(0xce);
      S.ReturnMode = returnMode;
      const uint32_t r = a[2];
      S.AttachPos = 1;
      PlayBgm(S.Ringtones[r][0], true);
      SetFlag(S.Ringtones[r][3], 1);
      S.PlayingId = S.Ringtones[r][0];
      S.PlayTime = 0;
      S.Unk_6f54 = 0;
      S.Unk_6f58 = 0x78;
      S.PlayingIdx = r;
      Achievement(3);
      return;
    }
    case 3: {  // text pages
      SetMode(0xcc);
      S.ReturnMode = returnMode;
      S.SavedFlag9c6 = GetFlag(0x9c6);
      S.SavedFlagA38 = GetFlag(0xa38);
      SetFlag(0xa38, 0);
      SetFlag(0x9c6, 0);
      SetFlag(0x645, 1);
      SW(0x6acc) = SW(0x6ae8);
      SW(0x6ad4) = 0;
      S.AttachPos = 0;
      SW(0x6ad0) = a[2];
      S.PageLines = a[3];
      SW(0x6adc) = S.PageLines < 0x21 ? 0 : S.PageLines - 0x20;
      SetFlag(a[4], 1);
      S.AttachPos = 1;
      Achievement(3);
      return;
    }
    case 5:
      SetMode(0xcf);
      SW(0x2ef0) = 0;
      S.ReturnMode = returnMode;
      break;
    default:
      return;
  }
  if (a[0] == 1 || a[0] == 5) {
    if (returnMode == 5) S.ReturnMode = 5 - (SW(0x6a4c) != 0);
    S.SavedFlag9c6 = GetFlag(0x9c6);
    S.SavedFlagA38 = GetFlag(0xa38);
    SetFlag(0xa38, 0);
    SetFlag(0x9c6, 0);
    SetFlag(0x645, 1);
    S.AttachPos = 2;
    const uint32_t w = a[3];
    SW(0x6b14) = a[2];
    if (w != 999 && w < S.WallpaperCount && S.Wallpapers[w][2] != 0) SetFlag(S.Wallpapers[w][2], 1);
    S.AttachPos += 2;
    S.AttachToggle = 0;
    SetFlag(0x647, 0);
  }
  Achievement(3);
}

void StartReply(int mail, int reply, int returnMode) {  // shared by 0x455470 and 0x457310
  SetMode(0x16);
  S.ReturnMode = returnMode;
  SW(0x6a84) = reply;
  SW(0x6a88) = 0;
  const int n = LineCount(S.Mails[reply][MailText] + 2, 0x116, 0x18) + 1;
  const int t = LineCount(S.Mails[reply][MailText], 0xfe, 0x18);
  SW(0x6a8c) = n + (t == 0 ? 1 : t);
  (void)mail;
}

// 0x455470 mode 19: answer / open attachment menu of a mail
void ModeMailActions() {
  const int mail = SW(0x6a5c);
  bool canReply = false;
  uint32_t entries = 0;
  if (GetFlag(0xa29) && MailBit(mail, 2) && !MailBit(mail, 4) && S.Mails[mail][MailReply] != 999) {
    canReply = true;
    entries = 1;
  }
  if (S.Mails[mail][MailAttach] != 999) entries++;
  if (Cancel()) {
    SetMode(5 - (SW(0x6a4c) != 0));
    return;
  }
  S.Hover = 0;
  if (MouseMode()) {
    SW(0x6a80) = 0xff;
    if (Hit(10, 1)) S.Hover = 1, SW(0x6a80) = 0;
    if (entries > 1 && Hit(0xb, 1)) S.Hover = 1, SW(0x6a80) = 1;
    if (Hit(10, 8)) ClickDecide();
    if (entries > 1 && Hit(0xb, 8)) ClickDecide();
  }
  const uint32_t sel = SW(0x6a80);
  if (sel == 0xff || !Decide()) {
    if (Up()) {
      if (sel == 0xff)
        SW(0x6a80) = 0;
      else if (entries > 1)
        SW(0x6a80) = sel ^ 1;
    }
    if (Down()) {
      if ((uint32_t)SW(0x6a80) == 0xff)
        SW(0x6a80) = 0;
      else if (entries > 1)
        SW(0x6a80) ^= 1;
    }
    return;
  }
  if (canReply && sel == 0) {
    if (MailBit(mail, 3)) Finished();
    StartReply(mail, S.Mails[mail][MailReply], 5);
    return;
  }
  S.AttachIdx = S.Mails[mail][MailAttach];
  OpenAttachment(5);
  Achievement(3);
}

// 0x456550 mode 20: main menu (mail / address book / settings)
void ModeMainMenu() {
  if (Cancel()) {
    SetMode(0);
    SW(0x6a70) = 0xff;
    return;
  }
  S.Hover = 0;
  if (MouseMode()) {
    SW(0x6a70) = 0xff;
    for (int i = 0; i < 3; i++)
      if (Hit(i + 2, 1)) S.Hover = 1, SW(0x6a70) = i == 2 ? 3 : i;
    for (int i = 0; i < 3; i++)
      if (Hit(i + 2, 8)) ClickDecide();
  }
  if (!Decide()) {
    const uint32_t v = SW(0x6a70);
    if (InDown & (BtnLeft | BtnRight)) SW(0x6a70) = v == 0xff ? 0 : (v < 2 ? v ^ 1 : v);
    if (InDown & (BtnUp | BtnDown)) SW(0x6a70) = (uint32_t)SW(0x6a70) == 0xff ? 0 : ((uint32_t)SW(0x6a70) < 2 ? 3 : 1);
    return;
  }
  switch (SW(0x6a70)) {
    case 0:
      SW(0x6a4c) = MouseMode() ? 0xff : 0;
      SetMode(1);
      break;
    case 1:
      SW(0x6a94) = MouseMode() ? 0xff : 0;
      SetMode(6);
      break;
    case 3:
      SW(0x6aec) = MouseMode() ? 0xff : 0;
      SetMode(0xd);
      BuildUnlocked();
      break;
  }
}

// 0x4567d0 mode 21: the main menu entry chosen by the script
void ModeMainMenuScripted() {
  switch (SW(0x6a70)) {
    case 0xff:
      SetMode(0);
      break;
    case 0:
      SW(0x6a4c) = MouseMode() ? 0xff : 0;
      SetMode(1);
      break;
    case 2:
      SW(0x6a94) = MouseMode() ? 0xff : 0;
      SetMode(6);
      break;
    case 3:
      SW(0x6aec) = MouseMode() ? 0xff : 0;
      SetMode(0xd);
      break;
  }
}

void SendReply(int mail, int reply) {  // shared by 0x4568a0 and 0x458df0
  SetMailBit(reply, 0, true);
  if (GetFlag(0xa32)) PushSent(reply);
  if (mail != 0xffff) {
    if (GetFlag(0xa32)) MarkReplied(mail);
    SetMailBit(mail, 4, true);
  }
  S.NoticeTimer = 0x3c;
  SetMode(9);
}

// 0x4568a0 mode 22: the answer (shown before sending)
void ModeReply() {
  const int mail = SW(0x6a5c), reply = SW(0x6a84);
  if (Cancel() && S.ReturnMode == 0x1b) {
    SW(0x6b30) = 999;
    SW(0x6b34) = 999;
    ClearLinkHitAreas();
    SetMode(0x1b);
    if (MouseMode()) S.LinkSel = 0xff;
    return;
  }
  S.ScrollHover = 0;
  S.Hover = 0;
  MailScroll(0, 0x6a8c, 0x6a88);
  if (!Decide()) {
    MailScrollKeys(0x6a8c, 0x6a88);
    return;
  }
  if (S.ReturnMode != 0x1b) {
    SendReply(mail, reply);
    return;
  }
  SetMode(0x28);  // confirm the answer chosen by a word
  if (MouseMode()) SW(0x6afc) = 0xff;
}

// 0x456ba0 mode 24: back to the mail after the notice
void ModeAfterSend() {
  const int mail = SW(0x6a5c);
  if (S.ReturnMode == 5 || S.ReturnMode == 0x1b) Achievement(0x1a);
  if (!Cancel()) {
    S.Hover = 0;
    if (MouseMode() && Hit(0, 8)) ClickDecide();
    if (!Decide()) return;
  }
  if (mail != 0xffff) SetMode(S.ReturnMode);
}

// 0x456c30 mode 27: the phone trigger, choosing an underlined word of the mail (S.LinkSel); the chosen word picks the
// answer (reply slot MailReply + word). Mouse / touch: the word under the pointer is chosen (none otherwise, the
// original hit ids 0x30 / 0x44 / 0x58 / 0x6c are the words 0..3) and a click takes it. Keys: Up / Down walk over the
// words of the shown lines (0x442520 lists them; here the hit areas of the drawn text, S.LinkAreas, are the same
// set), the first press chooses the first one, past the ends the text scrolls.
void ModePhoneTrigger() {
  const int mail = SW(0x6a5c);
  if (Cancel()) {
    SetMode(3);
    if (MouseMode()) SW(0x6a58) = 0xff;
    return;
  }
  S.ScrollHover = 0;
  S.Hover = 0;
  MailScroll(0, 0x6a78, 0x6a74);
  if (MouseMode()) {
    S.LinkSel = 0xff;
    for (uint32_t word = 0; word < 4; word++)
      if (Hit(48 + 20 * word, 1)) S.Hover = 1, S.LinkSel = word;
    if (Hit(0, 8)) ClickDecide();
  }
  if (Decide()) {
    if (S.Mails[mail][MailAttach] == 999) {
      if (!GetFlag(0xa29) || !GetFlag(0xa35) || mail != SW(0x6aa0) || S.Mails[mail][MailReply] == 999 ||
          MailBit(mail, 4)) {
        SetMode(3);
        if (MouseMode()) SW(0x6a58) = 0xff;
        return;
      }
      if (S.LinkSel == 0xff) return;
    }
    SW(0x6a80) = MouseMode() ? 0xff : 0;
    SetMode(0x1c);
    return;
  }
  if (MouseMode()) return;
  const bool up = Up(), down = Down();
  if (up == down) return;
  std::vector<uint32_t> shown;  // the words of the shown lines, in order
  for (const auto& a : S.LinkAreas)
    if (std::find(shown.begin(), shown.end(), (uint32_t)a.Word) == shown.end()) shown.push_back((uint32_t)a.Word);
  const auto at = std::find(shown.begin(), shown.end(), S.LinkSel);
  if (at == shown.end()) {
    if (!shown.empty()) {
      S.LinkSel = shown.front();
      return;
    }
  } else if (up && at != shown.begin()) {
    S.LinkSel = *(at - 1);
    return;
  } else if (down && at + 1 != shown.end()) {
    S.LinkSel = *(at + 1);
    return;
  }
  if (up && SW(0x6a74) != 0) SW(0x6a74)--;
  if (down && (uint32_t)SW(0x6a78) > 12 && (uint32_t)SW(0x6a74) < (uint32_t)SW(0x6a78) - 12) SW(0x6a74)++;
}

// 0x457310 mode 28: answer with the chosen word or open the attachment
void ModeTriggerActions() {
  const int mail = SW(0x6a5c);
  bool canReply = false;
  uint32_t entries = 0;
  if (GetFlag(0xa29) && GetFlag(0xa35) && mail == SW(0x6aa0) && S.Mails[mail][MailReply] != 999 &&
      !MailBit(mail, 4) && S.LinkSel != 0xff) {
    canReply = true;
    entries = 1;
  }
  if (S.Mails[mail][MailAttach] != 999) entries++;
  if (Cancel()) {
    ClearLinkHitAreas();
    SetMode(0x1b);
    if (MouseMode()) S.LinkSel = 0xff;
    return;
  }
  S.Hover = 0;
  if (MouseMode()) {
    SW(0x6a80) = 0xff;
    if (Hit(10, 1)) S.Hover = 1, SW(0x6a80) = 0;
    if (entries > 1 && Hit(0xb, 1)) S.Hover = 1, SW(0x6a80) = 1;
    if (Hit(10, 8)) ClickDecide();
    if (entries > 1 && Hit(0xb, 8)) ClickDecide();
  }
  if (!Decide()) {
    for (bool pressed : {Up(), Down()}) {
      if (!pressed) continue;
      if ((uint32_t)SW(0x6a80) == 0xff)
        SW(0x6a80) = 0;
      else if (entries > 1)
        SW(0x6a80) ^= 1;
    }
    return;
  }
  if (SW(0x6a80) == 0xff) return;
  if (canReply && SW(0x6a80) == 0) {
    const int reply = S.Mails[mail][MailReply + S.LinkSel];
    SW(0x6b30) = mail;
    SW(0x6b34) = reply;
    StartReply(mail, reply, 0x1b);
    return;
  }
  S.AttachIdx = S.Mails[mail][MailAttach];
  OpenAttachment(0x1b);
}

// 0x4579a0 mode 29: set or listen to a ringtone
void ModeRingtoneActions() {
  if (Cancel()) {
    SetMode(SW(0x6aec) == 1 ? 0xf : 0x10);
    if (MouseMode()) SW(0x6af0) = 0xff;
    return;
  }
  S.Hover = 0;
  if (MouseMode()) {
    SW(0x6af8) = 0xff;
    if (Hit(10, 1)) S.Hover = 1, SW(0x6af8) = 0;
    if (SW(0x6af0) != 0 && Hit(0xb, 1)) S.Hover = 1, SW(0x6af8) = 1;
    if (Hit(10, 8)) ClickDecide();
    if (SW(0x6af0) != 0 && Hit(0xb, 8)) ClickDecide();
  }
  if (Decide() && SW(0x6af8) != 0xff) {
    const int sel = SW(0x6af0);
    if (SW(0x6af8) == 1 || sel == 0) {
      SetMode(0x1e);
      const int col = SW(0x6aec) == 1 ? 0 : 1;
      const int var = SW(0x6aec) == 1 ? 0x1f6c : 0x1f74;
      SW(var) = sel == 0 ? 0xffff : S.Ringtones[S.RingtoneList[sel - 1]][col];
    } else {
      SetMode(0x1f);
      const uint32_t r = S.RingtoneList[sel - 1];
      S.PlayTime = 0;
      S.ReturnMode = (SW(0x6aec) != 1) + 0xf;
      S.Unk_6f54 = 0;
      S.PlayingIdx = r;
      S.Unk_6f58 = 0x78;
      S.PlayingId = S.Ringtones[r][0];
      PlayBgm(S.PlayingId, true);
    }
  }
  for (bool pressed : {Up(), Down()}) {
    if (!pressed) continue;
    if ((uint32_t)SW(0x6af8) == 0xff)
      SW(0x6af8) = 0;
    else if (SW(0x6af0) != 0)
      SW(0x6af8) ^= 1;
  }
}

void ResumeSceneBgm() {  // 0x458220 / 0x456220: back to the music of the scene
  if (SW(0x4358) != 0xffff)
    PlayBgm(SW(0x4358), GetFlag(0x9b4));
  else
    PlayBgm(0xffffffff, false);
}

void CountPlayTime() {
  if (BgmPlaying(S.PlayingId) && ++S.PlayTime > 21599999) S.PlayTime -= 21600000;
}

// 0x458190 mode 30: "ringtone set" notice
void ModeRingtoneSet() {
  Achievement(0x1d);
  if (!Cancel()) {
    if (MouseMode() && Hit(0, 8)) ClickDecide();
    if (!Decide()) return;
  }
  SetMode(SW(0x6aec) == 1 ? 0xf : 0x10);
  if (MouseMode()) SW(0x6af0) = 0xff;
}

// 0x458220 mode 31: listening to a ringtone
void ModeRingtonePlay() {
  CountPlayTime();
  const bool cancel = Cancel();
  if (MouseMode() && Hit(0, 8)) ClickDecide();
  if (Decide() || cancel) {
    SetMode(S.ReturnMode);
    ResumeSceneBgm();
  }
}

// 0x458310 mode 32: vibration pattern set / try
void ModeFourActions() {
  if (Cancel()) {
    SetMode(SW(0x6aec) == 3 ? 0x11 : 0x12);
    if (MouseMode()) SW(0x6af0) = 0xff;
    return;
  }
  if (Decide()) {
    if (SW(0x6af8) == 1 || SW(0x6af0) == 0) {
      SetMode(0x21);
      const int var = SW(0x6aec) == 3 ? 0x1f70 : 0x1f78;
      SW(var) = SW(0x6af0) == 0 ? 0xffff : SW(0x6af0) - 1;
    } else {
      SetMode(0x26);
      if (SW(0x6af0) >= 1 && SW(0x6af0) <= 3) SetFlag(0x647 + SW(0x6af0), 1);
    }
  }
  if (SW(0x6af0) != 0) {
    if (Up()) SW(0x6af8) ^= 1;
    if (Down()) SW(0x6af8) ^= 1;
  }
}

// 0x458470 mode 33: notice
void ModeFourSet() {
  if (Cancel() || Decide()) {
    SetMode(SW(0x6aec) == 3 ? 0x11 : 0x12);
    if (MouseMode()) SW(0x6af0) = 0xff;
  }
}

// 0x4584d0 mode 35: set or look at a wallpaper
void ModeWallpaperActions() {
  if (Cancel()) {
    SetMode(0xe);
    if (MouseMode()) S.WpSel = 0xff;
    return;
  }
  S.Hover = 0;
  if (MouseMode()) {
    SW(0x6af8) = 0xff;
    if (Hit(10, 1)) S.Hover = 1, SW(0x6af8) = 0;
    if (Hit(0xb, 1)) S.Hover = 1, SW(0x6af8) = 1;
    if (Hit(10, 8)) ClickDecide();
    if (Hit(0xb, 8)) ClickDecide();
  }
  if (Decide() && SW(0x6af8) != 0xff) {
    const uint32_t w = S.WallpaperList[S.WpSel + S.WpPage * 6];
    if (SW(0x6af8) == 1) {
      SetMode(0x24);
      SW(0x1f68) = w;
      SW(0x2eec) = w;
      return;
    }
    SetMode(0x25);
    SW(0x2eec) = w;
    return;
  }
  for (bool pressed : {Up(), Down()}) {
    if (!pressed) continue;
    SW(0x6af8) = (uint32_t)SW(0x6af8) == 0xff ? 0 : SW(0x6af8) ^ 1;
  }
}

// 0x458690 mode 36: "wallpaper set"
void ModeWallpaperSet() {
  Achievement(0x1c);
  if (!Cancel()) {
    if (MouseMode() && Hit(0, 8)) ClickDecide();
    if (!Decide()) return;
  }
  SetMode(0xe);
  if (MouseMode()) S.WpSel = 0xff;
}

// 0x458730 mode 37: looking at a wallpaper
void ModeWallpaperView() {
  if (!Cancel()) {
    if (MouseMode() && Hit(0, 8)) ClickDecide();
    if (!Decide()) return;
  }
  SetMode(0x23);
  if (MouseMode()) SW(0x6af8) = 0xff;
}

// 0x4587a0 mode 38: trying a vibration
void ModeFourTry() {
  if (Cancel() || Decide()) {
    SetMode(0x20);
    SetFlag(0x648, 0);
    SetFlag(0x649, 0);
    SetFlag(0x64a, 0);
  }
}

// 0x458df0 mode 40: send the answer chosen by a word?
void ModeTriggerConfirm() {
  const int mail = SW(0x6a5c), reply = SW(0x6a84);
  if (Cancel()) SetMode(0x16);
  S.Hover = 0;
  if (MouseMode()) {
    SW(0x6afc) = 0xff;
    if (Hit(10, 1)) S.Hover = 1, SW(0x6afc) = 0;
    if (Hit(10, 8)) ClickDecide();
  }
  if (!Decide() || SW(0x6afc) == 0xff) {
    if (Up() || Down()) SW(0x6afc) = 0;
    return;
  }
  SendReply(mail, reply);
}

// attachments: 0x455c80 .. 0x4564e0
void ModePictureIn() {  // 200
  if ((uint32_t)SW(0x6b0c) < 0x100) {
    SW(0x6b0c) += 0x10;
    if (SW(0x6b0c) == 0x100) {
      SetFlag(0x642, 1);
      SW(0x6b08) = S.Attach[S.AttachIdx][1];
    }
    return;
  }
  if (!Cancel()) {
    if (MouseMode() && Hit(0, 8)) ClickDecide();
    if (!Decide()) return;
  }
  if (!GetFlag(0x64c)) SetMode(0xc9);
}

void RestoreFlags() {
  SetFlag(0xa38, S.SavedFlagA38);
  SetFlag(0x9c6, S.SavedFlag9c6);
}

void ModePictureOut() {  // 201
  RestoreFlags();
  if (SW(0x6b0c) == 0)
    SetMode(S.ReturnMode);
  else
    SW(0x6b0c) -= 0x10;
}

void ModeStoryIn() {  // 202: pictures with text, page by page
  if (S.AttachToggle == 0) {
    SetFlag(0x647, 0);
    if ((uint32_t)SW(0x6b10) < 0x100) {
      SW(0x6b10) += 0x10;
      return;
    }
  } else {
    SetFlag(0x647, 1);
  }
  if (Cancel()) {
    SetMode(0xcb);
    return;
  }
  if (MouseMode() && Hit(0, 8)) ClickDecide();
  if (!Decide()) return;
  auto& a = S.Attach[S.AttachIdx];
  const uint32_t pic = a[S.AttachPos];
  if (pic == 0xff) {
    S.AttachPos++;
    SetMode(0xcb);
    return;
  }
  const uint32_t w = a[S.AttachPos + 1];
  S.AttachPos += 2;
  if (w != 999 && w < S.WallpaperCount && S.Wallpapers[w][2] != 0) SetFlag(S.Wallpapers[w][2], 1);
  Achievement(3);
  S.AttachToggle ^= 1;
  if (S.AttachToggle) {
    SetFlag(0x646, 1);
    SW(0x6b1c) = pic;
  } else {
    SetFlag(0x645, 1);
    SW(0x6b14) = pic;
  }
}

void ModeStoryOut() {  // 203
  RestoreFlags();
  if (SW(0x6b10) == 0)
    SetMode(S.ReturnMode);
  else
    SW(0x6b10) -= 0x10;
}

void ModeTextIn() {  // 204: text pages
  if ((uint32_t)SW(0x6ac8) < 0x100) {
    SW(0x6ac8) += 0x10;
    return;
  }
  if (Cancel()) {
    SetMode(0xcd);
    return;
  }
  S.ScrollHover = 0;
  S.Hover = 0;
  if (MouseMode()) {
    if (Hit(0, 0x200) && SW(0x6ad4) != 0) SW(0x6ad4)--;
    if (Hit(0, 0x400) && (uint32_t)SW(0x6ad4) < (uint32_t)SW(0x6adc)) SW(0x6ad4)++;
    if (Hit(0x1a, 1)) S.Hover = 1, S.ScrollHover = 1;
    if (Hit(0x1b, 1)) S.Hover = 1, S.ScrollHover = 2;
    if (Hit(0x1a, 8)) {
      if (SW(0x6ad4) != 0) SW(0x6ad4)--;
    } else if (Hit(0x1b, 8)) {
      if ((uint32_t)SW(0x6ad4) < (uint32_t)SW(0x6adc)) SW(0x6ad4)++;
    } else if (Hit(0, 8)) {
      ClickDecide();
    }
  }
  if (!Decide()) {
    if (Up() && SW(0x6ad4) != 0) SW(0x6ad4)--;
    if (Down() && (uint32_t)SW(0x6ad4) < (uint32_t)SW(0x6adc)) SW(0x6ad4)++;
    return;
  }
  auto& a = S.Attach[S.AttachIdx];
  const uint32_t base = 2 + S.AttachPos * 3;
  const uint32_t page = base < a.size() ? a[base] : 0xff;
  if (page != 0xff) {
    S.PageLines = a[base + 1];
    SW(0x6adc) = S.PageLines < 0x21 ? 0 : S.PageLines - 0x20;
    SetFlag(a[base + 2], 1);
    Achievement(3);
    SW(0x6ad4) = 0;
    SW(0x6ad0) = page;
    S.AttachPos++;
    return;
  }
  SetMode(0xcd);
}

void ModeTextOut() {  // 205
  RestoreFlags();
  if (SW(0x6ac8) == 0)
    SetMode(S.ReturnMode);
  else
    SW(0x6ac8) -= 0x10;
}

void ModeMusic() {  // 206: listening to an attached piece of music
  CountPlayTime();
  const bool cancel = Cancel();
  if (MouseMode() && Hit(0, 8)) ClickDecide();
  if (!Decide()) {
    if (!cancel) return;
  } else {
    auto& a = S.Attach[S.AttachIdx];
    const uint32_t next = a[2 + S.AttachPos++];
    if (next != 0xff) {
      PlayBgm(S.Ringtones[next][0], true);
      SetFlag(S.Ringtones[next][3], 1);
      S.PlayingId = S.Ringtones[next][0];
      S.PlayTime = 0;
      S.Unk_6f54 = 0;
      S.Unk_6f58 = 0x78;
      S.PlayingIdx = next;
      Achievement(3);
      return;
    }
  }
  SetMode(S.ReturnMode);
  ResumeSceneBgm();
}

void ModeSpecialIn() {  // 207
  if ((uint32_t)SW(0x6b10) < 0x100) {
    SW(0x6b10) += 0x10;
    return;
  }
  if (!Cancel()) {
    if (MouseMode() && Hit(0, 8)) ClickDecide();
    if (!Decide()) return;
  }
  S.ParticlesInit = true;  // 0x45b6f0
  SetMode(0xd0);
}

void ModeSpecial() {  // 208
  if ((uint32_t)SW(0x2ef0) < 0x3d) {
    SW(0x2ef0)++;
    if (SW(0x2ef0) == 0x3d) SetFlag(0xf24, 1);  // also unlocks something in the system data (not kept here)
    return;
  }
  if (!Cancel()) {
    if (MouseMode() && Hit(0, 8)) ClickDecide();
    if (!Decide()) return;
  }
  SetMode(0xd1);
}

void ModeSpecialOut() {  // 209
  if (SW(0x2ef0) != 0) {
    SW(0x2ef0)--;
    return;
  }
  RestoreFlags();
  if (SW(0x6b10) == 0)
    SetMode(S.ReturnMode);
  else
    SW(0x6b10) -= 0x10;
}

// 0x45a000 (10:37:17): dialling digits
void DialInput() {
  if (InDown & BtnCancel) {
    if (SW(0x6ac0) != 0) SW(0x6ac0)--;
    return;
  }
  S.Hover = 0;
  if (MouseMode()) {  // the keys of the pad (hit areas 34..45)
    SW(0x6abc) = 0xff;
    for (int i = 0; i < 12; i++)
      if (Hit(i + 0x22, 1)) S.Hover = 1, SW(0x6abc) = i;
    for (int i = 0; i < 12; i++)
      if (Hit(i + 0x22, 8)) ClickDecide();
  }
  if (Decide() && SW(0x6abc) != 0xff) {
    PlaySe(0x9c);
    S.Dial[SW(0x6ac0)] = S.DialDigits[SW(0x6abc)];
    SW(0x6ac0)++;
    if (SW(0x6ac0) == 4) {
      SetFlag(0xa31, 1);
      if (S.Dial[0] == 10)
        SW(0x6ac4) = (S.Dial[1] == 1 && S.Dial[2] == 2 && S.Dial[3] == 0) ? 0 : 2;
      else
        SW(0x6ac4) = (S.Dial[0] == 1 && S.Dial[1] == 2 && S.Dial[2] == 0 && S.Dial[3] == 10) ? 1 : 2;
    }
    return;
  }
  const uint32_t v = SW(0x6abc);
  if (Up()) SW(0x6abc) = v == 0xff ? 0 : (v < 3 ? v + 9 : v - 3);
  if (Down()) SW(0x6abc) = (uint32_t)SW(0x6abc) == 0xff ? 0 : ((uint32_t)SW(0x6abc) < 9 ? SW(0x6abc) + 3 : SW(0x6abc) - 9);
  if (Left()) {
    const int k = SW(0x6abc);
    SW(0x6abc) = k == 0xff ? 0 : ((k == 0 || k == 3 || k == 6 || k == 9) ? k + 2 : k - 1);
  }
  if (Right()) {
    const int k = SW(0x6abc);
    SW(0x6abc) = k == 0xff ? 0 : ((k == 2 || k == 5 || k == 8 || k == 11) ? k - 2 : k + 1);
  }
}

// 0x459ce0 (10:37:07): one frame of the open phone
void ModeLogic() {
  switch (SW(0x6a48)) {
    case 0: ModeHome(); break;
    case 1: ModeMailMenu(); break;
    case 2: ModeSentList(); break;
    case 3: ModeInbox(); break;
    case 4: ModeReadSent(); break;
    case 5: ModeReadInbox(); break;
    case 6: ModeAddressBook(); break;
    case 7: ModeContact(); break;
    case 9: ModeSentNotice(); break;
    case 0xd: ModeSettings(); break;
    case 0xe: ModeWallpapers(); break;
    case 0xf:
    case 0x10: ModeRingtones(); break;
    case 0x11:
    case 0x12: ModeFour(); break;
    case 0x13: ModeMailActions(); break;
    case 0x14: ModeMainMenu(); break;
    case 0x15: ModeMainMenuScripted(); break;
    case 0x16: ModeReply(); break;
    case 0x18: ModeAfterSend(); break;
    case 0x1b: ModePhoneTrigger(); break;
    case 0x1c: ModeTriggerActions(); break;
    case 0x1d: ModeRingtoneActions(); break;
    case 0x1e: ModeRingtoneSet(); break;
    case 0x1f: ModeRingtonePlay(); break;
    case 0x20: ModeFourActions(); break;
    case 0x21: ModeFourSet(); break;
    case 0x23: ModeWallpaperActions(); break;
    case 0x24: ModeWallpaperSet(); break;
    case 0x25: ModeWallpaperView(); break;
    case 0x26: ModeFourTry(); break;
    case 0x28: ModeTriggerConfirm(); break;
    case 200: ModePictureIn(); break;
    case 0xc9: ModePictureOut(); break;
    case 0xca: ModeStoryIn(); break;
    case 0xcb: ModeStoryOut(); break;
    case 0xcc: ModeTextIn(); break;
    case 0xcd: ModeTextOut(); break;
    case 0xce: ModeMusic(); break;
    case 0xcf: ModeSpecialIn(); break;
    case 0xd0: ModeSpecial(); break;
    case 0xd1: ModeSpecialOut(); break;
    default: break;
  }
}

// the phone owns the buttons it read this frame; the dialogue must not also take them
void ConsumeInput() {
  constexpr uint32_t mask = PAD1A | PAD1B | PAD1UP | PAD1DOWN | PAD1LEFT | PAD1RIGHT;
  PADinputButtonWentDown &= ~mask;
  PADinputButtonRepeatDown &= ~mask;
  PADinputMouseWentDown &= ~mask;
}

}  // namespace

// ------------------------------------------------------------------------------------------------ public

void Reset() {
  S.Bits.fill(0);
  S.MailState.fill(0);
  S.SentCount = 0;
  S.InboxCount = 0;
  SW(0x6a7c) = 0;
}

uint8_t* SaveData() { return S.Bits.data(); }

void AfterLoad() {
  S.MailState.fill(0);
  for (uint32_t i = 0; i < MailStateCount && (i >> 3) < S.Bits.size(); i++)
    if ((S.Bits[i >> 3] >> (i & 7)) & 1) S.MailState[i] = 1;
}

namespace {
bool SceneMouse = true;  // on in the game (10:3F 13 also runs only on a new start, not after a load)

// 0x434d40, the phone part: in the mouse mode a click on the small phone at the top left (or the middle button) asks
// the scripts to open the phone (flag 2363, polled by the main loop of _STARTUP_WIN); not while flag 2612 is set.
}  // namespace

static int OpenRequest = 0;  // frames the request stays up: the main loop of the scripts does not look at it every frame
void UpdateSceneMouse() {
  if (OpenRequest > 0 && --OpenRequest == 0) SetFlag(0x93b, 0);
  SetIndicatorHover(false);
  if (!SceneMouse || !MouseMode()) return;
  if (GetFlag(0xa28) && GetFlag(0xa32)) return;
  if (GetFlag(0xa34)) return;
  if (Inside(99, 58, 360, 90)) {
    SetIndicatorHover(true);
    if (Input::MouseButtonWentDown[SDL_BUTTON_LEFT] || Input::TouchTapCount == 1) {
      SetFlag(0x93b, 1);
      OpenRequest = 10;
      PADinputMouseWentDown = 0;  // the click / tap is not also the dialogue's (OK is a custom pad bit)
    }
  }
  if (Input::MouseButtonWentDown[SDL_BUTTON_MIDDLE]) {
    SetFlag(0x93b, 1);
    OpenRequest = 10;
  }
}

void SetSceneMouse(bool on) { SceneMouse = on; }

namespace {
uint32_t LeapSteps = 0, LeapFrame = 0;  // DAT_0145f9c4 / DAT_0146a288
}

// 0x41a140, the length of the counter: the distance between the two times (day * 1440 + minute, both as MMDD /
// hhmm), split into the digit steps of the counter (step tables 0x529cb8 / 0x529cdc). The digits themselves are
// not drawn yet.
void TimeLeapStart(const int (&v)[6]) {
  const int t0 = v[1] + ((v[0] % 100) * 0x24 - v[1] / 100) * 0x28;
  const int t1 = v[3] + ((v[2] % 100) * 0x24 - v[3] / 100) * 0x28;
  uint32_t u = static_cast<uint32_t>((t0 * 4 - t1 * 4) * 2);
  constexpr uint32_t c[5] = {1, 4, 16, 64, 256}, d[4] = {64, 16, 16, 16};
  uint32_t b0 = 0, p3 = 0, ac = 0, p2 = 0, a8 = 0, bc = 0, a4 = 0;
  const uint32_t i2 = c[0] * d[0];
  if (c[1] + i2 * 2 <= u) {
    const uint32_t i5 = d[1] * c[1];
    if ((i2 + i5) * 2 + c[2] <= u) {
      const uint32_t i7 = d[2] * c[2] + i5 + i2;
      if (c[3] + i7 * 2 <= u) {
        const uint32_t i4 = d[3] * c[3] + d[2] * c[2] + i5 + i2;
        if (c[4] + i4 * 2 <= u) {
          b0 = (u - i4 * 2) / c[4];
          u -= b0 * c[4];
        }
        const uint32_t v3 = (u - i7 * 2) / c[3];
        p3 = v3 >> 1;
        u -= v3 * c[3];
        ac = v3 - p3;
      }
      const uint32_t v3 = (u - (i2 + i5) * 2) / c[2];
      p2 = v3 >> 1;
      u -= v3 * c[2];
      a8 = v3 - p2;
    }
    const uint32_t v3 = (u - i2 * 2) / c[1];
    u -= v3 * c[1];
    bc = v3 >> 1;
    a4 = v3 - bc;
  }
  const uint32_t c0 = u >> 1, a0 = u - c0;
  LeapSteps = b0 + 4 + c0 + a0 + bc + a4 + p2 + a8 + p3 + ac;
  LeapFrame = 0;
}

void RenderMain() { RenderIndicator(); }

void Update(float /*dt*/) {
  if (GetFlag(0x9a8) && ++LeapFrame >= LeapSteps + 5) SetFlag(0x9a8, 0);  // 0x41a960
  CheckUnread();  // 0x44d850
  uint32_t ct = SW(0x6a44);
  if (!GetFlag(0xa28)) {
    if (ct != 0) SW(0x6a44) = ct - 1;
  } else if (ct < 0x14) {
    SW(0x6a44) = ct + 1;
  }
}

void Instruction(Sc3VmThread* thread) {
  thread->IpOffset += 2;
  const uint8_t type = *thread->GetIp();
  thread->IpOffset += 1;
  switch (type) {
    case 0x00:
    case 0x01: {  // set / clear a mail state bit
      const uint8_t bit = *thread->GetIp();
      thread->IpOffset += 1;
      const int mail = ExpressionEval(thread);
      SetMailBit(mail, bit, type == 0);
      break;
    }
    case 0x02:
    case 0x03: {  // jump if a mail state bit is set / clear
      const uint8_t bit = *thread->GetIp();
      thread->IpOffset += 1;
      const int mail = ExpressionEval(thread);
      const uint16_t label = *(uint16_t*)thread->GetIp();
      thread->IpOffset += 2;
      if (MailBit(mail, bit) == (type == 2)) thread->IpOffset = ScriptGetLabelAddress(thread->ScriptBufferId, label);
      break;
    }
    case 0x04: {  // mail table
      uint16_t labels[6];
      for (uint16_t& l : labels) {
        l = *(uint16_t*)thread->GetIp();
        thread->IpOffset += 2;
      }
      const uint32_t buf = thread->ScriptBufferId;
      auto at = [&](uint16_t label) {
        return (const uint16_t*)&ScriptBuffers[buf][ScriptGetLabelAddress(buf, label)];
      };
      // labels 1 and 2 hold the first string numbers of the phone texts and of the contacts (names, numbers)
      MailInit(buf, at(labels[0]), *at(labels[1]), *at(labels[2]), at(labels[3]), at(labels[4]), at(labels[5]));
      break;
    }
    case 0x05:
      BuildLists();
      break;
    case 0x06: {  // the selected mail of the current list (0x454420)
      if (SW(0x6a4c) == 0) {
        SW(0x6a50) = S.InboxCount / 12;
        SW(0x6a5c) = S.Inbox[SW(0x6a58) + SW(0x6a54) * 12];
      } else {
        SW(0x6a50) = S.SentCount / 12;
        SW(0x6a5c) = S.Sent[SW(0x6a58) + SW(0x6a54) * 12];
      }
      break;
    }
    case 0x07: {
      ReadInput();
      const int before = SW(0x6a48);
      ModeLogic();
      if (SW(0x6a48) != before)
        ImpLogSlow(LogLevel::Debug, LogChannel::VM, "SGHD phone mode {:d} -> {:d}\n", before, SW(0x6a48));
      ConsumeInput();
      break;
    }
    case 0x08:
      break;
    case 0x09:  // lines of the selected mail (0x45b8e0)
      SW(0x6a78) = MailLines(SW(0x6a5c));
      break;
    case 0x0a: {  // lines of the answer (0x45b840)
      SW(0x6a88) = 0;
      const int reply = SW(0x6a84);
      const int n = LineCount(S.Mails[reply][MailText] + 2, 0x116, 0x18) + 1;
      const int t = LineCount(S.Mails[reply][MailText], 0xfe, 0x18);
      SW(0x6a8c) = n + (t == 0 ? 1 : t);
      break;
    }
    case 0x0f:
    case 0x10:  // register / remove a contact
      SetContactBit(ExpressionEval(thread), type == 0x0f);
      break;
    case 0x11:  // clear the address book
      for (uint32_t c = 0; c < MaxContacts; c++) SetContactBit(c, false);
      break;
    case 0x12: {  // the mail that may be answered by a word (0x45a7f0)
      const int slot = ExpressionEval(thread);
      const int mail = ExpressionEval(thread);
      SW(0x6b30) = 999;
      SW(0x6b34) = 999;
      if (mail == 999) break;
      SW(0x6a9c) = slot;
      SW(0x6aa0) = mail;
      SetFlag(0xa35, 1);
      SetMailBit(mail, 0, true);
      break;
    }
    case 0x13:  // the answer chosen by a word (0x45a880)
      if (GetFlag(0xa35)) {
        const int idx = 0x6aa4 + SW(0x6a9c) * 4;
        SW(idx) = SW(0x6b34) == 999 ? 999 : (int)S.Mails[SW(0x6b34)][MailReply];
        SW(0x6b30) = 999;
        SW(0x6b34) = 999;
        SW(0x6a9c) = 0xff;
        SW(0x6aa0) = 999;
        SetFlag(0xa35, 0);
      }
      break;
    case 0x14:
    case 0x15: {  // who can be called (0x14) / mailed (0x15)
      int v[4];
      for (int& x : v) x = ExpressionEval(thread);
      SetFlag(type == 0x14 ? 0xa2b : 0xa2a, 1);
      SetFlag(0xa3c, 1);
      const int packed = ((v[3] * 0x100 + v[2]) * 0x100 + v[1]) * 0x100 + v[0];
      SW(type == 0x14 ? 0x6ab8 : 0x6b00) = packed;
      break;
    }
    case 0x16:  // the contact at the address book row GlobalVars[6821]
      SW(0x6a98) = S.Contacts[SW(0x6a94)];
      break;
    case 0x17:
      ReadInput();
      DialInput();
      ConsumeInput();
      break;
    case 0x18:
      S.Unk_eb994 = 0;
      break;
    case 0x19: {  // today's date (0x4544a0)
      std::time_t t = std::time(nullptr);
      std::tm* lt = std::localtime(&t);
      SW(0x1f7c) = (((lt->tm_mon + 1) * 100 + lt->tm_mday) * 100 + lt->tm_hour) * 100 + lt->tm_min;
      break;
    }
    case 0x1a: {  // a mail gets the date of today (0x45bb90)
      const int mail = ExpressionEval(thread);
      const uint32_t d = SW(0x1f7c);
      S.Mails[mail][MailDateHi] = d / 10000;
      S.Mails[mail][MailDateLo] = d % 10000;
      break;
    }
    default:  // 0x0b-0x0e, 0x1b-0x1e: nothing
      break;
  }
}

// 0x428790: the phone and the attachment screens are drawn on the layer GlobalVars[6842]
void RenderLayer(int layer) {
  if (layer == SW(0x6ae8)) {
    if ((uint32_t)SW(0x6b0c) < 0xff && (uint32_t)SW(0x6b10) < 0xff) RenderPhone();
    if (SW(0x6b0c) != 0) RenderPicture();
    if (SW(0x6b10) != 0) RenderPictureStory();
  }
  if (layer == SW(0x6acc)) RenderTextPage();
}

// 10:38 (0x4683e0): text pages of attachments and the mouse for script driven scrolling
void Instruction1038(Sc3VmThread* thread) {
  thread->IpOffset += 2;
  const uint8_t type = *thread->GetIp();
  thread->IpOffset += 1;
  ReadInput();
  switch (type) {
    case 0: {  // page table
      const uint16_t label = *(uint16_t*)thread->GetIp();
      thread->IpOffset += 2;
      S.TextPageBuffer = thread->ScriptBufferId;
      S.TextPageTable = ScriptGetLabelAddress(thread->ScriptBufferId, label);
      break;
    }
    case 1:  // 0x44d6a0 / 0x459ac0: start (flags 1620 / 1621, 1622 / 1623 are scroll requests)
    case 4:
      SetFlag(type == 1 ? 0x654 : 0x656, 0);
      SetFlag(type == 1 ? 0x655 : 0x657, 0);
      SetFlag(0xbba, 1);
      break;
    case 2: {  // 0x44d6f0: one frame of a text page
      S.ScrollHover = 0;
      SetFlag(0x654, 0);
      SetFlag(0x655, 0);
      S.Hover = 0;
      if (!MouseMode()) break;
      if (Hit(0, 0x200)) SetFlag(0x654, 1);
      if (Hit(0, 0x400)) SetFlag(0x655, 1);
      if (Hit(0x1a, 1)) S.Hover = 1, S.ScrollHover = 1;
      if (Hit(0x1b, 1)) S.Hover = 1, S.ScrollHover = 2;
      if (Hit(0x1a, 8)) {
        SetFlag(0x654, 1);
        break;
      }
      if (Hit(0x1b, 8)) {
        SetFlag(0x655, 1);
        break;
      }
      if (Hit(0, 8)) PADinputButtonWentDown |= PAD1A;
      break;
    }
    case 5: {  // 0x459b10: one frame of a mail scrolled by the script
      S.ScrollHover = 0;
      SetFlag(0x656, 0);
      SetFlag(0x657, 0);
      S.Hover = 0;
      if (!MouseMode()) break;
      if (Hit(0, 0x200)) SetFlag(0x656, 1);
      if (Hit(0, 0x400)) SetFlag(0x657, 1);
      bool free = true;
      const bool canUp = (uint32_t)SW(0x6a78) > 0xc && SW(0x6a74) != 0;
      const bool canDown = (uint32_t)SW(0x6a74) + 0xc < (uint32_t)SW(0x6a78);
      if (Hit(0x2e, 1)) {
        if (canUp) S.Hover = 1, S.ScrollHover = 1;
        free = false;
      }
      if (Hit(0x2f, 1)) {
        if (canDown) S.Hover = 1, S.ScrollHover = 2;
        free = false;
      }
      if (canUp && Hit(0x2e, 8)) SetFlag(0x656, 1);
      if (canDown && Hit(0x2f, 8)) SetFlag(0x657, 1);
      if (free && Hit(0, 8)) PADinputButtonWentDown |= PAD1A;
      break;
    }
    case 3:  // 0x44d650 / 0x459a70: end
    case 6:
      S.Hover = 0;
      SetFlag(type == 3 ? 0x654 : 0x656, 0);
      SetFlag(type == 3 ? 0x655 : 0x657, 0);
      SetFlag(0xbba, 0);
      break;
    default:
      break;
  }
}

}  // namespace Phone
}  // namespace SGHD
}  // namespace Impacto
