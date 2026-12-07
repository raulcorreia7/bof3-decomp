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
#define WORLD00_AREA024_SPIN_WORK_BASE MEM_PTR(u8, 0x800E5000u)
#define WORLD00_AREA024_STATE_BASE     MEM_PTR(volatile s16, 0x800E4940u)
#define WORLD00_AREA024_STATE_OFFSET   MEM_PTR(volatile s16, 0x800E4944u)
#define WORLD00_AREA024_VERTEX_DEST    MEM_PTR(volatile u8, 0x800E4BC8u)
#define WORLD00_AREA024_PTR_7AA8       MEM(volatile u8*, 0x80147AA8u)
#define WORLD00_AREA024_PTR_7AAC       MEM(volatile u8*, 0x80147AACu)
#define WORLD00_AREA024_SCRATCH_PTR    SP_REF(volatile Actor*, 0x44u)

/* D_801F2C04 */
extern VECTOR   g_AreaDebrisOrigin;
/* D_801F4214 */
extern Callback g_AreaShardStepHandlers[];

/* Area_ExpandSpriteStep */
/* Area_ExpandSpriteStep */
/* Area_DriftSpriteStep */
/* Area_DriftSpriteStep */

#endif
