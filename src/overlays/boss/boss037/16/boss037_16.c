/* boss037: one source file; the bytes show no boundary inside this image. */
#include "boss037_16.h"

static void Boss_EnemyScriptMode(s32 mode);
static u8   Boss_RunBattleEvent(u32 mode);
static void Boss_ChooseBattleEnding(void);
static void Boss_EndBattle(void);

/* func_800C1804 */
#include "overlays/boss/shared/Boss_RunMode.inc.c"

#include "overlays/boss/shared/Boss_InitEnemy.inc.c"

/* func_800C18AC */
MATCH static void Boss_EnemyScriptMode(s32 mode) {
    CALL_GUEST(g_BossEnemyScriptModeHandlers[(u8)mode])();
}

/* func_800C18E4 */
MATCH static void Boss_DoNothing(void) {
}

/* func_800C18EC */
MATCH static void Boss_DoNothing_800C18EC(void) {
}

/* func_800C18F4 */
MATCH static void Boss_DoNothing_800C18F4(void) {
}

/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_InstallBattleHooks.inc.c"

/* func_800C1934 */
MATCH static u8 Boss_RunBattleEvent(u32 mode) {
    return 0;
}

/* func_800C193C */
MATCH static void Boss_ChooseBattleEnding(void) {
    if BATTLE_IS_VICTORY () {
        g_ScenarioState.sub_step = 28;
        Battle_EndVictory();
    } else {
        Battle_EndDefeat();
    }
}

/* func_800C1988 */
MATCH static void Boss_EndBattle(void) {
}

u8            D_800C1990[12]         = {0x00, 0x00, 0x02, 0x02, 0x03, 0x03, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00};
u16           D_800C199C[4]          = {0x0601, 0x0600, 0x0602, 0xFFFF};
/* D_800C19A4 */
GuestCallback g_BossModeHandlers[12] = {GUEST_CELL(Boss_InitEnemy),
                                        GUEST_CELL(Battle_EnemyDoNothing),
                                        GUEST_CELL(Battle_EnemyRequestStance),
                                        GUEST_CELL(Battle_EnemyUpdateIdle),
                                        GUEST_CELL(Battle_EnemyModeStartAction),
                                        GUEST_CELL(Battle_EnemyUpdateStrike),
                                        GUEST_CELL(Battle_EnemyUpdateHit),
                                        GUEST_CELL(Battle_EnemyUpdateCast),
                                        GUEST_CELL(Battle_EnemyUpdateAction),
                                        GUEST_CELL(Battle_EnemyRunEscapeStep),
                                        GUEST_CELL(Battle_EnemyDoNothing),
                                        GUEST_CELL(func_801E5288)};

/* D_800C19D4 */
GuestCallback g_BossEnemyScriptModeHandlers[3] = {GUEST_CELL(Boss_DoNothing), GUEST_CELL(Boss_DoNothing_800C18EC),
                                                  GUEST_CELL(Boss_DoNothing_800C18F4)};
