#include "engine/slus/slus.h"

const uptr g_UIModeLocals[21] = {
    (uptr)GFX_FadeToBlack,       (uptr)GFX_FadeFromBlack,       (uptr)GFX_FadeToBlackFast,
    (uptr)GFX_FadeFromBlackFast, (uptr)GFX_FadeToBlackSlow,     (uptr)GFX_FadeFromBlackSlow,
    (uptr)GFX_FadeToBlackFront,  (uptr)GFX_FadeFromBlackFront,  (uptr)GFX_FadeToWhite,
    (uptr)GFX_FadeFromWhite,     (uptr)GFX_ZoomToBlackSlow,     (uptr)GFX_ZoomFromBlackSlow,
    (uptr)GFX_StartBlackFade,    (uptr)GFX_FadeToBlackSlower,   (uptr)GFX_FadeFromBlackSlower,
    (uptr)GFX_FadeToWhiteSlower, (uptr)GFX_FadeFromWhiteSlower, (uptr)GFX_ZoomToBlackSlower,
    (uptr)func_8014F2F0,         (uptr)GFX_FadeToBlackSlowest,  (uptr)GFX_SpinToBlack,
};
