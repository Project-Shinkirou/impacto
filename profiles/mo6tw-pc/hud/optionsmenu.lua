-- TODO(tyn): PC layout differs, coordinates approximate
-- Generated from profiles/mo6tw/hud/optionsmenu.lua by tools/impacto/mo6tw-pc/gen_hud.py in yuukana1/Tyranor-Next-Impacto: coordinates x1.5.
-- The PC sheets for these menus were repacked, so sprite bounds are not exact.
root.OptionsMenu = {
    Type = OptionsMenuType.MO6TW,
    DrawType = DrawComponentType.SystemMenu,
    BackgroundSprite = "OptionsBackground",
    SliderTrackSprite = "OptionsSliderTrack",
    SliderFillSprite = "OptionsSliderFill",
    SliderThumbSprite = "OptionsSliderThumb",
    VoiceToggleEnabledSprites = {},
    VoiceToggleDisabledSprites = {},
    VoiceToggleHighlightSprite = "OptionsVoiceToggleHighlight",
    SectionHeaderSprites = {},
    CheckboxBoxSprite = "OptionsCheckboxBox",
    CheckboxTickSprite = "OptionsCheckboxTick",
    CheckboxLabelSprites = {},
    VoiceToggleStart = { X = 120, Y = 698 },
    VoiceTogglePadding = { X = 144, Y = 84 },
    VoiceTogglePerLine = 5,
    FirstPageSliderPos = { X = 141, Y = 132 },
    FirstPageSliderMargin = 144,
    SliderThumbOffset = { X = 9, Y = 21 },
    CheckboxLabelOffset = { X = 36, Y = 5 },
    CheckboxFirstPos = { X = 135, Y = 98 },
    CheckboxFirstSectionPaddingX = 132,
    CheckboxMargin = { X = 48, Y = 120 },
    CheckboxSecondPos = { X = 135, Y = 578 },
    CheckboxSecondSectionFirstPaddingX = 200,
    AutoSaveTriggerXPos = { 183, 384, 585, 896 },
    ScreenSizeSliderPos = { X = 237, Y = 827 },
    TipsPos = { X = 279, Y = 938 },
    FirstPageSectionHeaderPos = { X = 119, Y = 71 },
    SecondPageSectionHeaderPos = { X = 119, Y = 47 },
    FadeInDuration = 0.2,
    FadeOutDuration = 0.2,

};

root.Sprites["OptionsBackground"] = {
    Sheet = "Options",
    Bounds = { X = 0, Y = 0, Width = 1920, Height = 1080 }
};

root.Sprites["OptionsSliderTrack"] = {
    Sheet = "Options",
    Bounds = { X = 2, Y = 1382, Width = 720, Height = 12 }
};

root.Sprites["OptionsSliderFill"] = {
    Sheet = "Options",
    Bounds = { X = 2, Y = 1397, Width = 720, Height = 12 }
};

root.Sprites["OptionsSliderThumb"] = {
    Sheet = "Options",
    Bounds = { X = 1445, Y = 1211, Width = 63, Height = 63 }
};

local enabledFirstX = 729;
local enabledFirstY = 1130;
local disabledFirstX = 6;
local disabledFirstY = 1130;

for i = 1, 14 do
    root.Sprites["OptionsVoiceToggleDisabled" .. i] = {
        Sheet = "Options",
        Bounds = {
            X = disabledFirstX,
            Y = disabledFirstY,
            Width = 132,
            Height = 72
        }
    };
    root.OptionsMenu.VoiceToggleDisabledSprites[#root.OptionsMenu.VoiceToggleDisabledSprites + 1] = "OptionsVoiceToggleDisabled" .. i;

    root.Sprites["OptionsVoiceToggleEnabled" .. i] = {
        Sheet = "Options",
        Bounds = {
            X = enabledFirstX,
            Y = enabledFirstY,
            Width = 132,
            Height = 72
        }
    };
    root.OptionsMenu.VoiceToggleEnabledSprites[#root.OptionsMenu.VoiceToggleEnabledSprites + 1] = "OptionsVoiceToggleEnabled" .. i;

    if i % 5 == 0 then
        enabledFirstX = 729;
        disabledFirstX = 6;
        enabledFirstY = enabledFirstY + 84;
        disabledFirstY = disabledFirstY + 84;
    else
        disabledFirstX = disabledFirstX + 144;
        enabledFirstX = enabledFirstX + 144;
    end
end

root.Sprites["OptionsVoiceToggleHighlight"] = {
    Sheet = "Options",
    Bounds = { X = 1452, Y = 1130, Width = 132, Height = 72 }
};

local firstX = 1952;
local firstY = 2;
local highlightedFirstY = 665;

for i = 1, 13 do
    root.Sprites["OptionsSectionHeader" .. i] = {
        Sheet = "Options",
        Bounds = {
            X = firstX,
            Y = firstY,
            Width = 600,
            Height = 48
        }
    };
    root.OptionsMenu.SectionHeaderSprites[#root.OptionsMenu.SectionHeaderSprites + 1] = "OptionsSectionHeader" .. i;

    root.Sprites["OptionsSectionHeaderHighlighted" .. i] = {
        Sheet = "Options",
        Bounds = {
            X = firstX,
            Y = highlightedFirstY,
            Width = 600,
            Height = 48
        }
    };
    root.OptionsMenu.SectionHeaderSprites[#root.OptionsMenu.SectionHeaderSprites + 1] = "OptionsSectionHeaderHighlighted" .. i;

    firstY = firstY + 51;
    highlightedFirstY = highlightedFirstY + 51;
end

root.Sprites["OptionsCheckboxBox"] = {
    Sheet = "Options",
    Bounds = { X = 1448, Y = 1283, Width = 45, Height = 45 }
};

root.Sprites["OptionsCheckboxTick"] = {
    Sheet = "Options",
    Bounds = { X = 1493, Y = 1283, Width = 45, Height = 45 }
};

firstX = 2603;
firstY = 2;

for i = 1, 14 do
    root.Sprites["OptionsCheckboxLabel" .. i] = {
        Sheet = "Options",
        Bounds = {
            X = firstX,
            Y = firstY,
            Width = 300,
            Height = 48
        }
    };
    root.OptionsMenu.CheckboxLabelSprites[#root.OptionsMenu.CheckboxLabelSprites + 1] = "OptionsCheckboxLabel" .. i;

    firstY = firstY + 48;
end