#include "magic003_03.h"

/* D_801F0AD8 */
GuestCallback g_BMagicSuperComboModeHandlers[10] = {
    GUEST_CELL(BMagic_SuperComboInit),         GUEST_CELL(BMagic_SuperComboShowReady),
    GUEST_CELL(BMagic_SuperComboShowGo),       GUEST_CELL(BMagic_SuperComboPickButton),
    GUEST_CELL(BMagic_SuperComboReadButton),   GUEST_CELL(BMagic_SuperComboWaitResult),
    GUEST_CELL(BMagic_SuperComboShowHitCount), GUEST_CELL(BMagic_SuperComboStartAttack),
    GUEST_CELL(BMagic_SuperComboEndAttack),    GUEST_CELL(BMagic_SuperComboEnd)};
