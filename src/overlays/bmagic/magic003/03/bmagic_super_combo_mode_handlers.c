#include "magic003_03.h"

/* D_801F0AD8 */
Callback g_BMagicSuperComboModeHandlers[10] = {BMagic_SuperComboInit,         BMagic_SuperComboShowReady,
                                               BMagic_SuperComboShowGo,       BMagic_SuperComboPickButton,
                                               BMagic_SuperComboReadButton,   BMagic_SuperComboWaitResult,
                                               BMagic_SuperComboShowHitCount, BMagic_SuperComboStartAttack,
                                               BMagic_SuperComboEndAttack,    BMagic_SuperComboEnd};
