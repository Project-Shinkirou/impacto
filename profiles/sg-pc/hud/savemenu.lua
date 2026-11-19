-- STEINS;GATE (Steam) save / load / quick load screens, drawn by the generic SaveMenuType.MO6TWPC class (six entries per
-- page, PREV/NEXT, thumbnail, number, play time and date text) over the three pictures SAVEMENU (system.mpk id 26),
-- LOADMENU (12) and QLOADMENU (25). Each is a 3072x1080 sheet: the screen at (0, 0, 1920x1080) with its title baked in
-- (a big dark panel at x 85..1840, y 108..978), and at x >= 1920 a banner (1920,0, 791x165), the "NO DATA" thumbnail
-- (2713,1, 241x136), the page digits (y 175..226, "/6" after them), three coloured bars and two lock icons (y 283).
-- The sheet has no card, highlight or button art, so those use a transparent patch (x >= 1950, y >= 500 is empty) and
-- the engine draws the numbers, times and dates as text; the thumbnails are 240x135 like the NO DATA one.
-- NOT measurable from the sheet: where the native game puts the entries. Two columns of three rows inside the panel,
-- PREV / NEXT as invisible 280x60 tap areas at the bottom of the panel with the page text between them, are estimates.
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
    QuickLoadEntrySprite = "SaveMenuCard",
    QuickLoadEntryHighlightedSprite = "SaveMenuCard",
    SaveEntrySprite = "SaveMenuCard",
    SaveEntryHighlightedSprite = "SaveMenuCard",
    LoadEntrySprite = "SaveMenuCard",
    LoadEntryHighlightedSprite = "SaveMenuCard",
    PrevButtonSprite = "SaveMenuButton",
    PrevButtonHighlightedSprite = "SaveMenuButton",
    NextButtonSprite = "SaveMenuButton",
    NextButtonHighlightedSprite = "SaveMenuButton",
    LockIconSprite = "SaveLock",
    EntryStartX = 130,
    EntryXPadding = 870,
    EntryStartY = 185,
    EntryYPadding = 215,
    PrevButtonPosition = { X = 560, Y = 880 },
    NextButtonPosition = { X = 1080, Y = 880 },
    PageTextCentre = { X = 960, Y = 905 },
    ThumbnailOffset = { X = 10, Y = 22 },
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
    Bounds = { X = 2713, Y = 1, Width = 241, Height = 136 }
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
    Bounds = { X = 1950, Y = 500, Width = 760, Height = 180 }
};
root.Sprites["SaveMenuButton"] = {
    Sheet = "SaveMenu",
    Bounds = { X = 1950, Y = 500, Width = 280, Height = 60 }
};
