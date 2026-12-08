-- TODO(tyn): PC layout differs, coordinates approximate
-- Generated from profiles/mo6tw/hud/extramenus.lua by tools/impacto/mo6tw-pc/gen_hud.py in yuukana1/Tyranor-Next-Impacto: coordinates x1.5.
-- The PC sheets for these menus were repacked, so sprite bounds are not exact.
root.ExtraMenus = {
    ClearListMenu = {
        DrawType = DrawComponentType.PlayData,
        Type = ClearListMenuType.MO6TW,
        BackgroundSprite = "ClearListBackground",
        WindowSprite = "ClearListWindow",
        WindowPosition = { X = 128, Y = 173 },
        WindowSpritePartLeft = "ClearListSceneWindowLeft",
        WindowSpritePartRight = "ClearListSceneWindowRight",
        FontSize = 48,
        SeparatorTable = 0,
        SeparatorEntry = 13,
        LabelPosition = { X = 1185, Y = 48 },
        ClearListLabel = "ClearListLabel",
        EndingsLabelPosition = { X = 96, Y = 174 },
        EndingsLabel = "EndingsLabel",
        EndingCountPosition =  { X = 840, Y = 258 },
        ScenesLabelPosition = { X = 192, Y = 342 },
        ScenesLabel = "ScenesLabel",
        SceneCountPosition =  { X = 840, Y = 426 },
        CompletionLabelPosition = { X = 144, Y = 510 },
        CompletionLabel = "CompletionLabel",
        CompletionPosition =  { X = 840, Y = 594 },
        AlbumLabelPosition = { X = 192, Y = 678 },
        AlbumLabel = "AlbumLabel",
        AlbumCountPosition = { X = 840, Y = 762 },
        PlayTimeLabelPosition = { X = 96, Y = 846 },
        PlayTimeLabel = "PlayTimeLabel",
        PlayTimeTextTable = 0,
        PlayTimeSecondsTextEntry = 9,
        PlayTimeMinutesTextEntry = 8,
        PlayTimeHoursTextEntry = 10,
        PlayTimeSecondsTextPosition =  { X = 843, Y = 930 },
        PlayTimeMinutesTextPosition =  { X = 771, Y = 930 },
        PlayTimeHoursTextPosition =  { X = 699, Y = 930 },
        PlayTimeSecondsPosition =  { X = 840, Y = 930 },
        PlayTimeMinutesPosition =  { X = 768, Y = 930 },
        PlayTimeHoursPosition =  { X = 696, Y = 930 },
        ClearListColorIndex = 0,
        ClearListTextBackground = "ClearListTextBackground",
        ClearListTextBGOffset = { X = 0, Y = 72 },
        EndingListLabel = "EndingListLabel",
        EndingCount = 14,
        EndingsListNumberInitialPosition = { X = 162, Y = 213 },
        EndingsListTextInitialPosition = { X = 234, Y = 213 },
        EndingsListTextMargin = { X = 0, Y = 54 },
        EndingsListTextFontSize = 42,
        EndingsListTextLockedTable = 0,
        EndingsListTextLockedEntry = 15,
        EndingsListTextTable = 3,
        EndingsListTextColorIndex = 0,
        SceneTitleLabel = "SceneTitleLabel",
        SceneCount = 158,
        SceneListNumberInitialPosition = { X = 162, Y = 210 },
        SceneListTextInitialPosition = { X = 234, Y = 210 },
        SceneListTextMargin = { X = 0, Y = 54 },
        SceneListFontSize = 36,
        SceneListTextTable = 4,
        SceneTitleItemsRenderingBounds = { X = 135, Y = 180, Width = 1193, Height = 807 },
        SceneListColorIndex = 0,
        SceneTitleLockedTable = 0,
        SceneTitleLockedEntry = 15,
        SceneTitleItemsWidth = 1257,
        ScrollbarStart = 210,
        ScrollAreaHeight = 750,
        ScrollbarTrackSprite = "ClearListScrollbarTrack",
        ScrollbarThumbSprite = "ClearListScrollbarThumb",
        ScrollbarPosition = { X = 1305, Y = 195 },
        ArrowsAnimationDuration = 0.3,
        ArrowLeft = "ClearListArrowLeft",
        ArrowLeftPosition = { X = 87, Y = 506 },
        ArrowRight = "ClearListArrowRight",
        ArrowRightPosition = { X = 1785, Y = 506 },
        FadeInDuration = 0.2,
        FadeOutDuration = 0.2
    },
    MovieMenu = {
        DrawType = DrawComponentType.ExtrasMovieMode,
        Type = MovieMenuType.MO6TW,
        BackgroundSprite = "MovieMenuBackground",
        FirstOPTopPartSprite = "MovieMenuFirstOPTopPart",
        FirstOPBottomPartSprite = "MovieMenuFirstOPBottomPart",
        SecondOPTopPartSprite = "MovieMenuSecondOPTopPart",
        SecondOPBottomPartSprite = "MovieMenuSecondOPBottomPart",
        UnlockedMovieThumbnailSprites = {},
        LockedMovieThumbnailSprites = {},
        SelectionHighlightTopLeft = "MovieMenuSelectionHighlightTopLeft",
        SelectionHighlightTopRight = "MovieMenuSelectionHighlightTopRight",
        SelectionHighlightBottomLeft = "MovieMenuSelectionHighlightBottomLeft",
        SelectionHighlightBottomRight = "MovieMenuSelectionHighlightBottomRight",
        ItemCount = 12,
        ItemsPerRow = 4,
        InitialItemPosition = { X = 227, Y = 120 },
        ItemOffset = { X = 375, Y = 309 },
        HighlightAnimationDuration = 0.5,
        HighlightTopLeftOffset = { X = 12, Y = 12 },
        HighlightTopRightOffset = { X = 18, Y = 14 },
        HighlightBottomLeftOffset = { X = 12, Y = 21 },
        HighlightBottomRightOffset = { X = 20, Y = 21 },
        FadeInDuration = 0.2,
        FadeOutDuration = 0.2
    },
    ActorsVoiceMenu = {
        DrawType = DrawComponentType.ExtrasActorsVoice,
        Type = ActorsVoiceMenuType.MO6TW,
        BackgroundSprite = "ActorsVoiceBackground",
        UnlockedSprites = {},
        LockedSprites = {},
        UnlockedHighlightedSprites = {},
        LockedHighlightedSprites = {},
        InitialItemPosition = { X = 384, Y = 168 },
        ItemOffset = { X = 0, Y = 90 },
        CharacterBackgroundBufferId = 4,
        FadeInDuration = 0.2,
        FadeOutDuration = 0.2
    },
    MusicMenu = {
        DrawType = DrawComponentType.ExtrasActorsVoice,
        Type = MusicMenuType.MO6TW,
        BackgroundSprite = "MusicMenuBackground",
        ItemsWindow = "MusicMenuItemsWindow",
        ItemsWindowPosition = { X = 1028, Y = 350 },
        ItemsWindowRenderingBounds = { X = 1053, Y = 363, Width = 630, Height = 642 },
        MusicListMargin = { X = 0, Y = 39 },
        MusicListInitialPosition = { X = 1085, Y = 378 },
        PlaybackWindow = "MusicMenuPlaybackWindow",
        PlaybackWindowPosition = { X = 326, Y = 147 },
        PlaybackModeLabels = {},
        PlaybackModeLabelPosition = { X = 1329, Y = 267 },
        CurrentlyPlayingLabelPosition = { X = 506, Y = 215 },
        Thumbnails = {},
        ThumbnailPosition = { X = 332, Y = 446 },
        ItemNames = {},
        ItemNameHighlightOffset = { X = 0, Y = -6 },
        Playlist =
            {
                30, 0, 1, 2, 3, 4, 5, 6, 7, 10, 11, 8, 9, 25, 12,
                13, 14, 15, 16, 17, 18, 19, 26, 27, 28, 29, 20,
                24, 22, 31, 32, 33, 34, 35, 37, 39, 40, 36, 41
            },
        TimerChars = {},
        TimerInitialPosition = { X = 1238, Y = 212 },
        TimerMargin = { X = 23, Y = 0 },
        LockedItem = "MusicMenuLockedItem",
        ScrollbarThumb = "MusicMenuScrollbarThumb",
        ScrollbarTrack = "MusicMenuScrollbarTrack",
        ScrollbarPosition = { X = 1701, Y = 366 },
        ScrollbarStart = 378,
        FadeInDuration = 0.2,
        FadeOutDuration = 0.2
    },
    AlbumMenu = {
        DrawType = DrawComponentType.Album,
        Type = MusicMenuType.MO6TW,
        CharacterButtons = {},
        HighlightedCharacterButtons = {},
        BackgroundSprite = "AlbumMenuBackground",
        InitialButtonPosition = { X = 224, Y = 173 },
        ButtonOddX = 632,
        ButtonEvenX = 224,
        ButtonMargin = { X = 0, Y = 135 },
        HighlightAnimationDuration = 0.5,
        YunoButtonIdx = 3,
        SuzuButtonIdx = 4,
        CharacterPortraits = {},
        OthersPortraitTopPart = "AlbumMenuOthersPortraitTop",
        OthersPortraitBottomPart = "AlbumMenuOthersPortraitBottom",
        PortraitPosition = { X = 1923, Y = 120 },
        OthersPortraitPosition = { X = 1923, Y = 186 },
        ThumbnailsPerRow = 3,
        ThumbnailsPerColumn = 3,
        Thumbnails = {},
        ThumbnailOffsets = {0, 30, 56, 80, 98, 117},
        LockedThumbnail = "AlbumMenuLockedThumbnail",
        ThumbnailBorder = "AlbumMenuThumbnailBorder",
        ThumbnailHighlightTopLeft = "AlbumMenuThumbnailHighlightTopLeft",
        ThumbnailHighlightTopRight = "AlbumMenuThumbnailHighlightTopRight",
        ThumbnailHighlightBottomLeft = "AlbumMenuThumbnailHighlightBottomLeft",
        ThumbnailHighlightBottomRight = "AlbumMenuThumbnailHighlightBottomRight",
        ThumbnailGridFirstPosition = { X = 231, Y = 195 },
        ThumbnailGridMargin = { X = 393, Y = 282 },
        ThumbnailGridBounds = { X = 191, Y = 159, Width = 1215, Height = 825 },
        ArrowsAnimationDuration = 0.2,
        ArrowUp = "AlbumMenuArrowUp",
        ArrowUpPosition = { X = 779, Y = 126 },
        ArrowDown = "AlbumMenuArrowDown",
        ArrowDownPosition = { X = 779, Y = 998 },
        ThumbnailButtonBorderOffset = { X = -12, Y = -14 },
        ThumbnailButtonTextFontSize = 32,
        ThumbnailButtonTextColorIndex = 0,
        ThumbnailButtonTextOffset = { X = -9, Y = -9 },
        FadeInDuration = 0.2,
        FadeOutDuration = 0.2
    }
};

