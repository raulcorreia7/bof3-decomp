/* boss001: one source file; the bytes show no boundary inside this image. */
#include "boss001_13.h"

static void Boss_EnemyScriptMode_800C1AF0(s32 mode);
static void Boss_EnemyScriptMode(s32 mode);
static u8   Boss_RunBattleEvent(u32 mode);
static void Boss_ChooseBattleEnding(void);
static void Boss_EndBattle(void);

/* func_800C1820 */
#include "overlays/boss/shared/Boss_RunMode.inc.c"

/* func_800C1864 */
MATCH static void Boss_InitEnemyScript(void) {
    Boss_StartEnemyScript(D_800C217C, Boss_EnemyScriptMode_800C1AF0, D_800C21AC);
}

/* func_800C18BC */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_RunStep.inc.c"

/* func_800C1900 */
MATCH static void Boss_EndDefeat2(void) {
    BOSS_END_DEFEAT();
}

/* func_800C1980 */
MATCH static void Boss_UpdateStep_800C1980(void) {
    SYS_DISPATCH_TASK(D_800C2204, step, g_Self);
}

MATCH static void func_800C19C4(void) {
    Battle_RequestEnemyScript(4);
    Area_CellSetPalette(99, 20);
    SELF(PartyMember)->header.step++;
}

MATCH static void func_800C1A08(void) {
    s32 y;

    if (D_801463BE == 0) {
        y                                   = SELF(PartyMember)->pos.y.fixed + COORD_HALF;
        SELF(PartyMember)->pos.y.fixed      = y;
        COORD_INT(SELF(PartyMember)->pos.z) = Area_HeightSample(SELF(PartyMember)->pos.x.fixed, y);
        Area_SceneSelectRecord(0x5F);
        g_BattleCurrentEnemy->script = D_800C2188;
        SELF(PartyMember)->unk_2A    = 0;
        Script_Select(1U);
        g_BattleResult |= 4;
        Area_CellSetPalette(100, 20);
        SELF(PartyMember)->header.step += 1;
    }
    Script_AnimStepLoop();
}

/* Boss_StepScriptAnimation */
/* func_800C1AD0 */
MATCH static void Boss_StepScriptAnimation(void) {
    Script_AnimStepLoop();
}

/* func_800C1AF0 */
MATCH static void Boss_EnemyScriptMode_800C1AF0(s32 mode) {
    D_800C2210[(u8)mode]();
}

/* func_800C1B28 */
MATCH static void Boss_DoNothing(void) {
}

/* func_800C1B30 */
MATCH static void Boss_DoNothing_800C1B30(void) {
}

/* func_800C1B38 */
MATCH static void Boss_DoNothing_800C1B38(void) {
}

/* func_800C1B40 */
MATCH void func_800C1B40(void) {
    SYS_DISPATCH_TASK(D_800C221C, mode, g_Self);
}

/* func_800C1B84 */
MATCH static void Boss_InitEnemyScript2(void) {
    Boss_StartEnemyScript(D_800C2194, Boss_EnemyScriptMode, D_800C21B4);
}

/* func_800C1BDC */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_UpdateStep2.inc.c"

/* func_800C1C20 */
MATCH static void Boss_EndDefeat(void) {
    BOSS_END_DEFEAT();
}

/* func_800C1CA0 */
MATCH static void Boss_UpdateStep3(void) {
    SYS_DISPATCH_TASK(g_BossStep3StepHandlers, step, g_Self);
}

MATCH static void func_800C1CE4(void) {
    PartyMember* work;

    Battle_RequestEnemyScript(4);
    work       = SELF(PartyMember);
    D_801463BE = 0x3C;
    work->header.step++;
}

