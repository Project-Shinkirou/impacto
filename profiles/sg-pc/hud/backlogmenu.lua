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
    ScrollbarPosition = { X = 1656, Y = 40 },
    ScrollbarThumbLength = 87,

    EntriesStart = { X = 547, Y = 149 },
    RenderingBounds = { X = 3040, Y = 1700, Width = 8, Height = 8 },
    EntryYPadding = 26,

    FadeInDuration = 0.5,
    FadeOutDuration = 0.5,
    FadeInDirectDuration = 0.25,
    FadeOutDirectDuration = 0.25,

    ScrollingSpeed = 900,
    PageUpDownHeight = 765,

    BacklogMask = "BacklogMask",
    HoverBounds = { X = 3040, Y = 1700, Width = 8, Height = 8 }
};

root.Sprites["BacklogBackground"] = {
    Sheet = "Backlog",
    Bounds = { X = 3040, Y = 1700, Width = 8, Height = 8 },
    -- Height does *not* include the repeat overlap
};

root.Sprites["BacklogHeader"] = {
    Sheet = "Backlog",
    Bounds = { X = 3040, Y = 1700, Width = 8, Height = 8 },
};

root.Sprites["BacklogControls"] = {
    Sheet = "Backlog",
    Bounds = { X = 3040, Y = 1700, Width = 8, Height = 8 },
};

root.Sprites["VoiceIcon"] = {
    Sheet = "Backlog",
    Bounds = { X = 3040, Y = 1700, Width = 8, Height = 8 },
};

root.Sprites["EntryHighlight"] = {
    Sheet = "Backlog",
    Bounds = { X = 3040, Y = 1700, Width = 8, Height = 8 }
};

root.Sprites["ScrollbarThumb"] = {
    Sheet = "Backlog",
    Bounds = { X = 3040, Y = 1700, Width = 8, Height = 8 },
};

root.Sprites["ScrollbarTrack"] = {
    Sheet = "Backlog",
    Bounds = { X = 3040, Y = 1700, Width = 8, Height = 8 },
};