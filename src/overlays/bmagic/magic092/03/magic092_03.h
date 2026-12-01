#ifndef OVERLAY_BMAGIC_MAGIC092_03_H
#define OVERLAY_BMAGIC_MAGIC092_03_H

/* The bmagic/magic092/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

void BMagic_FireblastSlotUpdate(void);

extern Callback g_BMagicFireblastTargetStepHandlers[];

extern Callback g_BMagicFireblastSlotModeHandlers[];

/* The effects of the record table: header.mode picks the handler of g_BMagicFireblastSlotModeHandlers. */
typedef enum BMagicFireblastSlotMode {
    BMAGIC_FIREBLAST_SLOT_FLAME = 0,
    BMAGIC_FIREBLAST_SLOT_GLOW  = 1
} BMagicFireblastSlotMode;

extern Callback     g_BMagicFireblastFlameStepHandlers[];
/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BattleEffect g_BMagicFireblastEffects[];
#define BMAGIC_EFFECT_SLOTS g_BMagicFireblastEffects
#define BMAGIC_EFFECT_COUNT BATTLE_EFFECT_COUNT
void            BMagic_FireblastDrawShadow(void);
extern Callback g_BMagicFireblastGlowStepHandlers[];

/* The pixels BMagic_FireblastGlowUpdate moves a glow each frame: toward the side param.tick picks, and up. */
#define BMAGIC_FIREBLAST_GLOW_DRIFT_X 16
#define BMAGIC_FIREBLAST_GLOW_RISE_Y  12

/* The frames between the starts of the target effects of two battlers. */
#define BMAGIC_FIREBLAST_TARGET_DELAY 16

void BMagic_FireblastTargetEnd(void);
void BMagic_FireblastTargetHit(void);
void BMagic_FireblastTargetSpawn(void);
void Effect_StepOnOwnTickFlag(void);
void BMagic_FireblastFlameUpdate(void);
void BMagic_FireblastGlowUpdate(void);
void BMagic_FireblastFlameGrow(void);
void Effect_CountDownByTwoEndAtOne(void);
void Effect_CountUpAndMarkBattler(void);
void Effect_StartAtTarget(void);
void BMagic_FireblastGlowGrow(void);
void Effect_AppearAtTarget(void);
void Effect_StepOnTickFlag(void);
void Effect_TickCounter(void);

#endif
