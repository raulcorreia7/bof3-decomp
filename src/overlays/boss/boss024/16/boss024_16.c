/* boss024: one source file; the bytes show no boundary inside this image. */
#include "boss024_16.h"
#include "menu/save_data.h"

static void Boss_EnemyScriptMode(s32 mode);
static void Boss_RunSample10Script(s32 mode);
static u8   Boss_RunStallionEvent(u32 mode);
static void Boss_ChooseStallionEnding(void);
static void Boss_EndStallionBattle(void);
static u8   Boss_RunSample10Event(u32 mode);
static void Boss_ChooseSample10Ending(void);
static void Boss_EndSample10Battle(void);

/* func_800C1804 */
#include "overlays/boss/shared/Boss_RunMode.inc.c"

/* func_800C1848 */
MATCH static void Boss_InitStallionScript(void) {
    Boss_StartEnemyScript(g_BossEnemyScripts, GUEST_CELL_AS(EnemyScriptCallback, Boss_EnemyScriptMode),
                          g_BossEnemySoundIds);
}

/* func_800C18A0 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_EnemyScriptMode.inc.c"

/* func_800C18D8 */
MATCH void Boss_DoNothing(void) {
}

/* func_800C18E0 */
MATCH void Boss_DoNothing_800C18E0(void) {
}

/* func_800C18E8 */
MATCH void Boss_DoNothing_800C18E8(void) {
}

/* func_800C18F0 */
MATCH void Boss_RunSample10Mode(void) {
    SYS_DISPATCH_TASK_CELL(g_BossSample10ModeHandlers, mode, g_Self);
}

/* func_800C1934 */
MATCH static void Boss_InitSample10Script(void) {
    Boss_StartEnemyScriptAction(g_BossEnemyScripts, GUEST_CELL_AS(EnemyScriptCallback, Boss_RunSample10Script),
                                g_BossEnemySoundIds);
}

/* func_800C1998 */
MATCH static void Boss_RunSample10Script(s32 mode) {
    CALL_GUEST(g_BossSample10ScriptHandlers[(u8)mode])();
}

/* func_800C19D0 */
MATCH void Boss_DoNothing_800C19D0(void) {
}

/* func_800C19D8 */
MATCH void Boss_DoNothing_800C19D8(void) {
}

/* func_800C19E0 */
MATCH void Boss_DoNothing_800C19E0(void) {
}

/* func_800C19E8 */
MATCH static void Boss_InstallStallionHooks(void) {
    BOSS_INSTALL_HOOKS(GUEST_CELL(Boss_ChooseStallionEnding), GUEST_CELL(Boss_EndStallionBattle),
                       GUEST_CELL_AS(BossEventCallback, Boss_RunStallionEvent));
}

/* func_800C1A20 */
MATCH static u8 Boss_RunStallionEvent(u32 mode) {
    return 0;
}

/* func_800C1A28 */
MATCH static void Boss_ChooseStallionEnding(void) {
    volatile u8* status;
    u8           bits;

    status = &g_Battle.outcome.result;
    bits   = *status;
    if (bits & BATTLE_RESULT_VICTORY) {
        g_ScriptVars[0]       = 5;
        *status               = bits | BATTLE_RESULT_NO_BGM;
        g_SaveData.snd_bgm_id = 0x44;
        Battle_EndVictory();
    } else {
        Battle_EndDefeat();
    }
}

/* func_800C1A90 */
MATCH static void Boss_EndStallionBattle(void) {
    Battle_ClearActorEntry(3);
}

/* func_800C1AB0 */
MATCH static void Boss_InstallSample10Hooks(void) {
    BOSS_INSTALL_HOOKS(GUEST_CELL(Boss_ChooseSample10Ending), GUEST_CELL(Boss_EndSample10Battle),
                       GUEST_CELL_AS(BossEventCallback, Boss_RunSample10Event));
}

/* func_800C1AE8 */
MATCH static u8 Boss_RunSample10Event(u32 mode) {
    return 0;
}

/* func_800C1AF0 */
MATCH static void Boss_ChooseSample10Ending(void) {
    BOSS_CHOOSE_SCENARIO_ENDING(5);
}

/* func_800C1B3C */
MATCH static void Boss_EndSample10Battle(void) {
}

/* D_800C1B44 */
u8 g_BossEnemyScripts[12] = {0x80, 0x00, 0x82, 0x02, 0x83, 0x03, 0x81, 0x01, 0x80, 0x00, 0x00, 0x00};

/* D_800C1B50 */
u16 g_BossEnemySoundIds[4] = {0x0600, 0xFFFF, 0xFFFF, 0x0601};

/* D_800C1B58 */
GuestCallback g_BossModeHandlers[12] = {GUEST_CELL(Boss_InitStallionScript),     GUEST_CELL(Battle_EnemyDoNothing),
                                        GUEST_CELL(Battle_EnemyRequestStance),   GUEST_CELL(Battle_EnemyUpdateIdle),
                                        GUEST_CELL(Battle_EnemyModeStartAction), GUEST_CELL(Battle_EnemyUpdateStrike),
                                        GUEST_CELL(Battle_EnemyUpdateHit),       GUEST_CELL(Battle_EnemyUpdateCast),
                                        GUEST_CELL(Battle_EnemyUpdateAction),    GUEST_CELL(Battle_EnemyRunEscapeStep),
                                        GUEST_CELL(Battle_EnemyDoNothing),       GUEST_CELL(func_801E5288)};

/* D_800C1B88 */
GuestCallback g_BossEnemyScriptModeHandlers[3] = {GUEST_CELL(Boss_DoNothing), GUEST_CELL(Boss_DoNothing_800C18E0),
                                                  GUEST_CELL(Boss_DoNothing_800C18E8)};

/* D_800C1B94 */
GuestCallback g_BossSample10ModeHandlers[12] = {
    GUEST_CELL(Boss_InitSample10Script),     GUEST_CELL(Battle_EnemyDoNothing),
    GUEST_CELL(Battle_EnemyRequestStance),   GUEST_CELL(Battle_EnemyUpdateIdle),
    GUEST_CELL(Battle_EnemyModeStartAction), GUEST_CELL(Battle_EnemyUpdateStrike),
    GUEST_CELL(Battle_EnemyUpdateHit),       GUEST_CELL(Battle_EnemyUpdateCast),
    GUEST_CELL(Battle_EnemyUpdateAction),    GUEST_CELL(Battle_EnemyRunEscapeStep),
    GUEST_CELL(Battle_EnemyDoNothing),       GUEST_CELL(func_801E5288)};

/* D_800C1BC4 */
GuestCallback g_BossSample10ScriptHandlers[3] = {
    GUEST_CELL(Boss_DoNothing_800C19D0), GUEST_CELL(Boss_DoNothing_800C19D8), GUEST_CELL(Boss_DoNothing_800C19E0)};
