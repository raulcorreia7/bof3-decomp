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

/* D_801EEC04 */
extern StepHandlers4 g_BMagicChargeTaskModeHandlers;
/* D_801EEC14 */
extern StepHandlers4 g_BMagicRestTaskBStepHandlers;
/* D_801EEC24 */
extern StepHandlers4 g_BMagicFlyingKickTaskModeHandlers;
/* D_801EEC34 */
extern StepHandlers8 g_BMagicChargeLeadStepHandlers;
/* D_801EEC54 */
extern StepHandlers5 g_BMagicChargeTrailStepHandlers;
extern Callback      D_801EEC68[];
/* Per-strength tint steps of the magic015 landing effect: the red step, then the green and blue step. */
extern u8            D_801F1640[][2];
/* The battle/battle/15 sprite-cell routines, called with a battler or the effect work record. */
/* func_800AFB48 */
u32                  Battle_CopyCellPalette(PartyMember* record);
/* func_800AFAB8 */
void                 Battle_ClearCellPaletteEntry(PartyMember* record);
/* D_801EEC84 */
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

void BMagic_ChargeImageUpdate(void);
void BMagic_ChargeLeadUpdate(void);
void BMagic_ChargeTrailUpdate(void);
void BMagic_FlyingKickImageFade(void);
void BMagic_FlyingKickImageFall(void);
void BMagic_FlyingKickImageRejoin(void);
void BMagic_FlyingKickImageRise(void);
void BMagic_FlyingKickImageStart(void);
void BMagic_FlyingKickImageStrike(void);
void BMagic_FlyingKickImageUpdate(void);
void Effect_End_801F1230(void);

#endif
