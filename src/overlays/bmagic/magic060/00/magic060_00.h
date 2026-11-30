#ifndef OVERLAY_BMAGIC_MAGIC060_00_H
#define OVERLAY_BMAGIC_MAGIC060_00_H

/* The bmagic/magic060/00 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* D_801EEC04 */
extern StepHandlers5 g_BMagicIdentifyStepRoutines;

/* D_801F0B8C is the twelve-glyph bar four bytes into D_801F0B88, the one-glyph bar. */
extern u8 D_801F0B64[];
extern u8 D_801F0B6C[];
extern u8 D_801F0B70[];
extern u8 D_801F0B74[];
extern u8 D_801F0B7C[];
extern u8 D_801F0B88[];
extern u8 D_801F0B8C[];

extern Callback D_801F0BBC[];
void            func_801F012C(void);

extern Callback    D_801F0BCC[];
extern MagicModule g_BMagicModule;
/* func_801EF2DC */
void               BMagic_IdentifyDrawEnemyStats(void);

void func_801F0428(void);
void Effect_DrawText(u8* text, s32 x, s32 y);
void func_801EF470(u8 item_id, u8 category, s32 y);
/* func_801EF76C */
void BMagic_IdentifyDrawCaption(u8* text, s32 x, s32 y);
/* func_801EF924 */
void BMagic_IdentifyDrawName(u8* text, s32 x, s32 y);
/* func_801EFB00 */
void BMagic_IdentifyDrawNumber(s32 value, s32 x, s32 y);

/* Advance the effect mode when the effect battler's parameter is `param_value`. */
#define MAGIC060_ADVANCE_AT_EFFECT_PARAM(param_value) \
    work = (PartyMember*)g_BattleEffectBattler;       \
    if (work->param.tick == (param_value)) {          \
        SELF(PartyMember)->header.step++;             \
    }

#endif
