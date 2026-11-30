/* boss012: one source file; the bytes show no boundary inside this image. */
#include "boss012_16.h"

static void func_800C1978(s32 mode);
static void Boss_EnemyScriptMode(s32 mode);
static void func_800C1C08(s32 mode);
static u8   Boss_RunBattleEvent(u32 mode);
static void Boss_ChooseBattleEnding(void);
static void Boss_EndBattle(void);

/* func_800C1804 */
MATCH static void Boss_RunMode(void) {
    SYS_DISPATCH_TASK(g_BossModeRoutines, 1, g_Self);
}

MATCH static void func_800C1848(void) {
    EnemyBattler* work;
    u8*           spad;

    work = g_BattleCurrentEnemy;
    spad = SELF_BYTES;
    EnemyBattler_SetScript(work, D_800C1E14, Boss_EnemyScriptMode, D_800C1E20);
    GFX_PaletteStartAnimation(spad, D_800C1E64);
    ACTOR_SET_MODE(2);
    Script_AnimStepLoop();
}

/* func_800C18B4 */
MATCH static void Boss_RunStep(void) {
    SYS_DISPATCH_TASK(g_BossStepRoutines, 2, g_Self);
}

MATCH static void func_800C18F8(void) {
    SYS_DISPATCH_TASK(D_800C1EBC, 3, g_Self);
}

MATCH void func_800C193C(void) {
    if (Script_AnimStepLoop() != 0) {
        SELF(Actor)->unk_03 = 1;
    }
}

MATCH static void func_800C1978(s32 mode) {
    g_Battle.flags |= BATTLE_STATE_EFFECT_LOADING;
    Script_AnimStepOnce();
    GFX_ClearRect(832, 256, 128, 256);
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_ENEMY, 1));
    SELF(Actor)->unk_18   = (s16)SELF(Actor)->screen_x;
    SELF(Actor)->unk_1C   = SELF(Actor)->screen_y;
    SELF(Actor)->screen_x = 50;
    SELF(Actor)->screen_y = 65;
    SELF(Actor)->gravity  = 0;
    SELF(Actor)->active_flags |= 0x88;
    func_800C1C08(LOHU(SELF(Actor)->gravity));
    SELF(Actor)->unk_03 = 2;
}

MATCH static void func_800C1A24(void) {
    func_800C1C08((u16)SELF(Actor)->gravity);
    func_800C1CD8((u16)SELF(Actor)->gravity);
    SELF(Actor)->gravity += 2;
    if (SELF(Actor)->gravity == 0x56) {
        SELF(Actor)->unk_03 = 3;
    }
}

MATCH static void func_800C1A90(void) {
    EnemyBattler* work;

    GFX_PaletteFreeSlotOwner(g_Self);
    Battle_DefeatEnemy();
    work = g_BattleCurrentEnemy;
    work->turn.damage_flags.value |= BATTLER_DAMAGE_SKIP_ACTION_STEP;
    SELF(Actor)->header.flags &= ~ACTOR_FLAG_HIDDEN;
    ACTOR_SET_MODE(3);
    SELF(Actor)->header.step = 0;
    SELF(Actor)->unk_03      = 0;
}

/* func_800C1B18 */
MATCH static void Boss_EnemyScriptMode(s32 mode) {
    g_BossEnemyScriptModeRoutines[(u8)mode]();
}

/* func_800C1B50 */
MATCH static void Boss_DoNothing(void) {
}

/* func_800C1B58 */
MATCH static void Boss_DoNothing_800C1B58(void) {
}

/* func_800C1B60 */
MATCH static void Boss_DoNothing_800C1B60(void) {
}

#include "overlays/boss/shared/Boss_InstallBattleHooks.h"

MATCH static u8 Boss_RunBattleEvent(u32 mode) {
    return 0;
}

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

MATCH static void Boss_EndBattle(void) {
}

#include "overlays/battle/battle.h"

MATCH static void func_800C1C08(s32 mode) {
    SPRT*  sprt;
    Actor* task;
    s32    y1;
    s32    y2;

    GFX_ADD_DRAW_MODE(GetTPage(TPAGE_DEPTH_15BIT, TPAGE_ABR_HALF, 0x340, 0x100));

    sprt = (SPRT*)g_GfxPrimCursor;
    setRGB0(sprt, 0x80, 0x80, 0x80);
    task     = SELF(PartyMember);
    sprt->x0 = task->unk_18 - 0x28;
    y1       = task->unk_1C;
    y2       = task->gravity - 0x3C;
    sprt->w  = 0x68;
    setUV0(sprt, 0, mode);
    sprt->h  = 0x56;
    sprt->y0 = y1 + y2;
    SetSprt(sprt);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT));
}

MATCH void func_800C1CD8(s32 shade) {
    POLY_FT4* poly;
    s32       bottom;
    Actor*    task;

    GFX_ADD_DRAW_MODE(GetTPage(TPAGE_DEPTH_15BIT, TPAGE_ABR_HALF, 0x340, 0x100));

    poly        = (POLY_FT4*)g_GfxPrimCursor;
    poly->tpage = GetTPage(TPAGE_DEPTH_15BIT, TPAGE_ABR_HALF, 0x340, 0x100);
    setRGB0(poly, 0x80, 0x80, 0x80);
    task = SELF(PartyMember);
    setXY2(poly, task->unk_18 - 0x28, 0, task->unk_18 + 0x40, 0);
    poly->x2 = task->unk_18 - 0x28;
    bottom   = task->gravity - 0x3C;
    poly->y2 = task->unk_1C + bottom;
    poly->x3 = task->unk_18 + 0x40;
    poly->y3 = (task->unk_1C - 0x3C) + task->gravity;
    setUV4(poly, 0, shade, 0x68, shade, 0, shade, 0x68, shade);
    SetPolyFT4(poly);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_FT4));
}
