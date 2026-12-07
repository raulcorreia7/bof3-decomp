#ifndef OVERLAY_BMAGIC_MAGIC060_00_H
#define OVERLAY_BMAGIC_MAGIC060_00_H

/* The bmagic/magic060/00 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

typedef struct BMagicIdentifyStepHandlers {
    Callback steps[5];
} BMagicIdentifyStepHandlers;

ASSERT_SIZE(BMagicIdentifyStepHandlers, 0x14);

/* D_801EEC04 */
extern BMagicIdentifyStepHandlers g_BMagicIdentifyStepHandlers;

/* D_801F0B8C is the twelve-glyph bar four bytes into D_801F0B88, the one-glyph bar. */
extern u8 D_801F0B64[];
extern u8 D_801F0B6C[];
extern u8 D_801F0B70[];
extern u8 D_801F0B74[];
extern u8 D_801F0B7C[];
extern u8 D_801F0B88[];
extern u8 D_801F0B8C[];

/* D_801F0B98: the texture origin (u, v) of the 12x12 glyph of each of the six resistance elements. */
extern Vec2U16 g_BMagicIdentifyResistanceCells[6];

/* Advance the effect mode when the effect battler's parameter is `param_value`. */
#define MAGIC060_ADVANCE_AT_EFFECT_PARAM(param_value) \
    work = (PartyMember*)g_BattleEffectBattler;       \
    if (work->param.timer == (param_value)) {         \
        SELF(PartyMember)->header.step++;             \
    }

#endif
