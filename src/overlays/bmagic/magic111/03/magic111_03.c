/* magic111: one source file; the bytes show no boundary inside this image. */
#include "magic111_03.h"

static void Effect_End(void);
static void func_801EF0F0(void);

typedef struct BMagicGridActorStepHandlers {
    Callback steps[3];
} BMagicGridActorStepHandlers;

static const BMagicGridActorStepHandlers D_801EEC10 = {{func_801EF0C0, func_801EF0F0, Effect_End}};
static Callback                          D_801EFAA8[];
static Callback                          D_801EFAB8[];

#include "overlays/bmagic/shared/BMagic_DispatchMode.inc.c"

#include "overlays/bmagic/shared/Effect_CopyActiveBattlerToSlot.inc.c"

MATCH static void func_801EEC7C(void) {
    PartyMember* work;
    u32          index;
    PartyMember* owner;

    SELF(PartyMember)->facing = g_BattleEffectBattler->facing;
    WorldPos_Copy(&SELF(PartyMember)->pos, &g_BattleEffectBattler->pos);
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 0;
    SELF(PartyMember)->header.mode += 1;
    index = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 87) & BYTE_MASK;
    Effect_CopyActiveBattlerToSlot(index);
    work                                = SELF(PartyMember);
    g_BattleEffects[index].header.mode  = 0;
    g_BattleEffects[index].header.step  = 0;
    g_BattleEffects[index].slot_mode    = 1;
    g_BattleEffects[index].effect_type  = 87;
    g_BattleEffects[index].target.party = work;
    SELF(PartyMember)->param.timer++;
    index                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 87) & BYTE_MASK;
    work                                = SELF(PartyMember);
    g_BattleEffects[index].header.mode  = 1;
    g_BattleEffects[index].target.party = work;
    SELF(PartyMember)->param.timer++;
    index                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 87) & BYTE_MASK;
    owner                               = SELF(PartyMember);
    g_BattleEffects[index].header.mode  = 2;
    g_BattleEffects[index].target.party = owner;
    SELF(PartyMember)->param.timer++;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 1));
    g_BattleEffectBattler->header.flags |= PARTY_MEMBER_FLAG_HANDLER_BUSY;
}

MATCH static void func_801EEF44(void) {
    if (SELF(PartyMember)->param.timer == 0) {
        Battle_SelectActiveBattlerScript(4, 0);
        g_BattleEffectBattler->header.flags &= ~PARTY_MEMBER_FLAG_HANDLER_BUSY;
        Battle_MarkDamaged(g_Battle.target_selector);
        SELF(PartyMember)->header.mode += 1;
    }
}

/* Shared code, placed here for link order. */
#include "shared/Effect_StartPlaying.inc.c"

/* func_801EEFF8 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

MATCH static void func_801EF03C(void) {
    BMagicGridActorStepHandlers handlers;

    handlers = D_801EEC10;
    SYS_DISPATCH_BYTE(handlers.steps, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0) {
        Area_AddGridActor();
    }
}

MATCH void func_801EF0C0(void) {
    PartyMember* work;

    work              = SELF(PartyMember);
    work->unk_29      = 2;
    work              = SELF(PartyMember);
    work->header.step = (work->header.step + 1);
}

MATCH static void func_801EF0F0(void) {
    u8           step;
    PartyMember* work;

    work = (PartyMember*)g_BattleEffectBattler;
    step = work->param.timer;
    if (step < 2) {
        work->param.timer              = step - 1;
        SELF(PartyMember)->header.step = SELF(PartyMember)->header.step + 1;
    }
}

/* func_801EF138 */
MATCH static void Effect_End(void) {
    Effect_Reset();
}

MATCH void func_801EF158(void) {
    SYS_DISPATCH_BYTE(D_801EFAA8, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0) {
        SELF(PartyMember)->vars[0]++;
        SELF(PartyMember)->vars[1]++;
        func_801EF330();
    }
}

