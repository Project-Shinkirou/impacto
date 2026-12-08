// The phone screens not drawn in phonerender.cpp, translated from the original draw routines (addresses in the
// comments). Destinations are in the original's 1280x720 units, texture sources in texture pixels.
#include "phonerender.h"
#include "phonestate.h"

#include "../../mem.h"

namespace Impacto {
namespace SGHD {
namespace Phone {

namespace {
constexpr float Scale = 1.5f;

// scroll arrows of a text screen (hover from the mouse, 0xffee88)
void DrawScrollArrows(int x, int y, int top, int count, int alpha) {
  if (count <= 0xc) return;
  const int surf = PhoneSurface();
  if (top != 0) Spr(surf, 2239.5f, 943.5f, 414, 13.5f, x, y + 0x1d, alpha, S.ScrollHover == 1 ? 0xffee88 : 0xffffff);
  if (top + 0xc < count)
    Spr(surf, 2239.5f, 960, 414, 13.5f, x, y + 0x134, alpha, S.ScrollHover == 2 ? 0xffee88 : 0xffffff);
}

// A mail: 0x452be0 (received), 0x452440 (sent), 0x44fe80 (the answer). Rows scroll by `top`; the first rows are the
// date (not for the answer), the subject, the address block (text + 0) and a separator, then the text (text + 2).
void DrawMail(int titleBar, int mail, int top, int count, float subjectIcon, bool answer, int x, int y, int alpha,
              bool links = false, int linkSel = 0xff) {
  const int surf = PhoneSurface();
  DrawTitleBar(titleBar, x, y, alpha);
  const int areaY = y + 0x1d;
  Rect(x * Scale, areaY * Scale, 414, 432, 0xffffff, alpha);
  const auto& m = S.Mails[mail];
  const int dateRows = answer ? 0 : 1;  // rows before the subject
  int iconY = areaY;
  if (!answer) {
    if (top == 0) {
      Spr(surf, 2239.5f, 1012.5f, 36, 36, x, areaY, alpha);
      if (m[MailAttach] != 999) Spr(surf, 2395.5f, 1012.5f, 36, 36, x + 0xfc, areaY, alpha);
      iconY = y + 0x35;
    }
  }
  if (top < dateRows + 1) {
    Spr(surf, subjectIcon, 1012.5f, 36, 36, x, iconY, alpha);
    iconY += 0x18;
  }
  int addrLines = LineCountOf(Str(m[MailText]), 0xfe, 0x18);
  if (addrLines == 0) addrLines = 1;
  const int headRows = addrLines + dateRows + 1;
  if (top <= headRows) {
    int shown;
    if (top < dateRows + 2) {
      Spr(surf, 2356.5f, 1012.5f, 36, 36, x, iconY, alpha);
      shown = addrLines;
    } else {
      shown = addrLines - top + dateRows + 1;
    }
    iconY = shown * 0x18 - 1 + iconY;
    Rect(x * Scale, iconY * Scale, 414, 1.5f, 0, alpha);
  }
  int rowsLeft = 0xc, ty = areaY;
  if (!answer && top == 0) {
    const uint32_t d = m[MailDateHi], t = m[MailDateLo];
    std::string s = Num2(d / 100) + "/" + Num2(d % 100) + " " + Num2(t / 100) + ":" + Num2(t % 100);
    if (s[9] == ' ') s[9] = '0';
    TextAscii(x + 0x18, areaY, s, 0, 0x18, alpha);
    ty = y + 0x35;
    rowsLeft = 0xb;
  }
  if (top < dateRows + 1) {
    Text(x + 0x18, ty, answer ? 0xfe : 0xfc, Str(m[MailText] + 1), 0, 1, 0, 0x18, alpha);
    ty += 0x18;
    rowsLeft--;
  }
  if (top <= headRows) {
    const int shown = top > dateRows + 1 ? addrLines - top + dateRows + 1 : addrLines;
    Text(x + 0x18, ty, 0xfe, Str(m[MailText]), addrLines - shown, shown, 0, 0x18, alpha);
    rowsLeft -= shown;
    ty += shown * 0x18;
  }
  const int bodySkip = top < headRows ? 0 : top - addrLines - dateRows - 1;
  if (links)
    TextLinks(x, ty, 0x114, Str(m[MailText] + 2), bodySkip, rowsLeft, 0x18, alpha, linkSel);
  else
    Text(x, ty, answer ? 0x116 : 0x114, Str(m[MailText] + 2), bodySkip, rowsLeft, 0, 0x18, alpha);
  DrawScrollArrows(x, y, top, count, alpha);
  Spr(surf, 2239.5f, 465, 414, 432, x, areaY, alpha);
}

void DrawReadInbox(int x, int y, int alpha) {  // mode 5
  DrawMail(2, SW(0x6a5c), SW(0x6a74), SW(0x6a78), 2278.5f, false, x, y, alpha);
}
void DrawReadSent(int x, int y, int alpha) {  // mode 4
  DrawMail(3, SW(0x6a5c), SW(0x6a74), SW(0x6a78), 2317.5f, false, x, y, alpha);
}
void DrawAnswer(int x, int y, int alpha) {  // mode 22
  DrawMail(10, SW(0x6a84), SW(0x6a88), SW(0x6a8c), 2317.5f, true, x, y, alpha);
}

// 0x44f4c0 mode 19: the mail with the answer / attachment choice
void DrawMailActions(int x, int y, int alpha) {
  if (SW(0x6a4c) == 0)
    DrawReadInbox(x, y, alpha);
  else
    DrawReadSent(x, y, alpha);
  const int mail = SW(0x6a5c);
  const bool canAnswer = GetFlag(0xa29) && MailBit(mail, 2) && !MailBit(mail, 4) && S.Mails[mail][MailReply] != 999;
  const bool attach = S.Mails[mail][MailAttach] != 999;
  if (!canAnswer && !attach) return;
  if (canAnswer && attach)
    DrawChoice(10, 0xb, SW(0x6a80), x, y + 0x1d, alpha);
  else if (!canAnswer)
    DrawChoice(0xb, 9999, SW(0x6a80), x, y + 0x1d, alpha);
  else
    DrawChoice(10, 9999, SW(0x6a80), x, y + 0x1d, alpha);
}

// 0x453380 mode 6: address book
void DrawAddressBook(int x, int y, int alpha) {
  DrawTitleBar(4, x, y, alpha);
  const int top = y + 0x1d;
  Rect(x * Scale, top * Scale, 414, 424.5f, 0xffffff, alpha);
  if (SW(0x6a94) != 0xff) Rect(x * Scale, (top + SW(0x6a94) * 0x18) * Scale, 414, 36, 0xffba95, alpha);
  for (uint32_t i = 0; i < S.ContactCount; i++)
    Text(x + 0xc, top + i * 0x18, 0x116, Str(S.StrBaseB + S.Contacts[i] * 2 + 1), 0, 1, 0, 0x18, alpha);
  Spr(PhoneSurface(), 2239.5f, 465, 414, 432, x, top, alpha);
}

// 0x453530 mode 7: call / mail the contact
void DrawContact(int x, int y, int alpha) {
  const uint32_t c = S.Contacts[SW(0x6a94)];
  const bool canMail = GetFlag(0xa2a) && S.CanMail[c];
  const bool canCall = GetFlag(0xa2b) && S.CanCall[c];
  DrawAddressBook(x, y, alpha);
  if (canMail && canCall)
    DrawChoice(0x10, 0x11, SW(0x6b04), x, y + 0x1d, alpha);
  else if (!canMail)
    DrawChoice(0x10, 9999, SW(0x6b04), x, y + 0x1d, alpha);
  else
    DrawChoice(0x11, 9999, SW(0x6b04), x, y + 0x1d, alpha);
}

// a box over the screen with a blinking mail mark and a centred red text (0x453640 sending, 0x450530 sent)
void DrawMailNotice(int strOffset, int x, int y, int alpha) {
  Spr(PhoneSurface(), 2239.5f, 1.5f, 414, 247.5f, x, y + 0x4c, alpha);
  DrawMark(1, x + 0x69, y + 0x50, alpha);
  const uint8_t* s = Str(S.StrBaseA + strOffset);
  const int w = std::min(TextWidth(s, 0x18), 0xfe);
  Text(x - (w >> 1) + 0x8a, y + 0x96, 0xfe, s, 0, 2, Red, 0x18, alpha);
}

}  // namespace

void DrawMailWithLinks(int titleBar, int mail, int top, int count, float subjectIcon, bool links, int linkSel, int x,
                       int y, int alpha) {
  DrawMail(titleBar, mail, top, count, subjectIcon, false, x, y, alpha, links, linkSel);
}

void DrawMoreScreens(int mode, int x, int y, int alpha) {
  switch (mode) {
    case 4: DrawReadSent(x, y, alpha); break;
    case 5: DrawReadInbox(x, y, alpha); break;
    case 6: DrawAddressBook(x, y, alpha); break;
    case 7: DrawContact(x, y, alpha); break;
    case 9:  // 0x453640: sending
      DrawAnswer(x, y, alpha);
      DrawMailNotice(0xe, x, y, alpha);
      break;
    case 0x13: DrawMailActions(x, y, alpha); break;
    case 0x16: DrawAnswer(x, y, alpha); break;
    case 0x18:  // 0x450530: sent
      DrawAnswer(x, y, alpha);
      DrawMailNotice(0xc, x, y, alpha);
      break;
    default: DrawRemainingScreens(mode, x, y, alpha); break;
  }
}

}  // namespace Phone
}  // namespace SGHD
}  // namespace Impacto
