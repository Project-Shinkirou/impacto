-- STEINS;GATE (Steam) system message box (confirmations such as "Load this data?" with Yes / No), drawn by the generic
-- SysMesBoxType.MO6TW class: a box of three sprite pieces whose width follows the longest message line, the message
-- lines and the choices as text. SYSMESSWINDOW.DDS / GSYSMES.DDS in system.mpk are 128x128 and fully transparent, so
-- the game draws its box procedurally; the pieces here are cut from a flat dark part of the Data sheet (the blurred
-- dark panel at x 10..780, y 1274..1526) instead. Sizes and positions are estimates, there is no reference screen.
local sheet = "Data";
local name = "SysMesBox";

root.SysMesBoxDisplay = {
    Type = SysMesBoxType.MO6TW,
    DrawType = DrawComponentType.SystemMessage,
    BoxX = 960,
    BoxY = 370,
    BoxMiddleBaseX = 1060,
    BoxMinimumWidth = 900,
    BoxMiddleBaseWidth = 210,
    BoxMiddleRemainBase = 100,
    BoxRightBaseX = 700,
    BoxRightRemainPad = 1,
    TextFontSize = 40,
    TextMiddleY = 410,
    TextX = 960,
    TextLineHeight = 54,
    TextMarginY = 21,
    ChoicePadding = 80,
    ChoiceY = 530,
    ChoiceXBase = 660,
    MinMaxMesWidth = 900,
    AnimationSpeed = 83,
    FadeInDuration = 0.256,
    FadeOutDuration = 0.256
};

-- No highlight bar in the sheet: a transparent patch.
root.Sprites["SelectionHighlight"] = {
    Sheet = sheet,
    Bounds = { X = 3040, Y = 1700, Width = 8, Height = 8 }
};
root.SysMesBoxDisplay.SelectionHighlight = "SelectionHighlight";

root.Sprites[name .. "BoxPartLeft"] = {
    Sheet = sheet,
    Bounds = { X = 40, Y = 1290, Width = 100, Height = 220 }
};
root.SysMesBoxDisplay.BoxPartLeft = name .. "BoxPartLeft";

root.Sprites[name .. "BoxPartRight"] = {
    Sheet = sheet,
    Bounds = { X = 600, Y = 1290, Width = 100, Height = 220 }
};
root.SysMesBoxDisplay.BoxPartRight = name .. "BoxPartRight";

root.Sprites[name .. "BoxPartMiddle"] = {
    Sheet = sheet,
    Bounds = { X = 140, Y = 1290, Width = 210, Height = 220 }
};
root.SysMesBoxDisplay.BoxPartMiddle = name .. "BoxPartMiddle";

root.Sprites[name .. "BoxDecoration"] = {
    Sheet = sheet,
    Bounds = { X = 3040, Y = 1700, Width = 8, Height = 8 }
};
root.SysMesBoxDisplay.BoxDecoration = name .. "BoxDecoration";
