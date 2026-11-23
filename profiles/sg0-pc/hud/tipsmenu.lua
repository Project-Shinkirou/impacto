-- STEINS;GATE (Steam) TIPS screen, TipsMenuType.SGHD. Everything below is taken from the original Game.exe: the draw
-- routine 0x43e440, TipsInit 0x43f050 and the main routine 0x43f720. The game computes in 1280x720 units and draws
-- at x1.5; values below are already in 1920x1080 units.
--   * TIPSCHIPS.DDS (system.mpk id 28) is the background (0, 0, 1920 x 1080), the scrollbar knob (1921.5, 31.5,
--     16.5 x 153), the NEW mark (1942.5, 63, 81 x 30) and the bar behind letter headers (1921.5, 187.5, 474 x 33);
--   * 27 rows from y 130.5, 30 px apart, text size 30 with a black copy 1.5 px down-right; the cursor is DATA01
--     (65, 1, 94, 30) stretched over x 103.5 .. 523.5, 36 px high from 4.5 px above the row;
--   * categories at x 175.5 (string 20 + category of the script's string table 2), blue when empty, NEW mark at
--     x 90 for categories with new tips; the last two are NEW and UNREAD;
--   * tips: 【letter】 headers at x 103.5 over the header bar (x 87); number right aligned to x 148.5, the
--     separator (string 8 from its third character), the name at x 178.5 (at most 345 wide): white when read, green
--     (0x44dd66) when not, "???" (string 7) in grey (0x777777) when not found; NEW mark at x 90;
--   * list scrollbar knob at x 529.5 from y 145.5 over 694.5 px;
--   * the shown tip: string 8 ("No.") at (588, 123) and its number at (660, 123), size 36; the name size 48 and the
--     second line size 30 (0x33ffff) right aligned to x 1797 at y 132 / 180; the label (0x99ffcc, size 36, at most
--     360 wide) at (612, 219); the content in the TIPS text mode at (592.5, 294), clipped to y 222 .. 1011, 15 px
--     after every content string, paged by 672 px (L1 / R1), knob at x 1797 from y 288 over 579 px;
--   * the button guide DATA01 (1537, 1663, 1534 x 40) at (1, 995).
-- loaded by the script into surface 156 for the original TIPS screen (games/sg0/tips.cpp)
root.SpriteSheets["TipsChips"] = {
    Path = { Mount = "system", Id = 24 },
    DesignWidth = 3072,
    DesignHeight = 2168,
    ScriptHandled = true
};

local function chips(name, x, y, w, h)
    root.Sprites[name] = { Sheet = "TipsChips", Bounds = { X = x, Y = y, Width = w, Height = h } };
    return name;
end

local function data(name, x, y, w, h)
    root.Sprites[name] = { Sheet = "Data", Bounds = { X = x, Y = y, Width = w, Height = h } };
    return name;
end

root.TipsMenu = {
    Type = TipsMenuType.SGHD,
    DrawType = DrawComponentType.SystemMenu,
    FadeInDuration = 16 / 60,
    FadeOutDuration = 16 / 60,
    BackgroundSprite = chips("TipsBackground", 0, 0, 1920, 1080),
    RowY = 130.5,
    RowHeight = 30,
    VisibleRows = 27,
    FontSize = 30,
    ShadowOffset = 1.5,
    CategoryX = 175.5,
    HeaderX = 103.5,
    NumberRightX = 148.5,
    NameX = 178.5,
    NameMaxWidth = 345,
    TextColor = 0xffffff,
    EmptyCategoryColor = 0x2222ff,
    UnreadColor = 0x44dd66,
    LockedColor = 0x777777,
    RowArea = { X = 103.5, Y = -4.5, Width = 420, Height = 36 },
    HighlightSprite = data("TipsHighlight", 65, 1, 94, 30),
    HeaderBarSprite = chips("TipsHeaderBar", 1921.5, 187.5, 474, 33),
    HeaderBarOffset = { X = 87, Y = -1.5 },
    NewSprite = chips("TipsNew", 1942.5, 63, 81, 30),
    NewX = 90,
    KnobSprite = chips("TipsKnob", 1921.5, 31.5, 16.5, 153),
    ListKnobPosition = { X = 529.5, Y = 145.5 },
    ListKnobRange = 694.5,
    NumberLabelPosition = { X = 588, Y = 123 },
    NumberPosition = { X = 660, Y = 123 },
    NumberFontSize = 36,
    TitleRightX = 1797,
    TitleY = 132,
    TitleFontSize = 48,
    SubtitleY = 180,
    SubtitleFontSize = 30,
    SubtitleColor = 0x33ffff,
    LabelPosition = { X = 612, Y = 219 },
    LabelFontSize = 36,
    LabelMaxWidth = 360,
    LabelColor = 0x99ffcc,
    ContentPosition = { X = 592.5, Y = 294 },
    ContentClip = { X = 570, Y = 222, Width = 1260, Height = 789 },
    ContentPageHeight = 672,
    ContentGap = 15,
    ContentScrollStep = 12,
    ContentKnobPosition = { X = 1797, Y = 288 },
    ContentKnobRange = 579,
    GuideSprite = data("TipsGuide", 1537, 1663, 1534, 40),
    GuidePosition = { X = 1, Y = 995 },
    TextTableId = 2,
    CategoryNameString = 20,
    LockedString = 7,
    NumberString = 8,
    ExtraHeaderString = 18,
    ShownTipVar = 2316,
    OpenModeVar = 2317,
};
