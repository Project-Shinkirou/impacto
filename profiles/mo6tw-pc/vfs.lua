-- Game root (symlink dir name == profile id) contains data/*.cpk with lowercase names.
local dataDir = root.ShinkiPcDataDir or root.BasePaths.RootGamedataDir .. "/" .. root.Mo6Pc.Dir .. "/data";

root.Vfs = {
    Mounts = {
        ["script"] = {dataDir .. "/script.cpk"},
        ["mes"] = {dataDir .. "/" .. root.Mo6Pc.Mes .. ".cpk"},
        ["system"] = {dataDir .. "/system.cpk"},
        ["bgm"] = {dataDir .. "/bgm.cpk"},
        ["se"] = {dataDir .. "/se.cpk"},
        ["sysse"] = {dataDir .. "/sysse.cpk"},
        ["voice"] = {dataDir .. "/voice.cpk"},
        ["bg"] = {dataDir .. "/bg.cpk"},
        ["chara"] = {dataDir .. "/chara.cpk"},
        ["mask"] = {dataDir .. "/mask.cpk"},
        ["movie"] = {dataDir .. "/movie.cpk"}
    }
};
