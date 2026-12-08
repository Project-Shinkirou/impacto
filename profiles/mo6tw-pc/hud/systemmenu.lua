-- Generated from profiles/mo6tw/hud/systemmenu.lua by tools/impacto/mo6tw-pc/gen_hud.py in yuukana1/Tyranor-Next-Impacto: coordinates x1.5
-- (PC system.cpk data01 is the PS3 Data sheet scaled by exactly 1.5).
root.SystemMenu = {
    Type = SystemMenuType.MO6TW,
    DrawType = DrawComponentType.SystemMenu,
    SystemMenuBackgroundSprite = "SystemMenuBackground",
    SystemMenuX = 1490,
    SystemMenuY = 171,
    MenuEntriesSprites = {},
    MenuEntriesHighlightedSprite = "MenuEntriesHSprite",
    MenuEntriesNum = 7,
    MenuEntriesHNum = 0,
    MenuEntriesX = 1502,
    MenuEntriesXOffset = 150,
    MenuEntriesFirstY = 189,
    MenuEntriesYPadding = 81,
    MenuEntriesTargetWidth = 381,
    FadeInDuration = 0.2,
    FadeOutDuration = 0.2
};

for i = 0, 6 do
    root.Sprites["SystemMenuEntry" .. i] = {
        Sheet = "Data",
        Bounds = {
            X = 876,
            Y = i * 48,
            Width = root.SystemMenu.MenuEntriesTargetWidth,
            Height = 45
        }
    };
    root.SystemMenu.MenuEntriesSprites[#root.SystemMenu.MenuEntriesSprites + 1] = "SystemMenuEntry" .. i;
end

root.Sprites["MenuEntriesHSprite"] = {
    Sheet = "Data",
    Bounds = { X = 98, Y = 2, Width = 141, Height = 45 }
};

root.Sprites["SystemMenuBackground"] = {
    Sheet = "Data",
    Bounds = { X = 2648, Y = 2, Width = 423, Height = 570 }
};
