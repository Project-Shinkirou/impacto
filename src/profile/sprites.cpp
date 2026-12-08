#include "sprites.h"
#include "profile_internal.h"
#include "../io/assetpath.h"
#include "../log.h"
#include "../renderer/renderer.h"
#include "../texture/texture.h"
#include "../texture/ddsloader.h"
#include <algorithm>
#include <cstdlib>
#include <future>
#include <memory>
#include <stdexcept>

namespace Impacto {
namespace Profile {

static Texture LoadTexture(Io::Stream* stream, std::string name) {
  Texture texture{};
  if (!texture.Load(stream)) {
    ImpLog(LogLevel::Error, LogChannel::Profile,
           "Spritesheet {:s} texture could not be imported, using fallback\n",
           name);
    texture.LoadCheckerboard();
  }

  delete stream;

  return texture;
}

static Texture LoadTexturePair(std::unique_ptr<Io::Stream> top,
                               std::unique_ptr<Io::Stream> bottom) {
  Texture texture{};
  if (!Gxm::TextureLoadDDSPair(top.get(), bottom.get(), &texture)) {
    throw std::runtime_error("DDS strips must have matching RGBA rows");
  }
  return texture;
}

void LoadSpritesheets() {
  EnsurePushMemberOfType("SpriteSheets", LUA_TTABLE);

  std::vector<std::tuple<std::string, std::future<Texture>>> futures;
  struct InkProbe {
    int CellSize = 0, Columns = 0;
    std::vector<float> Cells;
  };
  ankerl::unordered_dense::map<std::string, InkProbe> inkProbes;

  PushInitialIndex();
  while (PushNextTableElement() != 0) {
    std::string name(EnsureGetKey<std::string>());

    SpriteSheet& sheet = SpriteSheets[name];
    sheet.DesignWidth = EnsureGetMember<float>("DesignWidth");
    sheet.DesignHeight = EnsureGetMember<float>("DesignHeight");
    sheet.ScriptHandled = TryGetMember<bool>("ScriptHandled") == true;
    sheet.Path = EnsureGetMember<Io::AssetPath>("Path");
    // Some data sets replace a font's glyphs with ones drawn differently (a
    // translation's full-width punctuation in place of a proportional one);
    // the probe finds out which of the listed cells hold centred ink.
    if (TryPushMember("CentredInkProbe")) {
      InkProbe probe;
      probe.CellSize = EnsureGetMember<int>("CellSize");
      probe.Columns = EnsureGetMember<int>("Columns");
      TryGetMember("Cells", probe.Cells);
      inkProbes[name] = probe;
      Pop();
    }

    if (sheet.ScriptHandled) {
      sheet.Texture = Renderer->MapSpriteSheet(sheet);
    } else {
      Io::Stream* stream;
      IoError err = sheet.Path.Open(&stream);
      if (err != IoError_OK) {
        ImpLog(LogLevel::Fatal, LogChannel::Profile,
               "Could not open spritesheet {:s}\n", name);
        Window->Shutdown();
      }

      if (auto appendPath = TryGetMember<Io::AssetPath>("AppendPath")) {
        std::unique_ptr<Io::Stream> top(stream);
        Io::Stream* rawBottom = nullptr;
        const IoError appendError = appendPath->Open(&rawBottom);
        std::unique_ptr<Io::Stream> bottom(rawBottom);
        if (appendError != IoError_OK) {
          throw std::runtime_error("Could not open appended native spritesheet");
        }
        futures.emplace_back(name, std::async(std::launch::async,
            LoadTexturePair, std::move(top), std::move(bottom)));
      } else {
        futures.emplace_back(std::tuple(
            name, std::async(std::launch::async, LoadTexture, stream, name)));
      }
    }
    Pop();
  }

  for (auto& [name, future] : futures) {
    SpriteSheet& sheet = SpriteSheets[name];
    Texture texture = future.get();
    if (auto probe = inkProbes.find(name);
        probe != inkProbes.end() && texture.Format == TexFmt_RGBA) {
      const int cs = probe->second.CellSize;
      std::vector<int> centred;
      for (float cellF : probe->second.Cells) {
        const int cell = static_cast<int>(cellF);
        const int x0 = (cell % probe->second.Columns) * cs;
        const int y0 = (cell / probe->second.Columns) * cs;
        if (x0 + cs > texture.Width || y0 + cs > texture.Height) continue;
        int left = cs, right = -1;
        for (int y = y0; y < y0 + cs; y++) {
          for (int x = x0; x < x0 + cs; x++) {
            if (texture.Buffer[(size_t(y) * texture.Width + x) * 4 + 3] <= 24)
              continue;
            left = std::min(left, x - x0);
            right = std::max(right, x - x0);
          }
        }
        // ink that leaves about as much room on the right as on the left
        if (right >= 0 && left >= cs / 4 && std::abs(left - (cs - 1 - right)) <= cs / 8)
          centred.push_back(cell);
      }
      sheet.Texture = texture.Submit();
      if (!centred.empty()) CentredInkCells[sheet.Texture] = centred;
      continue;
    }
    sheet.Texture = texture.Submit();
  }

  Pop();

  EnsurePushMemberOfType("Sprites", LUA_TTABLE);

  PushInitialIndex();
  while (PushNextTableElement() != 0) {
    std::string name(EnsureGetKey<std::string>());

    Sprite& sprite = Sprites[name];
    sprite.Sheet = EnsureGetMember<SpriteSheet>("Sheet");
    sprite.Bounds = EnsureGetMember<RectF>("Bounds");
    if (!TryGetMember<glm::vec2>("BaseScale", sprite.BaseScale))
      sprite.BaseScale = glm::vec2(1.0f);

    Pop();
  }

  Pop();
}

}  // namespace Profile
}  // namespace Impacto