-- Clear list

root.Sprites["ClearListBackground"] = {
    Sheet = "ClearList",
    Bounds = { X = 0, Y = 0, Width = 1920, Height = 1080 }
};

root.Sprites["ClearListLabel"] = {
    Sheet = "ClearList",
    Bounds = { X = 1937, Y = 989, Width = 615, Height = 93 }
};

root.Sprites["EndingsLabel"] = {
    Sheet = "ClearList",
    Bounds = { X = 158, Y = 1088, Width = 864, Height = 72 }
};

root.Sprites["ScenesLabel"] = {
    Sheet = "ClearList",
    Bounds = { X = 158, Y = 1161, Width = 864, Height = 72 }
};

root.Sprites["CompletionLabel"] = {
    Sheet = "ClearList",
    Bounds = { X = 158, Y = 1235, Width = 864, Height = 72 }
};

root.Sprites["AlbumLabel"] = {
    Sheet = "ClearList",
    Bounds = { X = 158, Y = 1308, Width = 864, Height = 72 }
};

root.Sprites["PlayTimeLabel"] = {
    Sheet = "ClearList",
    Bounds = { X = 158, Y = 1382, Width = 864, Height = 72 }
};

root.Sprites["ClearListTextBackground"] = {
    Sheet = "ClearList",
    Bounds = { X = 158, Y = 1455, Width = 864, Height = 72 }
};

