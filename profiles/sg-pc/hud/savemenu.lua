-- STEINS;GATE (Steam) save / load / quick load screens, drawn by the generic SaveMenuType.MO6TWPC class over the three
-- pictures SAVEMENU (system.mpk id 26), LOADMENU (12) and QLOADMENU (25), 3072x1080 each.
-- Layout taken from the original Game.exe (save menu draw routine around 0x43b661, drawSprite 0x432230; the game
-- works in 1280x720 units and draws at x1.5):
--   * background: the sheet's (0, 0, 1920 x 1080) at (0, 0);
--   * 8 slots per page, 2 columns x 4 rows; 1280-space loop x0 = 86 (+579 per column), y0 = 162 (+127 per row);
--     the slot card is the sheet's (1921.5, 1.5, 789 x 166.5) drawn at ((x0 - 10) * 1.5, (y0 - 75) * 1.5),
--     i.e. x 114 / 982.5, y 130.5 / 321 / 511.5 / 702;
--   * thumbnail 240 x 135 at (x0 * 1.5, (y0 - 65) * 1.5) = card + (15, 15); "NO DATA" is the sheet's
--     (2713.5, 1.5, 240 x 135).
-- Not yet taken from the original (still estimates): slot number / play time / date text positions, the lock icon,
-- the page tabs (the original has 85 x 36 tabs at y 934 instead of PREV / NEXT).
root.SpriteSheets["SaveMenu"] = {
    Path = { Mount = "system", Id = 26 },
    DesignWidth = 3072,
    DesignHeight = 1080
};
root.SpriteSheets["LoadMenu"] = {
    Path = { Mount = "system", Id = 12 },
    DesignWidth = 3072,
    DesignHeight = 1080
};
root.SpriteSheets["QuickLoadMenu"] = {
    Path = { Mount = "system", Id = 25 },
    DesignWidth = 3072,
    DesignHeight = 1080
};

root.SaveMenu = {
    Type = SaveMenuType.MO6TWPC,
    DrawType = DrawComponentType.SystemMenu,
    SaveMenuBackgroundSprite = "SaveMenuBackground",
    SaveBackgroundSprite = "SaveMenuBackground",
    LoadBackgroundSprite = "LoadMenuBackground",
    QuickLoadBackgroundSprite = "QuickLoadMenuBackground",
    EmptyThumbnailSprite = "EmptyThumbnail",
    QuickLoadTextSprite = "SaveMenuTransparent",
    LoadTextSprite = "SaveMenuTransparent",
    SaveTextSprite = "SaveMenuTransparent",
    MenuTitleTextPos = { X = 0, Y = 0 },
    QuickLoadEntrySprite = "QuickLoadMenuCard",
    QuickLoadEntryHighlightedSprite = "QuickLoadMenuCard",
    SaveEntrySprite = "SaveMenuCard",
    SaveEntryHighlightedSprite = "SaveMenuCard",
    LoadEntrySprite = "LoadMenuCard",
    LoadEntryHighlightedSprite = "LoadMenuCard",
    PrevButtonSprite = "SaveMenuButton",
    PrevButtonHighlightedSprite = "SaveMenuButton",
    NextButtonSprite = "SaveMenuButton",
    NextButtonHighlightedSprite = "SaveMenuButton",
    LockIconSprite = "SaveLock",
    EntriesPerRow = 2,
    RowsPerPage = 4,
    EntryStartX = 114,
    EntryXPadding = 868.5,
    EntryStartY = 130.5,
    EntryYPadding = 190.5,
    PrevButtonPosition = { X = 560, Y = 880 },
    NextButtonPosition = { X = 1080, Y = 880 },
    PageTextCentre = { X = 960, Y = 905 },
    ThumbnailOffset = { X = 15, Y = 15 },
    ThumbnailSize = { X = 240, Y = 135 },
    LockIconOffset = { X = 12, Y = 24 },
    NumberTextOffset = { X = 270, Y = 20 },
    PlayTimeTextOffset = { X = 270, Y = 70 },
    DateTextOffset = { X = 270, Y = 112 },
    EntryFontSize = 28,
    FadeInDuration = 0.2,
    FadeOutDuration = 0.2
};

root.Sprites["SaveMenuBackground"] = {
    Sheet = "SaveMenu",
    Bounds = { X = 0, Y = 0, Width = 1920, Height = 1080 }
};
root.Sprites["LoadMenuBackground"] = {
    Sheet = "LoadMenu",
    Bounds = { X = 0, Y = 0, Width = 1920, Height = 1080 }
};
root.Sprites["QuickLoadMenuBackground"] = {
    Sheet = "QuickLoadMenu",
    Bounds = { X = 0, Y = 0, Width = 1920, Height = 1080 }
};
root.Sprites["EmptyThumbnail"] = {
    Sheet = "SaveMenu",
    Bounds = { X = 2713.5, Y = 1.5, Width = 240, Height = 135 }
};
root.Sprites["SaveLock"] = {
    Sheet = "SaveMenu",
    Bounds = { X = 1933, Y = 283, Width = 28, Height = 32 }
};
root.Sprites["SaveMenuTransparent"] = {
    Sheet = "SaveMenu",
    Bounds = { X = 1950, Y = 500, Width = 8, Height = 8 }
};
root.Sprites["SaveMenuCard"] = {
    Sheet = "SaveMenu",
    Bounds = { X = 1921.5, Y = 1.5, Width = 789, Height = 166.5 }
};
root.Sprites["LoadMenuCard"] = {
    Sheet = "LoadMenu",
    Bounds = { X = 1921.5, Y = 1.5, Width = 789, Height = 166.5 }
};
root.Sprites["QuickLoadMenuCard"] = {
    Sheet = "QuickLoadMenu",
    Bounds = { X = 1921.5, Y = 1.5, Width = 789, Height = 166.5 }
};
root.Sprites["SaveMenuButton"] = {
    Sheet = "SaveMenu",
    Bounds = { X = 1950, Y = 500, Width = 280, Height = 60 }
};
