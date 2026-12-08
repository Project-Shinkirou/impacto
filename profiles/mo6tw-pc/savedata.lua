-- Own save format (compatibility with the Steam save files is a non-goal), see
-- src/games/mo6twpc/savesystem.cpp. One file per language profile, written atomically.
root.SaveData = {
    Type = SaveDataType.MO6TWPC,
    SaveFilePath = root.BasePaths.RootSavesDir .. "/" .. root.Mo6Pc.Dir .. "/SYSTEM.DAT",
};
