-- STEINS;GATE (Steam, 2016): Game.exe next to USRDIR/*.mpk. Archive file ids are the order of the MPK table of
-- contents (script.mpk: 0 _ATCH, 1 _MAIL, 2 _STARTUP_WIN, 3 _SYSTEM, 4 _TIPS, ...).
local dataDir = root.ShinkiPcDataDir or root.BasePaths.RootGamedataDir .. "/sg-pc/USRDIR";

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
        ["manual"] = {dataDir .. "/manual.mpk"},
        -- Movies are Bink (BIKi) files in USRDIR/movie/1920x1080; the play number indexes the table of Game.exe
        -- (0xd42698), which is the order below (imv049 is not shipped with the Steam data).
        ["movie"] = {
            {
                Path = dataDir .. "/movie/1920x1080",
                Names = {
                    "ar.bk2", "ending_c.bk2", "ending_f.bk2", "ending_m.bk2", "ending_r.bk2", "ending_s.bk2",
                    "imv001.bk2", "imv002.bk2", "imv003.bk2", "imv004.bk2", "imv005.bk2", "imv006.bk2",
                    "imv007.bk2", "imv008.bk2", "imv009.bk2", "imv010.bk2", "imv018.bk2", "imv023.bk2",
                    "imv027.bk2", "imv034.bk2", "imv034b.bk2", "imv036.bk2", "imv037.bk2", "imv038.bk2",
                    "imv039.bk2", "imv041.bk2", "imv042.bk2", "imv043.bk2", "imv047.bk2", "imv049.bk2",
                    "imv050.bk2", "imv051.bk2", "op.bk2", "op2.bk2", "prologue01.bk2", "prologue02.bk2",
                    "timeleapbg.bk2", "title.bk2",
                },
            },
        }
    }
};