MATCH static void func_800C1D24(void) {
    volatile u16* counter;
    u16           timer;
    s32           y;

    counter  = &D_801463BE;
    timer    = *counter - 1;
    *counter = timer;
    if (timer == 0) {
        y                                   = SELF(PartyMember)->pos.y.fixed + COORD_HALF;
        SELF(PartyMember)->pos.y.fixed      = y;
        COORD_INT(SELF(PartyMember)->pos.z) = Area_HeightSample(SELF(PartyMember)->pos.x.fixed, y);
        Area_SceneSelectRecord(0x5F);
        g_BattleCurrentEnemy->script = D_800C21A0;
        SELF(PartyMember)->unk_2A    = 0;
        Script_Select(0U);
        SELF(PartyMember)->header.step += 1;
    }
    Script_AnimStepLoop();
}

MATCH static void func_800C1DE0(void) {
    Script_AnimStepLoop();
}

/* func_800C1E00 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_EnemyScriptMode.inc.c"

/* func_800C1E38 */
MATCH static void Boss_DoNothing_800C1E38(void) {
}

/* func_800C1E40 */
MATCH static void Boss_DoNothing_800C1E40(void) {
}

/* func_800C1E48 */
MATCH static void Boss_DoNothing_800C1E48(void) {
}

/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_InstallBattleHooks.inc.c"

/* func_800C1E88 */
MATCH static u8 Boss_RunBattleEvent(u32 mode) {
    switch (mode & BYTE_MASK) {
        case BOSS_EVENT_ACTION_START:
            if (g_Battle.active_battler != 0) {
                break;
            }
            if (g_Battle.action_type != BATTLE_ACTION_ABILITY) {
                break;
            }
            if (g_Battle.action->unk_02 != ABILITY_WHELP_BREATH) {
                break;
            }
            g_BattleEnemyBattlers[0].hp           = 1;
            g_BattleEnemyBattlers[0].stats.max_hp = 1;
            g_BattleEnemyBattlers[1].hp           = 1;
            g_BattleEnemyBattlers[1].stats.max_hp = 1;
            g_Game.members[0].u.turn.action_flags.value &= ~BATTLER_ACTION_DRAGON_FORM;
            break;
        case BOSS_EVENT_RESTART_BEGIN:
            if ((g_Battle.flags & BATTLE_STATE_REPRISAL_PENDING) && (g_Battle.target_selector == 0)) {
                g_BattleBossFlags |= 1;
            }
            break;
        case BOSS_EVENT_TURN_END:
        case BOSS_EVENT_TICK:
        case BOSS_EVENT_EFFECTS_LOADED:
            break;
        case BOSS_EVENT_RESTART_END:
            if (g_Battle.boss_flags & 1) {
                g_Game.members[0].u.turn.command.type   = BATTLE_COMMAND_ABILITY;
                g_Battle.action_type                    = BATTLE_ACTION_ABILITY;
                g_Game.members[0].u.turn.command.target = BATTLE_TARGET_ENEMY_SIDE;
                g_Battle.target_selector                = BATTLE_TARGET_ENEMY_SIDE;
                g_Game.members[0].u.turn.command.id     = ABILITY_WHELP_BREATH;
            }
            break;
        case BOSS_EVENT_BATTLE_RESET:
            g_Game.members[0].u.turn.action_flags.value |= BATTLER_ACTION_DRAGON_FORM;
            break;
    }
    return 0;
}

#include "scenario/state.h"

/* func_800C1FF8 */
MATCH static void Boss_ChooseBattleEnding(void) {
    if (g_Battle.outcome.result & BATTLE_RESULT_DEFEAT) {
        g_ScenarioState.step     = 6;
        g_ScenarioState.sub_step = 0x32;
    } else {
        g_ScenarioState.sub_step++;
    }
    Battle_EndToArea();
}

