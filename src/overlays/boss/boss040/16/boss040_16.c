/* boss040: one source file; the bytes show no boundary inside this image. */
#include "boss040_16.h"

static void Boss_EnemyScriptMode(s32 mode);
static void Boss_RunPartnerScript(s32 mode);
static u8   Boss_RunBattleEvent(u32 mode);
static void Boss_ChooseBattleEnding(void);
static void Boss_EndBattle(void);
static u8   Boss_RunAltEvent(u32 mode);
static void Boss_ChooseAltEnding(void);
static void Boss_EndAltBattle(void);

/* func_800C1804 */
#include "overlays/boss/shared/Boss_RunMode.inc.c"

#include "overlays/boss/shared/Boss_InitMainEnemy.inc.c"

/* func_800C18AC */
MATCH static void Boss_EnemyScriptMode(s32 mode) {
    g_BossEnemyScriptModeHandlers[(u8)mode]();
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
MATCH void Boss_RunPartnerMode(void) {
    SYS_DISPATCH_TASK(g_BossPartnerModeHandlers, mode, g_Self);
}

/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_InitPartnerEnemy.inc.c"

/* func_800C19A4 */
MATCH static void Boss_RunPartnerScript(s32 mode) {
    g_BossPartnerScriptHandlers[(u8)mode]();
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

/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_InstallBattleHooks.inc.c"

/* func_800C1A2C */
MATCH static u8 Boss_RunBattleEvent(u32 mode) {
    return 0;
}

/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_ChooseBattleEnding.inc.c"

/* func_800C1A80 */
MATCH static void Boss_EndBattle(void) {
}

/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_InstallAltHooks.inc.c"

/* func_800C1AC0 */
MATCH static u8 Boss_RunAltEvent(u32 mode) {
    return 0;
}

/* func_800C1AC8 */
MATCH static void Boss_ChooseAltEnding(void) {
    if BATTLE_IS_VICTORY () {
        g_ScenarioState.sub_step = 38;
        Battle_EndVictory();
    } else {
        Battle_EndDefeat();
    }
}

/* func_800C1B14 */
MATCH static void Boss_EndAltBattle(void) {
}

/* D_800C1B1C */
u8 g_BossEnemyScripts[12] = {0x01, 0x01, 0x02, 0x02, 0x04, 0x04, 0x03, 0x03, 0x01, 0x01, 0x00, 0x00};

/* D_800C1B28 */
u16 g_BossEnemySoundIds[4] = {0x0600, 0xFFFF, 0xFFFF, 0xFFFF};

/* D_800C1B30 */
Callback g_BossModeHandlers[12] = {Boss_InitMainEnemy,    Battle_EnemyDoNothing,  Battle_EnemyRequestStance, Battle_EnemyUpdateIdle,    Battle_EnemyModeStartAction, Battle_EnemyUpdateStrike,
                                   Battle_EnemyUpdateHit, Battle_EnemyUpdateCast, Battle_EnemyUpdateAction,  Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,       func_801E5288};

/* D_800C1B60 */
Callback g_BossEnemyScriptModeHandlers[3] = {Boss_DoNothing, Boss_DoNothing_800C18EC, Boss_DoNothing_800C18F4};

/* D_800C1B6C */
Callback g_BossPartnerModeHandlers[12] = {Boss_InitPartnerEnemy, Battle_EnemyDoNothing,  Battle_EnemyRequestStance, Battle_EnemyUpdateIdle,    Battle_EnemyModeStartAction, Battle_EnemyUpdateStrike,
                                          Battle_EnemyUpdateHit, Battle_EnemyUpdateCast, Battle_EnemyUpdateAction,  Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,       func_801E5288};

/* D_800C1B9C */
Callback g_BossPartnerScriptHandlers[3] = {Boss_DoNothing_800C19DC, Boss_DoNothing_800C19E4, Boss_DoNothing_800C19EC};
