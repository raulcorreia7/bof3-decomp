/* boss008: one source file; the bytes show no boundary inside this image. */
#include "boss008_16.h"

static void Boss_EnemyScriptMode(s32 mode);
static void func_800C236C(u8 phase);
static void Boss_EnemyScriptModeEnemy2(s32 mode);
static void Boss_EnemyScriptModeEnemy3(s32 mode);
static void Boss_EnemyScriptModeEnemy4(s32 mode);
static u8   Boss_RunBattleEvent(u32 mode);
static void Boss_ChooseBattleEnding(void);
static void Boss_EndBattle(void);
static u8   Boss_RunBattleEventSet2(u32 mode);
static void Boss_ChooseBattleEndingSet2(void);
static void Boss_EndBattleSet2(void);
static u8   Boss_RunBattleEventSet3(u32 mode);
static void Boss_ChooseBattleEndingSet3(void);
static void Boss_EndBattleSet3(void);
static void Boss_ChooseBattleEndingSet4(void);
static void Boss_EndBattleSet4(void);
static u8   Boss_RunBattleEventSet4(u32 mode);

/* func_800C1804 */
#include "overlays/boss/shared/Boss_RunMode.inc.c"

/* func_800C1848 */
MATCH static void Boss_InitEnemyScript(void) {
    Boss_StartEnemyScript(D_800C264C, Boss_EnemyScriptMode, D_800C2658);
}

/* func_800C18A0 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_RunStep.inc.c"

MATCH static void func_800C18E4(void) {
    SYS_DISPATCH_TASK(D_800C26A8, sub_step, g_Self);
}

MATCH static void func_800C1928(void) {
    SYS_DISPATCH_TASK(D_800C26B0, variant, g_Self);
}

MATCH static void func_800C196C(void) {
    SELF(PartyMember)->arg.count = 0x40;
    SELF(PartyMember)->timer     = 64;
    SND_SEPlay(EMI_SE_ID(SND_BANK_ENEMY, 1));
    SELF(PartyMember)->pick.vars++;
}

MATCH static void func_800C19C0(void) {
    s32 index;
    u32 b0;
    u32 b1;
    u32 b2;
    u32 color;

    if (SELF(PartyMember)->arg.count == SELF(PartyMember)->timer) {
        index = g_BattleCurrentEnemy->unk_F0 - 8;
        b0    = D_800C2640[index].r >> 3;
        b1    = D_800C2640[index].g >> 3;
        b2    = D_800C2640[index].b >> 3;
        color = (b0 << 10) + (b1 << 5);
        func_801D9DBC(0, 0, 11, b2 | color, 1);
        SELF(PartyMember)->timer >>= 1;
    } else {
        SELF(PartyMember)->arg.count -= 1;
    }
    if (SELF(PartyMember)->arg.count == 0) {
        SELF(PartyMember)->pick.vars += 1;
    }
}

MATCH static void func_800C1AB4(void) {
    PartyMember* work;
    PartyMember* spad;

    func_800C236C(SELF(PartyMember)->arg.count);
    work = SELF(PartyMember);
    if (work->arg.count == 0x30) {
        work->unk_48  = 2;
        spad          = SELF(PartyMember);
        spad->scale.x = COORD_ONE;
        spad->scale.y = COORD_ONE;
        SND_SEPlay(EMI_SE_ID(SND_BANK_ENEMY, 2));
        SELF(PartyMember)->pick.vars++;
    } else {
        work->arg.count += 4;
    }
}

MATCH static void func_800C1B48(void) {
    u32 value;
    u32 value2;
    u8  value3;

    func_800C236C(SELF(PartyMember)->arg.count);
    value3 = SELF(PartyMember)->arg.count;
    if (value3 == 0) {
        SELF(PartyMember)->unk_48 = 0;
        Area_SceneSelectRecord(0x83);
        Script_Select(0U);
        Battle_DefeatEnemy();
        SELF(PartyMember)->header.flags &= ~ACTOR_FLAG_HIDDEN;
        SELF(PartyMember)->header.mode = 6;
        SELF(PartyMember)->header.step = 4;
        SELF(PartyMember)->sub.sub_step += 1;
        SELF(PartyMember)->pick.vars = 0;
        return;
    }
    SELF(PartyMember)->arg.count = value3 - 4;
    value                        = SELF(PartyMember)->scale.x;
    if ((s32)value > 0) {
        SELF(PartyMember)->scale.x = value - 0x2000;
    } else {
        SELF(PartyMember)->scale.x = 0;
    }
    value2 = SELF(PartyMember)->scale.y;
    if ((s32)value2 > 0) {
        SELF(PartyMember)->scale.y = value2 - 0x2000;
        return;
    }
    SELF(PartyMember)->scale.y = 0;
}

/* Boss_StepScriptAnimation */
/* func_800C1C68 */
MATCH void Boss_StepScriptAnimation(void) {
    Script_AnimStepLoop();
}

