#ifndef OVERLAY_BMAGIC_MAGIC060_00_H
#define OVERLAY_BMAGIC_MAGIC060_00_H

/* The bmagic/magic060/00 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

#define MAGIC060_STEP_COUNT 5

typedef struct Magic060StepRoutines {
    Callback steps[MAGIC060_STEP_COUNT];
} Magic060StepRoutines;

extern Magic060StepRoutines D_801EEC04;

/* The text rows func_801EF174 stamps beside the character name: WEAK, EXP, a single 0x60 glyph, ITEM,
 * POINT and a bar. D_801F0B8C is the twelve-glyph bar four bytes into D_801F0B88, the one-glyph bar. */
extern u8 D_801F0B64[];
extern u8 D_801F0B6C[];
extern u8 D_801F0B70[];
extern u8 D_801F0B74[];
extern u8 D_801F0B7C[];
extern u8 D_801F0B88[];
extern u8 D_801F0B8C[];

extern Callback D_801F0BBC[];
void            func_801F012C(void);

extern Callback D_801F0BCC[];
void            func_801EF2DC(void);

void func_801F0428(void);
void Effect_DrawText(u8* text, s32 x, s32 y);
void func_801EF470(u8 item_id, u8 category, s32 y);
void func_801EF76C(u8* text, s32 x, s32 y);
void func_801EF924(u8* text, s32 x, s32 y);
void func_801EFB00(s32 value, s32 x, s32 y);

/* Advance the effect mode when the effect battler's parameter is `param_value`. A statement macro:
 * the member declares PartyMember* work. */
#define MAGIC060_ADVANCE_AT_EFFECT_PARAM(param_value) \
    work = (PartyMember*)g_BattleEffectBattler;       \
    if (work->param.unk_0B == (param_value)) {        \
        SELF(PartyMember)->header.step++;             \
    }

#endif
