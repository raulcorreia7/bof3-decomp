/* boss002: one source file; the bytes show no boundary inside this image. */
#include "boss002_16.h"

static void Boss_EnemyScriptMode(s32 mode);
static void Boss_EnemyScriptModeEnemy2(s32 mode);
static void Boss_EnemyScriptModeEnemy3(s32 mode);
static u8   Boss_RunBattleEvent(u32 mode);
static void Boss_ChooseBattleEnding(void);
static void Boss_EndBattle(void);
static u8   Boss_RunBattleEventSet2(u32 mode);
static void Boss_ChooseBattleEndingSet2(void);
static void Boss_EndBattleSet2(void);
static u8   Boss_RunBattleEventSet3(u32 mode);
static void Boss_ChooseBattleEndingSet3(void);
static void Boss_EndBattleSet3(void);

/* func_800C1804 */
MATCH static void Boss_RunMode(void) {
    SYS_DISPATCH_TASK(g_BossModeHandlers, 1, g_Self);
}

/* func_800C1848 */
MATCH static void Boss_InitEnemyScript(void) {
    Boss_StartEnemyScript(D_800C1F9C, Boss_EnemyScriptMode, D_800C1FAC);
}

/* func_800C18A0 */
MATCH static void Boss_RunStep(void) {
    SYS_DISPATCH_TASK(g_BossStepHandlers, 2, g_Self);
}

MATCH void func_800C18E4(void) {
    Script_Select(6);
    SELF(Actor)->header.step++;
}

MATCH void func_800C191C(void) {
    u8* record;
    u8* flags;
    s32 index;

    Script_AnimStepOnce();
    index  = (u8)Battle_FindActorByEntry(0);
    record = &g_Actors[index].interaction_flags;
    if (!Actor_RunWord(record, 0, -0xE, 0x40, -0x400, 0xFF, 0)) {
        Battle_ClearSlotPending(SELF(Actor)->work[2]);
        flags = &g_Battle.outcome.result;
        *flags |= BATTLE_RESULT_VICTORY;
        func_800ACFF4();
    }
}

/* func_800C19C8 */
MATCH static void Boss_EnemyScriptMode(s32 mode) {
    g_BossEnemyScriptModeHandlers[(u8)mode]();
}

MATCH void func_800C1A00(void) {
    EnemyBattler* work;

    work = g_BattleCurrentEnemy;
    if (work->hp == 65535) {
        g_Battle.action_type = 3;
        SELF(Actor)->work[1] = 0;
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_ENEMY, 2));
    }
}

MATCH void func_800C1A4C(void) {
    EnemyBattler* work;
    u8*           flags;
    u32           limit;
    s32           remaining;

    work      = g_BattleCurrentEnemy;
    remaining = work->hp - work->turn.hp_change;
    limit     = work->stats.max_hp >> 2;
    if (!((s32)limit < remaining)) {
        flags = &g_Battle.boss_flags;
        *flags |= 1;
        work->hp = 65535;
    }
}

/* func_800C1AA0 */
MATCH void Boss_DoNothing_800C1AA0(void) {
}

/* func_800C1AA8 */
MATCH static void Boss_RunModeEnemy2(void) {
    SYS_DISPATCH_TASK(g_BossModeEnemy2Handlers, 1, g_Self);
}

/* func_800C1AEC */
MATCH static void Boss_InitEnemyScriptEnemy2(void) {
    Boss_StartEnemyScript(D_800C1F9C, Boss_EnemyScriptModeEnemy2, D_800C1FAC);
}

/* func_800C1B44 */
MATCH static void Boss_RunStepEnemy2(void) {
    SYS_DISPATCH_TASK(g_BossEnemy2StepHandlers, 2, g_Self);
}

MATCH static void Boss_EndDefeat(void) {
    BOSS_END_DEFEAT();
}

/* func_800C1C08 */
MATCH static void Boss_EnemyScriptModeEnemy2(s32 mode) {
    g_BossEnemyScriptEnemy2ModeHandlers[(u8)mode]();
}

/* func_800C1C40 */
MATCH void Boss_DoNothing(void) {
}

/* func_800C1C48 */
MATCH void Boss_DoNothing_800C1C48(void) {
}

/* func_800C1C50 */
MATCH void Boss_DoNothing_800C1C50(void) {
}

/* func_800C1C58 */
MATCH static void Boss_RunModeEnemy3(void) {
    SYS_DISPATCH_TASK(g_BossEnemy3ModeHandlers, 1, g_Self);
}

/* func_800C1C9C */
MATCH static void Boss_InitEnemyActionEnemy3(void) {
    Boss_StartEnemyScriptAction(D_800C1F9C, Boss_EnemyScriptModeEnemy3, D_800C1FB4);
}

/* func_800C1D00 */
MATCH static void Boss_EnemyScriptModeEnemy3(s32 mode) {
    g_BossEnemyScriptEnemy3ModeHandlers[(u8)mode]();
}

