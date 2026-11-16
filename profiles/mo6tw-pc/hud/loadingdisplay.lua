-- Generated from profiles/mo6tw/hud/loadingdisplay.lua by tools/impacto/mo6tw-pc/gen_hud.py in yuukana1/Tyranor-Next-Impacto: coordinates x1.5
-- (PC system.cpk data01 is the PS3 Data sheet scaled by exactly 1.5).
root.LoadingDisplay = {
    ResourceLoadBgAnim = "ResourceLoadingBg",
    SaveLoadBgAnim = "SaveLoadingBg",
    LoadingIconAnim = "LoadingDisc",
    LoadingTextAnim = "LoadingText",
    ResourceBgPos = { X = 1611, Y = 917 },
    SaveBgPos = { X = 1529, Y = 897 },
    IconPos = { X = 1479, Y = 912 },
    TextPos = { X = 1538, Y = 942 },
    FadeInDuration = 0.66,
    FadeOutDuration = 0.33
};

MakeAnimation({
    Name = "ResourceLoadingBg",
    Sheet = "Data",
    FirstFrameX = 833,
    FirstFrameY = 816,
    FrameWidth = 309,
    ColWidth = 309,
    FrameHeight = 87,
    RowHeight = 90,
    Frames = 8,
    Duration = 0.8,
    Rows = 8,
    Columns = 1,
    PrimaryDirection = AnimationDirections.Down
});

MakeAnimation({
    Name = "SaveLoadingBg",
    Sheet = "Data",
    FirstFrameX = 582,
    FirstFrameY = 0,
    FrameWidth = 416,
    ColWidth = 419,
    FrameHeight = 122,
    RowHeight = 125,
    Frames = 4,
    Duration = 0.8,
    Rows = 2,
    Columns = 2,
    PrimaryDirection = AnimationDirections.Down,
    SecondaryDirection = AnimationDirections.Right
});

MakeAnimation({
    Name = "LoadingDisc",
    Sheet = "Data",
    FirstFrameX = 258,
    FirstFrameY = 2,
    FrameWidth = 90,
    ColWidth = 93,
    FrameHeight = 90,
    RowHeight = 93,
    Frames = 3,
    Duration = 0.8,
    Rows = 1,
    Columns = 3,
    PrimaryDirection = AnimationDirections.Right
});
root.Animations["LoadingDisc"].Frames[#root.Animations["LoadingDisc"].Frames + 1] = "LoadingDisc1";

MakeAnimation({
    Name = "LoadingText",
    Sheet = "Data",
    FirstFrameX = 260,
    FirstFrameY = 137,
    FrameWidth = 321,
    ColWidth = 321,
    FrameHeight = 32,
    RowHeight = 35,
    Frames = 5,
    Duration = 0.8,
    Rows = 5,
    Columns = 1,
    PrimaryDirection = AnimationDirections.Down
});