#ifndef OVERLAY_BMAGIC_MAGIC060_00_H
#define OVERLAY_BMAGIC_MAGIC060_00_H

/* The bmagic/magic060/00 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* D_801EEC04 */
extern StepHandlers5 g_BMagicIdentifyStepHandlers;

/* D_801F0B8C is the twelve-glyph bar four bytes into D_801F0B88, the one-glyph bar. */
extern u8 D_801F0B64[];
extern u8 D_801F0B6C[];
extern u8 D_801F0B70[];
extern u8 D_801F0B74[];
extern u8 D_801F0B7C[];
extern u8 D_801F0B88[];
extern u8 D_801F0B8C[];

/* D_801F0BBC */
extern Callback g_BMagicIdentifyDimStepHandlers[];

/* D_801F0BCC */
extern Callback    g_BMagicIdentifySquareStepHandlers[];
extern MagicModule g_BMagicModule;

/* Advance the effect mode when the effect battler's parameter is `param_value`. */
#define MAGIC060_ADVANCE_AT_EFFECT_PARAM(param_value) \
    work = (PartyMember*)g_BattleEffectBattler;       \
    if (work->param.tick == (param_value)) {          \
        SELF(PartyMember)->header.step++;             \
    }

#endif
