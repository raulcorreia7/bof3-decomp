#include "bate_00.h"

/* func_801D0E04 */

/* D_801D86E0 */
GuestCallback g_MenuBateStepHandlers[MENU_BATE_STEP_COUNT] = {GUEST_CELL(Menu_BateStep0), GUEST_CELL(Menu_ResetPanels),
                                                              GUEST_CELL(Menu_UpdateBateStep2),
                                                              GUEST_CELL(Menu_RunBateStep3)};

s8 D_801D86F0[16] = {87, 104, 101, 108, 112, 0, 0, 0, 66, 101, 121, 100, 0, 0, 0, 0};

/* D_801D8700 */
GuestCallback g_MenuBateStep2SubStepHandlers[3] = {
    GUEST_CELL(Menu_UpdateBateStep2Sub0), GUEST_CELL(Menu_UpdateBateStep2Sub1), GUEST_CELL(Menu_RunBateStep2Sub2)};
/* D_801D870C */
GuestCallback g_MenuBateStep2Sub0StepHandlers[3] = {GUEST_CELL(Menu_StartFadeIn), GUEST_CELL(func_801D0EE4),
                                                    GUEST_CELL(func_801D0F70)};
/* D_801D8718 */
GuestCallback g_MenuBateStep2Sub1StepHandlers[2] = {GUEST_CELL(func_801D1044), GUEST_CELL(Menu_BateEquipChooseItem)};
