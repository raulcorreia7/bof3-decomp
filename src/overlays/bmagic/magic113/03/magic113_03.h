#ifndef OVERLAY_BMAGIC_MAGIC113_03_H
#define OVERLAY_BMAGIC_MAGIC113_03_H

/* The bmagic/magic113/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* The orbit radius the effect keeps in the scratchpad word; BMagic_NotingDrawRing scales its sin and cos by it. */
#define s_BMagicNotingRadius g_ScratchPad.cells.words[0]
/* The three corners BMagic_NotingDrawShadow projects for each ring triangle. */

/* The stage byte (0x0B of the effect battler, which is the task) the effects use to cue one another. */
typedef enum BMagicNotingStage {
    BMAGIC_NOTING_STAGE_RINGS    = 3,
    BMAGIC_NOTING_STAGE_STAR     = 4,
    BMAGIC_NOTING_STAGE_WALL     = 5,
    BMAGIC_NOTING_STAGE_ACTORS   = 6,
    BMAGIC_NOTING_STAGE_RELEASED = 0x80,
    BMAGIC_NOTING_STAGE_RELEASE  = 0x84
} BMagicNotingStage;

/* The effects the task starts: header.mode picks the routine g_BMagicEffectModeHandlers runs. */
typedef enum BMagicNotingEffectMode {
    BMAGIC_NOTING_EFFECT_RING  = 0,
    BMAGIC_NOTING_EFFECT_STAR  = 1,
    BMAGIC_NOTING_EFFECT_WALL  = 2,
    BMAGIC_NOTING_EFFECT_ACTOR = 3
} BMagicNotingEffectMode;

/* Count the timer (byte 0x0A) up; at 12 lower the effect battler's stage and reset the effect. */
static inline void Effect_CountUpTimer(void) {
    PartyMember* work;
    u8           next;

    work        = SELF(PartyMember);
    next        = work->timer + 1;
    work->timer = next;
    if (next == 0xC) {
        BATTLE_ACTIVE_WORK->param.timer--;
        Effect_Reset();
    }
}

/* Starts an effect of id 3 on the task, copies the task's position into it and advances the mode; MODE is the new effect's mode. */
#define BMAGIC_NOTING_SPAWN_EFFECT(MODE)                                                              \
    slot                                   = Battle_AllocEffect(1, BMAGIC_EFFECT_NOTING) & BYTE_MASK; \
    work                                   = g_Self;                                                  \
    g_BattleEffects[slot].header.mode      = (MODE);                                                  \
    g_BattleEffects[slot].target.party     = work;                                                    \
    facing                                 = g_BattleEffectBattler->facing;                           \
    g_BattleEffects[slot].arg.count        = 0;                                                       \
    g_BattleEffects[slot].timer            = 0;                                                       \
    g_BattleEffects[slot].facing           = (facing + 2) & 3;                                        \
    g_BattleEffects[slot].pos.x            = SELF(PartyMember)->pos.x;                                \
    g_BattleEffects[slot].pos.y            = SELF(PartyMember)->pos.y;                                \
    COORD_INT(g_BattleEffects[slot].pos.z) = COORD_INT(SELF(PartyMember)->pos.z);                     \
    SELF(PartyMember)->header.mode += 1

/* D_801EEC04 */
extern const StepHandlers8 g_BMagicNotingStepHandlers;

/* D_801F0BA4 */
extern s32      g_BMagicNotingRingRadii[];
/* D_801F0BAC */
extern Callback g_BMagicNotingRingStepHandlers[];
/* D_801F0BB8: the corner angles of the star, in steps of 273 (a fifteenth of a turn). */
extern s8       g_BMagicNotingStarCorners[];
/* D_801F0BC0 */
extern Callback g_BMagicNotingStarStepHandlers[];
/* D_801F0BCC */
extern Callback g_BMagicNotingWallStepHandlers[];
/* D_801F0BD8 */
extern Callback g_BMagicNotingActorStepHandlers[];

/* Advance the effect's step when the effect battler's stage (byte 0x0B) is `param_value`. */
#define BMAGIC_NOTING_ADVANCE_AT_STAGE(param_value) \
    active = BATTLE_ACTIVE_WORK;                    \
    if (active->param.timer == (param_value)) {     \
        work              = SELF(PartyMember);      \
        work->header.step = work->header.step + 1;  \
    }

void BMagic_NotingInit(void);
void BMagic_NotingRelease(void);
void BMagic_NotingSpawnActors(void);
void BMagic_NotingSpawnRings(void);
void BMagic_NotingSpawnStar(void);
void BMagic_NotingSpawnWall(void);
void BMagic_NotingWait(void);
void Effect_CountDownAndMarkDamaged(void);
void BMagic_NotingRingFade(void);
void BMagic_NotingRingGrow(void);
void BMagic_NotingRingHold(void);
void BMagic_NotingStarFade(void);
void BMagic_NotingStarGrow(void);
void BMagic_NotingStarHold(void);
void BMagic_NotingWallFade(void);
void BMagic_NotingWallHold(void);
void BMagic_NotingWallRise(void);
void BMagic_NotingActorPlace(void);
void BMagic_NotingActorPlay(void);
void Effect_CountDownTimerStep(void);

void BMagic_NotingActorUpdate(void);
void BMagic_NotingRingUpdate(void);
void BMagic_NotingStarUpdate(void);
void BMagic_NotingWallUpdate(void);

#endif
