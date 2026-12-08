#pragma once

// CG LIBRARY data of STEINS;GATE (Steam), see album.cpp.

#include <array>

namespace Impacto {
namespace SGHD {
namespace Album {

constexpr int Pages = 7, GroupsPerPage = 12, MaxPictures = 10;

struct Group {
  int A, B;
  int Pictures[MaxPictures][6];
  int Count() const {
    int n = 0;
    while (n < MaxPictures && Pictures[n][0] != 0) n++;
    return n;
  }
};

extern const Group Groups[Pages * GroupsPerPage];

bool Seen(int cgFlag);                // the CG flag of the save (EVFlags)
void Count(int& seen, int& all);      // 0x415c90

}  // namespace Album
}  // namespace SGHD
}  // namespace Impacto