/* func_800C1C88 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_EnemyScriptMode.inc.c"

/* func_800C1CC0 */
MATCH void Boss_DoNothing(void) {
}

/* func_800C1CC8 */
MATCH static void Boss_DoNothing_800C1CC8(void) {
}

/* func_800C1CD0 */
MATCH static void Boss_DoNothing_800C1CD0(void) {
}

/* func_800C1CD8 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_UpdateModeEnemy2.inc.c"

/* func_800C1D1C */
MATCH static void Boss_InitEnemyScriptEnemy2(void) {
    Boss_StartEnemyScript(D_800C264C, Boss_EnemyScriptModeEnemy2, D_800C2658);
}

/* func_800C1D74 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_EnemyScriptModeEnemy2.inc.c"

/* func_800C1DAC */
MATCH static void Boss_DoNothing_800C1DAC(void) {
}

/* func_800C1DB4 */
MATCH static void Boss_DoNothing_800C1DB4(void) {
}

/* func_800C1DBC */
MATCH static void Boss_DoNothing_800C1DBC(void) {
}

/* func_800C1DC4 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_UpdateModeEnemy3.inc.c"

/* func_800C1E08 */
MATCH static void Boss_InitEnemyScriptEnemy3(void) {
    Boss_StartEnemyScript(D_800C264C, Boss_EnemyScriptModeEnemy3, D_800C2658);
}

/* func_800C1E60 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_EnemyScriptModeEnemy3.inc.c"

/* func_800C1E98 */
MATCH static void Boss_DoNothing_800C1E98(void) {
}

/* func_800C1EA0 */
MATCH static void Boss_DoNothing_800C1EA0(void) {
}

/* func_800C1EA8 */
MATCH static void Boss_DoNothing_800C1EA8(void) {
}

/* func_800C1EB0 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_UpdateModeEnemy4.inc.c"

/* func_800C1EF4 */
MATCH static void Boss_InitEnemyScriptEnemy4(void) {
    Boss_StartEnemyScript(D_800C264C, Boss_EnemyScriptModeEnemy4, D_800C2658);
}

/* func_800C1F4C */
MATCH static void Boss_EnemyScriptModeEnemy4(s32 mode) {
    g_BossEnemyScriptEnemy4ModeHandlers[(u8)mode]();
}

/* func_800C1F84 */
MATCH static void Boss_DoNothing_800C1F84(void) {
}

/* func_800C1F8C */
MATCH static void Boss_DoNothing_800C1F8C(void) {
}

/* func_800C1F94 */
MATCH static void Boss_DoNothing_800C1F94(void) {
}

/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_InstallBattleHooks.inc.c"

/* func_800C1FD4 */
MATCH static u8 Boss_RunBattleEvent(u32 mode) {
    return 0;
}

/* func_800C1FDC */
MATCH static void Boss_ChooseBattleEnding(void) {
    if BATTLE_IS_VICTORY () {
        g_ScriptVars[0] = 0x11;
        Battle_EndVictory();
    } else {
        Battle_EndDefeat();
    }
}

/* func_800C2028 */
MATCH static void Boss_EndBattle(void) {
    BOSS008_END_BATTLE_BEGIN(0);
    BOSS008_END_BATTLE_END();
}

/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_InstallBattleHooksSet2.inc.c"

