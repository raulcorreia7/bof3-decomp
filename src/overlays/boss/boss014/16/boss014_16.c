/* boss014: one source file; the bytes show no boundary inside this image. */
#include "boss014_16.h"

static void Boss_EnemyScriptMode(s32 mode);
static void Boss_RunSample8Script(s32 mode);
static u8   Boss_RunRockyEvent(u32 mode);
static void Boss_ChooseRockyEnding(void);
static void Boss_EndRockyBattle(void);
static u8   Boss_RunSample8Event(u32 mode);
static void Boss_ChooseSample8Ending(void);
static void Boss_EndSample8Battle(void);

/* func_800C1804 */
#include "overlays/boss/shared/Boss_RunMode.inc.c"

/* func_800C1848 */
MATCH static void Boss_InitRockyScript(void) {
    Boss_StartEnemyScript(g_BossEnemyScripts, GUEST_CELL_AS(EnemyScriptCallback, Boss_EnemyScriptMode),
                          g_BossEnemyActions);
}

/* func_800C18A0 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_EnemyScriptMode.inc.c"

/* func_800C18D8 */
MATCH void Boss_DoNothing(void) {
}

/* func_800C18E0 */
MATCH static void Boss_DoNothing_800C18E0(void) {
}

/* func_800C18E8 */
MATCH static void Boss_DoNothing_800C18E8(void) {
}

/* func_800C18F0 */
MATCH void Boss_RunSample8Mode(void) {
    SYS_DISPATCH_TASK_CELL(g_BossSample8ModeHandlers, mode, g_Self);
}

/* func_800C1934 */
MATCH static void Boss_InitSample8Script(void) {
    Boss_StartEnemyScriptAction(g_BossEnemyScripts, GUEST_CELL_AS(EnemyScriptCallback, Boss_RunSample8Script),
                                D_800C1B3C);
}

/* func_800C1998 */
MATCH static void Boss_RunSample8Script(s32 mode) {
    CALL_GUEST(g_BossSample8ScriptHandlers[(u8)mode])();
}

/* func_800C19D0 */
MATCH static void Boss_DoNothing_800C19D0(void) {
}

/* func_800C19D8 */
MATCH static void Boss_DoNothing_800C19D8(void) {
}

/* func_800C19E0 */
MATCH static void Boss_DoNothing_800C19E0(void) {
}

/* func_800C19E8 */
MATCH static void Boss_InstallRockyHooks(void) {
    BOSS_INSTALL_HOOKS(GUEST_CELL(Boss_ChooseRockyEnding), GUEST_CELL(Boss_EndRockyBattle),
                       GUEST_CELL_AS(BossEventCallback, Boss_RunRockyEvent));
}

/* func_800C1A20 */
MATCH static u8 Boss_RunRockyEvent(u32 mode) {
    return 0;
}

/* func_800C1A28 */
MATCH static void Boss_ChooseRockyEnding(void) {
    if BATTLE_IS_VICTORY () {
        g_ScriptVars[0] = 0x0C;
        Battle_EndVictory();
    } else {
        Battle_EndDefeat();
    }
}

/* func_800C1A74 */
MATCH static void Boss_EndRockyBattle(void) {
    Battle_ClearActorEntry(0);
}

/* func_800C1A94 */
MATCH static void Boss_InstallSample8Hooks(void) {
    BOSS_INSTALL_HOOKS(GUEST_CELL(Boss_ChooseSample8Ending), GUEST_CELL(Boss_EndSample8Battle),
                       GUEST_CELL_AS(BossEventCallback, Boss_RunSample8Event));
}

/* func_800C1ACC */
MATCH static u8 Boss_RunSample8Event(u32 mode) {
    return 0;
}

/* func_800C1AD4 */
MATCH static void Boss_ChooseSample8Ending(void) {
    BOSS_CHOOSE_SCENARIO_ENDING(5);
}

/* func_800C1B20 */
MATCH static void Boss_EndSample8Battle(void) {
}

/* D_800C1B28 */
u8 g_BossEnemyScripts[12] = {0x02, 0x82, 0x03, 0x83, 0x04, 0x84, 0x03, 0x83, 0x02, 0x82, 0x00, 0x00};

/* D_800C1B34 */
u16 g_BossEnemyActions[8] = {0x0600, 0x0600, 0xFFFF, 0x0601, 0x0600, 0x0600, 0xFFFF, 0xFFFF};

/* D_800C1B44 */
GuestCallback g_BossModeHandlers[12] = {GUEST_CELL(Boss_InitRockyScript),        GUEST_CELL(Battle_EnemyDoNothing),
                                        GUEST_CELL(Battle_EnemyRequestStance),   GUEST_CELL(Battle_EnemyUpdateIdle),
                                        GUEST_CELL(Battle_EnemyModeStartAction), GUEST_CELL(Battle_EnemyUpdateStrike),
                                        GUEST_CELL(Battle_EnemyUpdateHit),       GUEST_CELL(Battle_EnemyUpdateCast),
                                        GUEST_CELL(Battle_EnemyUpdateAction),    GUEST_CELL(Battle_EnemyRunEscapeStep),
                                        GUEST_CELL(Battle_EnemyDoNothing),       GUEST_CELL(func_801E5288)};

/* D_800C1B74 */
GuestCallback g_BossEnemyScriptModeHandlers[3] = {GUEST_CELL(Boss_DoNothing), GUEST_CELL(Boss_DoNothing_800C18E0),
                                                  GUEST_CELL(Boss_DoNothing_800C18E8)};

/* D_800C1B80 */
GuestCallback g_BossSample8ModeHandlers[12] = {
    GUEST_CELL(Boss_InitSample8Script),      GUEST_CELL(Battle_EnemyDoNothing),
    GUEST_CELL(Battle_EnemyRequestStance),   GUEST_CELL(Battle_EnemyUpdateIdle),
    GUEST_CELL(Battle_EnemyModeStartAction), GUEST_CELL(Battle_EnemyUpdateStrike),
    GUEST_CELL(Battle_EnemyUpdateHit),       GUEST_CELL(Battle_EnemyUpdateCast),
    GUEST_CELL(Battle_EnemyUpdateAction),    GUEST_CELL(Battle_EnemyRunEscapeStep),
    GUEST_CELL(Battle_EnemyDoNothing),       GUEST_CELL(func_801E5288)};

/* D_800C1BB0 */
GuestCallback g_BossSample8ScriptHandlers[3] = {
    GUEST_CELL(Boss_DoNothing_800C19D0), GUEST_CELL(Boss_DoNothing_800C19D8), GUEST_CELL(Boss_DoNothing_800C19E0)};
