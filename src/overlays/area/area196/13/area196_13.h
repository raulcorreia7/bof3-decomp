#ifndef OVERLAY_WORLD04_AREA196_13_H
#define OVERLAY_WORLD04_AREA196_13_H

/* The world04/area196/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world04.h"

/* The scratchpad work row the step paths read. */
/* The scroll counter the step paths test. */

/* The step handler bank. */
extern u8                  D_801F412C[];
/* The cone's ring radii, ring heights and the per-copy depth rows. */
extern u8                  D_801F4150[];
extern u8                  D_801F415C[];
extern u8                  D_801F4168[];
/* D_801F42F4 */
extern PartyMemberMessages g_PartyMemberMessages[2];

/* The image's step passes. */

void Area_RingClose(void);
void Area_RingFade(void);
void Area_RingHold(void);
void Area_RingRise(void);
void func_801F2CA4(void);

void func_801F3030();
#endif
