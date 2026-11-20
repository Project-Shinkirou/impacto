-- STEINS;GATE (Steam, 2016): Game.exe next to USRDIR/*.mpk. Archive file ids are the order of the MPK table of
-- contents (script.mpk: 0 _ATCH, 1 _MAIL, 2 _STARTUP_WIN, 3 _SYSTEM, 4 _TIPS, ...).
local dataDir = root.BasePaths.RootGamedataDir .. "/sg-pc/USRDIR";

root.Vfs = {
    Mounts = {
        ["script"] = {dataDir .. "/script.mpk"},
        ["system"] = {dataDir .. "/system.mpk"},
        ["bgm"] = {dataDir .. "/bgm.mpk"},
        ["se"] = {dataDir .. "/se.mpk"},
        ["voice"] = {dataDir .. "/voice.mpk"},
        ["bg"] = {dataDir .. "/bg.mpk"},
        ["chara"] = {dataDir .. "/chara.mpk"},
        ["mask"] = {dataDir .. "/mask.mpk"},
        ["manual"] = {dataDir .. "/manual.mpk"}
    }
};