root.Sprites["EndingListLabel"] = {
    Sheet = "ClearList",
    Bounds = { X = 1937, Y = 1085, Width = 615, Height = 93 }
};

root.Sprites["SceneTitleLabel"] = {
    Sheet = "ClearList",
    Bounds = { X = 1937, Y = 893, Width = 615, Height = 93 }
};

root.Sprites["ClearListWindow"] = {
    Sheet = "ClearList",
    Bounds = { X = 1937, Y = 2, Width = 957, Height = 831 }
};

root.Sprites["ClearListSceneWindowLeft"] = {
    Sheet = "ClearList",
    Bounds = { X = 1937, Y = 2, Width = 807, Height = 831 }
};

root.Sprites["ClearListSceneWindowRight"] = {
    Sheet = "ClearList",
    Bounds = { X = 2444, Y = 2, Width = 450, Height = 831 }
};

root.Sprites["ClearListScrollbarThumb"] = {
    Sheet = "ClearList",
    Bounds = { X = 98, Y = 1088, Width = 57, Height = 69 },
};

root.Sprites["ClearListScrollbarTrack"] = {
    Sheet = "ClearList",
    Bounds = { X = 2909, Y = 26, Width = 12, Height = 771 },
};

root.Sprites["ClearListArrowLeft"] = {
    Sheet = "ClearList",
    Bounds = { X = 2, Y = 1088, Width = 45, Height = 69 },
};

