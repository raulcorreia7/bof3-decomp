#ifndef OVERLAY_WORLD03_AREA149_13_H
#define OVERLAY_WORLD03_AREA149_13_H

/* The world03/area149/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world03.h"

/* The scratchpad work pointer; the dispatch entry bytes select a handler. */

/* The camera words and the slot flags the reset path sets. */
/* The integer half of the focus x, stepped by the scene trigger. */
FAKE_ALIAS_DECL(u16 D_80147A8E);
/* The event countdown D_801448EE, stepped and tested unsigned. */
/* Area 149 local declarations. */
/* The state handler tables the dispatchers index. */
/* D_801F37D0 */
extern GuestCallback g_AreaModeHandlers[];
/* D_801F4580 */
extern GuestCallback g_AreaSubStepHandlers[];

/* The intro-controller state byte the request steps advance. */

/* The overlay's companion step the wrapper enters. */

void Area_LiftCameraStart(void);
void Area_DrawScreenTintOp(void);
void Area_LiftCameraPull(void);
void func_801F2DAC(void);
void Area_ActorPlaceAtFocus(void);
void Area_RunSubStep(void);
void Area_LiftRideInit(void);

#endif
