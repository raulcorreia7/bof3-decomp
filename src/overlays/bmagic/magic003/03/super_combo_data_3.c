#include "magic003_03.h"

u8 g_BMagicSuperComboButtonCluts[4] = {0x20, 0x10, 0x60, 0x50};

Callback g_BMagicSuperComboModeHandlers[10] = {BMagic_SuperComboInit,       BMagic_SuperComboShowReady,    BMagic_SuperComboShowGo,      BMagic_SuperComboPickButton, BMagic_SuperComboReadButton,
                                               BMagic_SuperComboWaitResult, BMagic_SuperComboShowHitCount, BMagic_SuperComboStartAttack, BMagic_SuperComboEndAttack,  BMagic_SuperComboEnd};

Callback g_BMagicEffectModeHandlers[1] = {BMagic_SuperComboHitImageUpdate};

u8 D_801F0B04[12] = {0x00, 0x01, 0x01, 0x02, 0x03, 0x04, 0x05, 0x05, 0x02, 0x00, 0x00, 0x00};