root.Sprites["ClearListArrowRight"] = {
    Sheet = "ClearList",
    Bounds = { X = 50, Y = 1088, Width = 45, Height = 69 },
};

-- Movie menu

root.Sprites["MovieMenuBackground"] = {
    Sheet = "Movie",
    Bounds = { X = 0, Y = 0, Width = 1920, Height = 1080 }
};

root.Sprites["MovieMenuFirstOPTopPart"] = {
    Sheet = "Movie",
    Bounds = { X = 698, Y = 1370, Width = 345, Height = 143 }
};

root.Sprites["MovieMenuFirstOPBottomPart"] = {
    Sheet = "Movie",
    Bounds = { X = 1046, Y = 1370, Width = 345, Height = 143 }
};

root.Sprites["MovieMenuSecondOPTopPart"] = {
    Sheet = "Movie",
    Bounds = { X = 2, Y = 1370, Width = 345, Height = 143 }
};

root.Sprites["MovieMenuSecondOPBottomPart"] = {
    Sheet = "Movie",
    Bounds = { X = 350, Y = 1370, Width = 345, Height = 143 }
};

root.Sprites["MovieMenuSelectionHighlightTopLeft"] = {
    Sheet = "Movie",
    Bounds = { X = 1742, Y = 1082, Width = 33, Height = 33 }
};

root.Sprites["MovieMenuSelectionHighlightTopRight"] = {
    Sheet = "Movie",
    Bounds = { X = 1778, Y = 1082, Width = 33, Height = 33 }
};

root.Sprites["MovieMenuSelectionHighlightBottomLeft"] = {
    Sheet = "Movie",
    Bounds = { X = 1742, Y = 1118, Width = 33, Height = 33 }
};

