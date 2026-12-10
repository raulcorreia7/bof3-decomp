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
    Boss_StartEnemyScriptAction(D_800C1B34, GUEST_CELL_AS(EnemyScriptCallback, Boss_EnemyScriptMode), D_800C1B40);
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
MATCH void Boss_StartAttackEffect(void) {
    PartyMember* saved;

    saved = (SELF(PartyMember));
    SELF_SET(D_801EC2E0->target.party);
    Battle_PlayEnemySE((*g_BattleCurrentEnemy->sound_ids + 4) & HALF_MASK);
    Script_Select(2U);
    SELF_SET(saved);
    saved->header.mode += 1;
}

/* func_800C1A84 */
MATCH void Boss_StepAttackEffect(void) {
    PartyMember* saved;

    saved = SELF(PartyMember);
    SELF_SET((D_801EC2E0->target.bytes));
    if (Script_AnimStepOnce() & BYTE_MASK) {
        saved->header.mode++;
    }
    SELF_SET(saved);
}

/* D_800C1B34 */
u16           g_BossEnemyScript[6]   = {0, 0x0101, 0x0404, 0x0303, 0, 0};
/* D_800C1B40 */
u16           g_BossEnemyActions[6]  = {0x0600, 0x0600, 0x0602, 0xFFFF, 0x0601, 0};
/* D_800C1B4C */
GuestCallback g_BossModeHandlers[12] = {GUEST_CELL(Boss_InitEnemyAction),        GUEST_CELL(Battle_EnemyDoNothing),
                                        GUEST_CELL(Battle_EnemyRequestStance),   GUEST_CELL(Battle_EnemyUpdateIdle),
                                        GUEST_CELL(Battle_EnemyModeStartAction), GUEST_CELL(Battle_EnemyUpdateStrike),
                                        GUEST_CELL(Battle_EnemyUpdateHit),       GUEST_CELL(Battle_EnemyUpdateCast),
                                        GUEST_CELL(Battle_EnemyUpdateAction),    GUEST_CELL(Battle_EnemyRunEscapeStep),
                                        GUEST_CELL(Battle_EnemyDoNothing),       GUEST_CELL(func_801E5288)};

/* Shared code, placed here for link order. */
#include "shared/Effect_PlayOnce.inc.c"

/* D_800C1B7C */
GuestCallback g_BossEnemyScriptModeHandlers[3] = {GUEST_CELL(Boss_DoNothing_800C18F0), GUEST_CELL(Boss_DoNothing),
                                                  GUEST_CELL(Boss_DoNothing_800C1900)};
