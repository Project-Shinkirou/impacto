-- STEINS;GATE (Steam) backlog. Sprite bounds measured on BACKLOG.DDS (2048x1080): the dark panel with the BACKLOG
-- header spans x 95..1789, its scrollbar track x 1790..1823 (full height), the scrollbar thumb is at (1940, 58, 12x103),
-- the voice icon at (1974, 6, 59x54); columns 0..91 are transparent. The sheet has no highlight or controls strip: those
-- use a transparent patch. BLOGMASK.DDS (1920x1080) masks the text to the middle of the panel.
root.BacklogMenu = {
    Type = BacklogMenuType.CC,
    DrawType = DrawComponentType.SystemMenu,

    BacklogBackgroundSprite = "BacklogBackground",

    BacklogHeaderSprite = "BacklogHeader",
    BacklogHeaderPosition = { X = 0, Y = 0 },

    BacklogControlsSprite = "BacklogControls",
    BacklogControlsPosition = { X = 0, Y = 988 },

    EntryHighlightSprite = "EntryHighlight",
    EntryHighlightLocation = EntryHighlightLocationType.AllLinesLeftOfScreen,
    EntryHighlightOffset = { X = 0, Y = 0 },
    EntryHighlightPadding = 16.0,

    VoiceIconSprite = "VoiceIcon",
    VoiceIconOffset = { X = -7, Y = 3 },

    ScrollbarTrackSprite = "ScrollbarTrack",
    ScrollbarThumbSprite = "ScrollbarThumb",
    ScrollbarPosition = { X = 1790, Y = 0 },
    ScrollbarThumbLength = 103,

    EntriesStart = { X = 12, Y = 150 },
    RenderingBounds = { X = 95, Y = 135, Width = 1695, Height = 840 },
    EntryYPadding = 26,

    FadeInDuration = 0.5,
    FadeOutDuration = 0.5,
    FadeInDirectDuration = 0.25,
    FadeOutDirectDuration = 0.25,

    ScrollingSpeed = 900,
    PageUpDownHeight = 765,

    BacklogMask = "BacklogMask",
    HoverBounds = { X = 95, Y = 135, Width = 1695, Height = 840 }
};

root.Sprites["BacklogBackground"] = {
    Sheet = "Backlog",
    Bounds = { X = 0, Y = 0, Width = 1790, Height = 1080 },
    -- Height does *not* include the repeat overlap
};

root.Sprites["BacklogHeader"] = {
    Sheet = "Backlog",
    Bounds = { X = 0, Y = 0, Width = 1790, Height = 118 },
};

root.Sprites["BacklogControls"] = {
    Sheet = "Backlog",
    Bounds = { X = 10, Y = 300, Width = 60, Height = 60 },
};

root.Sprites["VoiceIcon"] = {
    Sheet = "Backlog",
    Bounds = { X = 1974, Y = 6, Width = 59, Height = 54 },
};

root.Sprites["EntryHighlight"] = {
    Sheet = "Backlog",
    Bounds = { X = 10, Y = 300, Width = 60, Height = 60 }
};

root.Sprites["ScrollbarThumb"] = {
    Sheet = "Backlog",
    Bounds = { X = 1940, Y = 58, Width = 12, Height = 103 },
};

root.Sprites["ScrollbarTrack"] = {
    Sheet = "Backlog",
    Bounds = { X = 1790, Y = 0, Width = 34, Height = 1080 },
};