root.Sprites["MovieMenuSelectionHighlightBottomRight"] = {
    Sheet = "Movie",
    Bounds = { X = 1778, Y = 1118, Width = 33, Height = 33 }
};

local firstX = 1922;
local firstY = 2;

for i = 1, 10 do
    root.Sprites["UnlockedMovieThumbnail" .. i] = {
        Sheet = "Movie",
        Bounds = {
            X = firstX,
            Y = firstY,
            Width = 345,
            Height = 285
        }
    };
    root.ExtraMenus.MovieMenu.UnlockedMovieThumbnailSprites[#root.ExtraMenus.MovieMenu.UnlockedMovieThumbnailSprites + 1] = "UnlockedMovieThumbnail" .. i;

    if i % 3 == 0 then
        firstX = 1922;
        firstY = firstY + 287;
    else
        firstX = firstX + 347;
    end
end

firstX = 2;
firstY = 1082;

for i = 1, 10 do
    if i == 6 then
        firstX = 2270;
        firstY = 866;
    elseif i == 8 then
        firstX = 1922;
        firstY = 1154;
    end

    root.Sprites["LockedMovieThumbnail" .. i] = {
        Sheet = "Movie",
        Bounds = {
            X = firstX,
            Y = firstY,
            Width = 345,
            Height = 285
        }
    };
    root.ExtraMenus.MovieMenu.LockedMovieThumbnailSprites[#root.ExtraMenus.MovieMenu.LockedMovieThumbnailSprites + 1] = "LockedMovieThumbnail" .. i;

    firstX = firstX + 347;
end

-- I don't fucking know, do you know?
-- I don't, fuck.
local temp = root.ExtraMenus.MovieMenu.UnlockedMovieThumbnailSprites[7];
root.ExtraMenus.MovieMenu.UnlockedMovieThumbnailSprites[7] = root.ExtraMenus.MovieMenu.UnlockedMovieThumbnailSprites[8];
root.ExtraMenus.MovieMenu.UnlockedMovieThumbnailSprites[8] = temp;

temp = root.ExtraMenus.MovieMenu.LockedMovieThumbnailSprites[7];
root.ExtraMenus.MovieMenu.LockedMovieThumbnailSprites[7] = root.ExtraMenus.MovieMenu.LockedMovieThumbnailSprites[8];
root.ExtraMenus.MovieMenu.LockedMovieThumbnailSprites[8] = temp;

-- Actors Voice menu

root.Sprites["ActorsVoiceBackground"] = {
    Sheet = "ActorsVoiceBackground",
    Bounds = { X = 0, Y = 0, Width = 1920, Height = 1080 }
};

firstX = 2;
firstY = 2;

for i = 1, 8 do
    root.Sprites["LockedHighlightedSprites" .. i] = {
        Sheet = "ActorsVoice",
        Bounds = {
            X = firstX,
            Y = firstY,
            Width = 1161,
            Height = 75
        }
    };
    root.ExtraMenus.ActorsVoiceMenu.LockedHighlightedSprites[#root.ExtraMenus.ActorsVoiceMenu.LockedHighlightedSprites + 1] = "LockedHighlightedSprites" .. i;

    root.Sprites["UnlockedHighlightedSprites" .. i] = {
        Sheet = "ActorsVoice",
        Bounds = {
            X = firstX + 1164,
            Y = firstY,
            Width = 1161,
            Height = 75
        }
    };
    root.ExtraMenus.ActorsVoiceMenu.UnlockedHighlightedSprites[#root.ExtraMenus.ActorsVoiceMenu.UnlockedHighlightedSprites + 1] = "UnlockedHighlightedSprites" .. i;

    root.Sprites["LockedSprites" .. i] = {
        Sheet = "ActorsVoice",
        Bounds = {
            X = firstX,
            Y = firstY + 672,
            Width = 1161,
            Height = 75
        }
    };
    root.ExtraMenus.ActorsVoiceMenu.LockedSprites[#root.ExtraMenus.ActorsVoiceMenu.LockedSprites + 1] = "LockedSprites" .. i;

    root.Sprites["UnlockedSprites" .. i] = {
        Sheet = "ActorsVoice",
        Bounds = {
            X = firstX + 1164,
            Y = firstY + 672,
            Width = 1161,
            Height = 75
        }
    };
    root.ExtraMenus.ActorsVoiceMenu.UnlockedSprites[#root.ExtraMenus.ActorsVoiceMenu.UnlockedSprites + 1] = "UnlockedSprites" .. i;

    firstY = firstY + 84;
end

-- Music menu

root.Sprites["MusicMenuBackground"] = {
    Sheet = "Music",
    Bounds = { X = 0, Y = 0, Width = 1920, Height = 1080 }
};

root.Sprites["MusicMenuItemsWindow"] = {
    Sheet = "Music",
    Bounds = { X = 1922, Y = 2, Width = 720, Height = 681 }
};

root.Sprites["MusicMenuPlaybackWindow"] = {
    Sheet = "Music",
    Bounds = { X = 2, Y = 1082, Width = 1431, Height = 171 }
};

firstX = 2;
firstY = 2;
local sheetIdx = 0;

for i = 1, 39 do
    root.Sprites["MusicMenuThumbnail" .. i] = {
        Sheet = "MusicThumbnails" .. sheetIdx,
        Bounds = {
            X = firstX,
            Y = firstY,
            Width = 600,
            Height = 600
        }
    };
    root.ExtraMenus.MusicMenu.Thumbnails[#root.ExtraMenus.MusicMenu.Thumbnails + 1] = "MusicMenuThumbnail" .. i;

    if i % 10 == 0 then
        sheetIdx = sheetIdx + 1;
        firstX = 2;
        firstY = 2;
    elseif (i % 5 == 0) then
        firstX = 2;
        firstY = firstY + 603;
    else
        firstX = firstX + 603;
    end
end

firstX = 1436;
firstY = 1080;

for i = 0, 3 do
    root.Sprites["MusicMenuPlaybackModeLabel" .. i] = {
        Sheet = "Music",
        Bounds = {
            X = firstX,
            Y = firstY,
            Width = 141,
            Height = 36
        }
    };
    root.ExtraMenus.MusicMenu.PlaybackModeLabels[#root.ExtraMenus.MusicMenu.PlaybackModeLabels + 1] = "MusicMenuPlaybackModeLabel" .. i;

    firstY = firstY + 39;
end

firstX = 1922;
firstY = 684;

for i = 1, 40 do
    if i ~= 20 then
        root.Sprites["MusicMenuItemName" .. i] = {
            Sheet = "Music",
            Bounds = {
                X = firstX,
                Y = firstY,
                Width = 537,
                Height = 33
            }
        };
        root.ExtraMenus.MusicMenu.ItemNames[#root.ExtraMenus.MusicMenu.ItemNames + 1] = "MusicMenuItemName" .. i;
    end

    if i % 20 == 0 then
        firstX = 2460;
        firstY = 684;
    else
        firstY = firstY + 36;
    end
end

root.Sprites["MusicMenuLockedItem"] = {
    Sheet = "Music",
    Bounds = { X = 1922, Y = 1368, Width = 537, Height = 33 }
};

root.Sprites["MusicMenuScrollbarThumb"] = {
    Sheet = "Music",
    Bounds = { X = 2, Y = 1256, Width = 51, Height = 69 }
};

root.Sprites["MusicMenuScrollbarTrack"] = {
    Sheet = "Music",
    Bounds = { X = 2670, Y = 0, Width = 14, Height = 641 }
};

firstX = 1580;
firstY = 1082;

for i = 0, 10 do
    root.Sprites["MusicMenuTimerChar" .. i] = {
        Sheet = "Music",
        Bounds = {
            X = firstX,
            Y = firstY,
            Width = 23,
            Height = 36
        }
    };
    root.ExtraMenus.MusicMenu.TimerChars[#root.ExtraMenus.MusicMenu.TimerChars + 1] = "MusicMenuTimerChar" .. i;

    firstX = firstX + 26;
end

-- Album menu

root.Sprites["AlbumMenuBackground"] = {
    Sheet = "Album",
    Bounds = { X = 0, Y = 0, Width = 1920, Height = 1080 }
};

local buttonX = 2;
local highlightedButtonX = 1922;
local buttonY = 1142;
local highlightedButtonY = 2;
local portraitX = 2;
local portraitY = 2;
local portraitWidths = {575, 620, 726, 533, 489};

for i = 1, 6 do
    if i == 4 then
        root.Sprites["AlbumMenuCharaButton" .. i .. "Locked"] = {
            Sheet = "Album",
            Bounds = {
                X = 1922,
                Y = 794,
                Width = 1065,
                Height = 129
            }
        };
        root.Sprites["AlbumMenuCharaButtonHighlighted" .. i .. "Locked"] = {
            Sheet = "Album",
            Bounds = {
                X = 1922,
                Y = 926,
                Width = 1065,
                Height = 129
            }
        };
        root.ExtraMenus.AlbumMenu.CharacterButtons[#root.ExtraMenus.AlbumMenu.CharacterButtons + 1] = "AlbumMenuCharaButton" .. i .. "Locked";
        root.ExtraMenus.AlbumMenu.HighlightedCharacterButtons[#root.ExtraMenus.AlbumMenu.HighlightedCharacterButtons + 1] = "AlbumMenuCharaButtonHighlighted" .. i .. "Locked";
    elseif i == 5 then
        root.Sprites["AlbumMenuCharaButton" .. i .. "Locked"] = {
            Sheet = "Album2",
            Bounds = {
                X = 1226,
                Y = 1220,
                Width = 1065,
                Height = 129
            }
        };
        root.Sprites["AlbumMenuCharaButtonHighlighted" .. i .. "Locked"] = {
            Sheet = "Album2",
            Bounds = {
                X = 1226,
                Y = 1088,
                Width = 1065,
                Height = 129
            }
        };
        root.ExtraMenus.AlbumMenu.CharacterButtons[#root.ExtraMenus.AlbumMenu.CharacterButtons + 1] = "AlbumMenuCharaButton" .. i .. "Locked";
        root.ExtraMenus.AlbumMenu.HighlightedCharacterButtons[#root.ExtraMenus.AlbumMenu.HighlightedCharacterButtons + 1] = "AlbumMenuCharaButtonHighlighted" .. i .. "Locked";
    end

    root.Sprites["AlbumMenuCharaButton" .. i] = {
        Sheet = "Album",
        Bounds = {
            X = buttonX,
            Y = buttonY,
            Width = 1065,
            Height = 129
        }
    };

    root.Sprites["AlbumMenuCharaButtonHighlighted" .. i] = {
        Sheet = "Album",
        Bounds = {
            X = highlightedButtonX,
            Y = highlightedButtonY,
            Width = 1065,
            Height = 129
        }
    };

    root.ExtraMenus.AlbumMenu.CharacterButtons[#root.ExtraMenus.AlbumMenu.CharacterButtons + 1] = "AlbumMenuCharaButton" .. i;
    root.ExtraMenus.AlbumMenu.HighlightedCharacterButtons[#root.ExtraMenus.AlbumMenu.HighlightedCharacterButtons + 1] = "AlbumMenuCharaButtonHighlighted" .. i;

    if i ~= 6 then
        root.Sprites["AlbumMenuCharaPortrait" .. i] = {
            Sheet = "Album2",
            Bounds = {
                X = portraitX,
                Y = portraitY,
                Width = portraitWidths[i],
                Height = 960
            }
        };
        root.ExtraMenus.AlbumMenu.CharacterPortraits[#root.ExtraMenus.AlbumMenu.CharacterPortraits + 1] = "AlbumMenuCharaPortrait" .. i;
        portraitX = portraitX + portraitWidths[i];
    end

    if i % 3 == 0 then
        buttonX = 1070;
        buttonY = 1142;
        highlightedButtonY = highlightedButtonY + 132;
    else
        buttonY = buttonY + 132;
        highlightedButtonY = highlightedButtonY + 132;
    end
end

temp = root.ExtraMenus.AlbumMenu.CharacterPortraits[4];
root.ExtraMenus.AlbumMenu.CharacterPortraits[4] = root.ExtraMenus.AlbumMenu.CharacterPortraits[5];
root.ExtraMenus.AlbumMenu.CharacterPortraits[5] = temp;

root.Sprites["AlbumMenuOthersPortraitTop"] = {
    Sheet = "Album2",
    Bounds = { X = 614, Y = 1088, Width = 609, Height = 447 }
};
root.Sprites["AlbumMenuOthersPortraitBottom"] = {
    Sheet = "Album2",
    Bounds = { X = 2, Y = 1088, Width = 609, Height = 447 }
};

local column = 0;
local row = 0;
local block = 0;
local thumbX = 2;
local thumbY = 2;
local thumbnailSheet = "AlbumThumbnails0";

for i = 0, 103 do
    root.Sprites["AlbumMenuThumbnail" .. i] = {
        Sheet = thumbnailSheet,
        Bounds = {
            X = thumbX,
            Y = thumbY,
            Width = 360,
            Height = 203
        }
    };

    root.ExtraMenus.AlbumMenu.Thumbnails[#root.ExtraMenus.AlbumMenu.Thumbnails + 1] = "AlbumMenuThumbnail" .. i;

    thumbX = thumbX + 363;
    column = column + 1;
    if column == 4 then
        thumbX = (block * 1452) + 2;
        thumbY = thumbY + 206;
        row = row + 1;
        column = 0;
        if row == 7 then
            row = 0;
            block = block + 1;
            if block == 2 then
                thumbnailSheet = "AlbumThumbnails1";
                block = 0;
                thumbX = 2;
                thumbY = 2;
            else
                thumbX = block * 1454;
                thumbY = 2;
            end
        end
    end
end

root.Sprites["AlbumMenuThumbnailBorder"] = {
    Sheet = "Album",
    Bounds = { X = 2138, Y = 1082, Width = 393, Height = 237 }
};
root.Sprites["AlbumMenuLockedThumbnail"] = {
    Sheet = "Album",
    Bounds = { X = 2547, Y = 1097, Width = 360, Height = 203 }
};

root.Sprites["AlbumMenuThumbnailHighlightTopLeft"] = {
    Sheet = "Album",
    Bounds = { X = 2138, Y = 1322, Width = 33, Height = 33 }
};
root.Sprites["AlbumMenuThumbnailHighlightTopRight"] = {
    Sheet = "Album",
    Bounds = { X = 2174, Y = 1322, Width = 33, Height = 33 }
};
root.Sprites["AlbumMenuThumbnailHighlightBottomLeft"] = {
    Sheet = "Album",
    Bounds = { X = 2138, Y = 1358, Width = 33, Height = 33 }
};
root.Sprites["AlbumMenuThumbnailHighlightBottomRight"] = {
    Sheet = "Album",
    Bounds = { X = 2174, Y = 1358, Width = 33, Height = 33 }
};

root.Sprites["AlbumMenuArrowUp"] = {
    Sheet = "Album",
    Bounds = { X = 2210, Y = 1322, Width = 51, Height = 33 }
};
root.Sprites["AlbumMenuArrowDown"] = {
    Sheet = "Album",
    Bounds = { X = 2210, Y = 1358, Width = 51, Height = 33 }
};