/* func_800C2060 */
MATCH static void Boss_EndBattle(void) {
    Battle_ShowActorEntry(6);
    Battle_CopyActorEntry(6, (PartyMember*)g_BattleEnemyBattlers, 1);
    SELF_SET(func_800AC754(6));
    Area_SceneSelectRecord(0x5F);
    SELF(PartyMember)->unk_2A = 0;
    SELF(PartyMember)->unk_48 = 0;
    Script_Select(1);
    SELF(PartyMember)->unk_58 = g_BattleEnemyBattlers[0].unk_58;
    SELF(PartyMember)->unk_5A = g_BattleEnemyBattlers[0].unk_5A;
    Battle_ShowActorEntry(7);
    Battle_CopyActorEntry(7, (PartyMember*)&g_BattleEnemyBattlers[1], 1);
    SELF_SET(func_800AC754(7));
    Area_SceneSelectRecord(0x5F);
    SELF(PartyMember)->unk_2A = 0;
    SELF(PartyMember)->unk_48 = 0;
    Script_Select(0);
    SELF(PartyMember)->unk_58 = g_BattleEnemyBattlers[1].unk_58;
    SELF(PartyMember)->unk_5A = g_BattleEnemyBattlers[1].unk_5A;
}

u8 D_800C217C[12] = {0x19, 0x99, 0x1A, 0x9A, 0x1B, 0x9B, 0x1A, 0x9A, 0x19, 0x99, 0x00, 0x00};

u8 D_800C2188[12] = {0x01, 0x81, 0x01, 0x81, 0x01, 0x81, 0x01, 0x81, 0x01, 0x81, 0x00, 0x00};

u8 D_800C2194[12] = {0x14, 0x94, 0x15, 0x95, 0x16, 0x96, 0x15, 0x95, 0x14, 0x94, 0x00, 0x00};

u8 D_800C21A0[12] = {0x00, 0x80, 0x00, 0x80, 0x00, 0x80, 0x00, 0x80, 0x00, 0x80, 0x00, 0x00};

u16 D_800C21AC[4] = {0x0600, 0xFFFF, 0xFFFF, 0xFFFF};

u16 D_800C21B4[4] = {0x0601, 0xFFFF, 0xFFFF, 0xFFFF};

/* D_800C21BC */
Callback g_BossModeHandlers[12] = {Boss_InitEnemyScript, Battle_EnemyDoNothing,  Battle_EnemyRequestStance, Battle_EnemyUpdateIdle,    Battle_EnemyModeStartAction, Battle_EnemyUpdateStrike,
                                   Boss_RunStep,         Battle_EnemyUpdateCast, Battle_EnemyUpdateAction,  Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,       Boss_UpdateStep_800C1980};

/* D_800C21EC */
Callback g_BossStepHandlers[6] = {Battle_EnemyEnterStep1, Battle_EnemyUpdateDamage, Battle_EnemyEnterStep1, Battle_EnemyUpdateRecoil, Boss_EndDefeat2, Battle_EnemyRunHPChange};

Callback D_800C2204[3] = {func_800C19C4, func_800C1A08, Boss_StepScriptAnimation};
Callback D_800C2210[3] = {Boss_DoNothing, Boss_DoNothing_800C1B30, Boss_DoNothing_800C1B38};

Callback D_800C221C[12] = {Boss_InitEnemyScript2, Battle_EnemyDoNothing,  Battle_EnemyRequestStance, Battle_EnemyUpdateIdle,    Battle_EnemyModeStartAction, Battle_EnemyUpdateStrike,
                           Boss_UpdateStep2,      Battle_EnemyUpdateCast, Battle_EnemyUpdateAction,  Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,       Boss_UpdateStep3};

/* D_800C224C */
Callback g_BossStep2Handlers[6] = {Battle_EnemyEnterStep1, Battle_EnemyUpdateDamage, Battle_EnemyEnterStep1, Battle_EnemyUpdateRecoil, Boss_EndDefeat, Battle_EnemyRunHPChange};

/* D_800C2264 */
Callback g_BossStep3StepHandlers[3]       = {func_800C1CE4, func_800C1D24, func_800C1DE0};
/* D_800C2270 */
Callback g_BossEnemyScriptModeHandlers[3] = {Boss_DoNothing_800C1E38, Boss_DoNothing_800C1E40, Boss_DoNothing_800C1E48};
