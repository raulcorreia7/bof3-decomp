/* boss050: one source file; the bytes show no boundary inside this image. */
#include "boss050_16.h"
#include "menu/save_data.h"

static void Boss_EnemyScriptMode(s32 mode);
static u8   Boss_RunBattleEvent(u32 mode);
static void Boss_ChooseBattleEnding(void);
static void Boss_EndBattle(void);

/* func_800C1810 */
#include "overlays/boss/shared/Boss_RunMode.inc.c"

/* func_800C1854 */
MATCH static void Boss_InitEnemyAction(void) {
    Boss_StartEnemyScriptAction(D_800C1B34, Boss_EnemyScriptMode, D_800C1B40);
}

/* func_800C18B8 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_EnemyScriptMode.inc.c"

/* Boss_DoNothing_800C18F0 */
/* func_800C18F0 */
MATCH static void Boss_DoNothing_800C18F0(void) {
}

/* func_800C18F8 */
MATCH static void Boss_DoNothing(void) {
}

/* func_800C1900 */
MATCH static void Boss_DoNothing_800C1900(void) {
}

/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_InstallBattleHooks.inc.c"

/* func_800C1940 */
MATCH static u8 Boss_RunBattleEvent(u32 mode) {
    return 0;
}

/* func_800C1948 */
MATCH static void Boss_ChooseBattleEnding(void) {
    if BATTLE_IS_VICTORY () {
        g_ScenarioState.sub_step = 0x10;
        Battle_EndVictory();
        g_SaveData.snd_bgm_id = 0x8C;
    } else {
        Battle_EndDefeat();
    }
}

/* func_800C19A0 */
MATCH static void Boss_EndBattle(void) {
}

/* func_800C19A8 */
MATCH static void Boss_RunAttackEffect(void) {
    Callback steps[3];

    memcpy(steps, D_800C1804, sizeof(steps));
    steps[SELF(Actor)->header.mode]();
}

/* func_800C1A08 */
MATCH static void Boss_StartAttackEffect(void) {
    PartyMember* saved;

    saved = (SELF(PartyMember));
    SELF_SET(D_801EC2E0->target.party);
    Battle_PlayEnemySE((*g_BattleCurrentEnemy->sound_ids + 4) & HALF_MASK);
    Script_Select(2U);
    SELF_SET(saved);
    saved->header.mode += 1;
}

/* func_800C1A84 */
MATCH static void Boss_StepAttackEffect(void) {
    PartyMember* saved;

    saved = SELF(PartyMember);
    SELF_SET((D_801EC2E0->target.bytes));
    if (Script_AnimStepOnce() & BYTE_MASK) {
        saved->header.mode++;
    }
    SELF_SET(saved);
}

/* Shared code, placed here for link order. */
#include "shared/Effect_PlayOnce.inc.c"

/* D_800C1B7C */
Callback g_BossEnemyScriptModeHandlers[3] = {Boss_DoNothing_800C18F0, Boss_DoNothing, Boss_DoNothing_800C1900};