/* func_800C1D38 */
MATCH void Boss_DoNothing_800C1D38(void) {
}

/* func_800C1D40 */
MATCH void Boss_DoNothing_800C1D40(void) {
}

/* func_800C1D48 */
MATCH void Boss_DoNothing_800C1D48(void) {
}

#include "overlays/boss/shared/Boss_InstallBattleHooks.h"

MATCH static u8 Boss_RunBattleEvent(u32 mode) {
    if ((u8)mode == 0) {
        if BATTLE_IS_VICTORY () {
            g_UIPanelMode = 2;
            UI_MessageStartArea(MSG_BOSS002_025);
        }
    }
    return 0;
}

MATCH static void Boss_ChooseBattleEnding(void) {
    if (FIELD(u32, &g_Battle.outcome.result, 0x0) & 0x6) {
        func_800AC934(0);
        g_ScriptVars[0] = 0x24;
        g_SndBGMId      = 0x1B;
        Battle_EndVictory();
    } else {
        Battle_EndDefeat();
    }
}

MATCH static void Boss_EndBattle(void) {
}

#include "overlays/boss/shared/Boss_InstallBattleHooksSet2.h"

MATCH static u8 Boss_RunBattleEventSet2(u32 mode) {
    return 0;
}

MATCH static void Boss_ChooseBattleEndingSet2(void) {
    if (FIELD(u32, &g_Battle.outcome.result, 0x0) & 0x6) {
        Battle_CopyActorEntry(0, (PartyMember*)g_BattleEnemyBattlers, 0);
        g_ScriptVars[0] = 0x6D;
        g_SndBGMId      = 0x18;
        Battle_EndVictory();
    } else {
        Battle_EndDefeat();
    }
}

MATCH static void Boss_EndBattleSet2(void) {
    Battle_ShowActorEntry(0);
}

#include "overlays/boss/shared/Boss_InstallBattleHooksSet3.h"

MATCH static u8 Boss_RunBattleEventSet3(u32 mode) {
    return 0;
}

MATCH static void Boss_ChooseBattleEndingSet3(void) {
    if (g_Battle.outcome.result & BATTLE_RESULT_VICTORY) {
        g_ScenarioState.step = 5;
        Battle_EndVictory();
    } else {
        Battle_EndDefeat();
    }
}

MATCH static void Boss_EndBattleSet3(void) {
}

u8 D_800C1F9C[16] = {0x00, 0x00, 0x01, 0x01, 0x03, 0x03, 0x08, 0x08, 0x00, 0x00, 0x05, 0x06, 0x07, 0x00, 0x00, 0x00};

u16 D_800C1FAC[4] = {0x0600, 0x0600, 0xFFFF, 0x0601};

u16 D_800C1FB4[4] = {0x0600, 0x0600, 0xFFFF, 0xFFFF};

Callback g_BossModeHandlers[12] = {Boss_InitEnemyScript, Battle_EnemyDoNothing, Battle_EnemyRequestStance, Battle_EnemyRunIdle, Battle_EnemyModeStartAction, Battle_EnemyRunStrike,
                                   Battle_EnemyRunHit,   Battle_EnemyRunCast,   Battle_EnemyRunAction,     Boss_RunStep,        Battle_EnemyDoNothing,       func_801E5288};

Callback g_BossStepHandlers[2]            = {func_800C18E4, func_800C191C};
Callback g_BossEnemyScriptModeHandlers[3] = {func_800C1A00, func_800C1A4C, Boss_DoNothing_800C1AA0};

Callback g_BossModeEnemy2Handlers[12] = {Boss_InitEnemyScriptEnemy2, Battle_EnemyDoNothing, Battle_EnemyRequestStance, Battle_EnemyRunIdle,       Battle_EnemyModeStartAction, Battle_EnemyRunStrike,
                                         Boss_RunStepEnemy2,         Battle_EnemyRunCast,   Battle_EnemyRunAction,     Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,       func_801E5288};

Callback g_BossEnemy2StepHandlers[6] = {Battle_EnemyEnterStep1, Battle_EnemyRunDamage, Battle_EnemyEnterStep1, Battle_EnemyRunRecoil, Boss_EndDefeat, Battle_EnemyRunHPChange};

Callback g_BossEnemyScriptEnemy2ModeHandlers[3] = {Boss_DoNothing, Boss_DoNothing_800C1C48, Boss_DoNothing_800C1C50};

Callback g_BossEnemy3ModeHandlers[12] = {Boss_InitEnemyActionEnemy3, Battle_EnemyDoNothing, Battle_EnemyRequestStance, Battle_EnemyRunIdle,       Battle_EnemyModeStartAction, Battle_EnemyRunStrike,
                                         Battle_EnemyRunHit,         Battle_EnemyRunCast,   Battle_EnemyRunAction,     Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,       func_801E5288};

Callback g_BossEnemyScriptEnemy3ModeHandlers[3] = {Boss_DoNothing_800C1D38, Boss_DoNothing_800C1D40, Boss_DoNothing_800C1D48};
