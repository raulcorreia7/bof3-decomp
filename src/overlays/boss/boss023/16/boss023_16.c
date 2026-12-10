/* boss023: one source file; the bytes show no boundary inside this image. */
#include "boss023_16.h"

static void Boss_EnemyScriptMode(s32 mode);
static u8   Boss_RunBattleEvent(u32 mode);
static void Boss_ChooseBattleEnding(void);
static void Boss_EndBattle(void);

/* func_800C1804 */
MATCH void Boss_RunMode(void) {
    SYS_DISPATCH_TASK_CELL(g_BossModeHandlers, mode, g_Self);
}

/* func_800C1848 */
MATCH static void Boss_InitEnemyScript(void) {
    if (SELF(Actor)->vars[2] == 3) {
        g_BattleCurrentEnemy->script = D_800C1A4C;
    } else {
        g_BattleCurrentEnemy->script = D_800C1A40;
    }
    if (SELF(Actor)->vars[2] == 3) {
        g_BattleCurrentEnemy->sound_ids = D_800C1A58;
    } else if (SELF(Actor)->vars[2] == 4) {
        g_BattleCurrentEnemy->sound_ids = D_800C1A60;
    } else {
        g_BattleCurrentEnemy->sound_ids = D_800C1A68;
    }
    g_BattleCurrentEnemy->script_handler = GUEST_CELL_AS(EnemyScriptCallback, Boss_EnemyScriptMode);
    SELF(Actor)->header.mode             = BATTLE_ENEMY_MODE_STANCE;
    Script_AnimStepLoop();
}

/* func_800C1934 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_EnemyScriptMode.inc.c"

/* func_800C196C */
MATCH static void Boss_DoNothing(void) {
}

/* func_800C1974 */
MATCH static void Boss_DoNothing_800C1974(void) {
}

/* func_800C197C */
MATCH static void Boss_DoNothing_800C197C(void) {
}

/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_InstallBattleHooks.inc.c"

/* func_800C19BC */
MATCH static u8 Boss_RunBattleEvent(u32 mode) {
    return 0;
}

u8            D_800C1A40[12]         = {0x81, 0x01, 0x82, 0x02, 0x83, 0x03, 0x82, 0x02, 0x81, 0x01, 0x00, 0x00};
u8            D_800C1A4C[12]         = {0x82, 0x02, 0x83, 0x03, 0x84, 0x04, 0x83, 0x03, 0x82, 0x02, 0x00, 0x00};
u16           D_800C1A58[4]          = {0x0600, 0xFFFF, 0xFFFF, 0xFFFF};
u16           D_800C1A60[4]          = {0x0601, 0xFFFF, 0xFFFF, 0xFFFF};
u16           D_800C1A68[4]          = {0x0602, 0xFFFF, 0xFFFF, 0xFFFF};
GuestCallback g_BossModeHandlers[12] = {GUEST_CELL(Boss_InitEnemyScript),        GUEST_CELL(Battle_EnemyDoNothing),
                                        GUEST_CELL(Battle_EnemyRequestStance),   GUEST_CELL(Battle_EnemyUpdateIdle),
                                        GUEST_CELL(Battle_EnemyModeStartAction), GUEST_CELL(Battle_EnemyUpdateStrike),
                                        GUEST_CELL(Battle_EnemyUpdateHit),       GUEST_CELL(Battle_EnemyUpdateCast),
                                        GUEST_CELL(Battle_EnemyUpdateAction),    GUEST_CELL(Battle_EnemyRunEscapeStep),
                                        GUEST_CELL(Battle_EnemyDoNothing),       GUEST_CELL(func_801E5288)};
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_ChooseBattleEndingSet3.inc.c"

#include "overlays/boss/shared/Boss_EndBattleSet2.inc.c"

/* D_800C1AA0 */
GuestCallback g_BossEnemyScriptModeHandlers[3] = {GUEST_CELL(Boss_DoNothing), GUEST_CELL(Boss_DoNothing_800C1974),
                                                  GUEST_CELL(Boss_DoNothing_800C197C)};
