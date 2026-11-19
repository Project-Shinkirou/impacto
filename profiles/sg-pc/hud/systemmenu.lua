-- STEINS;GATE (Steam) system menu: twelve entries in the order of the script's JumpTable on SW_SYSMENUCNO (3338):
-- BACK LOG, QUICK SAVE, QUICK LOAD, SAVE, LOAD, TIPS LIST, CONFIG, FULL SCREEN, HELP, RETURN TITLE, CLOSE MENU,
-- EXIT GAME. Drawn by the generic SystemMenuType.MO6TW class.
-- Layout taken from the original Game.exe (system menu draw routine around 0x43cd20, drawSprite 0x432230; 1280x720
-- units drawn at x1.5), all from DATA01.DDS:
--   * per row i a label (sheet x right-aligned at 1258.5, y 1.5 + 66 i, up to 264 x 61.5) drawn first at
--     x 153, y 178.5 + 57 i; it is revealed from its right edge over 8 frames while the row has focus, so it slides
--     out from behind the panel;
--   * the panel (1261.5, 37.5, 82.5 x 750) at (93, 163.5);
--   * the icon (78 x 61.5, y 1.5 + 66 i) at (96, 178.5 + 57 i): grey x 832.5 normally, white x 913.5 when focused
--     (dark x 751.5 when the entry is unavailable; not reproduced yet);
--   * the whole menu slides in from the left by (256 - SW_SYSMENUALPHA) / 2 * 1.5, i.e. 192 at alpha 0.
-- Hit areas: the original's table (Game.exe .data 0x129adc) has rows of 321 x 57 at (96, 177 + 57 i).
local rowPitch = 57;
local firstY = 178.5;

root.SystemMenu = {
    Type = SystemMenuType.MO6TW,
    DrawType = DrawComponentType.SystemMenu,
    SystemMenuBackgroundSprite = "SystemMenuBackground",
    SystemMenuX = 93,
    SystemMenuY = 163.5,
    MenuEntriesSprites = {},
    MenuEntriesHighlightedSprites = {},
    MenuEntriesLabelSprites = {},
    MenuEntriesHighlightedSprite = "MenuEntriesHSprite",
    MenuEntriesNum = 12,
    MenuEntriesHNum = 12,
    MenuEntriesX = 96,
    MenuEntriesXOffset = 0,
    MenuEntriesFirstY = firstY,
    MenuEntriesYPadding = rowPitch,
    MenuEntriesTargetWidth = 78,
    MenuEntriesLabelX = 153,
    MenuEntriesLabelRevealDuration = 8 / 60,
    SlideInDistance = 192,
    MenuEntriesHoverBounds = { X = 0, Y = -1.5, Width = 321, Height = 57 },
    FadeInDuration = 0.2,
    FadeOutDuration = 0.2
};

for i = 0, 11 do
    local srcY = 1.5 + 66 * i;
    root.Sprites["SystemMenuEntry" .. i] = {
        Sheet = "Data",
        Bounds = { X = 832.5, Y = srcY, Width = 78, Height = 61.5 }
    };
    root.SystemMenu.MenuEntriesSprites[#root.SystemMenu.MenuEntriesSprites + 1] = "SystemMenuEntry" .. i;

    root.Sprites["SystemMenuEntryFocused" .. i] = {
        Sheet = "Data",
        Bounds = { X = 913.5, Y = srcY, Width = 78, Height = 61.5 }
    };
    root.SystemMenu.MenuEntriesHighlightedSprites[#root.SystemMenu.MenuEntriesHighlightedSprites + 1] = "SystemMenuEntryFocused" .. i;

    root.Sprites["SystemMenuLabel" .. i] = {
        Sheet = "Data",
        Bounds = { X = 1258.5 - 264, Y = srcY, Width = 264, Height = 61.5 }
    };
    root.SystemMenu.MenuEntriesLabelSprites[#root.SystemMenu.MenuEntriesLabelSprites + 1] = "SystemMenuLabel" .. i;
end

-- The original draws no highlight bar: a transparent patch.
root.Sprites["MenuEntriesHSprite"] = {
    Sheet = "Data",
    Bounds = { X = 3040, Y = 1700, Width = 8, Height = 8 }
};

root.Sprites["SystemMenuBackground"] = {
    Sheet = "Data",
    Bounds = { X = 1261.5, Y = 37.5, Width = 82.5, Height = 750 }
};
