#ifndef OVERLAY_WORLD00_AREA015_13_H
#define OVERLAY_WORLD00_AREA015_13_H

/* The world00/area015/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world00.h"

FAKE_ALIAS_DECL(u8 D_80146871);
extern EncounterZone* g_EncounterZones[]; /* the exe declares the lists const; these writers patch a rate */
/* Step tables the step bytes select. */
/* D_801F40F0 */
extern GuestCallback  g_AreaSubStepHandlers[];

/* D_801F40F8 */
extern u8 g_AreaGuardLookAnims[];
/* D_801F40F9 */
extern u8 g_AreaGuardLookMirrors[];

/* D_801F40FC */
extern GuestCallback g_AreaPatrolStepHandlers[];

#endif
