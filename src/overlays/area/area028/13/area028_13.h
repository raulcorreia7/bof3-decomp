#ifndef OVERLAY_WORLD00_AREA028_13_H
#define OVERLAY_WORLD00_AREA028_13_H

/* The area028 world overlay's local declarations: the 32-entry position ring,
 * the scratch position view and the work state handler table. Only this image
 * includes the file. */

#include "overlays/area/worlds/world00.h"

#define WORLD_POSITION_RING_ENTRY_COUNT 32u

extern DVECTOR D_800E4A00;

void          func_801F2C80(void);
/* func_801F2F5C */
void          Area_ClearRingSlots(void);
/* func_801F2FB0 */
void          Area_InitRingSlot(void* slot);
/* func_801F3004 */
AreaSlotWork* Area_FindFreeRingSlot(void);
void          func_801F318C(s16 radius);
/* func_801F3414 */
void          Area_DoNothing(void);
void          func_801F3424(void);
/* func_801F2D1C */
void          Area_ClearActor(void);

#endif
