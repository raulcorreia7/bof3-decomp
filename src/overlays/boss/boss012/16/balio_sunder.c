/* boss012: one source file; the bytes show no boundary inside this image. */
#include "boss012_16.h"

/* D_800C1800 */
OverlayHeader g_EmiOverlayHeader = {0x123};

static void Boss_BalioSunderDeathDrawFade(s32 shade);

static void Boss_BalioSunderDeathStart(s32 mode);
static void Boss_EnemyScriptMode(s32 mode);
static void Boss_BalioSunderDeathDrawStrip(s32 mode);
static u8   Boss_RunBattleEvent(u32 mode);
static void Boss_ChooseBattleEnding(void);
static void Boss_EndBattle(void);

/* func_800C1804 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_RunMode.inc.c"

/* Boss_GarrInitEnemyScript */
/* func_800C1848 */
MATCH static void Boss_BalioSunderInitEnemyScript(void) {
    EnemyBattler* work;
    u8*           spad;

    work = g_BattleCurrentEnemy;
    spad = SELF_BYTES;
    EnemyBattler_SetScript(work, g_BossBalioSunderEnemyScript, Boss_EnemyScriptMode, g_BossBalioSunderEnemyActions);
    GFX_PaletteStartAnimation(spad, g_BossBalioSunderPaletteAnimation);
    ACTOR_SET_MODE(2);
    Script_AnimStepLoop();
}

/* func_800C18B4 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_RunStep.inc.c"

/* Boss_BalioSunderUpdateDeathStep */
/* func_800C18F8 */
MATCH static void Boss_BalioSunderUpdateDeathStep(void) {
    SYS_DISPATCH_TASK(g_BossBalioSunderDeathStepHandlers, sub_step, g_Self);
}

/* Boss_AmmoniteUpdateStep */
/* func_800C193C */
MATCH void Boss_BalioSunderDeathWait(void) {
    if (Script_AnimStepLoop() != 0) {
        SELF(Actor)->vars[0] = 1;
    }
}

/* Boss_BalioSunderDeathStart */
/* func_800C1978 */
MATCH static void Boss_BalioSunderDeathStart(s32 mode) {
    g_Battle.flags |= BATTLE_STATE_EFFECT_LOADING;
    Script_AnimStepOnce();
    GFX_ClearRect(832, 256, 128, 256);
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_ENEMY, 1));
    SELF(Actor)->args[0]  = (s16)SELF(Actor)->screen_x;
    SELF(Actor)->args[1]  = SELF(Actor)->screen_y;
    SELF(Actor)->screen_x = 50;
    SELF(Actor)->screen_y = 65;
    SELF(Actor)->gravity  = 0;
    SELF(Actor)->active_flags |= 0x88;
    Boss_BalioSunderDeathDrawStrip(LOHU(SELF(Actor)->gravity));
    SELF(Actor)->vars[0] = 2;
}

/* Boss_BalioSunderDeathWipe */
/* func_800C1A24 */
MATCH static void Boss_BalioSunderDeathWipe(void) {
    Boss_BalioSunderDeathDrawStrip((u16)SELF(Actor)->gravity);
    Boss_BalioSunderDeathDrawFade((u16)SELF(Actor)->gravity);
    SELF(Actor)->gravity += 2;
    if (SELF(Actor)->gravity == 0x56) {
        SELF(Actor)->vars[0] = 3;
    }
}

/* Boss_BalioSunderDeathEnd */
/* func_800C1A90 */
MATCH static void Boss_BalioSunderDeathEnd(void) {
    EnemyBattler* work;

    GFX_PaletteFreeSlotOwner(g_Self);
    Battle_DefeatEnemy();
    work = g_BattleCurrentEnemy;
    work->turn.damage_flags.value |= BATTLER_DAMAGE_SKIP_ACTION_STEP;
    SELF(Actor)->header.flags &= ~ACTOR_FLAG_HIDDEN;
    ACTOR_SET_MODE(3);
    SELF(Actor)->header.step = 0;
    SELF(Actor)->vars[0]     = 0;
}

/* func_800C1B18 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_EnemyScriptMode.inc.c"

/* func_800C1B50 */
MATCH static void Boss_DoNothing(void) {
}

/* func_800C1B58 */
MATCH static void Boss_DoNothing_800C1B58(void) {
}

/* func_800C1B60 */
MATCH static void Boss_DoNothing_800C1B60(void) {
}

/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_InstallBattleHooks.inc.c"

/* func_800C1BA0 */
MATCH static u8 Boss_RunBattleEvent(u32 mode) {
    return 0;
}

/* func_800C1BA8 */
MATCH static void Boss_ChooseBattleEnding(void) {
    u8* status;
    u8  bits;

    status = &g_Battle.outcome.result;
    bits   = *status;
    if (bits & BATTLE_RESULT_VICTORY) {
        g_ScriptVars[0] = 0x23;
        *status         = bits | BATTLE_RESULT_NO_BGM;
        Battle_EndVictory();
    } else {
        Battle_EndDefeat();
    }
}

/* func_800C1C00 */
MATCH static void Boss_EndBattle(void) {
}

#include "overlays/battle/battle.h"

/* Boss_BalioSunderDeathDrawStrip */
/* func_800C1C08 */
MATCH static void Boss_BalioSunderDeathDrawStrip(s32 mode) {
    SPRT*  sprt;
    Actor* task;
    s32    y1;
    s32    y2;

    GFX_ADD_DRAW_MODE(GetTPage(TPAGE_DEPTH_15BIT, TPAGE_ABR_HALF, 0x340, 0x100));

    sprt = GFX_CURSOR(SPRT);
    setRGB0(sprt, 0x80, 0x80, 0x80);
    task     = SELF(PartyMember);
    sprt->x0 = task->args[0] - 0x28;
    y1       = task->args[1];
    y2       = task->gravity - 0x3C;
    sprt->w  = 0x68;
    setUV0(sprt, 0, mode);
    sprt->h  = 0x56;
    sprt->y0 = y1 + y2;
    SetSprt(sprt);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT));
}

/* Boss_BalioSunderDeathDrawFade */
/* func_800C1CD8 */
MATCH static void Boss_BalioSunderDeathDrawFade(s32 shade) {
    POLY_FT4* poly;
    s32       bottom;
    Actor*    task;

    GFX_ADD_DRAW_MODE(GetTPage(TPAGE_DEPTH_15BIT, TPAGE_ABR_HALF, 0x340, 0x100));

    poly        = GFX_CURSOR(POLY_FT4);
    poly->tpage = GetTPage(TPAGE_DEPTH_15BIT, TPAGE_ABR_HALF, 0x340, 0x100);
    setRGB0(poly, 0x80, 0x80, 0x80);
    task = SELF(PartyMember);
    setXY2(poly, task->args[0] - 0x28, 0, task->args[0] + 0x40, 0);
    poly->x2 = task->args[0] - 0x28;
    bottom   = task->gravity - 0x3C;
    poly->y2 = task->args[1] + bottom;
    poly->x3 = task->args[0] + 0x40;
    poly->y3 = (task->args[1] - 0x3C) + task->gravity;
    setUV4(poly, 0, shade, 0x68, shade, 0, shade, 0x68, shade);
    SetPolyFT4(poly);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_FT4));
}
