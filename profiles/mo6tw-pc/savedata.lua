-- TODO(tyn): no save system for the PC release yet (same as mo8).
-- AllowMissingImplementation: LoadSystemData reports OK with all system state at
-- its zero defaults, otherwise the startup script takes its fatal error path.
root.SaveData = {
    Type = SaveDataType.None,
    AllowMissingImplementation = true,
    SaveFilePath = root.BasePaths.RootSavesDir .. "/" .. root.Mo6Pc.Dir .. "/SYSTEM.DAT",
};
