/* boss014: one source file; the bytes show no boundary inside this image. */
#include "boss014_16.h"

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

/* func_800C1848 */
MATCH static void Boss_InitEnemyScript(void) {
    Boss_StartEnemyScript(g_BossEnemyScripts, Boss_EnemyScriptMode, g_BossEnemyActions);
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
MATCH void Boss_RunPartnerMode(void) {
    SYS_DISPATCH_TASK(g_BossPartnerModeHandlers, mode, g_Self);
}

/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_EnemyInitStep.inc.c"

/* func_800C1998 */
MATCH static void Boss_RunPartnerScript(s32 mode) {
    g_BossPartnerScriptHandlers[(u8)mode]();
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

/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_InstallBattleHooks.inc.c"

/* func_800C1A20 */
MATCH static u8 Boss_RunBattleEvent(u32 mode) {
    return 0;
}

/* func_800C1A28 */
MATCH static void Boss_ChooseBattleEnding(void) {
    if BATTLE_IS_VICTORY () {
        g_ScriptVars[0] = 0x0C;
        Battle_EndVictory();
    } else {
        Battle_EndDefeat();
    }
}

/* func_800C1A74 */
MATCH static void Boss_EndBattle(void) {
    Battle_ClearActorEntry(0);
}

/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_InstallAltHooks.inc.c"

/* func_800C1ACC */
MATCH static u8 Boss_RunAltEvent(u32 mode) {
    return 0;
}

/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_ChooseAltEnding.inc.c"

/* func_800C1B20 */
MATCH static void Boss_EndAltBattle(void) {
}

/* D_800C1B28 */
u8 g_BossEnemyScripts[12] = {0x02, 0x82, 0x03, 0x83, 0x04, 0x84, 0x03, 0x83, 0x02, 0x82, 0x00, 0x00};

/* D_800C1B34 */
u16 g_BossEnemyActions[8] = {0x0600, 0x0600, 0xFFFF, 0x0601, 0x0600, 0x0600, 0xFFFF, 0xFFFF};

/* D_800C1B44 */
Callback g_BossModeHandlers[12] = {Boss_InitEnemyScript,  Battle_EnemyDoNothing,  Battle_EnemyRequestStance, Battle_EnemyUpdateIdle,    Battle_EnemyModeStartAction, Battle_EnemyUpdateStrike,
                                   Battle_EnemyUpdateHit, Battle_EnemyUpdateCast, Battle_EnemyUpdateAction,  Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,       func_801E5288};

/* D_800C1B74 */
Callback g_BossEnemyScriptModeHandlers[3] = {Boss_DoNothing, Boss_DoNothing_800C18E0, Boss_DoNothing_800C18E8};

/* D_800C1B80 */
Callback g_BossPartnerModeHandlers[12] = {Boss_EnemyInitStep,    Battle_EnemyDoNothing,  Battle_EnemyRequestStance, Battle_EnemyUpdateIdle,    Battle_EnemyModeStartAction, Battle_EnemyUpdateStrike,
                                          Battle_EnemyUpdateHit, Battle_EnemyUpdateCast, Battle_EnemyUpdateAction,  Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,       func_801E5288};

/* D_800C1BB0 */
Callback g_BossPartnerScriptHandlers[3] = {Boss_DoNothing_800C19D0, Boss_DoNothing_800C19D8, Boss_DoNothing_800C19E0};