/* func_800C20C0 */
MATCH static u8 Boss_RunBattleEventSet2(u32 mode) {
    return 0;
}

/* func_800C20C8 */
MATCH static void Boss_ChooseBattleEndingSet2(void) {
    if BATTLE_IS_VICTORY () {
        g_ScriptVars[0] = 0x20;
        Battle_EndVictory();
    } else {
        Battle_EndDefeat();
    }
}

/* func_800C2114 */
MATCH static void Boss_EndBattleSet2(void) {
    BOSS008_END_BATTLE_BEGIN(1);
    SELF(PartyMember)->unk_2A = 1;
    BOSS008_END_BATTLE_END();
}

/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_InstallBattleHooksSet3.inc.c"

/* func_800C21BC */
MATCH static u8 Boss_RunBattleEventSet3(u32 mode) {
    return 0;
}

/* func_800C21C4 */
MATCH static void Boss_ChooseBattleEndingSet3(void) {
    if BATTLE_IS_VICTORY () {
        g_ScriptVars[0] = 0x30;
        Battle_EndVictory();
    } else {
        Battle_EndDefeat();
    }
}

/* func_800C2210 */
MATCH static void Boss_EndBattleSet3(void) {
    BOSS008_END_BATTLE_BEGIN(2);
    SELF(PartyMember)->unk_2A = 1;
    BOSS008_END_BATTLE_END();
}

/* func_800C2280 */
MATCH static void Boss_InstallBattleHooksSet4(void) {
    g_Battle.choose_ending_hook = Boss_ChooseBattleEndingSet4;
    g_Battle.end_hook           = Boss_EndBattleSet4;
    g_Battle.boss_event_hook    = Boss_RunBattleEventSet4;
}

/* func_800C22B8 */
MATCH static u8 Boss_RunBattleEventSet4(u32 mode) {
    return 0;
}

/* func_800C22C0 */
MATCH static void Boss_ChooseBattleEndingSet4(void) {
    if BATTLE_IS_VICTORY () {
        g_ScriptVars[0] = 0x44;
        Battle_EndVictory();
    } else {
        Battle_EndDefeat();
    }
}

/* func_800C230C */
MATCH static void Boss_EndBattleSet4(void) {
    BOSS008_END_BATTLE_BEGIN(3);
    BOSS008_END_BATTLE_END();
}

/* Draws a 64-triangle ring of radius phase around the current enemy, white at its centre and the enemy type's D_800C2640 colour at the rim. */
MATCH static void func_800C236C(u8 phase) {
    s32           ring[64][2];
    EnemyBattler* enemy;
    POLY_G3*      prim;
    u8            i;
    s32           next;

    i = 0;
    do {
        ring[i][0] = FIXED_MUL(rsin(i << 7), phase);
        ring[i][1] = FIXED_MUL(rcos(i << 7), phase);
        i++;
    } while (i < ARRAY_COUNT(ring));

    GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_EFFECT, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 0x3C0, 0));
    i = 0;
    do {
        prim = GFX_CURSOR(POLY_G3);
        SetPolyG3(prim);
        setRGB0(prim, 0xFF, 0xFF, 0xFF);
        setRGB1(prim, D_800C2640[g_BattleCurrentEnemy->unk_F0 - 8].r, D_800C2640[g_BattleCurrentEnemy->unk_F0 - 8].g, D_800C2640[g_BattleCurrentEnemy->unk_F0 - 8].b);
        setRGB2(prim, D_800C2640[g_BattleCurrentEnemy->unk_F0 - 8].r, D_800C2640[g_BattleCurrentEnemy->unk_F0 - 8].g, D_800C2640[g_BattleCurrentEnemy->unk_F0 - 8].b);
        enemy = SELF(EnemyBattler);
        next  = (i + 1) & 0x1F;
        setXY3(prim, enemy->screen_x, enemy->screen_y, enemy->screen_x + ring[i][0], enemy->screen_y + ring[i][1], enemy->screen_x + ring[next][0], enemy->screen_y + ring[next][1]);
        SetSemiTrans(prim, 1);
        GFX_AddPrim(GFX_LAYER_EFFECT, sizeof(POLY_G3));
        i++;
    } while (i < ARRAY_COUNT(ring));
}

