/* boss021: one source file; the bytes show no boundary inside this image. */
#include "boss021_16.h"

static void Boss_EnemyScriptMode(s32 mode);
static void Boss_RunGolemScript(s32 mode);
static u8   Boss_RunBattleEvent(u32 mode);
static void Boss_ChooseBattleEnding(void);
static void Boss_EndBattle(void);

/* func_800C181C */
#include "overlays/boss/shared/Boss_RunMode.inc.c"

/* func_800C1860 */
MATCH static void Boss_InitEnemyScript(void) {
    Boss_StartEnemyScript(g_BossEmitaiEnemyScript, GUEST_CELL_AS(EnemyScriptCallback, Boss_EnemyScriptMode),
                          g_BossEnemyActions);
}

/* func_800C18B8 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_RunStep.inc.c"

/* func_800C18FC */
MATCH static void Boss_StartDeath(void) {
    EnemyBattler* work;

    Script_Request(4);
    SELF(Actor)->mirror = 0;
    Script_AnimStepOnce();
    Battle_DefeatEnemy();
    work = g_BattleCurrentEnemy;
    work->turn.damage_flags.value |= BATTLER_DAMAGE_SKIP_ACTION_STEP;
    SELF(Actor)->header.flags &= ~ACTOR_FLAG_HIDDEN;
    ACTOR_SET_MODE(BATTLE_ENEMY_MODE_IDLE);
    SELF(Actor)->header.step = 0;
    SELF(Actor)->vars[0]     = 0;
}

/* func_800C198C */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_EnemyScriptMode.inc.c"

/* Boss_EmitaiClearAction */
/* func_800C19C4 */
MATCH static void Boss_EmitaiClearAction(void) {
    g_Battle.action_type = BATTLE_ACTION_NONE;
}

/* func_800C19D4 */
MATCH void Boss_DoNothing(void) {
}

/* Boss_DoNothing_800C19DC */
/* func_800C19DC */
MATCH static void Boss_DoNothing_800C19DC(void) {
}

/* func_800C19E4 */
MATCH static void Boss_RunGolemMode(void) {
    SYS_DISPATCH_TASK_CELL(g_BossGolemModeHandlers, mode, g_Self);
}

/* func_800C1A28 */
MATCH static void Boss_InitGolemScript(void) {
    Boss_StartEnemyScript(g_BossGolemScripts, GUEST_CELL_AS(EnemyScriptCallback, Boss_RunGolemScript),
                          g_BossGolemSoundIds);
}

/* func_800C1A80 */
MATCH static void Boss_RunGolemScript(s32 mode) {
    CALL_GUEST(g_BossGolemScriptHandlers[(u8)mode])();
}

/* func_800C1AB8 */
MATCH static void Boss_DoNothing_800C1AB8(void) {
}

/* func_800C1AC0 */
MATCH static void Boss_DoNothing_800C1AC0(void) {
}

/* func_800C1AC8 */
MATCH static void Boss_DoNothing_800C1AC8(void) {
}

/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_InstallBattleHooks.inc.c"

/* func_800C1B08 */
MATCH static u8 Boss_RunBattleEvent(u32 mode) {
    u8 slot;

    switch ((u8)mode) {
        case BOSS_EVENT_TICK:
            for (slot = 0; slot < BATTLE_PARTY_CHARACTERS_COUNT; slot++) {
                if (Battle_SlotIsBlocked(slot & BYTE_MASK) == 0) {
                    g_Game.members[slot].chr.status |= STATUS_SILENCED;
                }
            }
            for (slot = 3; slot < COMBATANT_COUNT; slot++) {
                if (Battle_SlotIsBlocked(slot & BYTE_MASK) == 0) {
                    ENEMY_COMBATANT(slot & BYTE_MASK).status |= STATUS_SILENCED;
                }
            }
            break;
        case BOSS_EVENT_RESTART_BEGIN:
        case BOSS_EVENT_ACTION_START:
        case BOSS_EVENT_TURN_END:
        case BOSS_EVENT_EFFECTS_LOADED:
        case BOSS_EVENT_RESTART_END:
            break;
    }
    return 0;
}

