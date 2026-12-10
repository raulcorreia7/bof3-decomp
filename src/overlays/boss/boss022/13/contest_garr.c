/* boss022: one source file; the bytes show no boundary inside this image. */
#include "boss022_13.h"
#include "menu/save_data.h"

static void Boss_EnemyScriptMode(s32 mode);
static u8   Boss_RunBattleEvent(u32 mode);
static void Boss_ChooseBattleEnding(void);
static void Boss_EndBattle(void);

/* func_800C1804 */
#include "overlays/boss/shared/Boss_RunMode.inc.c"

/* func_800C1848 */
MATCH static void Boss_GarrInitEnemyScript(void) {
    EnemyBattler* work;

    work = g_BattleCurrentEnemy;
    EnemyBattler_SetScript(work, g_BossGarrEnemyScript, GUEST_CELL_AS(EnemyScriptCallback, Boss_EnemyScriptMode),
                           g_BossGarrEnemyActions);
    ACTOR_SET_MODE(BATTLE_ENEMY_MODE_ENTRANCE);
    Area_SceneSelectRecord(0x153);
    SELF(Actor)->mirror = 0;
    Script_Select(0);
}

/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_EndEntrance.inc.c"

/* func_800C18F4 */
#include "overlays/boss/shared/Boss_RunStep.inc.c"

/* func_800C1938 */
MATCH static void Boss_EndDefeat(void) {
    BOSS_END_DEFEAT();
}

/* func_800C19B8 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_EnemyScriptMode.inc.c"

/* func_800C19F0 */
MATCH static void Boss_DoNothing(void) {
}

/* func_800C19F8 */
MATCH static void Boss_DoNothing_800C19F8(void) {
}

/* func_800C1A00 */
MATCH static void Boss_DoNothing_800C1A00(void) {
}

/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_InstallBattleHooks.inc.c"

/* func_800C1A40 */
MATCH static u8 Boss_RunBattleEvent(u32 mode) {
    return 0;
}

/* func_800C1A48 */
MATCH static void Boss_ChooseBattleEnding(void) {
    g_ScriptVars[0]       = 0xC;
    g_BattlePartyOrder    = 3;
    g_SaveData.snd_bgm_id = 0x6A;
    g_BattlePartyOrder    = 3;
    g_Battle.outcome.result |= BATTLE_RESULT_NO_BGM;
    g_Battle.outcome.options &= ~BATTLE_OPT_KEEP_BGM;
    Battle_EndToArea();
}

/* func_800C1ABC */
MATCH static void Boss_EndBattle(void) {
    Battle_ShowActorEntry(0);
    SELF_SET(func_800AC754(0));
    Area_SceneSelectRecord(0xAA);
    SELF(Actor)->mirror     = 0;
    SELF(Actor)->scale_flag = 0;
    Script_Select(6);
}

/* D_800C1B18 */
u8            g_BossGarrEnemyScript[12] = {0x01, 0x81, 0x02, 0x82, 0x03, 0x83, 0x02, 0x82, 0x01, 0x81, 0x00, 0x00};
/* D_800C1B24 */
u16           g_BossGarrEnemyActions[4] = {0x0600, 0x0601, 0x0602, 0xFFFF};
/* D_800C1B2C */
GuestCallback g_BossModeHandlers[12]    = {GUEST_CELL(Boss_GarrInitEnemyScript),
                                           GUEST_CELL(Boss_EndEntrance),
                                           GUEST_CELL(Battle_EnemyRequestStance),
                                           GUEST_CELL(Battle_EnemyUpdateIdle),
                                           GUEST_CELL(Battle_EnemyModeStartAction),
                                           GUEST_CELL(Battle_EnemyUpdateStrike),
                                           GUEST_CELL(Boss_RunStep),
                                           GUEST_CELL(Battle_EnemyUpdateCast),
                                           GUEST_CELL(Battle_EnemyUpdateAction),
                                           GUEST_CELL(Battle_EnemyRunEscapeStep),
                                           GUEST_CELL(Battle_EnemyDoNothing),
                                           GUEST_CELL(func_801E5288)};
/* D_800C1B5C */
GuestCallback g_BossStepHandlers[6]     = {GUEST_CELL(Battle_EnemyEnterStep1), GUEST_CELL(Battle_EnemyUpdateDamage),
                                           GUEST_CELL(Battle_EnemyEnterStep1), GUEST_CELL(Battle_EnemyUpdateRecoil),
                                           GUEST_CELL(Boss_EndDefeat),         GUEST_CELL(Battle_EnemyRunHPChange)};

/* D_800C1B74 */
GuestCallback g_BossEnemyScriptModeHandlers[3] = {GUEST_CELL(Boss_DoNothing), GUEST_CELL(Boss_DoNothing_800C19F8),
                                                  GUEST_CELL(Boss_DoNothing_800C1A00)};
