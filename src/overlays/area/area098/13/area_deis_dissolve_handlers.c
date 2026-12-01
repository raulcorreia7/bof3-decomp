#include "area098_13.h"

Callback g_AreaDeisDissolveHandlers[5] = {func_801F2C48, Area_DeisDissolveCopyImage, Area_DeisDissolveScatter, Area_DeisDissolveShuffle, Area_DeisDissolveTwinkle};
Callback g_AreaDeisRayHandlers[3]      = {Area_DeisRayStart, func_801F35B0, Area_DeisRayBlast};
Callback g_AreaDeisBurstHandlers[9]    = {Area_DeisBurstStart,  Area_DeisBurstGrow, Area_DeisGlowHold,     Area_DeisBurstRise, Area_UpdateSpawn,
                                          Area_DeisBurstLaunch, Area_DeisBurstFly,  Area_DeisBurstFlyWait, Area_DeisBurstFade};
Callback g_AreaDeisMoteHandlers[4]     = {Area_DeisMoteStart, Area_DeisMoteRise, Area_DeisMoteWall, Area_DeisMoteWallFade};