MATCH static void func_801EF1D4(void) {
    s32 start;

    start                        = RANDOM_MASK(0x3F);
    SELF(PartyMember)->vars[0]   = start;
    SELF(PartyMember)->vars[1]   = start + 0x1F;
    SELF(PartyMember)->arg.count = 0;
    SELF(PartyMember)->timer     = 60;
    SELF(PartyMember)->header.step += 1;
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_CountUpAndStep.inc.c"

#include "overlays/bmagic/shared/Effect_CountDownAndStep.inc.c"

#include "overlays/bmagic/shared/Effect_TickOnTimerZero.inc.c"

static void func_801EF970(void);

/* Draws a full-screen semi-transparent glow quad. */
MATCH void func_801EF330(void) {
    POLY_G4* prim;
    s32      tpage;
    u8       r;
    u8       g;
    u8       b;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_OVER_BATTLERS, tpage);
    prim = GFX_CURSOR(POLY_G4);
    SetPolyG4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    setXYWH(prim, 0, 0, 319, 239);
    g_ScratchPadHalves[0] = (SELF(PartyMember)->vars[0] & 0x3F) << 6;
    D_1F800002            = (SELF(PartyMember)->vars[1] & 0x3F) << 6;
    r                     = SELF(PartyMember)->arg.count * (FIXED_MUL(rsin(g_ScratchPadHalves[0]), 6) + 8);
    g                     = SELF(PartyMember)->arg.count * (FIXED_MUL(rsin(D_1F800002), 6) + 8);
    b                     = SELF(PartyMember)->arg.count * (FIXED_MUL(rsin(D_1F800002), 6) + 8);
    setRGB0(prim, r, g, b);
    g_ScratchPadHalves[0] = ((SELF(PartyMember)->vars[0] + 0xF) & 0x3F) << 6;
    D_1F800002            = ((SELF(PartyMember)->vars[1] + 0xF) & 0x3F) << 6;
    r                     = SELF(PartyMember)->arg.count * (FIXED_MUL(rsin(D_1F800002), 6) + 8);
    g                     = SELF(PartyMember)->arg.count * (FIXED_MUL(rsin(g_ScratchPadHalves[0]), 6) + 8);
    b                     = SELF(PartyMember)->arg.count * (FIXED_MUL(rsin(D_1F800002), 6) + 8);
    setRGB1(prim, r, g, b);
    g_ScratchPadHalves[0] = ((SELF(PartyMember)->vars[0] + 0x1F) & 0x3F) << 6;
    D_1F800002            = ((SELF(PartyMember)->vars[1] + 0x1F) & 0x3F) << 6;
    r                     = SELF(PartyMember)->arg.count * (FIXED_MUL(rsin(D_1F800002), 6) + 8);
    g                     = SELF(PartyMember)->arg.count * (FIXED_MUL(rsin(D_1F800002), 6) + 8);
    b                     = SELF(PartyMember)->arg.count * (FIXED_MUL(rsin(g_ScratchPadHalves[0]), 6) + 8);
    setRGB2(prim, r, g, b);
    g_ScratchPadHalves[0] = ((SELF(PartyMember)->vars[0] + 0x2F) & 0x3F) << 6;
    D_1F800002            = ((SELF(PartyMember)->vars[1] + 0x2F) & 0x3F) << 6;
    r                     = SELF(PartyMember)->arg.count * (FIXED_MUL(rsin(g_ScratchPadHalves[0]), 6) + 8);
    g                     = SELF(PartyMember)->arg.count * (FIXED_MUL(rsin(g_ScratchPadHalves[0]), 6) + 8);
    b                     = SELF(PartyMember)->arg.count * (FIXED_MUL(rsin(D_1F800002), 6) + 8);
    setRGB3(prim, r, g, b);
    GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(POLY_G4));
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_OVER_BATTLERS, tpage);
}

MATCH static void func_801EF7F8(void) {
    SYS_DISPATCH_BYTE(D_801EFAB8, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.step != 0) {
        func_801EF970();
    }
}

MATCH static void func_801EF870(void) {
    if (g_BattleEffectBattler->param.timer < 3U) {
        SELF(PartyMember)->arg.count = 0;
        SELF(PartyMember)->header.step += 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_CountUpByTwoAndStep.inc.c"

/* func_801EF914 */
MATCH static void Effect_TickOnTimerZero_801EF914(void) {
    PartyMember* work;

    BMAGIC_TICK_ON_TIMER_ZERO(2);
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_DrawFullScreenQuad.inc.c"

MATCH static void func_801EF970(void) {
    POLY_F4* prim;
    s32      shade;
    s32      tpage;

    EFFECT_DRAW_FULL_SCREEN_QUAD(BMAGIC_LAYER_OVER_BATTLERS);
}

/* D_801EFA9C */
Callback g_BMagicEffectModeHandlers[3] = {func_801EF03C, func_801EF158, func_801EF7F8};

static Callback D_801EFAA8[4] = {func_801EF1D4, Effect_CountUpAndStep, Effect_CountDownAndStep, Effect_TickOnTimerZero};
static Callback D_801EFAB8[3] = {func_801EF870, Effect_CountUpByTwoAndStep, Effect_TickOnTimerZero_801EF914};
