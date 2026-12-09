#ifndef OVERLAY_BMAGIC_MAGIC092_03_H
#define OVERLAY_BMAGIC_MAGIC092_03_H

/* The bmagic/magic092/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* func_801EF7FC */
void BMagic_FireblastSlotUpdate(void);

/* D_801F07C0 */
extern GuestCallback g_BMagicFireblastTargetStepHandlers[];

/* The effects of the record table: header.mode picks the handler of s_BMagicFireblastSlotModeHandlers. */
typedef enum BMagicFireblastSlotMode {
    BMAGIC_FIREBLAST_SLOT_FLAME = 0,
    BMAGIC_FIREBLAST_SLOT_GLOW  = 1
} BMagicFireblastSlotMode;

/* D_801F07D8 */
/* The effect slot table BMagic_AllocEffect scans, and its row count. */
/* D_801F07F8 */
extern BattleEffect g_BMagicFireblastEffects[];
#define BMAGIC_EFFECT_SLOTS g_BMagicFireblastEffects
#define BMAGIC_EFFECT_COUNT BATTLE_EFFECT_COUNT
/* func_801EF580 */
void BMagic_FireblastDrawShadow(void);

/* The pixels BMagic_FireblastGlowUpdate moves a glow each frame: toward the side param.timer picks, and up. */
#define BMAGIC_FIREBLAST_GLOW_DRIFT_X 16
#define BMAGIC_FIREBLAST_GLOW_RISE_Y  12

/* The frames between the starts of the target effects of two battlers. */
#define BMAGIC_FIREBLAST_TARGET_DELAY 16

void BMagic_FireblastTargetEnd(void);
void BMagic_FireblastTargetHit(void);
void BMagic_FireblastTargetSpawn(void);
void Effect_StepOnOwnTickFlag(void);
void Effect_CountDownByTwoEndAtOne(void);
void Effect_FlameColumnRise(void);
void Effect_StartAtTarget(void);
void Effect_AppearAtTarget(void);
void Effect_StepOnTickFlag(void);
void Effect_TickCounter(void);

void BMagic_FireblastTargetUpdate(void);

#endif
