include(root.BasePaths.RootProfilesDir .. '/cc/game.lua');

-- Steam stores the native font atlas in two consecutive DDS strips.
-- Keep every source row, including the tail padding; glyph cells stay 48x48.
root.SpriteSheets["Font"].AppendPath = { Mount = "system", Id = 9 };
root.SpriteSheets["Font"].DesignHeight = 4096 + 1920;
root.Fonts["Default"].CellSize = { X = 48, Y = 48 };
root.Fonts["Default"].BitmapEmWidth = 48;
root.Fonts["Default"].BitmapEmHeight = 48;

local data = root.BasePaths.RootGamedataDir .. "/"
local suffix = root.UseBackupArchives and "_bak.mpk" or ".mpk"
root.Vfs.Mounts = {
    script = {data .. "script" .. suffix},
    system = {data .. "system" .. suffix},
    bg = {data .. "bg1.mpk", data .. "bg2.mpk"},
    bgm = {data .. "bgm.mpk"},
    se = {data .. "se.mpk"},
    sysse = {data .. "sysse.mpk"},
    voice = {data .. "voice.mpk"},
    chara = {data .. "chara.mpk"},
    mask = {data .. "mask.mpk"},
}
root.ShinkiMovieOrderPath = data .. "movie/1920x1080.cls"
