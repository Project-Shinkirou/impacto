

root.LayerCount = 100;
root.GameFeatures = GameFeature.Sc3VirtualMachine | GameFeature.Renderer2D | GameFeature.Input | GameFeature.Audio | GameFeature.Video;
root.DesignWidth = 1920;
root.DesignHeight = 1080;

root.WindowName = "STEINS;GATE";
root.WindowIconPath = "resources/cc/icondata/icon.png";
root.CursorArrowPath = "resources/cc/icondata/cursor_arrow.png";
root.CursorPointerPath = "resources/cc/icondata/cursor_pointer.png";
root.UseMoviePriority = true;
root.UseWaveEffects = true;

root.CharaIsMvl = false;
root.LayFileBigEndian = false;
root.LayFileTexXMultiplier = 1;
root.LayFileTexYMultiplier = 1;

root.ScreenCaptureCount = 2;

root.Vm = {
    StartScript = 2,
    StartScriptBuffer = 0,
    GameInstructionSet = InstructionSet.SGHD,
    UseReturnIds = true,

    ScrWorkChaStructSize = 40,
    ScrWorkChaOffsetStructSize = 10,
    ScrWorkBgStructSize = 40,
    ScrWorkBgOffsetStructSize = 10,
    ScrWorkCaptureStructSize = 20,
    ScrWorkCaptureOffsetStructSize = 10,
    ScrWorkCaptureEffectInfoStructSize = 3,
    ScrWorkBgEffStructSize = 30,
    -- three screen fills at GlobalVars[4400 / 4410 / 4420] (color, alpha, layer, x, y, w, h, second layer),
    -- drawn by 0x428d50; the world line change puts its colour wash on the third one
    ScrWorkMaskCount = 3,
    ScrWorkMaskStructSize = 10,
    ScrWorkMaskPri2Offset = 5,
    ScrWorkBgEffOffsetStructSize = 20,

    MaxLinkedBgBuffers = 2
};

root.PlatformId = 131072;

include(root.BasePaths.RootProfilesDir .. '/common/scriptinput.lua');
-- The phone opens with PADcustom[22], which the original sets to L2 | R2 (Z / C on the keyboard, 0x44ce30).
root.Input.PADcustomA[23] = root.PADinput.PAD1L2 | root.PADinput.PAD1R2;
root.Input.PADcustomB[23] = root.PADinput.PAD1L2 | root.PADinput.PAD1R2;
include(root.BasePaths.RootProfilesDir .. '/common/scriptvars.lua');
include(root.BasePaths.RootProfilesDir .. '/sg-pc/scriptvars.lua');
include(root.BasePaths.RootProfilesDir .. '/sg-pc/savedata.lua');
include(root.BasePaths.RootProfilesDir .. '/sg-pc/tipssystem.lua');
include(root.BasePaths.RootProfilesDir .. '/sg-pc/vfs.lua');
include(root.BasePaths.RootProfilesDir .. '/sg-pc/sprites.lua');
include(root.BasePaths.RootProfilesDir .. '/common/animation.lua');
include(root.BasePaths.RootProfilesDir .. '/common/overlay.lua');
include(root.BasePaths.RootProfilesDir .. '/sg-pc/charset.lua');
include(root.BasePaths.RootProfilesDir .. '/sg-pc/font-widths.lua');
include(root.BasePaths.RootProfilesDir .. '/sg-pc/font.lua');
include(root.BasePaths.RootProfilesDir .. '/sg-pc/dialogue.lua');
include(root.BasePaths.RootProfilesDir .. '/sg-pc/waveeffects.lua');
include(root.BasePaths.RootProfilesDir .. '/sg-pc/hud/saveicon.lua');
include(root.BasePaths.RootProfilesDir .. '/sg-pc/hud/loadingdisplay.lua');
include(root.BasePaths.RootProfilesDir .. '/sg-pc/hud/datedisplay.lua');
include(root.BasePaths.RootProfilesDir .. '/sg-pc/hud/titlemenu.lua');
include(root.BasePaths.RootProfilesDir .. '/sg-pc/hud/systemmenu.lua');
include(root.BasePaths.RootProfilesDir .. '/sg-pc/hud/savemenu.lua');
include(root.BasePaths.RootProfilesDir .. '/sg-pc/hud/optionsmenu.lua');
include(root.BasePaths.RootProfilesDir .. '/sg-pc/hud/helpmenu.lua');
include(root.BasePaths.RootProfilesDir .. '/sg-pc/hud/backlogmenu.lua');
include(root.BasePaths.RootProfilesDir .. '/sg-pc/hud/sysmesboxdisplay.lua');
include(root.BasePaths.RootProfilesDir .. '/sg-pc/hud/selectiondisplay.lua');
include(root.BasePaths.RootProfilesDir .. '/sg-pc/hud/tipsmenu.lua');
include(root.BasePaths.RootProfilesDir .. '/sg-pc/hud/tipsnotification.lua');
include(root.BasePaths.RootProfilesDir .. '/sg-pc/gamespecific.lua');
