-- TODO(tyn): PC layout differs, coordinates approximate
-- Generated from profiles/mo6tw/hud/savemenu.lua by tools/impacto/mo6tw-pc/gen_hud.py in yuukana1/Tyranor-Next-Impacto: coordinates x1.5.
-- The PC sheets for these menus were repacked, so sprite bounds are not exact.
root.SaveMenu = {
    Type = SaveMenuType.MO6TW,
    DrawType = DrawComponentType.SystemMenu,
    SaveMenuBackgroundSprite = "SaveMenuBackground",
    EmptyThumbnailSprite = "EmptyThumbnail",
    QuickLoadTextSprite = "QuickLoadText",
    LoadTextSprite = "LoadText",
    SaveTextSprite = "SaveText",
    MenuTitleTextPos = { X = 93, Y = 50 },
    EntryStartX = 230,
    EntryXPadding = 768,
    EntryStartY = 153,
    EntryYPadding = 212,
    QuickLoadEntrySprite = "QuickLoadEntry",
    QuickLoadEntryHighlightedSprite = "QuickLoadEntryHighlighted",
    SaveEntrySprite = "SaveEntry",
    SaveEntryHighlightedSprite = "SaveEntryHighlighted",
    LoadEntrySprite = "LoadEntry",
    LoadEntryHighlightedSprite = "LoadEntryHighlighted",
    FadeInDuration = 0.2,
    FadeOutDuration = 0.2
};

root.Sprites["SaveMenuBackground"] = {
    Sheet = "Save",
    Bounds = { X = 0, Y = 0, Width = 1920, Height = 1080 }
};

root.Sprites["EmptyThumbnail"] = {
    Sheet = "Save",
    Bounds = { X = 1922, Y = 2, Width = 267, Height = 162 }
};

root.Sprites["QuickLoadText"] = {
    Sheet = "Save",
    Bounds = { X = 1922, Y = 167, Width = 393, Height = 63 }
};
root.Sprites["SaveText"] = {
    Sheet = "Save",
    Bounds = { X = 1922, Y = 233, Width = 393, Height = 63 }
};
root.Sprites["LoadText"] = {
    Sheet = "Save",
    Bounds = { X = 1922, Y = 299, Width = 393, Height = 63 }
};

root.Sprites["QuickLoadEntry"] = {
    Sheet = "Save",
    Bounds = { X = 2, Y = 1082, Width = 762, Height = 192 }
};

root.Sprites["SaveEntry"] = {
    Sheet = "Save",
    Bounds = { X = 767, Y = 1082, Width = 762, Height = 192 }
};

root.Sprites["LoadEntry"] = {
    Sheet = "Save",
    Bounds = { X = 1532, Y = 1082, Width = 762, Height = 192 }
};

root.Sprites["QuickLoadEntryHighlighted"] = {
    Sheet = "Save",
    Bounds = { X = 2, Y = 1277, Width = 762, Height = 192 }
};

root.Sprites["SaveEntryHighlighted"] = {
    Sheet = "Save",
    Bounds = { X = 767, Y = 1277, Width = 762, Height = 192 }
};

root.Sprites["LoadEntryHighlighted"] = {
    Sheet = "Save",
    Bounds = { X = 1532, Y = 1277, Width = 762, Height = 192 }
};