RGBU8 D_800C2640[4] = {{0xBF, 0xFF, 0xBF}, {0xFF, 0xBF, 0xFF}, {0xFF, 0xBF, 0xBF}, {0xFF, 0xFF, 0xBF}};

u8 D_800C264C[12] = {0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x00, 0x01, 0x00, 0x00};

u16 D_800C2658[4] = {0x0600, 0x0600, 0xFFFF, 0xFFFF};

/* D_800C2660 */
Callback g_BossModeHandlers[12] = {Boss_InitEnemyScript, Battle_EnemyDoNothing,  Battle_EnemyRequestStance, Battle_EnemyUpdateIdle,    Battle_EnemyModeStartAction, Battle_EnemyUpdateStrike,
                                   Boss_RunStep,         Battle_EnemyUpdateCast, Battle_EnemyUpdateAction,  Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,       func_801E5288};

/* D_800C2690 */
Callback g_BossStepHandlers[6] = {Battle_EnemyEnterStep1, Battle_EnemyUpdateDamage, Battle_EnemyEnterStep1, Battle_EnemyUpdateRecoil, func_800C18E4, Battle_EnemyRunHPChange};

Callback D_800C26A8[2]                    = {func_800C1928, Boss_StepScriptAnimation};
Callback D_800C26B0[4]                    = {func_800C196C, func_800C19C0, func_800C1AB4, func_800C1B48};
/* D_800C26C0 */
Callback g_BossEnemyScriptModeHandlers[3] = {Boss_DoNothing, Boss_DoNothing_800C1CC8, Boss_DoNothing_800C1CD0};

/* D_800C26CC */
Callback g_BossModeEnemy2Handlers[12] = {Boss_InitEnemyScriptEnemy2, Battle_EnemyDoNothing, Battle_EnemyRequestStance, Battle_EnemyUpdateIdle,   Battle_EnemyModeStartAction,
                                         Battle_EnemyUpdateStrike,   Boss_RunStep,          Battle_EnemyUpdateCast,    Battle_EnemyUpdateAction, Battle_EnemyRunEscapeStep,
                                         Battle_EnemyDoNothing,      func_801E5288};

/* D_800C26FC */
Callback g_BossEnemyScriptEnemy2ModeHandlers[3] = {Boss_DoNothing_800C1DAC, Boss_DoNothing_800C1DB4, Boss_DoNothing_800C1DBC};

/* D_800C2708 */
Callback g_BossEnemy3ModeHandlers[12] = {Boss_InitEnemyScriptEnemy3, Battle_EnemyDoNothing, Battle_EnemyRequestStance, Battle_EnemyUpdateIdle,   Battle_EnemyModeStartAction,
                                         Battle_EnemyUpdateStrike,   Boss_RunStep,          Battle_EnemyUpdateCast,    Battle_EnemyUpdateAction, Battle_EnemyRunEscapeStep,
                                         Battle_EnemyDoNothing,      func_801E5288};

/* D_800C2738 */
Callback g_BossEnemyScriptEnemy3ModeHandlers[3] = {Boss_DoNothing_800C1E98, Boss_DoNothing_800C1EA0, Boss_DoNothing_800C1EA8};

/* D_800C2744 */
Callback g_BossEnemy4ModeHandlers[12] = {Boss_InitEnemyScriptEnemy4, Battle_EnemyDoNothing, Battle_EnemyRequestStance, Battle_EnemyUpdateIdle,   Battle_EnemyModeStartAction,
                                         Battle_EnemyUpdateStrike,   Boss_RunStep,          Battle_EnemyUpdateCast,    Battle_EnemyUpdateAction, Battle_EnemyRunEscapeStep,
                                         Battle_EnemyDoNothing,      func_801E5288};

/* D_800C2774 */
Callback g_BossEnemyScriptEnemy4ModeHandlers[3] = {Boss_DoNothing_800C1F84, Boss_DoNothing_800C1F8C, Boss_DoNothing_800C1F94};
