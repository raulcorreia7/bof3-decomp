/* boss002: one source file; the bytes show no boundary inside this image. */
#include "boss002_16.h"
#include "menu/save_data.h"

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
#include "overlays/boss/shared/Boss_RunMode.inc.c"

/* func_800C1848 */
MATCH static void Boss_InitEnemyScript(void) {
    Boss_StartEnemyScript(D_800C1F9C, Boss_EnemyScriptMode, D_800C1FAC);
}

/* func_800C18A0 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_RunStep.inc.c"

MATCH static void func_800C18E4(void) {
    Script_Select(6);
    SELF(Actor)->header.step++;
}

MATCH static void func_800C191C(void) {
    u8* record;
    u8* flags;
    s32 index;

    Script_AnimStepOnce();
    index  = (u8)Battle_FindActorByEntry(0);
    record = &g_Actors[index].interaction_flags;
    if (!Actor_Run(record, 0, -0xE, 0x40, -0x400, 0xFF, 0)) {
        Battle_ClearSlotPending(SELF(Actor)->vars[2]);
        flags = &g_Battle.outcome.result;
        *flags |= BATTLE_RESULT_VICTORY;
        func_800ACFF4();
    }
}

/* func_800C19C8 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_EnemyScriptMode.inc.c"

MATCH static void func_800C1A00(void) {
    EnemyBattler* work;

    work = g_BattleCurrentEnemy;
    if (work->hp == 65535) {
        g_Battle.action_type = 3;
        SELF(Actor)->vars[1] = 0;
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_ENEMY, 2));
    }
}

MATCH static void func_800C1A4C(void) {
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
MATCH static void Boss_DoNothing_800C1AA0(void) {
}

/* func_800C1AA8 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_UpdateModeEnemy2.inc.c"

/* func_800C1AEC */
MATCH static void Boss_InitEnemyScriptEnemy2(void) {
    Boss_StartEnemyScript(D_800C1F9C, Boss_EnemyScriptModeEnemy2, D_800C1FAC);
}

/* func_800C1B44 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_UpdateStepEnemy2.inc.c"

/* func_800C1B88 */
MATCH static void Boss_EndDefeat(void) {
    BOSS_END_DEFEAT();
}

/* func_800C1C08 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_EnemyScriptModeEnemy2.inc.c"

/* func_800C1C40 */
MATCH void Boss_DoNothing(void) {
}

/* func_800C1C48 */
MATCH static void Boss_DoNothing_800C1C48(void) {
}

/* func_800C1C50 */
MATCH static void Boss_DoNothing_800C1C50(void) {
}

/* func_800C1C58 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_UpdateModeEnemy3.inc.c"

/* func_800C1C9C */
MATCH static void Boss_InitEnemyActionEnemy3(void) {
    Boss_StartEnemyScriptAction(D_800C1F9C, Boss_EnemyScriptModeEnemy3, D_800C1FB4);
}

/* func_800C1D00 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_EnemyScriptModeEnemy3.inc.c"

/* func_800C1D38 */
MATCH static void Boss_DoNothing_800C1D38(void) {
}

/* func_800C1D40 */
MATCH static void Boss_DoNothing_800C1D40(void) {
}

/* func_800C1D48 */
MATCH static void Boss_DoNothing_800C1D48(void) {
}

/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_InstallBattleHooks.inc.c"

/* func_800C1D88 */
MATCH static u8 Boss_RunBattleEvent(u32 mode) {
    if ((u8)mode == 0) {
        if BATTLE_IS_VICTORY () {
            g_UIPanelMode = 2;
            UI_MessageStartArea(MSG_BOSS002_025);
        }
    }
    return 0;
}

/* func_800C1DD4 */
MATCH static void Boss_ChooseBattleEnding(void) {
    if (FIELD(u32, &g_Battle.outcome.result, 0x0) & 0x6) {
        Battle_ClearActorEntry(0);
        g_ScriptVars[0]       = 0x24;
        g_SaveData.snd_bgm_id = 0x1B;
        Battle_EndVictory();
    } else {
        Battle_EndDefeat();
    }
}

/* func_800C1E34 */
MATCH static void Boss_EndBattle(void) {
}

/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_InstallBattleHooksSet2.inc.c"

/* func_800C1E74 */
MATCH static u8 Boss_RunBattleEventSet2(u32 mode) {
    return 0;
}

