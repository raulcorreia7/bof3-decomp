/* boss001: one source file; the bytes show no boundary inside this image. */
#include "boss001_13.h"

static void Boss_RunGaryScript(s32 mode);
static void Boss_RunMoguScript(s32 mode);
static u8   Boss_RunBattleEvent(u32 mode);
static void Boss_ChooseBattleEnding(void);
static void Boss_EndBattle(void);

/* func_800C1820 */
#include "overlays/boss/shared/Boss_RunMode.inc.c"

/* func_800C1864 */
MATCH static void Boss_InitGaryScript(void) {
    Boss_StartEnemyScript(g_BossGaryScripts, GUEST_CELL_AS(EnemyScriptCallback, Boss_RunGaryScript),
                          g_BossGarySoundIds);
}

/* func_800C18BC */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_RunStep.inc.c"

/* func_800C1900 */
MATCH static void Boss_EndGaryDefeat(void) {
    BOSS_END_DEFEAT();
}

/* func_800C1980 */
MATCH static void Boss_RunGaryCollapse(void) {
    SYS_DISPATCH_TASK_CELL(g_BossGaryCollapseStepHandlers, step, g_Self);
}

/* func_800C19C4 */
MATCH static void Boss_StartCharCollapse(void) {
    Battle_RequestEnemyScript(4);
    Area_CellSetPalette(99, 20);
    SELF(PartyMember)->header.step++;
}

