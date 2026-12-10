/* boss002: one source file; the bytes show no boundary inside this image. */
#include "boss002_16.h"
#include "menu/save_data.h"

static void Boss_EnemyScriptMode(s32 mode);
static void Boss_RunNueCaveScript(s32 mode);
static void Boss_RunSample1Script(s32 mode);
static u8   Boss_RunMtGlausEvent(u32 mode);
static void Boss_ChooseMtGlausEnding(void);
static void Boss_EndMtGlausBattle(void);
static u8   Boss_RunNueCaveEvent(u32 mode);
static void Boss_ChooseNueCaveEnding(void);
static void Boss_EndNueCaveBattle(void);
static u8   Boss_RunSample1Event(u32 mode);
static void Boss_ChooseSample1Ending(void);
static void Boss_EndSample1Battle(void);

/* func_800C1804 */
#include "overlays/boss/shared/Boss_RunMode.inc.c"

/* func_800C1848 */
MATCH static void Boss_InitEnemyScript(void) {
    Boss_StartEnemyScript(g_BossNueScripts, GUEST_CELL_AS(EnemyScriptCallback, Boss_EnemyScriptMode),
                          g_BossNueSoundIds);
}

/* func_800C18A0 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_RunStep.inc.c"

/* func_800C18E4 */
MATCH static void Boss_StartFleeAnim(void) {
    Script_Select(6);
    SELF(Actor)->header.step++;
}

/* func_800C191C */
MATCH static void Boss_EndFleeAnim(void) {
    u8* record;
    u8* flags;
    s32 index;

    Script_AnimStepOnce();
    index  = (u8)Battle_FindActorByEntry(0);
    record = &g_Actors[index].interaction_flags;
    if (!Actor_DispatchMovement(record, 0, -0xE, 0x40, -0x400, 0xFF, 0)) {
        Battle_ClearSlotPending(SELF(Actor)->vars[2]);
        flags = &g_Battle.outcome.result;
        *flags |= BATTLE_RESULT_VICTORY;
        func_800ACFF4();
    }
}

/* func_800C19C8 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_EnemyScriptMode.inc.c"

/* func_800C1A00 */
MATCH static void Boss_TriggerRetreat(void) {
    EnemyBattler* work;

    work = g_BattleCurrentEnemy;
    if (work->hp == 65535) {
        g_Battle.action_type = 3;
        SELF(Actor)->vars[1] = 0;
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_ENEMY, 2));
    }
}

/* func_800C1A4C */
MATCH static void Boss_CheckRetreatHP(void) {
    EnemyBattler* work;
    u8*           flags;
    u32           limit;
    s32           remaining;

    work      = g_BattleCurrentEnemy;
    remaining = work->hp - work->turn.hp_change;
    limit     = work->stats.max_hp >> 2;
    if (!((s32)limit < remaining)) {
        flags = &g_Battle.boss_flags;
        *flags |= 1;
        work->hp = 65535;
    }
}

/* func_800C1AA0 */
MATCH static void Boss_DoNothing_800C1AA0(void) {
}

/* func_800C1AA8 */
MATCH static void Boss_RunNueCaveMode(void) {
    SYS_DISPATCH_TASK_CELL(g_BossNueCaveModeHandlers, mode, g_Self);
}

/* func_800C1AEC */
MATCH static void Boss_InitNueCaveScript(void) {
    Boss_StartEnemyScript(g_BossNueScripts, GUEST_CELL_AS(EnemyScriptCallback, Boss_RunNueCaveScript),
                          g_BossNueSoundIds);
}

/* func_800C1B44 */
MATCH static void Boss_RunNueCaveHitStep(void) {
    SYS_DISPATCH_TASK_CELL(g_BossNueCaveHitStepHandlers, step, g_Self);
}

/* func_800C1B88 */
MATCH static void Boss_EndDefeat(void) {
    BOSS_END_DEFEAT();
}

/* func_800C1C08 */
MATCH static void Boss_RunNueCaveScript(s32 mode) {
    CALL_GUEST(g_BossNueCaveScriptHandlers[(u8)mode])();
}

/* func_800C1C40 */
MATCH void Boss_DoNothing(void) {
}

/* func_800C1C48 */
MATCH static void Boss_DoNothing_800C1C48(void) {
}

/* func_800C1C50 */
MATCH static void Boss_DoNothing_800C1C50(void) {
}

