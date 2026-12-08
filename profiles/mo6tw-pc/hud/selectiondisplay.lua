-- Generated from profiles/mo6tw/hud/selectiondisplay.lua by tools/impacto/mo6tw-pc/gen_hud.py in yuukana1/Tyranor-Next-Impacto: coordinates x1.5
-- (PC system.cpk data01 is the PS3 Data sheet scaled by exactly 1.5).
root.SelectionDisplay = {
    DrawType = DrawComponentType.Text,
    SelectionBackgroundSprite = "SelectionBackground",
    PlainSelectionFrameTopLeftSprite = "PlainSelectionFrameTopLeft",
    PlainSelectionFrameTopSideSprite = "PlainSelectionFrameTopSide",
    PlainSelectionFrameTopRightSprite = "PlainSelectionFrameTopRight",
    PlainSelectionFrameLeftSideSprite = "PlainSelectionFrameLeftSide",
    PlainSelectionFrameBottomLeftSprite = "PlainSelectionFrameBottomLeft",
    PlainSelectionFrameRightSideSprite = "PlainSelectionFrameRightSide",
    PlainSelectionFrameBottomRightSprite = "PlainSelectionFrameBottomRight",
    PlainSelectionFrameBottomSideSprite = "PlainSelectionFrameBottomSide",
    PlainSelectionFrameMiddleSprite = "PlainSelectionFrameMiddle",
    SelectionHighlightSprite = "SelectionHighlight",
    SelectionMaxCount = 5,
    SelectionBackgroundX = 342,
    SelectionBackgroundY = {416, 416, 294, 194, 143},
    SelectionYSpacing = 122,
    PlainSelectionYSpacing = 15,
    FadeAnimationDurationInOut = 0.2
};

root.Sprites["SelectionBackground"] = {
    Sheet = "Data",
    Bounds = { X = 2, Y = 803, Width = 1244, Height = 104 }
};

root.Sprites["PlainSelectionFrameTopLeft"] = {
    Sheet = "Data",
    Bounds = { X = 0, Y = 0, Width = 24, Height = 24 }
};

root.Sprites["PlainSelectionFrameTopSide"] = {
    Sheet = "Data",
    Bounds = { X = 24, Y = 0, Width = 24, Height = 24 }
};

root.Sprites["PlainSelectionFrameTopRight"] = {
    Sheet = "Data",
    Bounds = { X = 48, Y = 0, Width = 24, Height = 24 }
};

root.Sprites["PlainSelectionFrameLeftSide"] = {
    Sheet = "Data",
    Bounds = { X = 0, Y = 24, Width = 24, Height = 24 }
};

root.Sprites["PlainSelectionFrameBottomLeft"] = {
    Sheet = "Data",
    Bounds = { X = 0, Y = 48, Width = 24, Height = 24 }
};

root.Sprites["PlainSelectionFrameRightSide"] = {
    Sheet = "Data",
    Bounds = { X = 48, Y = 24, Width = 24, Height = 24 }
};

root.Sprites["PlainSelectionFrameBottomRight"] = {
    Sheet = "Data",
    Bounds = { X = 48, Y = 48, Width = 24, Height = 24 }
};

root.Sprites["PlainSelectionFrameBottomSide"] = {
    Sheet = "Data",
    Bounds = { X = 24, Y = 48, Width = 24, Height = 24 }
};

root.Sprites["PlainSelectionFrameMiddle"] = {
    Sheet = "Data",
    Bounds = { X = 24, Y = 24, Width = 24, Height = 24 }
};

root.Sprites["SelectionHighlight"] = {
    Sheet = "Data",
    Bounds = { X = 98, Y = 50, Width = 141, Height = 45 }
};
