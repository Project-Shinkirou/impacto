-- Save / load / quick load menu of the PC release (SaveMenuType.MO6TWPC: six entries per page, PREV/NEXT).
-- Sprite bounds measured on system.cpk savemenu (id 24; ids 25/26 have identical layout) with
-- tools/impacto/mo6tw-pc/seg.py plus an alpha connected-component scan:
--   background 0,0 1920x1080; entry cards 752x180 at y = 1272 (save), 1458 (load), 1644 (quick load),
--   left column x = 2 (normal), right column x = 764 (highlighted); PREV/NEXT 294x70 at x = 768
--   (normal) and 1074 (highlighted), y = 1093 / 1177; lock icon 28x30 at 1789,1086; the title words
--   (SAVE / LOAD / QUICK LOAD) sit right of the cards at x ~ 1528.
-- Inside a card (offsets from the card origin (2, y)): thumbnail box 260x146 at (71, 17), divider line at
-- y = 92, the baked-in "play time" / "save date" labels at x = 348-470, y = 99-130 and 137-163, so the
-- values go at x = 480.
-- NOT measurable from the sheet: where the native menu places the cards on the 1920x1080 screen.
-- TODO(tyn): the grid origin, pitch and the PREV/NEXT / page text positions are an estimate (cards
-- centred horizontally, three rows below the header gradient, buttons in the footer band).
root.SaveMenu = {
    Type = SaveMenuType.MO6TWPC,
    DrawType = DrawComponentType.SystemMenu,
    SaveMenuBackgroundSprite = "SaveMenuBackground",
    EmptyThumbnailSprite = "EmptyThumbnail",
    QuickLoadTextSprite = "QuickLoadText",
    LoadTextSprite = "LoadText",
    SaveTextSprite = "SaveText",
    MenuTitleTextPos = { X = 93, Y = 24 },
    QuickLoadEntrySprite = "QuickLoadEntry",
    QuickLoadEntryHighlightedSprite = "QuickLoadEntryHighlighted",
    SaveEntrySprite = "SaveEntry",
    SaveEntryHighlightedSprite = "SaveEntryHighlighted",
    LoadEntrySprite = "LoadEntry",
    LoadEntryHighlightedSprite = "LoadEntryHighlighted",
    PrevButtonSprite = "SavePrev",
    PrevButtonHighlightedSprite = "SavePrevHighlighted",
    NextButtonSprite = "SaveNext",
    NextButtonHighlightedSprite = "SaveNextHighlighted",
    LockIconSprite = "SaveLock",
    EntryStartX = 202,
    EntryXPadding = 764,
    EntryStartY = 150,
    EntryYPadding = 232,
    PrevButtonPosition = { X = 636, Y = 940 },
    NextButtonPosition = { X = 990, Y = 940 },
    PageTextCentre = { X = 960, Y = 878 },
    ThumbnailOffset = { X = 71, Y = 17 },
    ThumbnailSize = { X = 260, Y = 146 },
    LockIconOffset = { X = 2, Y = 2 },
    NumberTextOffset = { X = 350, Y = 38 },
    PlayTimeTextOffset = { X = 480, Y = 99 },
    DateTextOffset = { X = 480, Y = 134 },
    EntryFontSize = 17,
    FadeInDuration = 0.2,
    FadeOutDuration = 0.2
};

local function sprite(x, y, w, h)
    return { Sheet = "Save", Bounds = { X = x, Y = y, Width = w, Height = h } };
end

root.Sprites["SaveMenuBackground"] = sprite(0, 0, 1920, 1080);
root.Sprites["EmptyThumbnail"] = sprite(2, 1086, 752, 180);

root.Sprites["SaveText"] = sprite(1526, 1272, 180, 70);
root.Sprites["LoadText"] = sprite(1522, 1458, 196, 70);
root.Sprites["QuickLoadText"] = sprite(1524, 1644, 415, 86);

root.Sprites["SaveEntry"] = sprite(2, 1272, 752, 180);
root.Sprites["SaveEntryHighlighted"] = sprite(764, 1272, 752, 180);
root.Sprites["LoadEntry"] = sprite(2, 1458, 752, 180);
root.Sprites["LoadEntryHighlighted"] = sprite(764, 1458, 752, 180);
root.Sprites["QuickLoadEntry"] = sprite(2, 1644, 752, 180);
root.Sprites["QuickLoadEntryHighlighted"] = sprite(764, 1644, 752, 180);

root.Sprites["SavePrev"] = sprite(768, 1093, 294, 70);
root.Sprites["SavePrevHighlighted"] = sprite(1074, 1093, 294, 70);
root.Sprites["SaveNext"] = sprite(768, 1177, 294, 70);
root.Sprites["SaveNextHighlighted"] = sprite(1074, 1177, 294, 70);
root.Sprites["SaveLock"] = sprite(1789, 1086, 28, 30);
