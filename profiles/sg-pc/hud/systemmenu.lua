-- STEINS;GATE (Steam) system menu: twelve entries in the order of the script's JumpTable on SW_SYSMENUCNO (3338):
-- BACK LOG, QUICK SAVE, QUICK LOAD, SAVE, LOAD, TIPS LIST, CONFIG, FULL SCREEN, HELP, RETURN TITLE, CLOSE MENU,
-- EXIT GAME. Uses the generic SystemMenuType.MO6TW class (it follows SW_SYSMENUALPHA and writes SW_SYSMENUCNO),
-- with one focused sprite per entry (MenuEntriesHighlightedSprites).
-- Sprites measured on DATA01.DDS (3072x1788): per row a dark icon (x 767), a grey icon (x 845, the normal state),
-- a white icon (x 924) and the italic label (x 1003..1230); rows are 65.6px apart starting at y = 32 (icon centre);
-- the tall rounded bar (1272,43, 61x708) is the panel behind the icon column.
-- NOT measurable from the sheet: where the game places the panel on screen. The panel sits at the left edge with
-- twelve rows of 59px (708 / 12); only the focused row shows its label, to the right of the panel.
local panelX = 66;
local panelY = 176;
local rowPitch = 59;
local cellHeight = 66;

root.SystemMenu = {
    Type = SystemMenuType.MO6TW,
    DrawType = DrawComponentType.SystemMenu,
    SystemMenuBackgroundSprite = "SystemMenuBackground",
    SystemMenuX = panelX,
    SystemMenuY = panelY,
    MenuEntriesSprites = {},
    MenuEntriesHighlightedSprites = {},
    MenuEntriesHighlightedSprite = "MenuEntriesHSprite",
    MenuEntriesNum = 12,
    MenuEntriesHNum = 12,
    MenuEntriesX = panelX + 3,
    MenuEntriesXOffset = 0,
    MenuEntriesFirstY = panelY - 3,
    MenuEntriesYPadding = rowPitch,
    MenuEntriesTargetWidth = 62,
    FadeInDuration = 0.2,
    FadeOutDuration = 0.2
};

for i = 0, 11 do
    local cellY = math.max(0, math.floor(32 + 65.6 * i - cellHeight / 2 + 0.5));
    root.Sprites["SystemMenuEntry" .. i] = {
        Sheet = "Data",
        Bounds = { X = 841, Y = cellY, Width = 62, Height = cellHeight }
    };
    root.SystemMenu.MenuEntriesSprites[#root.SystemMenu.MenuEntriesSprites + 1] = "SystemMenuEntry" .. i;

    root.Sprites["SystemMenuEntryFocused" .. i] = {
        Sheet = "Data",
        Bounds = { X = 920, Y = cellY, Width = 316, Height = cellHeight }
    };
    root.SystemMenu.MenuEntriesHighlightedSprites[#root.SystemMenu.MenuEntriesHighlightedSprites + 1] = "SystemMenuEntryFocused" .. i;
end

-- No highlight bar in the sheet: a transparent patch.
root.Sprites["MenuEntriesHSprite"] = {
    Sheet = "Data",
    Bounds = { X = 3040, Y = 1700, Width = 8, Height = 8 }
};

root.Sprites["SystemMenuBackground"] = {
    Sheet = "Data",
    Bounds = { X = 1272, Y = 43, Width = 61, Height = 708 }
};
