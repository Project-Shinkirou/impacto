-- STEINS;GATE (Steam) speaks the Chaos;Child (PS4) style save protocol (Save 4/70/71/16/60/61/80/81, AutoSave
-- 0xff/10/5 and the QuickSave/SaveState group, LoadData 0/1), which the MO6TWPC save system implements: it persists
-- the CC layout ScrWork/flag ranges (see src/games/mo6twpc/savesystem.cpp). Own file format; compatibility with the
-- Steam save files is a non-goal.
root.SaveData = {
    Type = SaveDataType.MO6TWPC,
    SaveFilePath = root.BasePaths.RootSavesDir .. "/sg0-pc/SYSTEM.DAT",
    -- a phone app is often killed in the background without the game being quit: keep the system data (flags,
    -- play time, settings, CG / BGM / TIPS) written when it goes there
    WriteSystemDataOnBackground = true,
};
