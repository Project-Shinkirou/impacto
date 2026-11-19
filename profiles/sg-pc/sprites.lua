-- STEINS;GATE (Steam) sprite sheets. Ids are the order of the system.mpk table of contents:
--  2 BACKLOG, 3 BLOGMASK, 6 DATA01, 9 FONT, 27 SYSMESSWINDOW, 30 TITLE_CHIP (see docs/steins-gate-steam-sghd.md).
-- The sheets below that are not measured yet ("MesBox", "NamePlate", "Menu", "MenuChip", "Title", "SysMesBox") alias
-- the Data sheet so that the copied Chaos;Child HUD definitions still load; their sprites are placeholders.
root.SpriteSheets = {
    ["Data"] = {
        Path = { Mount = "system", Id = 6 },
        DesignWidth = 3072,
        DesignHeight = 1788
    },
    ["Font"] = {
        Path = { Mount = "system", Id = 9 },
        DesignWidth = 3072,
        DesignHeight = 6000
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
