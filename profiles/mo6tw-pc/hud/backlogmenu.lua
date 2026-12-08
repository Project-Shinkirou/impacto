-- PC layout differs from the x1.5 scaled PS3 one: the voice icon, scrollbar thumb and track below are measured on the
-- PC backlog sheet (alpha components); the entry layout and the highlight bar are still approximate.
-- TODO(tyn): remaining coordinates approximate
-- Generated from profiles/mo6tw/hud/backlogmenu.lua by tools/impacto/mo6tw-pc/gen_hud.py in yuukana1/Tyranor-Next-Impacto: coordinates x1.5.
-- The PC sheets for these menus were repacked, so sprite bounds are not exact.
root.BacklogMenu = {
    Type = BacklogMenuType.MO6TW,
    -- The PC scripts open the backlog through the CC style submenu variables (SW_SYSSUBMENUNO 1) inside the system menu
    -- layer, not on the PS3 ExtrasScenes layer, which is never drawn while the backlog is open.
    DrawType = DrawComponentType.SystemMenu,

    BacklogBackgroundSprite = "BacklogBackground",

    EntryHighlightSprite = "EntryHighlight",
    EntryHighlightLocation = EntryHighlightLocationType.BottomLeftOfEntry,
    EntryHighlightOffset = { X = 0, Y = 0 },
    EntryHighlightPadding = 0.0,

    VoiceIconSprite = "VoiceIcon",
    VoiceIconOffset = { X = 0, Y = 0 },

    ScrollbarTrackSprite = "ScrollbarTrack",
    ScrollbarThumbSprite = "ScrollbarThumb",
    ScrollbarPosition = { X = 1748, Y = 147 },
    ScrollbarThumbLength = 36,

    EntriesStart = { X = 0, Y = 135 },
    RenderingBounds = { X = 125, Y = 125, Width = 1676, Height = 885 },
    EntryYPadding = 33,

    HoverBounds = { X = 195, Y = 125, Width = 1488, Height = 885 },

    FadeInDuration = 0.2,
    FadeOutDuration = 0.2,

    ScrollingSpeed = 900,
    PageUpDownHeight = 780
};

root.Sprites["BacklogBackground"] = {
    Sheet = "Backlog",
    Bounds = { X = 0, Y = 0, Width = 1920, Height = 1080 },
};

root.Sprites["VoiceIcon"] = {
    Sheet = "Backlog",
    Bounds = { X = 1969, Y = 7, Width = 49, Height = 44 },
};

root.Sprites["EntryHighlight"] = {
    Sheet = "Data",
    Bounds = { X = 98, Y = 2, Width = 141, Height = 45 }
};

root.Sprites["ScrollbarThumb"] = {
    Sheet = "Backlog",
    Bounds = { X = 1965, Y = 63, Width = 36, Height = 36 },
};

root.Sprites["ScrollbarTrack"] = {
    Sheet = "Backlog",
    Bounds = { X = 1927, Y = 149, Width = 10, Height = 902 },
};