/* boss040: one source file; the bytes show no boundary inside this image. */
#include "boss040_16.h"

static void Boss_EnemyScriptMode(s32 mode);
static void Boss_RunHugeSlugScript(s32 mode);
static u8   Boss_RunSample2Event(u32 mode);
static void Boss_ChooseSample2Ending(void);
static void Boss_EndSample2Battle(void);
static u8   Boss_RunHugeSlugEvent(u32 mode);
static void Boss_ChooseHugeSlugEnding(void);
static void Boss_EndHugeSlugBattle(void);

/* func_800C1804 */
#include "overlays/boss/shared/Boss_RunMode.inc.c"

/* func_800C1848 */
MATCH static void Boss_InitSample2Script(void) {
    Boss_StartEnemyScriptAction(g_BossEnemyScripts, GUEST_CELL_AS(EnemyScriptCallback, Boss_EnemyScriptMode),
                                g_BossEnemySoundIds);
}

/* func_800C18AC */
MATCH static void Boss_EnemyScriptMode(s32 mode) {
    CALL_GUEST(g_BossEnemyScriptModeHandlers[(u8)mode])();
}

/* func_800C18E4 */
MATCH void Boss_DoNothing(void) {
}

/* func_800C18EC */
MATCH void Boss_DoNothing_800C18EC(void) {
}

/* func_800C18F4 */
MATCH void Boss_DoNothing_800C18F4(void) {
}

/* func_800C18FC */
MATCH void Boss_RunHugeSlugMode(void) {
    SYS_DISPATCH_TASK_CELL(g_BossHugeSlugModeHandlers, mode, g_Self);
}

/* func_800C1940 */
MATCH static void Boss_InitHugeSlugScript(void) {
    Boss_StartEnemyScriptAction(g_BossEnemyScripts, GUEST_CELL_AS(EnemyScriptCallback, Boss_RunHugeSlugScript),
                                g_BossEnemySoundIds);
}

/* func_800C19A4 */
MATCH static void Boss_RunHugeSlugScript(s32 mode) {
    CALL_GUEST(g_BossHugeSlugScriptHandlers[(u8)mode])();
}

/* Boss_DoNothing_800C19DC */
/* func_800C19DC */
MATCH void Boss_DoNothing_800C19DC(void) {
}

/* func_800C19E4 */
MATCH static void Boss_DoNothing_800C19E4(void) {
}

/* func_800C19EC */
MATCH void Boss_DoNothing_800C19EC(void) {
}

/* func_800C19F4 */
MATCH static void Boss_InstallSample2Hooks(void) {
    BOSS_INSTALL_HOOKS(GUEST_CELL(Boss_ChooseSample2Ending), GUEST_CELL(Boss_EndSample2Battle),
                       GUEST_CELL_AS(BossEventCallback, Boss_RunSample2Event));
}

/* func_800C1A2C */
MATCH static u8 Boss_RunSample2Event(u32 mode) {
    return 0;
}

/* func_800C1A34 */
MATCH static void Boss_ChooseSample2Ending(void) {
    BOSS_CHOOSE_SCENARIO_ENDING(5);
}

/* func_800C1A80 */
MATCH static void Boss_EndSample2Battle(void) {
}

/* func_800C1A88 */
MATCH static void Boss_InstallHugeSlugHooks(void) {
    BOSS_INSTALL_HOOKS(GUEST_CELL(Boss_ChooseHugeSlugEnding), GUEST_CELL(Boss_EndHugeSlugBattle),
                       GUEST_CELL_AS(BossEventCallback, Boss_RunHugeSlugEvent));
}

/* func_800C1AC0 */
MATCH static u8 Boss_RunHugeSlugEvent(u32 mode) {
    return 0;
}

/* func_800C1AC8 */
MATCH static void Boss_ChooseHugeSlugEnding(void) {
    if BATTLE_IS_VICTORY () {
        g_ScenarioState.sub_step = 38;
        Battle_EndVictory();
    } else {
        Battle_EndDefeat();
    }
}

/* func_800C1B14 */
MATCH static void Boss_EndHugeSlugBattle(void) {
}

/* D_800C1B1C */
u8 g_BossEnemyScripts[12] = {0x01, 0x01, 0x02, 0x02, 0x04, 0x04, 0x03, 0x03, 0x01, 0x01, 0x00, 0x00};

/* D_800C1B28 */
u16 g_BossEnemySoundIds[4] = {0x0600, 0xFFFF, 0xFFFF, 0xFFFF};

/* D_800C1B30 */
GuestCallback g_BossModeHandlers[12] = {GUEST_CELL(Boss_InitSample2Script),      GUEST_CELL(Battle_EnemyDoNothing),
                                        GUEST_CELL(Battle_EnemyRequestStance),   GUEST_CELL(Battle_EnemyUpdateIdle),
                                        GUEST_CELL(Battle_EnemyModeStartAction), GUEST_CELL(Battle_EnemyUpdateStrike),
                                        GUEST_CELL(Battle_EnemyUpdateHit),       GUEST_CELL(Battle_EnemyUpdateCast),
                                        GUEST_CELL(Battle_EnemyUpdateAction),    GUEST_CELL(Battle_EnemyRunEscapeStep),
                                        GUEST_CELL(Battle_EnemyDoNothing),       GUEST_CELL(func_801E5288)};

/* D_800C1B60 */
GuestCallback g_BossEnemyScriptModeHandlers[3] = {GUEST_CELL(Boss_DoNothing), GUEST_CELL(Boss_DoNothing_800C18EC),
                                                  GUEST_CELL(Boss_DoNothing_800C18F4)};

/* D_800C1B6C */
GuestCallback g_BossHugeSlugModeHandlers[12] = {
    GUEST_CELL(Boss_InitHugeSlugScript),     GUEST_CELL(Battle_EnemyDoNothing),
    GUEST_CELL(Battle_EnemyRequestStance),   GUEST_CELL(Battle_EnemyUpdateIdle),
    GUEST_CELL(Battle_EnemyModeStartAction), GUEST_CELL(Battle_EnemyUpdateStrike),
    GUEST_CELL(Battle_EnemyUpdateHit),       GUEST_CELL(Battle_EnemyUpdateCast),
    GUEST_CELL(Battle_EnemyUpdateAction),    GUEST_CELL(Battle_EnemyRunEscapeStep),
    GUEST_CELL(Battle_EnemyDoNothing),       GUEST_CELL(func_801E5288)};

/* D_800C1B9C */
GuestCallback g_BossHugeSlugScriptHandlers[3] = {
    GUEST_CELL(Boss_DoNothing_800C19DC), GUEST_CELL(Boss_DoNothing_800C19E4), GUEST_CELL(Boss_DoNothing_800C19EC)};
