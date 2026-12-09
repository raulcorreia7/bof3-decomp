#include "magic064_03.h"

/* D_801F1394 */
GuestCallback g_BMagicEffectModeHandlers[4] = {
    GUEST_CELL(Effect_ClearTimerNextStep), GUEST_CELL(BMagic_WeretigerDimDown),
    GUEST_CELL(BMagic_WeretigerDimWaitOwner), GUEST_CELL(BMagic_WeretigerDimUp)};

/* D_801F13A4 */
Vec2U16 g_BMagicWeretigerSpriteUVs[4] = {
    {0x0000, 0x0000},
    {0x0000, 0x0050},
    {0x0058, 0x0000},
    {0x0058, 0x0050}
};

/* D_801F13B4 */
Magic064Ring g_BMagicWeretigerRings[192] = {0};

/* D_801F28B4 */
Magic064Ring* g_BMagicWeretigerActiveRing = 0;
