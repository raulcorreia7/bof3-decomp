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

extern StepHandlers4 g_BMagicChargeTaskModeHandlers;
extern StepHandlers4 g_BMagicRestTaskBStepHandlers;
extern StepHandlers4 g_BMagicFlyingKickTaskModeHandlers;
extern StepHandlers8 g_BMagicChargeLeadStepHandlers;
extern StepHandlers5 g_BMagicChargeTrailStepHandlers;
extern Callback      D_801EEC68[];
/* Per-strength tint steps of the magic015 landing effect: the red step, then the green and blue step. */
extern u8            D_801F1640[][2];
/* The battle/battle/15 sprite-cell routines, called with a battler or the effect work record. */
u32                  Battle_CopyCellPalette(PartyMember* record);
void                 Battle_ClearCellPaletteEntry(PartyMember* record);
extern Callback      g_BMagicFlyingKickImageStepHandlers[];

/* Fades the tint down to -0x80, then once the effect battler's param is 1 and the fade is done, moves the effect onto that battler and advances. Needs a local `s8 tint`. */
#define EFFECT_APPEAR_AT_BATTLER()                                                                                                     \
    tint = (s8)SELF(PartyMember)->unk_5D;                                                                                              \
    if (tint != -0x80) {                                                                                                               \
        SELF(PartyMember)->unk_5D = tint - 0x10;                                                                                       \
        SELF(PartyMember)->unk_5E -= 0x10;                                                                                             \
        SELF(PartyMember)->unk_5F -= 0x10;                                                                                             \
    }                                                                                                                                  \
    if ((g_BattleEffectBattler->param.tick == 1) && ((s8)SELF(PartyMember)->unk_5D == -0x80) && (Script_AnimStepOnce() & BYTE_MASK)) { \
        SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed;                                                           \
        SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed;                                                           \
        SELF(PartyMember)->pos.z.fixed = g_BattleEffectBattler->pos.z.fixed;                                                           \
        SELF(PartyMember)->header.step++;                                                                                              \
    }

#endif
