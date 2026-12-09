#include "engine/slus/slus.h"

const UIModeLocalHandlers g_UIModeLocals = {
    {
     GUEST_FN(GFX_FadeToBlack),       GUEST_FN(GFX_FadeFromBlack),       GUEST_FN(GFX_FadeToBlackFast),
     GUEST_FN(GFX_FadeFromBlackFast), GUEST_FN(GFX_FadeToBlackSlow),     GUEST_FN(GFX_FadeFromBlackSlow),
     GUEST_FN(GFX_FadeToBlackFront),  GUEST_FN(GFX_FadeFromBlackFront),  GUEST_FN(GFX_FadeToWhite),
     GUEST_FN(GFX_FadeFromWhite),     GUEST_FN(GFX_ZoomToBlackSlow),     GUEST_FN(GFX_ZoomFromBlackSlow),
     GUEST_FN(GFX_StartBlackFade),    GUEST_FN(GFX_FadeToBlackSlower),   GUEST_FN(GFX_FadeFromBlackSlower),
     GUEST_FN(GFX_FadeToWhiteSlower), GUEST_FN(GFX_FadeFromWhiteSlower), GUEST_FN(GFX_ZoomToBlackSlower),
     GUEST_FN(func_8014F2F0),         GUEST_FN(GFX_FadeToBlackSlowest),  GUEST_FN(GFX_SpinToBlack),
     }
};
