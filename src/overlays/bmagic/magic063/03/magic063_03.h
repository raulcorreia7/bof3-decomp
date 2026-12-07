#ifndef OVERLAY_BMAGIC_MAGIC063_03_H
#define OVERLAY_BMAGIC_MAGIC063_03_H

/* The bmagic/magic063/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

typedef struct BMagicSuddenDeathStepHandlers {
    Callback steps[5];
} BMagicSuddenDeathStepHandlers;

ASSERT_SIZE(BMagicSuddenDeathStepHandlers, 0x14);

extern BMagicSuddenDeathStepHandlers D_801EEC04;
extern Callback                      D_801F040C[];

/* D_801F0440 */
extern u8 D_801F0454[];
extern u8 D_801F0470[];

/* The task that claimed the claim-table row at `offset`. */
static inline PartyMember* BMagic_ClaimTask(u32 offset) {
    return *(PartyMember**)((u8*)D_801F0470 + offset);
}

/* The four sparkle wedges of BMagic_SuddenDeathMoteDraw: the radius and angle of their two outer corners. */
extern s16 D_801F041C[];
extern s16 D_801F0424[];
extern s16 D_801F042C[];
extern s16 D_801F0434[];
/* The phase each wedge adds to the effect tick. */
extern u8  D_801F043C[];
/* func_801EF994 */
void       Effect_SetOrbitModelMatrix(void);
/* func_801EFA5C */
void       BMagic_SuddenDeathMoteDraw(void);
u32        BMagic_SuddenDeathMoteAlloc(void);
void       func_801F03B0(void);

#endif
