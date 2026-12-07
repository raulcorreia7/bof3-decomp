#ifndef OVERLAY_BMAGIC_MAGIC015_00_H
#define OVERLAY_BMAGIC_MAGIC015_00_H

/* The bmagic/magic015/00 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* The effects Charge starts: header.mode picks the routine g_BMagicEffectModeHandlers runs. */
typedef enum BMagicChargeEffectMode {
    BMAGIC_CHARGE_EFFECT_LEAD,
    BMAGIC_CHARGE_EFFECT_TRAIL
} BMagicChargeEffectMode;

/* The effect Flying Kick starts; modes 1 and 2 belong to the other entries. */
#define BMAGIC_FLYING_KICK_EFFECT_IMAGE 3

typedef struct BMagicFlyingKickModeHandlers {
    Callback steps[4];
} BMagicFlyingKickModeHandlers;

ASSERT_SIZE(BMagicFlyingKickModeHandlers, 0x10);

typedef struct BMagicChargeLeadStepHandlers {
    Callback steps[8];
} BMagicChargeLeadStepHandlers;

ASSERT_SIZE(BMagicChargeLeadStepHandlers, 0x20);

typedef struct BMagicChargeTrailStepHandlers {
    Callback steps[5];
} BMagicChargeTrailStepHandlers;

ASSERT_SIZE(BMagicChargeTrailStepHandlers, 0x14);

/* D_801EEC04 */
extern BMagicFlyingKickModeHandlers       g_BMagicChargeTaskModeHandlers;
/* D_801EEC14 */
extern const BMagicFlyingKickModeHandlers g_BMagicRestTaskBStepHandlers;
/* D_801EEC24 */
extern BMagicFlyingKickModeHandlers       g_BMagicFlyingKickTaskModeHandlers;
/* D_801EEC34 */
extern BMagicChargeLeadStepHandlers       g_BMagicChargeLeadStepHandlers;
/* D_801EEC54 */
extern BMagicChargeTrailStepHandlers      g_BMagicChargeTrailStepHandlers;
/* D_801EEC68 */
extern Callback                           g_BMagicChargeImageStepHandlers[];
/* Per-strength tint steps of the magic015 landing effect: the red step, then the green and blue step. */
extern u8                                 D_801F1640[][2];
/* The battle/battle/15 sprite-cell routines, called with a battler or the effect work record. */
/* func_800AFB48 */
u32                                       Battle_CopyCellPalette(PartyMember* record);
/* func_800AFAB8 */
void                                      Battle_ClearCellPaletteEntry(PartyMember* record);
/* D_801EEC84 */
extern Callback                           g_BMagicFlyingKickImageStepHandlers[];

/* Fades the tint down to -0x80, then once the effect battler's param is 1 and the fade is done, moves the effect onto that battler and advances. Needs a local `s8 tint`. */
#define EFFECT_APPEAR_AT_BATTLER()                                                                                                                \
    tint = (s8)SELF(PartyMember)->tint.bytes.rgb.r;                                                                                               \
    if (tint != -0x80) {                                                                                                                          \
        SELF(PartyMember)->tint.bytes.rgb.r = tint - 0x10;                                                                                        \
        SELF(PartyMember)->tint.bytes.rgb.g -= 0x10;                                                                                              \
        SELF(PartyMember)->tint.bytes.rgb.b -= 0x10;                                                                                              \
    }                                                                                                                                             \
    if ((g_BattleEffectBattler->param.timer == 1) && ((s8)SELF(PartyMember)->tint.bytes.rgb.r == -0x80) && (Script_AnimStepOnce() & BYTE_MASK)) { \
        SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed;                                                                      \
        SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed;                                                                      \
        SELF(PartyMember)->pos.z.fixed = g_BattleEffectBattler->pos.z.fixed;                                                                      \
        SELF(PartyMember)->header.step++;                                                                                                         \
    }

#endif