/* func_800C1C58 */
MATCH static void Boss_RunSample1Mode(void) {
    SYS_DISPATCH_TASK_CELL(g_BossSample1ModeHandlers, mode, g_Self);
}

/* func_800C1C9C */
MATCH static void Boss_InitSample1Script(void) {
    Boss_StartEnemyScriptAction(g_BossNueScripts, GUEST_CELL_AS(EnemyScriptCallback, Boss_RunSample1Script),
                                g_BossSample1SoundIds);
}

/* func_800C1D00 */
MATCH static void Boss_RunSample1Script(s32 mode) {
    CALL_GUEST(g_BossSample1ScriptHandlers[(u8)mode])();
}

/* func_800C1D38 */
MATCH static void Boss_DoNothing_800C1D38(void) {
}

/* func_800C1D40 */
MATCH static void Boss_DoNothing_800C1D40(void) {
}

/* func_800C1D48 */
MATCH static void Boss_DoNothing_800C1D48(void) {
}

/* func_800C1D50 */
MATCH static void Boss_InstallMtGlausHooks(void) {
    BOSS_INSTALL_HOOKS(GUEST_CELL(Boss_ChooseMtGlausEnding), GUEST_CELL(Boss_EndMtGlausBattle),
                       GUEST_CELL_AS(BossEventCallback, Boss_RunMtGlausEvent));
}

/* func_800C1D88 */
MATCH static u8 Boss_RunMtGlausEvent(u32 mode) {
    if ((u8)mode == 0) {
        if BATTLE_IS_VICTORY () {
            g_UIPanelMode = 2;
            UI_MessageStartArea(MSG_BOSS002_025);
        }
    }
    return 0;
}

/* func_800C1DD4 */
MATCH static void Boss_ChooseMtGlausEnding(void) {
    if (LOWU(g_Battle.outcome.result) & 0x6) {
        Battle_ClearActorEntry(0);
        g_ScriptVars[0]       = 0x24;
        g_SaveData.snd_bgm_id = 0x1B;
        Battle_EndVictory();
    } else {
        Battle_EndDefeat();
    }
}

/* func_800C1E34 */
MATCH static void Boss_EndMtGlausBattle(void) {
}

/* func_800C1E3C */
MATCH static void Boss_InstallNueCaveHooks(void) {
    BOSS_INSTALL_HOOKS(GUEST_CELL(Boss_ChooseNueCaveEnding), GUEST_CELL(Boss_EndNueCaveBattle),
                       GUEST_CELL_AS(BossEventCallback, Boss_RunNueCaveEvent));
}

/* func_800C1E74 */
MATCH static u8 Boss_RunNueCaveEvent(u32 mode) {
    return 0;
}

/* func_800C1E7C */
MATCH static void Boss_ChooseNueCaveEnding(void) {
    if (LOWU(g_Battle.outcome.result) & 0x6) {
        Battle_CopyActorEntry(0, (PartyMember*)g_BattleEnemyBattlers, 0);
        g_ScriptVars[0]       = 0x6D;
        g_SaveData.snd_bgm_id = 0x18;
        Battle_EndVictory();
    } else {
        Battle_EndDefeat();
    }
}

/* func_800C1EE8 */
MATCH static void Boss_EndNueCaveBattle(void) {
    Battle_ShowActorEntry(0);
}

/* func_800C1F08 */
MATCH static void Boss_InstallSample1Hooks(void) {
    BOSS_INSTALL_HOOKS(GUEST_CELL(Boss_ChooseSample1Ending), GUEST_CELL(Boss_EndSample1Battle),
                       GUEST_CELL_AS(BossEventCallback, Boss_RunSample1Event));
}

/* func_800C1F40 */
MATCH static u8 Boss_RunSample1Event(u32 mode) {
    return 0;
}

/* func_800C1F48 */
MATCH static void Boss_ChooseSample1Ending(void) {
    if (g_Battle.outcome.result & BATTLE_RESULT_VICTORY) {
        g_ScenarioState.sub_step = 5;
        Battle_EndVictory();
    } else {
        Battle_EndDefeat();
    }
}

/* func_800C1F94 */
MATCH static void Boss_EndSample1Battle(void) {
}

/* D_800C1F9C */
u8 g_BossNueScripts[16] = {0x00, 0x00, 0x01, 0x01, 0x03, 0x03, 0x08, 0x08,
                           0x00, 0x00, 0x05, 0x06, 0x07, 0x00, 0x00, 0x00};