/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_ChooseBattleEndingSet3.inc.c"

/* func_800C1C64 */
MATCH static void Boss_EndBattle(void) {
    u8* work;

    Battle_ShowActorEntry(0);
    work = (u8*)func_800AC754(0);
    SELF_SET(work);
    work[0x2A] = 0;
    Script_Select(4);
    Battle_ClearActorEntry(1);
    Battle_ClearActorEntry(2);
}

/* D_800C1CB0 */
u8 g_BossEmitaiEnemyScript[12] = {0x88, 0x08, 0x88, 0x08, 0x89, 0x09, 0x88, 0x08, 0x88, 0x08, 0x00, 0x00};

/* D_800C1CBC */
u8 g_BossGolemScripts[12] = {0x00, 0x80, 0x01, 0x81, 0x02, 0x82, 0x01, 0x81, 0x00, 0x80, 0x00, 0x00};

/* D_800C1CC8 */
u16 g_BossEnemyActions[4] = {0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF};

/* D_800C1CD0 */
u16 g_BossGolemSoundIds[4] = {0x0600, 0xFFFF, 0xFFFF, 0xFFFF};

/* D_800C1CD8 */
GuestCallback g_BossModeHandlers[12] = {GUEST_CELL(Boss_InitEnemyScript),
                                        GUEST_CELL(Battle_EnemyDoNothing),
                                        GUEST_CELL(Battle_EnemyRequestStance),
                                        GUEST_CELL(Battle_EnemyUpdateIdle),
                                        GUEST_CELL(Battle_EnemyModeStartAction),
                                        GUEST_CELL(Battle_EnemyUpdateStrike),
                                        GUEST_CELL(Boss_RunStep),
                                        GUEST_CELL(Battle_EnemyUpdateCast),
                                        GUEST_CELL(Battle_EnemyUpdateAction),
                                        GUEST_CELL(Battle_EnemyRunEscapeStep),
                                        GUEST_CELL(Battle_EnemyDoNothing),
                                        GUEST_CELL(func_801E5288)};

/* D_800C1D08 */
GuestCallback g_BossStepHandlers[6] = {GUEST_CELL(Battle_EnemyEnterStep1), GUEST_CELL(Battle_EnemyUpdateDamage),
                                       GUEST_CELL(Battle_EnemyEnterStep1), GUEST_CELL(Battle_EnemyUpdateRecoil),
                                       GUEST_CELL(Boss_StartDeath),        GUEST_CELL(Battle_EnemyRunHPChange)};

/* D_800C1D20 */
GuestCallback g_BossEnemyScriptModeHandlers[3] = {GUEST_CELL(Boss_EmitaiClearAction), GUEST_CELL(Boss_DoNothing),
                                                  GUEST_CELL(Boss_DoNothing_800C19DC)};

/* D_800C1D2C */
GuestCallback g_BossGolemModeHandlers[12] = {
    GUEST_CELL(Boss_InitGolemScript),        GUEST_CELL(Battle_EnemyDoNothing),
    GUEST_CELL(Battle_EnemyRequestStance),   GUEST_CELL(Battle_EnemyUpdateIdle),
    GUEST_CELL(Battle_EnemyModeStartAction), GUEST_CELL(Battle_EnemyUpdateStrike),
    GUEST_CELL(Battle_EnemyUpdateHit),       GUEST_CELL(Battle_EnemyUpdateCast),
    GUEST_CELL(Battle_EnemyUpdateAction),    GUEST_CELL(Battle_EnemyRunEscapeStep),
    GUEST_CELL(Battle_EnemyDoNothing),       GUEST_CELL(func_801E5288)};

/* D_800C1D5C */
GuestCallback g_BossGolemScriptHandlers[3] = {GUEST_CELL(Boss_DoNothing_800C1AB8), GUEST_CELL(Boss_DoNothing_800C1AC0),
                                              GUEST_CELL(Boss_DoNothing_800C1AC8)};
