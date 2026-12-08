-- Generated from profiles/mo6tw/dialogue.lua by tools/impacto/mo6tw-pc/gen_hud.py in yuukana1/Tyranor-Next-Impacto: coordinates x1.5
-- (PC system.cpk data01 is the PS3 Data sheet scaled by exactly 1.5).
root.Sprites["ADVBox"] = {
    Sheet = "Data",
    Bounds = { X = 0, Y = 464, Width = 1541, Height = 309 }
};

root.Sprites["DialogueWaitIcon"] = {
    Sheet = "Data",
    Bounds = { X = 627, Y = 414, Width = 48, Height = 48 }
};

root.Sprites["ADVBoxPartLeft"] = {
    Sheet = "Data",
    Bounds = { X = 1542, Y = 464, Width = 42, Height = 270 }
};

root.Sprites["ADVBoxPartRight"] = {
    Sheet = "Data",
    Bounds = { X = 1587, Y = 464, Width = 42, Height = 270 }
};

root.Sprites["ADVBoxDecoration"] = {
    Sheet = "Data",
    Bounds = { X = 557, Y = 182, Width = 72, Height = 69 }
};

root.Dialogue = {
    SystemMesMessageModeIdx = 8,
    TextModesInfo = {
        ["8"] = {
            -- Preserve the PC box's 48 px text and 51 px line height.
            TextGlyphSize = { X = 48, Y = 48 },
            LineSpacing = 3,
        },
    },
    TipsMessageModeIdx = 7,
    TipsColorIndex = 0,
    REVMessageModeIdx = 9,
    REVColor = 0,
    REVNameColor = 24,
    REVOutlineMode = 2,
    REVNameOutlineMode = 2,
    ADVBoxSprite = "ADVBox",
    ADVBoxPos = { X = 191, Y = 750 },
    FadeOutDuration = 0.33,
    FadeInDuration = 0.33,
    TextFadeInDuration = 0.33,
    TextFadeOutDuration = 0.33,
    DialogueBoxCurrentType = DialogueBoxType.MO6TW,
    ADVBoxPartLeft = "ADVBoxPartLeft",
    ADVBoxPartRight = "ADVBoxPartRight",
    ADVBoxPartLeftPos = { X = 152, Y = 750 },
    ADVBoxPartRightPos = { X = 1730, Y = 750 },
    ADVBoxDecoration = "ADVBoxDecoration",
    ADVBoxDecorationPos = { X = 1502, Y = 969 },
    NVLBoxMaxOpacity = 0.55,

    OldNametagPositioning = true,
    NameInsideNametag = true,
    NametagCurrentType = NametagType.ThreePiece,
    NametagPosition = { X = 150, Y = 687 },
    NametagLeftSprite = "NametagLeftSprite",
    NametagMiddleSprite = "NametagMiddleSprite",
    NametagRightSprite = "NametagRightSprite",
    NametagMiddleBaseWidth = 0.0,

    WaitIconCurrentType = WaitIconType.Rotating3D,
    WaitIconSprite = "DialogueWaitIcon",
    WaitIconAnimationDuration = 3.2,
    KeyWaitIconPos = { X = 0, Y = 0 }, -- TODO(tyn): unmeasured (key-wait icon only); upstream mo6tw/mo8 also use 0,0
    WaitIconOffset = { X = 6, Y = 6 },

    DialogueFont = "Default",
    SetFontSizeRatio = 1000.0,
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
        {0xF8910B, 0x000000}, {0x33F12A, 0x000000},
        {0x44DD66, 0x000000}, {0xAAFFAA, 0x000000}
    },
    MaxPageSize = 2000,
    PageCount = 3,
    ColorTagIsUint8 = false
};

root.Sprites["NametagLeftSprite"] = {
    Sheet = "Data",
    Bounds = { X = 2, Y = 399, Width = 35, Height = 62 }
};

root.Sprites["NametagMiddleSprite"] = {
    Sheet = "Data",
    Bounds = { X = 36, Y = 399, Width = 285, Height = 62 }
};

root.Sprites["NametagRightSprite"] = {
    Sheet = "Data",
    Bounds = { X = 321, Y = 399, Width = 35, Height = 62 }
};
