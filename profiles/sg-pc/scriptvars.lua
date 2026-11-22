local sv = root.ScriptVars;

sv.SW_TITLECUR1 = 2139;
sv.SW_TITLECUR2 = 2140; --Actual guess
sv.SW_BG1POSX_OFS = 2400;
sv.SW_BG1POSY_OFS = 2401;
sv.SW_BG1SX_OFS = 2402;
sv.SW_BG1SY_OFS = 2403;
sv.SW_BG1SIZE_OFS = 2404;
sv.SW_BG1LX_OFS = 2405;
sv.SW_BG1LY_OFS = 2406;
sv.SW_BG1ROTZ_OFS = 2407;
sv.SW_BG1ALPHA_OFS = 2408;
sv.SW_MASK1COLOR = 4400;
sv.SW_MASK1ALPHA = 4401;
sv.SW_MASK1PRI = 4402;
sv.SW_MASK1POSX = 4403;
sv.SW_MASK1POSY = 4404;
sv.SW_MASK1SIZEX = 4405;
sv.SW_MASK1SIZEY = 4406;
sv.SW_MESMODE0 = 4363;

sv.SF_SYSTEMMENUCAPTURE=1378;

-- Movie flags of Game.exe PlayMovie (0x460d00): it sets flag 0x73b (1851) while a movie plays and stores the
-- cancel argument in 0x9bc (2492); the common table has 1823 / 2493. MACROSYS2 (world line change, label 375)
-- loops on 1851 until the movie ends, so with the common value it stopped every movie on its first frame.
sv.SF_MOVIEPLAY = 1851;
sv.SF_MOVIEFL = 2492;

-- The common table puts SW_MESWIN0TYPE at 4422, which is the second mask priority in STEINS;GATE (the scripts write 34 / 100
-- there). The scripts never set a window type, so read an unused block instead (draw window and text).
sv.SW_MESWIN0TYPE = 7970;
