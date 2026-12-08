-- STEINS;GATE 0 save / load / quick load menu: drawn and driven by the game code ported from Game.exe
-- (games/sg0/savemenu.cpp, instruction 10:23 and the system menu layer). The engine's save menu class is not used.
root.SaveMenu = {
    Type = SaveMenuType.None,
    EmptyThumbnailSprite = "SaveMenuNone",
    FadeInDuration = 0.2,
    FadeOutDuration = 0.2
};

-- a transparent patch of DATA01
root.Sprites["SaveMenuNone"] = {
    Sheet = "Data",
    Bounds = { X = 3040, Y = 1500, Width = 8, Height = 8 }
};
