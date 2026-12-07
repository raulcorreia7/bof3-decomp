#ifndef OVERLAY_WORLD00_AREA024_14_H
#define OVERLAY_WORLD00_AREA024_14_H

/* The area024 world overlay's local declarations: its sprite, spin and scratch
 * work records, handler table and prototypes. Only this image includes the
 * file. */

#include "common/geometry.h"
#include "shared/AreaSprite.h"
#include "overlays/area/worlds/world00.h"
#include "area/effects.h"

#define WORLD00_AREA024_WORK_BASE      AREA_WORK_AS(volatile AreaSprite)
#define WORLD00_AREA024_SPIN_WORK_BASE (AREA_WORK_AS(u8) + 0x800)
#define WORLD00_AREA024_STATE_BASE     ((volatile s16*)(AREA_WORK_AS(u8) + 0x140))
#define WORLD00_AREA024_STATE_OFFSET   ((volatile s16*)(AREA_WORK_AS(u8) + 0x144))
#define WORLD00_AREA024_VERTEX_DEST    (AREA_WORK_AS(volatile u8) + 0x3C8)
#define WORLD00_AREA024_PTR_7AA8       (*(u8* volatile*)&g_PartyActors[0].script)
#define WORLD00_AREA024_PTR_7AAC       (*(u8* volatile*)&g_PartyActors[0].range_54.table)
#define WORLD00_AREA024_SCRATCH_PTR    SP_REF(volatile Actor*, 0x44u)

extern VECTOR   D_801F2C04;
extern Callback D_801F4214[];

/* Area_ExpandSpriteStep */
/* Area_ExpandSpriteStep */
/* Area_DriftSpriteStep */
/* Area_DriftSpriteStep */

#endif
