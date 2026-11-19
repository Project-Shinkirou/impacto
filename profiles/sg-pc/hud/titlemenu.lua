-- STEINS;GATE (Steam) title screen, drawn by the Chaos;Child PC title menu class (TitleMenuType.CC), which has the same
-- structure: a main list (START / LOAD / EXTRA / CONFIG / HELP), a LOAD sub list (QUICK LOAD, LOAD) and an EXTRA sub
-- list. All art is on TITLE_CHIP.DDS (system.mpk id 30, 3072x1536): the background with the logo and the copyright
-- line is one 1920x1080 picture at (0,0); the main entries are pairs (normal | highlighted) at x=1922 / x=2123;
-- the sub entries are 249x37 cells at x=1957 (light) / 2245 (dark) with an orange pointer at x=1930.
-- Positions on screen are estimates (no reference screenshot of the Windows game): a left aligned list.
-- The Chaos;Child specific layers (fence, smoke, overlay, menu backing) are neutralised with a fully transparent pixel.
local clear = { X = 3040, Y = 1500, Width = 8, Height = 8 };

root.TitleMenu = {
    Type = TitleMenuType.CC,
    DrawType = DrawComponentType.SystemMenu,
    PressToStartPos = { X = 140, Y = 995 },
    PressToStartAnimDurationIn = 0.7,
    PressToStartAnimDurationOut = 0.7,
    PressToStartAnimFastDurationIn = 0.1,
    PressToStartAnimFastDurationOut = 0.1,
    BackgroundX = 0,
    BackgroundY = 0,
    BackgroundBoundsX = 0,
    BackgroundBoundsYNormal = 0,
    BackgroundBoundsYTrue = 0,
    BackgroundBoundsWidth = 1920,
    BackgroundBoundsHeight = 1080,
    FenceX = 0,
    FenceY = 0,
    FenceBoundsX = 3040,
    FenceBoundsYNormal = 1500,
    FenceBoundsYTrue = 1500,
    FenceBoundsWidth = 8,
    FenceBoundsHeight = 8,
    CopyrightX = 0,
    CopyrightY = 0,
    CopyrightXMoveOffset = 0,
    SmokeX = 0,
    SmokeY = 0,
    SmokeBoundsX = 3040,
    SmokeBoundsY = 1500,
    SmokeBoundsWidth = 8,
    SmokeBoundsHeight = 8,
    SmokeAnimationBoundsXOffset = 0,
    SmokeAnimationBoundsXMax = 0,
    SmokeOpacityNormal = 0.0,
    SmokeAnimationDurationIn = 32,
    SmokeAnimationDurationOut = 32,
    MoveLeftAnimationDurationIn = 0.7,
    MoveLeftAnimationDurationOut = 0.7,
    MenuSprite = "TitleMenuMenu",
    MenuX = 0,
    MenuY = 0,
    PressToStartSprite = "TitleMenuPressToStart",
    BackgroundSprite = "TitleMenuBackground",
    FenceSprite = "TitleMenuFence",
    CopyrightSprite = "TitleMenuCopyright",
    OverlaySprite = "TitleMenuOverlay",
    SmokeSprite = "TitleMenuSmoke",
    ItemHighlightSprite = "TitleMenuItemHighlight",
    -- main entries are drawn at (2 * ItemHighlightOffsetX, ItemYBase + i * ItemPadding)
    ItemHighlightOffsetX = 80,
    ItemHighlightOffsetY = 0,
    ItemHighlightPointerSprite = "TitleMenuPointerItemHighlight",
    ItemHighlightPointerY = 40,
    ItemPadding = 64,
    ItemYBase = 420,
    -- sub entries are drawn at (2 * Secondary*ItemHighlightOffsetX, ItemYBase + row * ItemPadding)
    SecondaryFirstItemHighlightOffsetX = 220,
    SecondarySecondItemHighlightOffsetX = 355,
    SecondaryThirdItemHighlightOffsetX = 490,
    -- the sub lists open on the row of the entry that opened them (LOAD = row 1, EXTRA = row 2)
    ContinueSubRow = 1,
    ExtraSubRow = 2,
    LoadSprite = "TitleMenuLoad",
    LoadHighlightSprite = "TitleMenuLoadHighlight",
    QuickLoadSprite = "TitleMenuQLoad",
    QuickLoadHighlightSprite = "TitleMenuQLoadHighlight",
    TipsSprite = "TitleMenuTips",
    TipsHighlightSprite = "TitleMenuTipsHighlight",
    LibrarySprite = "TitleMenuLibrary",
    LibraryHighlightSprite = "TitleMenuLibraryHighlight",
    EndingListSprite = "TitleMenuEndingList",
    EndingListHighlightSprite = "TitleMenuEndingListHighlight",
    MenuEntriesSprites = {},
    MenuEntriesHighlightedSprites = {},
    MenuEntriesNum = 5,
    -- SW_TITLECUR1 values of STEINS;GATE's title script (_STARTUP_WIN label 87): 0 START, 10 QUICK LOAD, 11 LOAD,
    -- 20 CLEAR LIST, 21 CG LIBRARY, 22 SOUND, 23 MOVIE, 24 TIPS, 30 CONFIG, 40 HELP (Chaos;Child uses other numbers).
    QuickLoadId = 10,
    LoadId = 11,
    EndingListId = 20,
    LibraryId = 21,
    TipsId = 24,
    ConfigId = 30,
    HelpId = 40
};

