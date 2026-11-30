#ifndef OVERLAY_WORLD00_AREA015_13_H
#define OVERLAY_WORLD00_AREA015_13_H

/* The world00/area015/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world00.h"

extern u8             D_80146871;
extern EncounterZone* g_EncounterZones[]; /* the exe declares the lists const; these writers patch a rate */
/* Step tables the step bytes select. */
extern void (*g_AreaSubStepRoutines[])(void);

extern u8 D_801F40F8[];
extern u8 D_801F40F9[];

extern void (*D_801F40FC[])(void);

#endif