/* D_800C1FAC */
u16 g_BossNueSoundIds[4] = {0x0600, 0x0600, 0xFFFF, 0x0601};

/* D_800C1FB4 */
u16 g_BossSample1SoundIds[4] = {0x0600, 0x0600, 0xFFFF, 0xFFFF};

/* D_800C1FBC */
GuestCallback g_BossModeHandlers[12] = {
    GUEST_CELL(Boss_InitEnemyScript),   GUEST_CELL(Battle_EnemyDoNothing),       GUEST_CELL(Battle_EnemyRequestStance),
    GUEST_CELL(Battle_EnemyUpdateIdle), GUEST_CELL(Battle_EnemyModeStartAction), GUEST_CELL(Battle_EnemyUpdateStrike),
    GUEST_CELL(Battle_EnemyUpdateHit),  GUEST_CELL(Battle_EnemyUpdateCast),      GUEST_CELL(Battle_EnemyUpdateAction),
    GUEST_CELL(Boss_RunStep),           GUEST_CELL(Battle_EnemyDoNothing),       GUEST_CELL(func_801E5288)};

/* D_800C1FEC */
GuestCallback g_BossStepHandlers[2]            = {GUEST_CELL(Boss_StartFleeAnim), GUEST_CELL(Boss_EndFleeAnim)};
/* D_800C1FF4 */
GuestCallback g_BossEnemyScriptModeHandlers[3] = {GUEST_CELL(Boss_TriggerRetreat), GUEST_CELL(Boss_CheckRetreatHP),
                                                  GUEST_CELL(Boss_DoNothing_800C1AA0)};

/* D_800C2000 */
GuestCallback g_BossNueCaveModeHandlers[12] = {
    GUEST_CELL(Boss_InitNueCaveScript),      GUEST_CELL(Battle_EnemyDoNothing),
    GUEST_CELL(Battle_EnemyRequestStance),   GUEST_CELL(Battle_EnemyUpdateIdle),
    GUEST_CELL(Battle_EnemyModeStartAction), GUEST_CELL(Battle_EnemyUpdateStrike),
    GUEST_CELL(Boss_RunNueCaveHitStep),      GUEST_CELL(Battle_EnemyUpdateCast),
    GUEST_CELL(Battle_EnemyUpdateAction),    GUEST_CELL(Battle_EnemyRunEscapeStep),
    GUEST_CELL(Battle_EnemyDoNothing),       GUEST_CELL(func_801E5288)};

/* D_800C2030 */
GuestCallback g_BossNueCaveHitStepHandlers[6] = {
    GUEST_CELL(Battle_EnemyEnterStep1),   GUEST_CELL(Battle_EnemyUpdateDamage), GUEST_CELL(Battle_EnemyEnterStep1),
    GUEST_CELL(Battle_EnemyUpdateRecoil), GUEST_CELL(Boss_EndDefeat),           GUEST_CELL(Battle_EnemyRunHPChange)};

/* D_800C2048 */
GuestCallback g_BossNueCaveScriptHandlers[3] = {GUEST_CELL(Boss_DoNothing), GUEST_CELL(Boss_DoNothing_800C1C48),
                                                GUEST_CELL(Boss_DoNothing_800C1C50)};

/* D_800C2054 */
GuestCallback g_BossSample1ModeHandlers[12] = {
    GUEST_CELL(Boss_InitSample1Script),      GUEST_CELL(Battle_EnemyDoNothing),
    GUEST_CELL(Battle_EnemyRequestStance),   GUEST_CELL(Battle_EnemyUpdateIdle),
    GUEST_CELL(Battle_EnemyModeStartAction), GUEST_CELL(Battle_EnemyUpdateStrike),
    GUEST_CELL(Battle_EnemyUpdateHit),       GUEST_CELL(Battle_EnemyUpdateCast),
    GUEST_CELL(Battle_EnemyUpdateAction),    GUEST_CELL(Battle_EnemyRunEscapeStep),
    GUEST_CELL(Battle_EnemyDoNothing),       GUEST_CELL(func_801E5288)};

/* D_800C2084 */
GuestCallback g_BossSample1ScriptHandlers[3] = {
    GUEST_CELL(Boss_DoNothing_800C1D38), GUEST_CELL(Boss_DoNothing_800C1D40), GUEST_CELL(Boss_DoNothing_800C1D48)};
