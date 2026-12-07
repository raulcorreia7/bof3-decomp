#ifndef OVERLAY_AREA_ENCOUNTER_H
#define OVERLAY_AREA_ENCOUNTER_H

#include "types.h"

#endif

/* Declarations of the executable and game/00 sources: an overlay that calls these without a prototype compiles the call differently, so they are visible only after ENGINE_LOCAL_DECLS. */
#if defined(ENGINE_LOCAL_DECLS) && !defined(OVERLAY_AREA_ENCOUNTER_H_LOCAL)
#define OVERLAY_AREA_ENCOUNTER_H_LOCAL

/* func_801A0490 */
u8*  Area_EncounterFindZoneOf(s32 map_x, s32 map_y, s32 table_index);
void Area_EncounterRollThreshold(u32 keep_armed);
s32  Area_EncounterCanStart(void);
s32  Area_EncounterBuild(u8 work_mode, s32 work_index);

#endif
