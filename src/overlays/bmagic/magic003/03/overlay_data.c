#include "magic003_03.h"

/* D_801F0B00 */
GuestCallback g_BMagicEffectModeHandlers[1] ALIGNED(4) = {GUEST_CELL(BMagic_SuperComboHitImageUpdate)};
u8            D_801F0B04[12] ALIGNED(4) = {0x00, 0x01, 0x01, 0x02, 0x03, 0x04, 0x05, 0x05, 0x02, 0x00, 0x00, 0x00};
/* D_801F0B10 */
RectU16       g_BMagicSuperComboBoxes[5] ALIGNED(4) = {
    {78, 0, 156, 12},
    {30, 0, 60,  12},
    {24, 0, 48,  12},
    {24, 0, 48,  12},
    {0,  0, 12,  12}
};
/* D_801F0B38 */
BattleEffect g_BMagicSuperComboEffects[32] ALIGNED(4) = {{0}};
