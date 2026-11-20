-- STEINS;GATE (Steam) title screen, TitleMenuType.SGHD. Everything below is taken from the original Game.exe: the
-- title draw routines (dispatch on SW_TITLEMODE 0x4414f0, main list 0x4411e0, LOAD sub list 0x440600, EXTRA sub lists
-- 0x440be0 / 0x441080, decoration 0x4407f0, press start 0x4422e0, button guide 0x436030), the input routine
-- (0x441650) and the hit areas at 0x52bf20 (group 10). All art is on TITLE_CHIP.DDS (system.mpk id 30) and DATA01.
-- The game computes in 1280x720 units and draws at x1.5; values below are already in 1920x1080 units.
--   * mode 0: background, the screen fades in from black; 1: "press start" blinks over 64 frames; 2: it blinks fast
--     (SW_TITLEDISPCT & 15); 3: the menu fades in with SW_TITLEDISPCT * 8 while the entries come in from 192 px to the
--     right; 4: background and menu fade in with (32 - SW_TITLEDISPCT) * 8; 5: as 3, under a screen opened from it;
--   * main entries 198 x 46.5 at (1557, 115.5 + 118.5 i): normal x 2122.5 (HELP 2524.5), chosen x 1921.5 (HELP
--     2323.5); a chosen entry blinks (8 frames) for 64 frames before the script is told;
--   * LOAD and EXTRA open a sub list (32 frames, coming in from 96 px to the right): items 285 x 36 at x 1248, normal
--     x 2209.5, chosen x 1921.5 (with the pointer), a bracket at x 1531.5; EXTRA has 5 items once flag 860 is set,
--     else CLEAR LIST and TIPS;
--   * decoration: blueprint pieces drawn every other frame, three of them shown at random (re-chosen every 10..39
--     frames), and a bar of random length;
--   * the bracketed numbers are SW_TITLECUR1 values of the title script (_STARTUP_WIN label 87).
-- The satellite on the original title is a Bink 2 movie, which this engine does not play.

local function chip(name, x, y, w, h)
    root.Sprites[name] = { Sheet = "TitleChip", Bounds = { X = x, Y = y, Width = w, Height = h } };
    return name;
end

local mainNormal, mainChosen = {}, {};
for i = 0, 3 do
    mainNormal[#mainNormal + 1] = chip("TitleMenuEntry" .. i, 2122.5, 1.5 + 49.5 * i, 198, 46.5);
    mainChosen[#mainChosen + 1] = chip("TitleMenuEntryH" .. i, 1921.5, 1.5 + 49.5 * i, 198, 46.5);
end
mainNormal[#mainNormal + 1] = chip("TitleMenuEntry4", 2524.5, 1.5, 198, 46.5);
mainChosen[#mainChosen + 1] = chip("TitleMenuEntryH4", 2323.5, 1.5, 198, 46.5);

local menuHits = {};
for _, y in ipairs({ 114, 232, 351, 469, 588 }) do
    menuHits[#menuHits + 1] = { X = 1555, Y = y, Width = 198, Height = 46 };
end

-- sub list item: sheet row srcY, screen y, hit area y, SW_TITLECUR1 value
local function item(name, srcY, y, hitY, id)
    return { Sprite = chip("TitleMenu" .. name, 2209.5, srcY, 285, 36),
             HighlightedSprite = chip("TitleMenu" .. name .. "H", 1921.5, srcY, 285, 36),
             Position = { X = 1248, Y = y }, HitArea = { X = 1248, Y = hitY, Width = 285, Height = 36 }, Id = id };
end

local smallBracket = chip("TitleMenuBracketSmall", 2785.5, 1.5, 30, 51);

root.TitleMenu = {
    Type = TitleMenuType.SGHD,
    DrawType = DrawComponentType.SystemMenu,
    BackgroundSprite = chip("TitleMenuBackground", 0, 0, 1920, 1080),
    PressToStartSprite = chip("TitleMenuPressToStart", 1.5, 1081.5, 597, 46.5),
    PressToStartPos = { X = 667.5, Y = 622.5 },
    PressToStartAnimDurationIn = 32 / 60,
    PressToStartAnimDurationOut = 32 / 60,
    PressToStartBlinkFrames = 64,
    GuideSprite = "TitleMenuGuide",
    GuidePosition = { X = 1, Y = 995 },
    MenuEntriesNum = 5,
    MenuEntriesSprites = mainNormal,
    MenuEntriesHighlightedSprites = mainChosen,
    MenuPosition = { X = 1557, Y = 115.5 },
    MenuSpacing = 118.5,
    MenuSlideDistance = 192,
    MenuHitAreas = menuHits,
    -- START, LOAD (sub list), EXTRA (sub list), CONFIG, HELP
    MenuEntryIds = { 0, 10, 20, 30, 40 },
    DecideFrames = 64,
    DecideBlinkFrames = 8,
    SubOpenFrames = 32,
    SubSlideDistance = 96,
    SubLists = {
        { Entry = 1, BracketSprite = smallBracket, BracketPosition = { X = 1531.5, Y = 231 },
          Items = { item("QuickLoad", 199.5, 214.5, 214, 10), item("Load", 238.5, 264, 264, 11) } },
        { Entry = 2, IfFlag = 860, BracketSprite = chip("TitleMenuBracketLarge", 2785.5, 55.5, 30, 250.5),
          BracketPosition = { X = 1531.5, Y = 250.5 },
          Items = { item("ClearList", 277.5, 259.5, 259, 20), item("CGLibrary", 316.5, 309, 309, 21),
                    item("SoundLibrary", 355.5, 358.5, 358, 22), item("MovieLibrary", 394.5, 408, 408, 23),
                    item("Tips", 433.5, 457.5, 457, 24) } },
        { Entry = 2, IfNotFlag = 860, BracketSprite = smallBracket, BracketPosition = { X = 1531.5, Y = 348 },
          Items = { item("ClearList2", 277.5, 330, 330, 20), item("Tips2", 433.5, 379.5, 379, 24) } },
    },
    FlickerItems = {
        { Sprite = chip("TitleFlicker0", 1.5, 1131, 267, 111), Position = { X = 133.5, Y = 0 }, Random = true },
        { Sprite = chip("TitleFlicker1", 1.5, 1245, 396, 108), Position = { X = 96, Y = 288 }, Random = true },
        { Sprite = chip("TitleFlicker2", 1.5, 1356, 342, 117), Position = { X = 96, Y = 462 }, Random = true },
        { Sprite = chip("TitleFlicker3", 1.5, 1476, 648, 58.5), Position = { X = 649.5, Y = 127.5 } },
        { Sprite = chip("TitleFlicker4", 271.5, 1131, 249, 111), Position = { X = 144, Y = 598.5 } },
    },
    FlickerBar = { Sprite = chip("TitleFlickerBar", 346.5, 1356, 144, 18), Position = { X = 150, Y = 738 },
                   Widths = { 46.5, 97.5, 144 } },
};

root.Sprites["TitleMenuGuide"] = { Sheet = "Data", Bounds = { X = 1, Y = 1537, Width = 1534, Height = 40 } };
