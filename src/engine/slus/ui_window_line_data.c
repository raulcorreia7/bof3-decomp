#include "engine/slus/slus.h"

const UIModeLocalHandlers g_UIModeLocals = {
    {
     GUEST_CELL(GFX_FadeToBlack),       GUEST_CELL(GFX_FadeFromBlack),       GUEST_CELL(GFX_FadeToBlackFast),
     GUEST_CELL(GFX_FadeFromBlackFast), GUEST_CELL(GFX_FadeToBlackSlow),     GUEST_CELL(GFX_FadeFromBlackSlow),
     GUEST_CELL(GFX_FadeToBlackFront),  GUEST_CELL(GFX_FadeFromBlackFront),  GUEST_CELL(GFX_FadeToWhite),
     GUEST_CELL(GFX_FadeFromWhite),     GUEST_CELL(GFX_ZoomToBlackSlow),     GUEST_CELL(GFX_ZoomFromBlackSlow),
     GUEST_CELL(GFX_StartBlackFade),    GUEST_CELL(GFX_FadeToBlackSlower),   GUEST_CELL(GFX_FadeFromBlackSlower),
     GUEST_CELL(GFX_FadeToWhiteSlower), GUEST_CELL(GFX_FadeFromWhiteSlower), GUEST_CELL(GFX_ZoomToBlackSlower),
     GUEST_CELL(func_8014F2F0),         GUEST_CELL(GFX_FadeToBlackSlowest),  GUEST_CELL(GFX_SpinToBlack),
     }
};