-- main entries: START, LOAD, EXTRA, CONFIG at x=1922 / 2123 (rows y=1, 50, 100, 149); HELP at x=2324 / 2525 (y=1)
local mainRows = { 1, 50, 100, 149 };
for i = 0, 4 do
    local nx, hx, y = 1922, 2123, mainRows[i + 1];
    if i == 4 then nx, hx, y = 2324, 2525, 1; end
    root.Sprites["TitleMenuEntry" .. i] = { Sheet = "TitleChip", Bounds = { X = nx, Y = y, Width = 197, Height = 48 } };
    root.Sprites["TitleMenuEntryH" .. i] = { Sheet = "TitleChip", Bounds = { X = hx, Y = y, Width = 197, Height = 48 } };
    root.TitleMenu.MenuEntriesSprites[#root.TitleMenu.MenuEntriesSprites + 1] = "TitleMenuEntry" .. i;
    root.TitleMenu.MenuEntriesHighlightedSprites[#root.TitleMenu.MenuEntriesHighlightedSprites + 1] = "TitleMenuEntryH" .. i;
end

-- sub entries (light 1957 | dark 2245), rows pitch 39 from y=199
local function sub(name, row)
    local y = 199 + row * 39;
    root.Sprites["TitleMenu" .. name] = { Sheet = "TitleChip", Bounds = { X = 1957, Y = y, Width = 249, Height = 37 } };
    root.Sprites["TitleMenu" .. name .. "Highlight"] = { Sheet = "TitleChip", Bounds = { X = 2245, Y = y, Width = 249, Height = 37 } };
end
sub("QLoad", 0);        -- QUICK LOAD
sub("Load", 1);         -- LOAD
sub("EndingList", 2);   -- CLEAR LIST
sub("Library", 3);      -- CG LIBRARY
sub("Tips", 6);         -- TIPS

root.Sprites["TitleMenuItemHighlight"] = { Sheet = "TitleChip", Bounds = clear };
root.Sprites["TitleMenuPointerItemHighlight"] = { Sheet = "TitleChip", Bounds = { X = 1930, Y = 206, Width = 25, Height = 25 } };
root.Sprites["TitleMenuPressToStart"] = { Sheet = "TitleChip", Bounds = { X = 100, Y = 1076, Width = 460, Height = 49 } };
root.Sprites["TitleMenuBackground"] = { Sheet = "TitleChip", Bounds = { X = 0, Y = 0, Width = 1920, Height = 1080 } };
root.Sprites["TitleMenuFence"] = { Sheet = "TitleChip", Bounds = clear };
root.Sprites["TitleMenuCopyright"] = { Sheet = "TitleChip", Bounds = clear };
root.Sprites["TitleMenuMenu"] = { Sheet = "TitleChip", Bounds = clear };
root.Sprites["TitleMenuOverlay"] = { Sheet = "TitleChip", Bounds = clear };
root.Sprites["TitleMenuSmoke"] = { Sheet = "TitleChip", Bounds = clear };
