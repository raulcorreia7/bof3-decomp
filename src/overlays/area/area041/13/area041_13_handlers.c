#include "area041_13.h"

Callback D_801F42DC[4]         = {Area_SlideStart, Area_SlideWait, Area_SlideDown, Area_SlideDraw};
/* D_801F42EC */
Callback g_AreaStepHandlers[7] = {Area_ToppleStart, Area_ToppleWait,  Area_ToppleShake,     Area_ToppleWaitPush,
                                  Area_ToppleFall,  Area_ToppleCrash, Area_ToppleDrawFallen};
