#include "engine/slus/slus.h"

#include "slus.h"

const u32 g_UIModeLocals[21] = {
    (u32)GFX_FadeToBlack,      (u32)GFX_FadeFromBlack,      (u32)GFX_FadeToBlackFast,     (u32)GFX_FadeFromBlackFast, (u32)GFX_FadeToBlackSlow,     (u32)GFX_FadeFromBlackSlow,
    (u32)GFX_FadeToBlackFront, (u32)GFX_FadeFromBlackFront, (u32)GFX_FadeToWhite,         (u32)GFX_FadeFromWhite,     (u32)GFX_ZoomToBlackSlow,     (u32)GFX_ZoomFromBlackSlow,
    (u32)GFX_StartBlackFade,   (u32)GFX_FadeToBlackSlower,  (u32)GFX_FadeFromBlackSlower, (u32)GFX_FadeToWhiteSlower, (u32)GFX_FadeFromWhiteSlower, (u32)GFX_ZoomToBlackSlower,
    (u32)func_8014F2F0,        (u32)GFX_FadeToBlackSlowest, (u32)GFX_SpinToBlack,
};
