-- STEINS;GATE 0 (Steam, 2018): Game.exe next to USRDIR/*.mpk. Archive file ids are the order of the MPK table of
-- contents (script.mpk: 0 _phone, 1 _rndrine, ..., 6 _Startup_win, 7 _system, 8 _tips, ...), which is also the order
-- of the name tables in Game.exe (0x48b930).
local dataDir = root.ShinkiPcDataDir or root.BasePaths.RootGamedataDir .. "/sg0-pc/USRDIR";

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
        -- Movies are Bink 2 files in USRDIR/movie/1920x1080; the play number indexes the name table of Game.exe
        -- (0xdcf998, read by 0x48b930 for mount 8), in the file name case the Steam data ships.
        ["movie"] = {
            {
                Path = dataDir .. "/movie/1920x1080",
                Names = {
                    "END01.bk2", "END02.bk2", "END03.bk2", "END04.bk2", "IMV001.bk2", "IMV002.bk2", "IMV003.bk2",
                    "IMV004.bk2", "IMV005.bk2", "IMV006.bk2", "IMV007.bk2", "IMV008.bk2", "IMV009.bk2", "IMV010.bk2",
                    "IMV011.bk2", "IMV012.bk2", "OP.bk2", "TIT_000.bk2", "TIT_001.bk2", "TIT_A01.bk2", "TIT_A02.bk2",
                    "TIT_A03.bk2", "TIT_A04.bk2", "TIT_B01.bk2", "TIT_B02.bk2", "TIT_B03A.bk2", "TIT_B03B.bk2",
                    "TIT_B04.bk2", "TIT_K01.bk2", "TIT_M01.bk2", "TIT_T01.bk2", "anisama.bk2", "intro.bk2",
                },
            },
        }
    }
};
