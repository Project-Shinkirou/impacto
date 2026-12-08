-- STEINS;GATE (Steam) sprite sheets. Ids are the order of the system.mpk table of contents:
--  2 BACKLOG, 3 BLOGMASK, 6 DATA01, 9 FONT, 27 SYSMESSWINDOW, 30 TITLE_CHIP (see docs/steins-gate-steam-sghd.md).
-- The sheets below that are not measured yet ("MesBox", "NamePlate", "Menu", "MenuChip", "Title", "SysMesBox") alias
-- the Data sheet so that the copied Chaos;Child HUD definitions still load; their sprites are placeholders.
root.SpriteSheets = {
    -- The phone textures are loaded by the scripts (LoadTexture into surfaces 170..179), so these sheets are script
    -- handled: 15 PACG, 16..20 PHONE / _B.._E (one per phone design), 21 PHONE2, 22 PHONE3, 23 PWCG, 24 PWCGTHUM.
    ["ClearListMenu"] = {
        Path = { Mount = "system", Id = 4 },
        DesignWidth = 3072,
        DesignHeight = 1536,
        ScriptHandled = true
    },
    ["AlbumMenu"] = {
        Path = { Mount = "system", Id = 0 },
        DesignWidth = 3072,
        DesignHeight = 1536,
        ScriptHandled = true
    },
    ["AlbumThumbs"] = {
        Path = { Mount = "system", Id = 1 },
        DesignWidth = 3072,
        DesignHeight = 4224,
        ScriptHandled = true
    },
    ["SoundMenu"] = {
        Path = { Mount = "system", Id = 14 },
        DesignWidth = 3072,
        DesignHeight = 1536,
        ScriptHandled = true
    },
    ["MovieMenu"] = {
        Path = { Mount = "system", Id = 13 },
        DesignWidth = 3072,
        DesignHeight = 1536,
        ScriptHandled = true
    },
    ["Phone"] = {
        Path = { Mount = "system", Id = 16 },
        DesignWidth = 3072,
        DesignHeight = 1536,
        ScriptHandled = true
    },
    ["PhoneB"] = {
        Path = { Mount = "system", Id = 17 },
        DesignWidth = 3072,
        DesignHeight = 1536,
        ScriptHandled = true
    },
    ["PhoneC"] = {
        Path = { Mount = "system", Id = 18 },
        DesignWidth = 3072,
        DesignHeight = 1536,
        ScriptHandled = true
    },
    ["PhoneD"] = {
        Path = { Mount = "system", Id = 19 },
        DesignWidth = 3072,
        DesignHeight = 1536,
        ScriptHandled = true
    },
    ["PhoneE"] = {
        Path = { Mount = "system", Id = 20 },
        DesignWidth = 3072,
        DesignHeight = 1536,
        ScriptHandled = true
    },
    ["Phone2"] = {
        Path = { Mount = "system", Id = 21 },
        DesignWidth = 3072,
        DesignHeight = 1536,
        ScriptHandled = true
    },
    ["Phone3"] = {
        Path = { Mount = "system", Id = 22 },
        DesignWidth = 3072,
        DesignHeight = 1536,
        ScriptHandled = true
    },
    ["PhoneWallpapers"] = {
        Path = { Mount = "system", Id = 23 },
        DesignWidth = 4096,
        DesignHeight = 2048,
        ScriptHandled = true
    },
    ["PhoneWallpaperThumbs"] = {
        Path = { Mount = "system", Id = 24 },
        DesignWidth = 768,
        DesignHeight = 768,
        ScriptHandled = true
    },
    ["PhonePictures"] = {
        Path = { Mount = "system", Id = 15 },
        DesignWidth = 4096,
        DesignHeight = 4096,
        ScriptHandled = true
    },
    ["Data"] = {
        Path = { Mount = "system", Id = 6 },
        DesignWidth = 3072,
        DesignHeight = 1788
    },
    ["Font"] = {
        Path = { Mount = "system", Id = 9 },
        DesignWidth = 3072,
        DesignHeight = 6000,
        -- the 2018 Chinese patch draws id 226 (middle dot) as a centred full-width glyph; the original's is
        -- proportional (advance 32 in font-widths.lua)
        CentredInkProbe = { CellSize = 48, Columns = 64, Cells = { 226 } },
    },
    ["TitleChip"] = {
        Path = { Mount = "system", Id = 30 },
        DesignWidth = 3072,
        DesignHeight = 1536
    },
    ["Backlog"] = {
        Path = { Mount = "system", Id = 2 },
        DesignWidth = 2048,
        DesignHeight = 1080
    },
    ["BacklogMask"] = {
        Path = { Mount = "system", Id = 3 },
        DesignWidth = 1920,
        DesignHeight = 1080
    },
    ["MesBox"] = {
        Path = { Mount = "system", Id = 6 },
        DesignWidth = 3072,
        DesignHeight = 1788
    },
    ["NamePlate"] = {
        Path = { Mount = "system", Id = 6 },
        DesignWidth = 3072,
        DesignHeight = 1788
    },
    ["Menu"] = {
        Path = { Mount = "system", Id = 6 },
        DesignWidth = 3072,
        DesignHeight = 1788
    },
    ["MenuChip"] = {
        Path = { Mount = "system", Id = 6 },
        DesignWidth = 3072,
        DesignHeight = 1788
    },
    ["Title"] = {
        Path = { Mount = "system", Id = 30 },
        DesignWidth = 3072,
        DesignHeight = 1536
    },
    ["SysMesBox"] = {
        Path = { Mount = "system", Id = 6 },
        DesignWidth = 3072,
        DesignHeight = 1788
    }
};

root.Sprites = {};