/* func_800C1E7C */
MATCH static void Boss_ChooseBattleEndingSet2(void) {
    if (FIELD(u32, &g_Battle.outcome.result, 0x0) & 0x6) {
        Battle_CopyActorEntry(0, (PartyMember*)g_BattleEnemyBattlers, 0);
        g_ScriptVars[0]       = 0x6D;
        g_SaveData.snd_bgm_id = 0x18;
        Battle_EndVictory();
    } else {
        Battle_EndDefeat();
    }
}

/* func_800C1EE8 */
MATCH static void Boss_EndBattleSet2(void) {
    Battle_ShowActorEntry(0);
}

/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_InstallBattleHooksSet3.inc.c"

/* func_800C1F40 */
MATCH static u8 Boss_RunBattleEventSet3(u32 mode) {
    return 0;
}

/* func_800C1F48 */
MATCH static void Boss_ChooseBattleEndingSet3(void) {
    if (g_Battle.outcome.result & BATTLE_RESULT_VICTORY) {
        g_ScenarioState.sub_step = 5;
        Battle_EndVictory();
    } else {
        Battle_EndDefeat();
    }
}

/* func_800C1F94 */
MATCH static void Boss_EndBattleSet3(void) {
}

u8 D_800C1F9C[16] = {0x00, 0x00, 0x01, 0x01, 0x03, 0x03, 0x08, 0x08, 0x00, 0x00, 0x05, 0x06, 0x07, 0x00, 0x00, 0x00};

u16 D_800C1FAC[4] = {0x0600, 0x0600, 0xFFFF, 0x0601};

u16 D_800C1FB4[4] = {0x0600, 0x0600, 0xFFFF, 0xFFFF};

/* D_800C1FBC */
Callback g_BossModeHandlers[12] = {Boss_InitEnemyScript,  Battle_EnemyDoNothing,  Battle_EnemyRequestStance, Battle_EnemyUpdateIdle, Battle_EnemyModeStartAction, Battle_EnemyUpdateStrike,
                                   Battle_EnemyUpdateHit, Battle_EnemyUpdateCast, Battle_EnemyUpdateAction,  Boss_RunStep,           Battle_EnemyDoNothing,       func_801E5288};

/* D_800C1FEC */
Callback g_BossStepHandlers[2]            = {func_800C18E4, func_800C191C};
/* D_800C1FF4 */
Callback g_BossEnemyScriptModeHandlers[3] = {func_800C1A00, func_800C1A4C, Boss_DoNothing_800C1AA0};

/* D_800C2000 */
Callback g_BossModeEnemy2Handlers[12] = {Boss_InitEnemyScriptEnemy2,  Battle_EnemyDoNothing,     Battle_EnemyRequestStance, Battle_EnemyUpdateIdle,
                                         Battle_EnemyModeStartAction, Battle_EnemyUpdateStrike,  Boss_UpdateStepEnemy2,     Battle_EnemyUpdateCast,
                                         Battle_EnemyUpdateAction,    Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,     func_801E5288};

/* D_800C2030 */
Callback g_BossEnemy2StepHandlers[6] = {Battle_EnemyEnterStep1, Battle_EnemyUpdateDamage, Battle_EnemyEnterStep1, Battle_EnemyUpdateRecoil, Boss_EndDefeat, Battle_EnemyRunHPChange};

/* D_800C2048 */
Callback g_BossEnemyScriptEnemy2ModeHandlers[3] = {Boss_DoNothing, Boss_DoNothing_800C1C48, Boss_DoNothing_800C1C50};

/* D_800C2054 */
Callback g_BossEnemy3ModeHandlers[12] = {Boss_InitEnemyActionEnemy3,  Battle_EnemyDoNothing,     Battle_EnemyRequestStance, Battle_EnemyUpdateIdle,
                                         Battle_EnemyModeStartAction, Battle_EnemyUpdateStrike,  Battle_EnemyUpdateHit,     Battle_EnemyUpdateCast,
                                         Battle_EnemyUpdateAction,    Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,     func_801E5288};

/* D_800C2084 */
Callback g_BossEnemyScriptEnemy3ModeHandlers[3] = {Boss_DoNothing_800C1D38, Boss_DoNothing_800C1D40, Boss_DoNothing_800C1D48};
