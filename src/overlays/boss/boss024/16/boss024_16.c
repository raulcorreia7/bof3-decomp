/* boss024: one source file; the bytes show no boundary inside this image. */
#include "boss024_16.h"
#include "menu/save_data.h"

static void Boss_EnemyScriptMode(s32 mode);
static void func_800C1998(s32 mode);
static u8   Boss_RunBattleEvent(u32 mode);
static void Boss_ChooseBattleEnding(void);
static void Boss_EndBattle(void);
static u8   Boss_RunBattleEventSet2(u32 mode);
static void Boss_ChooseBattleEndingSet2(void);
static void Boss_EndBattleSet2(void);

/* func_800C1804 */
#include "overlays/boss/shared/Boss_RunMode.inc.c"

/* func_800C1848 */
MATCH static void Boss_InitEnemyScript(void) {
    Boss_StartEnemyScript(D_800C1B44, Boss_EnemyScriptMode, D_800C1B50);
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
MATCH void func_800C18F0(void) {
    SYS_DISPATCH_TASK(D_800C1B94, mode, g_Self);
}

/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_EnemyInitStep.inc.c"

/* func_800C1998 */
MATCH static void func_800C1998(s32 mode) {
    D_800C1BC4[(u8)mode]();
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

/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_InstallBattleHooks.inc.c"

/* func_800C1A20 */
MATCH static u8 Boss_RunBattleEvent(u32 mode) {
    return 0;
}

/* func_800C1A28 */
MATCH static void Boss_ChooseBattleEnding(void) {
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
MATCH static void Boss_EndBattle(void) {
    Battle_ClearActorEntry(3);
}

/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_InstallBattleHooksSet2.inc.c"

/* func_800C1AE8 */
MATCH static u8 Boss_RunBattleEventSet2(u32 mode) {
    return 0;
}

/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_ChooseBattleEndingSet2.inc.c"

/* func_800C1B3C */
MATCH static void Boss_EndBattleSet2(void) {
}

u8 D_800C1B44[12] = {0x80, 0x00, 0x82, 0x02, 0x83, 0x03, 0x81, 0x01, 0x80, 0x00, 0x00, 0x00};

u16 D_800C1B50[4] = {0x0600, 0xFFFF, 0xFFFF, 0x0601};

/* D_800C1B58 */
Callback g_BossModeHandlers[12] = {Boss_InitEnemyScript,  Battle_EnemyDoNothing,  Battle_EnemyRequestStance, Battle_EnemyUpdateIdle,    Battle_EnemyModeStartAction, Battle_EnemyUpdateStrike,
                                   Battle_EnemyUpdateHit, Battle_EnemyUpdateCast, Battle_EnemyUpdateAction,  Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,       func_801E5288};

/* D_800C1B88 */
Callback g_BossEnemyScriptModeHandlers[3] = {Boss_DoNothing, Boss_DoNothing_800C18E0, Boss_DoNothing_800C18E8};

Callback D_800C1B94[12] = {Boss_EnemyInitStep,    Battle_EnemyDoNothing,  Battle_EnemyRequestStance, Battle_EnemyUpdateIdle,    Battle_EnemyModeStartAction, Battle_EnemyUpdateStrike,
                           Battle_EnemyUpdateHit, Battle_EnemyUpdateCast, Battle_EnemyUpdateAction,  Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,       func_801E5288};

Callback D_800C1BC4[3] = {Boss_DoNothing_800C19D0, Boss_DoNothing_800C19D8, Boss_DoNothing_800C19E0};
