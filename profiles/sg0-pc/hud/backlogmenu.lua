-- STEINS;GATE 0 backlog. The screen itself (the SYSM_SAVEMENU background, the BACKLOG panel faded in through its
-- mask, the BACKLOG corner mark) is drawn by the game code ported from Game.exe (0x451fe0, games/sg0/sysmenu.cpp,
-- under the engine's menus); this engine backlog class draws the entries and the scroll bar over it, with the
-- original's geometry (0x451fe0 / 0x464b90, 1280x720 units drawn at x1.5):
--   * text from x 240 (360), the window of the entries y 46..646 (69..969), first entry at y 84 (126);
--   * voice icon: BACKLOG.DDS (1926, 114, 66 x 54), 22.5 left of and 3.5 below the entry;
--   * scroll bar thumb: BACKLOG.DDS (1926, 0, 42 x 108) at x 1776, y 60 .. 60 + 804.
-- The panel does not scroll: the engine's background, header and track are a transparent strip of the sheet
-- (columns 0..80 of BACKLOG.DDS are empty).
root.BacklogMenu = {
    Type = BacklogMenuType.CC,
    DrawType = DrawComponentType.SystemMenu,

    BacklogBackgroundSprite = "BacklogNone",

    BacklogHeaderSprite = "BacklogNone",
    BacklogHeaderPosition = { X = 0, Y = 0 },

    BacklogControlsSprite = "BacklogNone",
    BacklogControlsPosition = { X = 0, Y = 0 },

    EntryHighlightSprite = "BacklogNone",
    EntryHighlightLocation = EntryHighlightLocationType.AllLinesLeftOfScreen,
    EntryHighlightOffset = { X = 0, Y = 0 },
    EntryHighlightPadding = 16.0,

    VoiceIconSprite = "VoiceIcon",
    VoiceIconOffset = { X = -22.5, Y = 3.5 },

    ScrollbarTrackSprite = "ScrollbarTrack",
    ScrollbarThumbSprite = "ScrollbarThumb",
    ScrollbarPosition = { X = 1776, Y = 60 },
    ScrollbarThumbLength = 108,

    -- the entries are laid out in message mode 9 (REVMessageModeIdx), which starts 240 to the right
    EntriesStart = { X = 120, Y = 126 },
    RenderingBounds = { X = 0, Y = 69, Width = 1920, Height = 900 },
    EntryYPadding = 27,

    FadeInDuration = 0.5,
    FadeOutDuration = 0.5,
    FadeInDirectDuration = 0.25,
    FadeOutDirectDuration = 0.25,

    ScrollingSpeed = 900,
    PageUpDownHeight = 765,

    HoverBounds = { X = 300, Y = 69, Width = 1440, Height = 900 }
};

root.Sprites["BacklogNone"] = {
    Sheet = "Backlog",
    Bounds = { X = 0, Y = 0, Width = 80, Height = 1080 },
};

root.Sprites["VoiceIcon"] = {
    Sheet = "Backlog",
    Bounds = { X = 1926, Y = 114, Width = 66, Height = 54 },
};

root.Sprites["ScrollbarThumb"] = {
    Sheet = "Backlog",
    Bounds = { X = 1926, Y = 0, Width = 42, Height = 108 },
};

root.Sprites["ScrollbarTrack"] = {
    Sheet = "Backlog",
    Bounds = { X = 0, Y = 0, Width = 42, Height = 912 },
};
