-- Generated from profiles/mo6tw/hud/saveicon.lua by tools/impacto/mo6tw-pc/gen_hud.py in yuukana1/Tyranor-Next-Impacto: coordinates x1.5
-- (PC system.cpk data01 is the PS3 Data sheet scaled by exactly 1.5).
root.SaveIcon = {
    ForegroundAnimation = "SaveIcon",
    DefaultPosition = { X = 1608, Y = 54 },
    BackgroundSprite = "SaveIconBg",
    BackgroundOffset = { X = -11, Y = -6 },
    BackgroundMaxAlpha = 0.5,
    FadeInDuration = 0.25,
    FadeOutDuration = 0.25
};

MakeAnimation({
    Name = "SaveIcon",
    Sheet = "Data",
    FirstFrameX = 386,
    FirstFrameY = 182,
    FrameWidth = 144,
    ColWidth = 144,
    FrameHeight = 33,
    RowHeight = 36,
    Frames = 4,
    Duration = 0.8,
    Rows = 4,
    Columns = 1,
    PrimaryDirection = AnimationDirections.Down
});

root.Sprites["SaveIconBg"] = {
    Sheet = "Data",
    Bounds = { X = 2159, Y = 2, Width = 126, Height = 126 }
};