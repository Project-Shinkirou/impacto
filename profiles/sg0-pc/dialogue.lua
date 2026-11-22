-- Message window (Game.exe 0x45fca9: drawSprite with mask 0x44c0b0, texture slot 74 = MESWIN): the window
-- (0, 882) 1920 x 324 with the mask (0, 1212) below it, drawn at (0, 756).
root.Sprites["ADVBox"] = {
    Sheet = "MesBox",
    Bounds = { X = 0, Y = 882, Width = 1920, Height = 324 }
};

root.Sprites["ADVBoxMask"] = {
    Sheet = "MesBox",
    Bounds = { X = 0, Y = 1212, Width = 1920, Height = 324 }
};

root.Sprites["NametagLeft"] = { Sheet = "MesBox", Bounds = { X = 1.5, Y = 817.5, Width = 165, Height = 33 } };
root.Sprites["NametagRight"] = { Sheet = "MesBox", Bounds = { X = 169.5, Y = 817.5, Width = 165, Height = 33 } };

root.Sprites["WaitIconSprite"] = {
    Sheet = "Data",
    Bounds = { X = 3040, Y = 1700, Width = 8, Height = 8 },
};

root.Dialogue = {
    SystemMesMessageModeIdx = 8,
    TipsMessageModeIdx = 7,

    REVMessageModeIdx = 9,
    REVColor = 0,
    REVNameColor = 61, -- Unsure
    REVOutlineMode = 1,
    REVNameOutlineMode = 1,
    ADVBoxSprite = "ADVBox",
    ADVBoxMask = "ADVBoxMask",
    ADVBoxEffectDuration = 10,
    ADVBoxPos = { X = 0, Y = 756 },
    FadeOutDuration = 0.33,
    FadeInDuration = 0.33,
    TextFadeInDuration = 0.33,
    TextFadeOutDuration = 0.33,
    DialogueBoxCurrentType = DialogueBoxType.CC,
    NVLBoxMaxOpacity = 0.55,

    -- The name: mode 0 of _SYSTEM (FixedPos, centred, NamePos (200, 678), MaxNameWidth 880) is centred on the
    -- screen, between two brush strokes of MESWIN (Game.exe 0x45fd4b / 0x45fda9: x = 528 - (w + 16) / 2 and
    -- 644 + (w + 16) / 2, y = 676, in 1280x720 units, w the name width).
    FixedNameCenterOnHalfWidth = true,
    NametagCurrentType = NametagType.CenteredTwoPiece,
    NametagPosition = { X = 961.5, Y = 1014 },
    NametagLeftSprite = "NametagLeft",
    NametagRightSprite = "NametagRight",
    NametagSideOffsets = { X = 169.5, Y = 4.5 },
    NametagSidePadding = 24,


    WaitIconCurrentType = WaitIconType.None,

    AutoIconCurrentType = AutoIconType.SpriteAnim,
    AutoIconSpriteAnim = "AutoIconSpriteAnim",
    AutoIconOffset = { X = 1570, Y = 696 },
    SkipIconCurrentType = SkipIconType.SpriteAnim,
    SkipIconSpriteAnim = "SkipIconSpriteAnim",
    SkipIconOffset = { X = 1712, Y = 702 },
    DialogueFont = "Default",
    SetFontSizeRatio = 800.0,
    DefaultFontSize = 48,
    ColorTable = {
        {0xFFFFFF, 0x000000}, {0x5080FF, 0x000000},
        {0xFF7080, 0x000000}, {0xFFA0F8, 0x000000},
        {0x46FF80, 0x000000}, {0x90FFFF, 0x000000},
        {0xFFFF70, 0x000000}, {0x80FFC0, 0x000000},
        {0xFFB080, 0x000000}, {0xB080FF, 0x000000},
        {0x000000, 0x808080}, {0x000000, 0x5080FF},
        {0x000000, 0xFF7080}, {0x000000, 0xFFA0F8},
        {0x000000, 0x268840}, {0x000000, 0x409999},
        {0x000000, 0x888830}, {0x000000, 0x80FFC0},
        {0x000000, 0xFFB080}, {0x000000, 0xB080FF},
        {0xD0D0D0, 0x000000}, {0xD0D0FF, 0x000000},
        {0xFFD0D0, 0x000000}, {0xFFD0FF, 0x000000},
        {0xD0FFD0, 0x000000}, {0xD0FFFF, 0x000000},
        {0xFFFFD0, 0x000000}, {0xE8FFD0, 0x000000},
        {0xFFE8D0, 0x000000}, {0xD0E8FF, 0x000000},
        {0xFFFFFF, 0x808080}, {0xFFFFFF, 0x5080FF},
        {0xFFFFFF, 0xFF7080}, {0xFFFFFF, 0xFFA0F8},
        {0xFFFFFF, 0x46FF80}, {0xFFFFFF, 0x90FFFF},
        {0xFFFFFF, 0xFFFF70}, {0xFFFFFF, 0x80FFC0},
        {0xFFFFFF, 0xFFB080}, {0xFFFFFF, 0xB080FF},
        {0xFFEEEE, 0x000000}, {0xFFCCCC, 0x000000},
        {0xFFAAAA, 0x000000}, {0xFF9999, 0x000000},
        {0xFF8888, 0x000000}, {0xFFFF00, 0x000000},
        {0xFEF000, 0x000000}, {0xFF7777, 0x000000},
        {0xFF6666, 0x000000}, {0xFF5555, 0x000000},
        {0xFF4444, 0x000000}, {0xFF3333, 0x000000},
        {0xFF2222, 0x000000}, {0xFF0000, 0x000000},
        {0xDD0000, 0x000000}, {0xBB0000, 0x000000},
        {0xB00000, 0x000000}, {0xAA0000, 0x000000},
        {0x950000, 0x000000}, {0x808080, 0x000000},
        {0xAAAAAA, 0x000000}, {0xAAC1C9, 0x000000},
        {0x000000, 0x000000}, {0x000000, 0x000000},
        {0x000000, 0x000000}, {0x000000, 0x000000},
        {0x000000, 0x000000}, {0xF80B0B, 0x000000},
        {0xF8910B, 0x000000}, {0x33F12A, 0x000000}
    },
    MaxPageSize = 2000,
    PageCount = 3,
    ColorTagIsUint8 = false,
};

MakeAnimation({
    Name = "SkipIconSpriteAnim",
    Sheet = "Data",
    FirstFrameX = 0,
    FirstFrameY = 812,
    FrameWidth = 160,
    ColWidth = 160,
    FrameHeight = 154,
    RowHeight = 154,
    Frames = 9,
    Duration = 0.7,
    Rows = 1,
    Columns = 9,
    PrimaryDirection = AnimationDirections.Right
});

MakeAnimation({
    Name = "AutoIconSpriteAnim",
    Sheet = "Data",
    FirstFrameX = 0,
    FirstFrameY = 966,
    FrameWidth = 160,
    ColWidth = 160,
    FrameHeight = 154,
    RowHeight = 154,
    Frames = 9,
    Duration = 0.7,
    Rows = 1,
    Columns = 9,
    PrimaryDirection = AnimationDirections.Right
});
