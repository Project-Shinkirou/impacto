-- Generated from profiles/mo6tw/hud/sysmesboxdisplay.lua by tools/impacto/mo6tw-pc/gen_hud.py in yuukana1/Tyranor-Next-Impacto: coordinates x1.5
-- (PC system.cpk data01 is the PS3 Data sheet scaled by exactly 1.5).
local sheet = "Data";
local name = "SysMesBox";

root.SysMesBoxDisplay = {
    Type = SysMesBoxType.MO6TW,
    DrawType = DrawComponentType.SystemMessage,
    BoxX = 903,
    BoxY = 306,
    BoxMiddleBaseX = 1175,
    BoxMinimumWidth = 1152,
    BoxMiddleBaseWidth = 210,
    BoxMiddleRemainBase = 231,
    BoxRightBaseX = 555,
    BoxRightRemainPad = 72,
    TextMiddleY = 354,
    TextX = 960,
    ChoicePadding = 60,
    ChoiceY = 548,
    ChoiceXBase = 1020,
    MinMaxMesWidth = 441,
    AnimationSpeed = 83,
    FadeInDuration = 0.256,
    FadeOutDuration = 0.256
};

root.Sprites["SelectionHighlight"] = {
    Sheet = "Data",
    Bounds = { X = 98, Y = 50, Width = 141, Height = 45 }
};
root.SysMesBoxDisplay.SelectionHighlight = "SelectionHighlight";

root.Sprites[name .. "BoxPartLeft"] = {
    Sheet = sheet,
    Bounds = {
        X = 2,
        Y = 909,
        Width = 272,
        Height = 318
    }
};
root.SysMesBoxDisplay.BoxPartLeft = name .. "BoxPartLeft";

root.Sprites[name .. "BoxPartRight"] = {
    Sheet = sheet,
    Bounds = {
        X = 483,
        Y = 909,
        Width = 272,
        Height = 318
    }
};
root.SysMesBoxDisplay.BoxPartRight = name .. "BoxPartRight";

root.Sprites[name .. "BoxPartMiddle"] = {
    Sheet = sheet,
    Bounds = {
        X = 273,
        Y = 909,
        Width = 210,
        Height = 318
    }
};
root.SysMesBoxDisplay.BoxPartMiddle = name .. "BoxPartMiddle";

root.Sprites[name .. "BoxDecoration"] = {
    Sheet = sheet,
    Bounds = {
        X = 2075,
        Y = 176,
        Width = 888,
        Height = 12
    }
};
root.SysMesBoxDisplay.BoxDecoration = name .. "BoxDecoration";