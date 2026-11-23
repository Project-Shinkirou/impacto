-- STEINS;GATE 0 (Steam) sprite sheets. Ids are the order of the system.mpk table of contents:
--  0 album_thum, 1 backlog, 2 clearlist, 3 config, 4 data01, 5 data03, 6 eff_lenzflare, 7 exmenu, 8 exmenu2,
--  9 font_a, 10 font_b, 11 font2_a, 12 font2_b, 13 gsysmes, 14 help, 15 menuchip, 16 meswin, 17 phone, 18 phone_b,
--  19 phone3, 20 pwcg, 21 savemenu, 22 sysm_savemenu, 23 sysm_tips, 24 tipschips, 25 title_chip, 26..28 title_logo1..3,
--  29 wavtable.dat, 30 phone_rine.
-- Sheets whose screens are not ported yet alias the closest sheet so that the HUD definitions load.
local function sheet(id, w, h, scriptHandled)
    return { Path = { Mount = "system", Id = id }, DesignWidth = w, DesignHeight = h, ScriptHandled = scriptHandled };
end

root.SpriteSheets = {
    ["ClearListMenu"] = sheet(2, 3072, 2432, true),
    ["AlbumMenu"] = sheet(7, 3072, 3072, true),
    ["AlbumThumbs"] = sheet(0, 2944, 1856, true),
    ["SoundMenu"] = sheet(7, 3072, 3072, true),
    ["MovieMenu"] = sheet(8, 1920, 984, true),
    ["Data"] = sheet(4, 3200, 1536),
    ["Font"] = sheet(9, 3072, 3840),
    ["TitleChip"] = sheet(25, 3072, 1536),
    ["Backlog"] = sheet(1, 2048, 2208),
    ["BacklogMask"] = sheet(1, 2048, 2208),
    ["MesBox"] = sheet(16, 3072, 1728),
    ["NamePlate"] = sheet(16, 3072, 1728),
    ["Menu"] = sheet(15, 3264, 2176),
    ["MenuChip"] = sheet(15, 3264, 2176),
    ["Title"] = sheet(25, 3072, 1536),
    ["TitleLogo1"] = sheet(26, 3840, 3840),
    ["TitleLogo2"] = sheet(27, 3840, 3840),
    ["TitleLogo3"] = sheet(28, 3840, 2304),
    ["SysMesBox"] = sheet(13, 2048, 1440),
    -- the phone (games/sg0): drawn from the surfaces the scripts load them into (74 meswin, 170 pwcg, 172 phone3,
    -- 175 phone, 176 phone_b, 179 phone_rine)
    ["PhoneMeswin"] = sheet(16, 3072, 1728, true),
    ["PhoneWallpaper"] = sheet(20, 3072, 1536, true),
    ["PhoneOpening"] = sheet(19, 2816, 2316, true),
    ["Phone"] = sheet(17, 3072, 1536, true),
    ["PhoneB"] = sheet(18, 3072, 1536, true),
    ["PhoneRine"] = sheet(30, 704, 1212, true),
    -- the system menu (games/sg0/sysmenu.cpp): MENUCHIP as the scripts load it (surface 96)
    ["SystemMenuChip"] = sheet(15, 3264, 2176, true),
    -- the save menu (games/sg0/savemenu.cpp): surfaces 155 SYSM_SAVEMENU, 157 SYSM_TIPS, 159 SAVEMENU; the text of the
    -- ported screens comes from the fonts as the scripts load them (76 FONT_A, 78 FONT2_A)
    ["SysSaveMenu"] = sheet(22, 3072, 1848, true),
    ["ConfigChip"] = sheet(3, 3072, 2496, true),
    ["SysBacklog"] = sheet(1, 2048, 2208, true),
    ["TipsChips"] = sheet(24, 3072, 2168, true),
    ["SysFontB"] = sheet(10, 3072, 48, true),
    ["SysFont2B"] = sheet(12, 3072, 48, true),
    ["SysTips"] = sheet(23, 3072, 1928, true),
    ["SaveMenuChip"] = sheet(21, 3072, 2048, true),
    ["SysFontA"] = sheet(9, 3072, 3840, true),
    ["SysFont2A"] = sheet(11, 3072, 3840, true),
};

root.Sprites = {};
