/* boss038: one source file; the bytes show no boundary inside this image. */
#include "boss038_16.h"

/* func_800C1804 */
MATCH static void Boss_RunMode(void) {
    SYS_DISPATCH_TASK(g_BossModeHandlers, 1, g_Self);
}

#include "game/enemy.h"

static void Boss_AmmoniteRunEnemyScriptMode(u8 index);
static void Boss_EnemyScriptMode(s32 mode);
static void Boss_AmmoniteChooseBattleEnding(void);
static void Boss_DoNothing_800C1B74(void);
static u8   Boss_AmmoniteRunBattleEvent(u32 mode);
static u8   Boss_RunBattleEvent(u32 mode);
static void Boss_ChooseBattleEnding(void);
static void Boss_EndBattle(void);

/* func_800C1848 */
MATCH static void Boss_InitEnemyScript(void) {
    g_BattleCurrentEnemy->script         = g_BossEnemyScript;
    g_BattleCurrentEnemy->script_handler = Boss_AmmoniteRunEnemyScriptMode;
    g_BattleCurrentEnemy->sound_ids      = g_BossEnemyActions;
    g_BattleCurrentEnemy->turn.action_flags.value |= BATTLER_ACTION_OWN_MODE;
    SELF(PartyMember)->header.mode = 2;
    Script_AnimStepLoop();
    if (SYS_TestFlag(g_SceneFlags, 2) != 0) {
        Battle_LoadEnemyBattler((g_BattleCurrentEnemy->slot - 3) & BYTE_MASK, Battle_FindEnemySlotById(ENEMY_ID_AMMONITE_ALT) & BYTE_MASK);
    }
}

/* func_800C18EC */
MATCH static void Boss_AmmoniteRunEnemyScriptMode(u8 index) {
    g_BossAmmoniteEnemyScriptModeHandlers[index]();
}

/* func_800C1924 */
MATCH void Boss_DoNothing(void) {
}

/* func_800C192C */
MATCH void Boss_DoNothing_800C192C(void) {
}

/* func_800C1934 */
MATCH void Boss_DoNothing_800C1934(void) {
}

/* Boss_AmmoniteRunStep */
/* func_800C193C */
MATCH void Boss_AmmoniteRunStep(void) {
    SYS_DISPATCH_TASK(g_BossAmmoniteStepHandlers, 1, g_Self);
}

#include "overlays/boss/shared/Boss_SetEnemyScript.h"

/* func_800C19E4 */
MATCH static void Boss_EnemyScriptMode(s32 mode) {
    g_BossEnemyScriptModeHandlers[(u8)mode]();
}

/* func_800C1A1C */
MATCH void Boss_DoNothing_800C1A1C(void) {
}

/* func_800C1A24 */
MATCH void Boss_DoNothing_800C1A24(void) {
}

/* func_800C1A2C */
MATCH void Boss_DoNothing_800C1A2C(void) {
}

/* func_800C1A34 */
MATCH void Boss_AmmoniteInstallBattleHooks(void) {
    g_Battle.choose_ending_hook = Boss_AmmoniteChooseBattleEnding;
    g_Battle.end_hook           = Boss_DoNothing_800C1B74;
    g_Battle.boss_event_hook    = Boss_AmmoniteRunBattleEvent;
    g_Battle.target_selector    = BATTLE_TARGET_ENEMY_SIDE;
    SELF_SET(&g_BattleEnemyBattlers[7]);
    Battle_CenterCamera();
    g_AreaScrollTargetCoordX.fixed = g_AreaEncounterPlacement.origin.x.fixed + (SELF(PartyMember)->pos.x.fixed - g_AreaEncounterPlacement.origin.x.fixed) / 2;
    g_AreaScrollTargetCoordY.fixed = g_AreaEncounterPlacement.origin.y.fixed + (SELF(PartyMember)->pos.y.fixed - g_AreaEncounterPlacement.origin.y.fixed) / 2;
    g_AreaCameraSpeed              = 0x20;
}

/* func_800C1B08 */
MATCH static u8 Boss_AmmoniteRunBattleEvent(u32 mode) {
    return 0;
}

#include "scenario/state.h"

/* func_800C1B10 */
MATCH static void Boss_AmmoniteChooseBattleEnding(void) {
    if (g_Battle.outcome.result & BATTLE_RESULT_VICTORY) {
        g_ScriptVars[0]      = 5;
        g_ScenarioState.step = 0x20;
        g_SndBGMId           = 0x77;
        Battle_EndVictory();
        return;
    }
    Battle_EndDefeat();
}

/* func_800C1B74 */
MATCH static void Boss_DoNothing_800C1B74(void) {
}

#include "overlays/boss/shared/Boss_InstallBattleHooks.h"

MATCH static u8 Boss_RunBattleEvent(u32 mode) {
    return 0;
}

#include "overlays/boss/shared/Boss_ChooseBattleEnding.h"

MATCH static void Boss_EndBattle(void) {
}

u8 g_BossEnemyScript[12] = {0x00, 0x00, 0x01, 0x01, 0x02, 0x02, 0x03, 0x03, 0x00, 0x00, 0x00, 0x00};

u16 g_BossEnemyActions[4] = {0x0600, 0x0602, 0x0601, 0xFFFF};

Callback g_BossModeHandlers[12] = {Boss_InitEnemyScript, Battle_EnemyDoNothing, Battle_EnemyRequestStance, Battle_EnemyRunIdle,       Battle_EnemyModeStartAction, Battle_EnemyRunStrike,
                                   Battle_EnemyRunHit,   Battle_EnemyRunCast,   Battle_EnemyRunAction,     Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,       func_801E5288};

Callback g_BossAmmoniteEnemyScriptModeHandlers[3] = {Boss_DoNothing, Boss_DoNothing_800C192C, Boss_DoNothing_800C1934};

Callback g_BossAmmoniteStepHandlers[12] = {Boss_SetEnemyScript, Battle_EnemyDoNothing, Battle_EnemyRequestStance, Battle_EnemyRunIdle,       Battle_EnemyModeStartAction, Battle_EnemyRunStrike,
                                           Battle_EnemyRunHit,  Battle_EnemyRunCast,   Battle_EnemyRunAction,     Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,       func_801E5288};

Callback g_BossEnemyScriptModeHandlers[3] = {Boss_DoNothing_800C1A1C, Boss_DoNothing_800C1A24, Boss_DoNothing_800C1A2C};
