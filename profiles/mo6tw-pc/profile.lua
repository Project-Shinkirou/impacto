-- Shared profile of the Windows/Steam release of Memories Off 6 T-Wave.
-- Included by the per-language game.lua files, which must set root.Mo6Pc first:
--   Lang (ja|zhs|zht), Dir (profile id == game directory name), Mes (mes00|mes01|mes02),
--   LoadExtraSheets (optional, see sprites.lua).
root.LayerCount = 100;
root.GameFeatures = GameFeature.Sc3VirtualMachine | GameFeature.Renderer2D | GameFeature.Input | GameFeature.Audio | GameFeature.Video | GameFeature.DebugMenu;
root.DesignWidth = 1920;
root.DesignHeight = 1080;

root.WindowName = "Memories Off 6 ~T-Wave~";

root.CharaIsMvl = true;
root.UseMoviePriority = true;
root.VoiceTableLittleEndian = true;

root.ScreenCaptureCount = 2;

root.Vm = {
    StartScript = 0,
    StartScriptBuffer = 0,
    GameInstructionSet = InstructionSet.MO6TWPC,
    UseReturnIds = true,
    UseMsbStrings = true,
    UseSeparateMsbArchive = true,

    ScrWorkChaStructSize = 40,
    ScrWorkChaOffsetStructSize = 10,
    ScrWorkBgStructSize = 40,
    ScrWorkBgOffsetStructSize = 10,
    ScrWorkCaptureStructSize = 20,
    ScrWorkCaptureOffsetStructSize = 10,
    ScrWorkCaptureEffectInfoStructSize = 3,

    MaxLinkedBgBuffers = 2
};

local profileDir = root.BasePaths.RootProfilesDir .. '/mo6tw-pc/';

include(root.BasePaths.RootProfilesDir .. '/common/scriptinput.lua');
include(root.BasePaths.RootProfilesDir .. '/common/scriptvars.lua');
include(profileDir .. 'scriptvars.lua');
include(profileDir .. 'savedata.lua');
include(profileDir .. 'tipssystem.lua');
include(profileDir .. 'vfs.lua');
include(profileDir .. 'sprites.lua');
include(root.BasePaths.RootProfilesDir .. '/common/animation.lua');
include(root.BasePaths.RootProfilesDir .. '/common/overlay.lua');
include(profileDir .. 'charset.lua');
include(profileDir .. 'font-widths.lua');
include(profileDir .. 'font.lua');
include(profileDir .. 'dialogue.lua');
include(profileDir .. 'hud/saveicon.lua');
include(profileDir .. 'hud/loadingdisplay.lua');
include(profileDir .. 'hud/datedisplay.lua');
include(profileDir .. 'hud/titlemenu.lua');
include(profileDir .. 'hud/systemmenu.lua');
include(profileDir .. 'hud/savemenu.lua');
include(profileDir .. 'hud/sysmesboxdisplay.lua');
include(profileDir .. 'hud/selectiondisplay.lua');
include(profileDir .. 'hud/backlogmenu.lua');
include(profileDir .. 'hud/optionsmenu.lua');
include(profileDir .. 'hud/tipsmenu.lua');
include(profileDir .. 'hud/extramenus.lua');
include(profileDir .. 'hud/tipsnotification.lua');