/* func_800C1A08 */
MATCH static void Boss_DropCharredBody(void) {
    s32 y;

    if (g_Battle.work == 0) {
        y                                   = SELF(PartyMember)->pos.y.fixed + COORD_HALF;
        SELF(PartyMember)->pos.y.fixed      = y;
        COORD_INT(SELF(PartyMember)->pos.z) = Area_HeightSample(SELF(PartyMember)->pos.x.fixed, y);
        Area_SceneSelectRecord(0x5F);
        g_BattleCurrentEnemy->script = g_BossGaryCharredScripts;
        SELF(PartyMember)->mirror    = 0;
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
MATCH static void Boss_RunGaryScript(s32 mode) {
    CALL_GUEST(g_BossGaryScriptHandlers[(u8)mode])();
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
MATCH void Boss_RunMoguMode(void) {
    SYS_DISPATCH_TASK_CELL(g_BossMoguModeHandlers, mode, g_Self);
}

/* func_800C1B84 */
MATCH static void Boss_InitMoguScript(void) {
    Boss_StartEnemyScript(g_BossMoguScripts, GUEST_CELL_AS(EnemyScriptCallback, Boss_RunMoguScript),
                          g_BossMoguSoundIds);
}

/* func_800C1BDC */
MATCH static void Boss_RunMoguHitStep(void) {
    SYS_DISPATCH_TASK_CELL(g_BossMoguHitStepHandlers, step, g_Self);
}

/* func_800C1C20 */
MATCH static void Boss_EndMoguDefeat(void) {
    BOSS_END_DEFEAT();
}

/* func_800C1CA0 */
MATCH static void Boss_RunMoguCollapse(void) {
    SYS_DISPATCH_TASK_CELL(g_BossMoguCollapseStepHandlers, step, g_Self);
}

/* func_800C1CE4 */
MATCH static void Boss_StartCharTimer(void) {
    PartyMember* work;

    Battle_RequestEnemyScript(4);
    work          = SELF(PartyMember);
    g_Battle.work = 0x3C;
    work->header.step++;
}

/* func_800C1D24 */
MATCH static void Boss_DropMoguBody(void) {
    volatile u16* counter;
    u16           timer;
    s32           y;

    counter  = &g_Battle.work;
    timer    = *counter - 1;
    *counter = timer;
    if (timer == 0) {
        y                                   = SELF(PartyMember)->pos.y.fixed + COORD_HALF;
        SELF(PartyMember)->pos.y.fixed      = y;
        COORD_INT(SELF(PartyMember)->pos.z) = Area_HeightSample(SELF(PartyMember)->pos.x.fixed, y);
        Area_SceneSelectRecord(0x5F);
        g_BattleCurrentEnemy->script = g_BossMoguCharredScripts;
        SELF(PartyMember)->mirror    = 0;
        Script_Select(0U);
        SELF(PartyMember)->header.step += 1;
    }
    Script_AnimStepLoop();
}

/* func_800C1DE0 */
MATCH static void Boss_LoopMoguAnim(void) {
    Script_AnimStepLoop();
}

/* func_800C1E00 */
MATCH static void Boss_RunMoguScript(s32 mode) {
    CALL_GUEST(g_BossMoguScriptHandlers[(u8)mode])();
}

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
            if (g_Battle.action->ability_id != ABILITY_WHELP_BREATH) {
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
    SELF(PartyMember)->mirror     = 0;
    SELF(PartyMember)->scale_flag = 0;
    Script_Select(1);
    SELF(PartyMember)->script_pc   = g_BattleEnemyBattlers[0].script_pc;
    SELF(PartyMember)->frame_cells = g_BattleEnemyBattlers[0].frame_cells;
    Battle_ShowActorEntry(7);
    Battle_CopyActorEntry(7, (PartyMember*)&g_BattleEnemyBattlers[1], 1);
    SELF_SET(func_800AC754(7));
    Area_SceneSelectRecord(0x5F);
    SELF(PartyMember)->mirror     = 0;
    SELF(PartyMember)->scale_flag = 0;
    Script_Select(0);
    SELF(PartyMember)->script_pc   = g_BattleEnemyBattlers[1].script_pc;
    SELF(PartyMember)->frame_cells = g_BattleEnemyBattlers[1].frame_cells;
}

/* D_800C217C */
u8 g_BossGaryScripts[12] = {0x19, 0x99, 0x1A, 0x9A, 0x1B, 0x9B, 0x1A, 0x9A, 0x19, 0x99, 0x00, 0x00};

/* D_800C2188 */
u8 g_BossGaryCharredScripts[12] = {0x01, 0x81, 0x01, 0x81, 0x01, 0x81, 0x01, 0x81, 0x01, 0x81, 0x00, 0x00};

/* D_800C2194 */
u8 g_BossMoguScripts[12] = {0x14, 0x94, 0x15, 0x95, 0x16, 0x96, 0x15, 0x95, 0x14, 0x94, 0x00, 0x00};

/* D_800C21A0 */
u8 g_BossMoguCharredScripts[12] = {0x00, 0x80, 0x00, 0x80, 0x00, 0x80, 0x00, 0x80, 0x00, 0x80, 0x00, 0x00};

/* D_800C21AC */
u16 g_BossGarySoundIds[4] = {0x0600, 0xFFFF, 0xFFFF, 0xFFFF};

/* D_800C21B4 */
u16 g_BossMoguSoundIds[4] = {0x0601, 0xFFFF, 0xFFFF, 0xFFFF};

/* D_800C21BC */
GuestCallback g_BossModeHandlers[12] = {GUEST_CELL(Boss_InitGaryScript),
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
                                        GUEST_CELL(Boss_RunGaryCollapse)};

/* D_800C21EC */
GuestCallback g_BossStepHandlers[6] = {GUEST_CELL(Battle_EnemyEnterStep1), GUEST_CELL(Battle_EnemyUpdateDamage),
                                       GUEST_CELL(Battle_EnemyEnterStep1), GUEST_CELL(Battle_EnemyUpdateRecoil),
                                       GUEST_CELL(Boss_EndGaryDefeat),     GUEST_CELL(Battle_EnemyRunHPChange)};

/* D_800C2204 */
GuestCallback g_BossGaryCollapseStepHandlers[3] = {GUEST_CELL(Boss_StartCharCollapse), GUEST_CELL(Boss_DropCharredBody),
                                                   GUEST_CELL(Boss_StepScriptAnimation)};
/* D_800C2210 */
GuestCallback g_BossGaryScriptHandlers[3]       = {GUEST_CELL(Boss_DoNothing), GUEST_CELL(Boss_DoNothing_800C1B30),
                                                   GUEST_CELL(Boss_DoNothing_800C1B38)};

/* D_800C221C */
GuestCallback g_BossMoguModeHandlers[12] = {
    GUEST_CELL(Boss_InitMoguScript),         GUEST_CELL(Battle_EnemyDoNothing),
    GUEST_CELL(Battle_EnemyRequestStance),   GUEST_CELL(Battle_EnemyUpdateIdle),
    GUEST_CELL(Battle_EnemyModeStartAction), GUEST_CELL(Battle_EnemyUpdateStrike),
    GUEST_CELL(Boss_RunMoguHitStep),         GUEST_CELL(Battle_EnemyUpdateCast),
    GUEST_CELL(Battle_EnemyUpdateAction),    GUEST_CELL(Battle_EnemyRunEscapeStep),
    GUEST_CELL(Battle_EnemyDoNothing),       GUEST_CELL(Boss_RunMoguCollapse)};

/* D_800C224C */
GuestCallback g_BossMoguHitStepHandlers[6] = {GUEST_CELL(Battle_EnemyEnterStep1), GUEST_CELL(Battle_EnemyUpdateDamage),
                                              GUEST_CELL(Battle_EnemyEnterStep1), GUEST_CELL(Battle_EnemyUpdateRecoil),
                                              GUEST_CELL(Boss_EndMoguDefeat),     GUEST_CELL(Battle_EnemyRunHPChange)};

/* D_800C2264 */
GuestCallback g_BossMoguCollapseStepHandlers[3] = {GUEST_CELL(Boss_StartCharTimer), GUEST_CELL(Boss_DropMoguBody),
                                                   GUEST_CELL(Boss_LoopMoguAnim)};
/* D_800C2270 */
GuestCallback g_BossMoguScriptHandlers[3] = {GUEST_CELL(Boss_DoNothing_800C1E38), GUEST_CELL(Boss_DoNothing_800C1E40),
                                             GUEST_CELL(Boss_DoNothing_800C1E48)};
