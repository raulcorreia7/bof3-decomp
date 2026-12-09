#ifndef OVERLAY_WORLD01_AREA049_13_H
#define OVERLAY_WORLD01_AREA049_13_H

/* The world01/area049/13 overlay's local declarations. Only this image
 * includes the file. */

#include "overlays/area/worlds/world01.h"
#include "overlays/scenario/scenario.h"
#include "shared/AreaSprite.h"

/* The work-window byte offset and row stride this overlay scans. */
#define SCRATCH_ROW_OFFSET 0x00
#define SCRATCH_ROW_STRIDE 0x28

extern u32           D_80117000;
extern GuestCallback D_8011818C[];
extern GuestCallback D_80118194[];
extern GuestCallback D_8011819C[];
/* D_801181B4 */
extern GuestCallback g_AreaStep2StepHandlers[];

/* The fixed x/y pair and the flag bit a scene spawns its helper actors with,
 * both indexed by the task's cell column. */
extern Offset2 D_801181C0[];
extern u8      D_801181D0[];

/* The visible cell window per column: first row, first column, last row, last column. */
extern u8          D_801181D4[][4];
extern AreaSprite* D_801181DC;
FAKE_ALIAS_DECL(u8 D_80144ED0[]);
/* D_1F800034 viewed unsigned via SPAD_SCREEN_U16 in sys/scratchpad.h. */

void Area_SparkUpdateMode(void);
void Area_AdvanceActorStepOp(void);

#endif
