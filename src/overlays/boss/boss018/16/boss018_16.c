/* boss018: one source file; the bytes show no boundary inside this image. */
#include "boss018_16.h"

static void Boss_EnemyScriptMode(s32 mode);
static void Boss_RunRematchScript(s32 mode);
static void Boss_RunFinalScript(s32 mode);
static void Boss_RunBarrierScript(s32 mode);
static void Boss_SetBarrierTiles(s32 base, s32 pattern);
static u8   Boss_RunBattleEvent(u32 mode);
static void Boss_ChooseBattleEnding(void);
static void Boss_EndBattle(void);
static u8   Boss_RunAltEvent(u32 mode);
static void Boss_ChooseAltEnding(void);
static void Boss_EndAltBattle(void);
static u8   Boss_RunThirdEvent(u32 mode);
static void Boss_ChooseThirdEnding(void);
static void Boss_EndThirdBattle(void);
static void Boss_SyncBarrierTiles(void);
static void Boss_SetCharacterId(void);

/* func_800C184C */
#include "overlays/boss/shared/Boss_RunMode.inc.c"

/* func_800C1890 */
MATCH static void Boss_InitFirstEncounter(void) {
    EnemyBattler* work;

    if (SYS_TestFlag(g_SceneFlags, 53) != 0) {
        g_BattleCurrentEnemy->hp = D_801FD700;
        g_BattleCurrentEnemy->ap = D_801FD6FE;
    } else {
        SYS_SetFlag(g_SceneFlags, 53);
    }
    work = g_BattleCurrentEnemy;
    EnemyBattler_SetScript(work, g_BossFirstScripts, Boss_EnemyScriptMode, g_BossFirstSoundIds);
    ACTOR_SET_MODE(1);
    Script_Request(2);
    Script_AnimStepLoop();
}

/* func_800C1940 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_EndEntrance.inc.c"

/* func_800C197C */
#include "overlays/boss/shared/Boss_EnemyScriptMode.inc.c"

/* func_800C19B4 */
MATCH void Boss_RedirectFirstTarget(void) {
    if (g_Game.members[0].u.turn.command.target == 4) {
        g_Battle.target_selector = 5;
    }
}

/* func_800C19D8 */
MATCH void Boss_DoNothing(void) {
}

/* func_800C19E0 */
MATCH void Boss_DoNothing_800C19E0(void) {
}

/* func_800C19E8 */
MATCH void Boss_RunRematchMode(void) {
    SYS_DISPATCH_TASK(g_BossRematchModeHandlers, mode, g_Self);
}

/* func_800C1A2C */
MATCH static void Boss_InitRematchScript(void) {
    EnemyBattler* work;

    if (SYS_TestFlag(g_SceneFlags, 54) != 0) {
        g_BattleCurrentEnemy->hp = D_801FD700;
        g_BattleCurrentEnemy->ap = D_801FD6FE;
    } else {
        SYS_SetFlag(g_SceneFlags, 54);
    }
    work = g_BattleCurrentEnemy;
    EnemyBattler_SetScript(work, g_BossRematchScripts, Boss_RunRematchScript, g_BossRematchSoundIds);
    ACTOR_SET_MODE(1);
    Script_Request(2);
    Script_AnimStepLoop();
}

/* func_800C1ADC */
MATCH static void Boss_EndRematchEntrance(void) {
    if (Script_AnimStepOnce() != 0) {
        ACTOR_SET_MODE(2);
    }
}

/* func_800C1B18 */
MATCH static void Boss_RunRematchScript(s32 mode) {
    g_BossRematchScriptHandlers[(u8)mode]();
}

/* func_800C1B50 */
MATCH static void Boss_RedirectRematchTarget(void) {
    if (g_Game.members[0].u.turn.command.target == 4) {
        g_Battle.target_selector = 5;
    }
}

/* func_800C1B74 */
MATCH void Boss_DoNothing_800C1B74(void) {
}

/* Boss_DoNothing_800C1B7C */
/* func_800C1B7C */
MATCH static void Boss_DoNothing_800C1B7C(void) {
}

/* func_800C1B84 */
MATCH static void Boss_RunFinalMode(void) {
    SYS_DISPATCH_TASK(g_BossFinalModeHandlers, mode, g_Self);
}

/* func_800C1BC8 */
MATCH static void Boss_InitFinalScript(void) {
    if (SYS_TestFlag(g_SceneFlags, 55) != 0) {
        g_BattleCurrentEnemy->hp = D_801FD700;
        g_BattleCurrentEnemy->ap = D_801FD6FE;
    } else {
        SYS_SetFlag(g_SceneFlags, 55U);
    }
    g_BattleCurrentEnemy->script         = g_BossFinalScripts;
    g_BattleCurrentEnemy->script_handler = Boss_RunFinalScript;
    g_BattleCurrentEnemy->sound_ids      = g_BossFinalSoundIds;
    SELF(PartyMember)->header.mode       = 2;
    Script_AnimStepLoop();
}

/* func_800C1C6C */
MATCH static void Boss_RunFinalScript(s32 mode) {
    g_BossFinalScriptHandlers[(u8)mode]();
}

/* func_800C1CA4 */
MATCH static void Boss_RedirectFinalTarget(void) {
    if (g_Game.members[0].u.turn.command.target == 4) {
        g_Battle.target_selector = 5;
    }
}

/* func_800C1CC8 */
MATCH void Boss_DoNothing_800C1CC8(void) {
}

/* func_800C1CD0 */
MATCH void Boss_DoNothing_800C1CD0(void) {
}

/* func_800C1CD8 */
MATCH void Boss_RunBarrierMode(void) {
    if (SELF(Actor)->vars[2] == 4) {
        if (SYS_TestFlag(g_SceneFlags, 52)) {
            g_BattleCurrentEnemy->script = g_BossRightDamagedScripts;
        } else {
            g_BattleCurrentEnemy->script = g_BossRightBarrierScripts;
        }
    } else {
        if (SYS_TestFlag(g_SceneFlags, 51)) {
            g_BattleCurrentEnemy->script = g_BossLeftDamagedScripts;
        } else {
            g_BattleCurrentEnemy->script = g_BossLeftBarrierScripts;
        }
    }
    g_BossBarrierModeHandlers[SELF(Actor)->header.mode]();
}

/* func_800C1DC4 */
MATCH void Boss_InitBarrierScript(void) {
    if ((SYS_TestFlag(g_SceneFlags, 30) != 0) || (SYS_TestFlag(g_SceneFlags, 35) != 0)) {
        if (SELF(PartyMember)->slot == 4) {
            g_BattleCurrentEnemy->hp = D_801FD702;
        } else {
            g_BattleCurrentEnemy->hp = D_801FD6FC;
        }
    }
    if (SELF(PartyMember)->slot == 5) {
        SELF(PartyMember)->facing |= 2;
        g_BattleCurrentEnemy->script = g_BossLeftBarrierScripts;
    } else {
        g_BattleCurrentEnemy->script = g_BossRightBarrierScripts;
    }
    g_BattleCurrentEnemy->script_handler = Boss_RunBarrierScript;
    g_BattleCurrentEnemy->sound_ids      = g_BossBarrierSoundIds;
    SELF(PartyMember)->header.mode       = 2;
    Script_AnimStepLoop();
}

/* func_800C1EE4 */
MATCH static void Boss_UpdateStep_800C1EE4(void) {
    SYS_DISPATCH_TASK(g_BossBarrierHitHandlers, step, g_Self);
}

/* func_800C1F28 */
MATCH static void Boss_CollapseBarrier(void) {
    Script_Select(4);
    Battle_DefeatEnemy();
    if (SELF(PartyMember)->slot == 4) {
        Boss_SetBarrierTiles(1, 2);
    } else {
        Boss_SetBarrierTiles(0, 2);
    }
    D_801EB66E                         = Area_HeightSample(D_801EB664, D_801EB668);
    COORD_INT(g_Game.members[0].pos.z) = Area_HeightSample(g_Game.members[0].pos.x.fixed, g_Game.members[0].pos.y.fixed);
    SELF(PartyMember)->header.flags &= ~ACTOR_FLAG_HIDDEN;
    ACTOR_SET_MODE(3);
    SELF(PartyMember)->header.step  = 0;
    SELF(PartyMember)->sub.sub_step = 0;
}

/* func_800C1FF8 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_RunStep.inc.c"

/* func_800C203C */
MATCH static void Boss_ShakeBarrier(void) {
    Actor* work;

    work = g_Self;
    work->pos.y.fixed += (g_FrameCount & 0x1) << 9;
}

/* func_800C2064 */
MATCH static void Boss_DoNothing_800C2064(void) {
}

/* func_800C206C */
MATCH static void Boss_DoNothing_800C206C(void) {
}

/* func_800C2074 */
MATCH static void Boss_RunBarrierScript(s32 mode) {
    g_BossBarrierScriptHandlers[(u8)mode]();
}

/* func_800C20AC */
MATCH static void Boss_ClearAction(void) {
    g_Battle.action_type = BATTLE_ACTION_NONE;
}

/* func_800C20BC */
MATCH static void Boss_PlayBarrierHitSE(void) {
    EnemyBattler* work;

    work = g_BattleCurrentEnemy;
    if (work->turn.hp_change > 0) {
        SND_SEQueueSelection((RANDOM_MASK(1)) ? 0x600 : 0x601);
    }
}

/* func_800C210C */
MATCH static void Boss_DoNothing_800C210C(void) {
}

/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_InstallBattleHooks.inc.c"

/* func_800C214C */
MATCH static u8 Boss_RunBattleEvent(u32 mode) {
    BOSS_RUN_BATTLE_EVENT_BODY(mode);
}

/* func_800C2258 */
MATCH static void Boss_ChooseBattleEnding(void) {
    s8 next_step;

    if (!(g_Battle.outcome.result & BATTLE_RESULT_VICTORY)) {
        goto block_4;
    }
    if (g_Battle.boss_flags & 0x2) {
        g_ScenarioState.sub_step = 0x1A;
    } else {
        g_ScenarioState.sub_step = 0x1B;
    }
    Battle_EndVictory();
    goto block_11;
block_4:
    if (g_Battle.boss_flags & 0x1) {
        goto block_7;
    }
    if (SYS_TestFlag(g_SceneFlags, 35) == 0) {
        goto block_9;
    }
    if (SYS_TestFlag(g_SceneFlags, 36) == 0) {
        goto block_8;
    }
block_7:
    Battle_EndDefeat();
    goto block_11;
block_8:
    Boss_SetCharacterId();
    next_step = 0x3A;
    goto block_10;
block_9:
    Boss_SetCharacterId();
    next_step = 0x1C;
block_10:
    g_ScenarioState.sub_step = next_step;
    Battle_EndToArea();
block_11:
    D_801FD702 = D_801EB7DC;
    D_801FD6FC = D_801EB8F4;
    D_801FD700 = D_801EB6C4;
    D_801FD6FE = D_801EB6C6;
    return;
}

/* func_800C2378 */
MATCH static void Boss_EndBattle(void) {
    u8* row;

    row = D_801EB6B2;
    if ((*(u16*)row & 0x4000) == 0) {
        Battle_CopyActorEntry(0, (PartyMember*)(row - 0x82), 1);
        Battle_ShowActorEntry(0);
    }
    Battle_CopyActorEntry(3, (PartyMember*)(row + 0x96), 0);
    Battle_ShowActorEntry(3);
    Battle_CopyActorEntry(4, (PartyMember*)(row + 0x1AE), 0);
    Battle_ShowActorEntry(4);
}

/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_InstallAltHooks.inc.c"

/* func_800C2430 */
MATCH static u8 Boss_RunAltEvent(u32 mode) {
    BOSS_RUN_BATTLE_EVENT_BODY(mode);
}

/* func_800C253C */
MATCH static void Boss_ChooseAltEnding(void) {
    s8 next_step;

    if (!(g_Battle.outcome.result & BATTLE_RESULT_VICTORY)) {
        goto block_4;
    }
    if (g_Battle.boss_flags & 0x2) {
        g_ScenarioState.sub_step = 0x1A;
    } else {
        g_ScenarioState.sub_step = 0x23;
    }
    Battle_EndVictory();
    goto block_11;
block_4:
    if (g_Battle.boss_flags & 0x1) {
        goto block_7;
    }
    if (SYS_TestFlag(g_SceneFlags, 35) == 0) {
        goto block_9;
    }
    if (SYS_TestFlag(g_SceneFlags, 36) == 0) {
        goto block_8;
    }
block_7:
    Battle_EndDefeat();
    goto block_11;
block_8:
    Boss_SetCharacterId();
    next_step = 0x3A;
    goto block_10;
block_9:
    Boss_SetCharacterId();
    next_step = 0x1C;
block_10:
    g_ScenarioState.sub_step = next_step;
    Battle_EndToArea();
block_11:
    D_801FD702 = D_801EB7DC;
    D_801FD6FC = D_801EB8F4;
    D_801FD700 = D_801EB6C4;
    D_801FD6FE = D_801EB6C6;
    return;
}

/* func_800C265C */
MATCH static void Boss_EndAltBattle(void) {
    u8* row;

    row = D_801EB6B2;
    if ((*(u16*)row & 0x4000) == 0) {
        Battle_CopyActorEntry(1, (PartyMember*)(row - 0x82), 1);
        Battle_ShowActorEntry(1);
    }
    Battle_CopyActorEntry(3, (PartyMember*)(row + 0x96), 0);
    Battle_ShowActorEntry(3);
    Battle_CopyActorEntry(4, (PartyMember*)(row + 0x1AE), 0);
    Battle_ShowActorEntry(4);
}

/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_InstallThirdHooks.inc.c"

/* func_800C2714 */
MATCH static u8 Boss_RunThirdEvent(u32 mode) {
    BOSS_RUN_BATTLE_EVENT_BODY(mode);
}

/* func_800C2820 */
MATCH static void Boss_ChooseThirdEnding(void) {
    s8 step;

    if (!(g_Battle.outcome.result & BATTLE_RESULT_VICTORY)) {
        goto block_4;
    }
    if (g_Battle.boss_flags & 0x2) {
        g_ScenarioState.sub_step = 0x1A;
    } else {
        g_ScenarioState.sub_step = 0x29;
    }
    Battle_EndVictory();
    goto block_11;
block_4:
    if (g_Battle.boss_flags & 0x1) {
        goto block_7;
    }
    if (SYS_TestFlag(g_SceneFlags, 35) == 0) {
        goto block_9;
    }
    if (SYS_TestFlag(g_SceneFlags, 36) == 0) {
        goto block_8;
    }
block_7:
    Battle_EndDefeat();
    goto block_11;
block_8:
    step = 0x3A;
    goto block_10;
block_9:
    step = 0x1C;
block_10:
    g_ScenarioState.sub_step = step;
    Boss_SetCharacterId();
    Battle_EndToArea();
block_11:
    D_801FD702 = D_801EB7DC;
    D_801FD6FC = D_801EB8F4;
    D_801FD700 = D_801EB6C4;
    D_801FD6FE = D_801EB6C6;
}

/* func_800C292C */
MATCH static void Boss_EndThirdBattle(void) {
    u8* row;

    row = D_801EB6B2;
    if ((*(u16*)row & 0x4000) == 0) {
        Battle_CopyActorEntry(2, (PartyMember*)(row - 0x82), 1);
        Battle_ShowActorEntry(2);
    }
    Battle_CopyActorEntry(3, (PartyMember*)(row + 0x96), 0);
    Battle_ShowActorEntry(3);
    Battle_CopyActorEntry(4, (PartyMember*)(row + 0x1AE), 0);
    Battle_ShowActorEntry(4);
}

#include "area/area.h"

/* func_800C29AC */
MATCH static void Boss_SetBarrierTiles(s32 base, s32 pattern) {
    s32 row;
    s32 col;

    for (row = 0; row < 2; row++) {
        for (col = 0; col < 2; col++) {
            MEM_PTR(u32, MAP_BUNDLE_BASE + AREA_MAP_BUNDLE_SIZE)
            [(g_BossBarrierTileOrigins[base].y + row) * AREA_MAP_BUNDLE->width + (g_BossBarrierTileOrigins[base].x + col)] = g_BossBarrierTilePatterns[pattern];
        }
    }
}

/* func_800C2A40 */
MATCH static void Boss_SetCharacterId(void) {
    switch (g_Game.members[0].chr.character_id) {
        case CHAR_ID_RYU_YOUNG:
            g_Game.battle_order = 0x2C;
            break;
        case CHAR_ID_NINA_YOUNG:
            g_Game.battle_order = 0x2D;
            break;
        case CHAR_ID_MOMO:
            g_Game.battle_order = 0x2E;
            break;
        case CHAR_ID_PECO:
            g_Game.battle_order = 0x2F;
            break;
    }
}

/* func_800C2AA4 */
MATCH static void Boss_SyncBarrierTiles(void) {
    if (!(g_BattleEnemyBattlers[1].status & STATUS_KO)) {
        if (g_BattleEnemyBattlers[1].status & STATUS_LOW_HP) {
            SYS_SetFlag(g_SceneFlags, 52);
            SELF_SET(&g_BattleEnemyBattlers[1]);
            Script_Request(3);
            Boss_SetBarrierTiles(1, 1);
        } else {
            SYS_ClearFlag(g_SceneFlags, 52);
            SELF_SET(&g_BattleEnemyBattlers[1]);
            Script_Request(2);
            Boss_SetBarrierTiles(1, 0);
        }
    }
    if (!(g_BattleEnemyBattlers[2].status & STATUS_KO)) {
        if (g_BattleEnemyBattlers[2].status & STATUS_LOW_HP) {
            SYS_SetFlag(g_SceneFlags, 51);
            SELF_SET(&g_BattleEnemyBattlers[2]);
            Script_Request(3);
            Boss_SetBarrierTiles(0, 1);
        } else {
            SYS_ClearFlag(g_SceneFlags, 51);
            SELF_SET(&g_BattleEnemyBattlers[2]);
            Script_Request(2);
            Boss_SetBarrierTiles(0, 0);
        }
    }
    D_801EB66E                         = Area_HeightSample(D_801EB664, D_801EB668);
    COORD_INT(g_Game.members[0].pos.z) = Area_HeightSample(g_Game.members[0].pos.x.fixed, g_Game.members[0].pos.y.fixed);
    if (g_Game.members[0].u.turn.action_flags.value & 2) {
        D_801EBF5C = g_Game.members[0].pos.z.fixed;
    }
}

/* D_800C2C38 */
u8 g_BossFirstScripts[12] = {0x03, 0x83, 0x04, 0x84, 0x05, 0x85, 0x04, 0x84, 0x03, 0x83, 0x00, 0x00};

/* D_800C2C44 */
u8 g_BossRematchScripts[12] = {0x03, 0x83, 0x04, 0x84, 0x05, 0x85, 0x04, 0x84, 0x03, 0x83, 0x00, 0x00};

/* D_800C2C50 */
u8 g_BossFinalScripts[12] = {0x03, 0x83, 0x04, 0x84, 0x05, 0x85, 0x04, 0x84, 0x03, 0x83, 0x00, 0x00};

/* D_800C2C5C */
u8 g_BossRightBarrierScripts[12] = {0x82, 0x02, 0x82, 0x02, 0x82, 0x02, 0x82, 0x02, 0x82, 0x02, 0x00, 0x00};

/* D_800C2C68 */
u8 g_BossRightDamagedScripts[12] = {0x83, 0x03, 0x83, 0x03, 0x83, 0x03, 0x83, 0x03, 0x83, 0x03, 0x00, 0x00};

/* D_800C2C74 */
u8 g_BossLeftBarrierScripts[12] = {0x02, 0x82, 0x02, 0x82, 0x02, 0x82, 0x02, 0x82, 0x02, 0x82, 0x00, 0x00};

/* D_800C2C80 */
u8 g_BossLeftDamagedScripts[12] = {0x03, 0x83, 0x03, 0x83, 0x03, 0x83, 0x03, 0x83, 0x02, 0x82, 0x00, 0x00};

/* D_800C2C8C */
u16 g_BossFirstSoundIds[4] = {0x0602, 0x0602, 0xFFFF, 0xFFFF};

/* D_800C2C94 */
u16 g_BossRematchSoundIds[4] = {0x0602, 0x0602, 0xFFFF, 0xFFFF};

/* D_800C2C9C */
u16 g_BossFinalSoundIds[4] = {0x0602, 0x0602, 0xFFFF, 0xFFFF};

/* D_800C2CA4 */
u16 g_BossBarrierSoundIds[4] = {0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF};

/* D_800C2CAC */
Callback g_BossModeHandlers[12] = {Boss_InitFirstEncounter, Boss_EndEntrance,       Battle_EnemyRequestStance, Battle_EnemyUpdateIdle,    Battle_EnemyModeStartAction, Battle_EnemyUpdateStrike,
                                   Battle_EnemyUpdateHit,   Battle_EnemyUpdateCast, Battle_EnemyUpdateAction,  Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,       func_801E5288};

/* D_800C2CDC */
Callback g_BossEnemyScriptModeHandlers[3] = {Boss_RedirectFirstTarget, Boss_DoNothing, Boss_DoNothing_800C19E0};

/* D_800C2CE8 */
Callback g_BossRematchModeHandlers[12] = {Boss_InitRematchScript, Boss_EndRematchEntrance, Battle_EnemyRequestStance, Battle_EnemyUpdateIdle,    Battle_EnemyModeStartAction, Battle_EnemyUpdateStrike,
                                          Battle_EnemyUpdateHit,  Battle_EnemyUpdateCast,  Battle_EnemyUpdateAction,  Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,       func_801E5288};

/* D_800C2D18 */
Callback g_BossRematchScriptHandlers[3] = {Boss_RedirectRematchTarget, Boss_DoNothing_800C1B74, Boss_DoNothing_800C1B7C};

/* D_800C2D24 */
Callback g_BossFinalModeHandlers[12] = {Boss_InitFinalScript,  Battle_EnemyDoNothing,  Battle_EnemyRequestStance, Battle_EnemyUpdateIdle,    Battle_EnemyModeStartAction, Battle_EnemyUpdateStrike,
                                        Battle_EnemyUpdateHit, Battle_EnemyUpdateCast, Battle_EnemyUpdateAction,  Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,       func_801E5288};

/* D_800C2D54 */
Callback g_BossFinalScriptHandlers[3] = {Boss_RedirectFinalTarget, Boss_DoNothing_800C1CC8, Boss_DoNothing_800C1CD0};

/* D_800C2D60 */
Callback g_BossBarrierModeHandlers[13] = {Boss_InitBarrierScript,
                                          Battle_EnemyDoNothing,
                                          Battle_EnemyRequestStance,
                                          Battle_EnemyUpdateIdle,
                                          Battle_EnemyModeStartAction,
                                          Battle_EnemyUpdateStrike,
                                          Boss_UpdateStep_800C1EE4,
                                          Battle_EnemyUpdateCast,
                                          Battle_EnemyUpdateAction,
                                          Battle_EnemyRunEscapeStep,
                                          Battle_EnemyDoNothing,
                                          func_801E5288,
                                          Boss_RunStep};

/* D_800C2D94 */
Callback g_BossBarrierHitHandlers[6] = {Battle_EnemyEnterStep1, Battle_EnemyUpdateDamage, Battle_EnemyEnterStep1, Battle_EnemyUpdateRecoil, Boss_CollapseBarrier, Battle_EnemyRunHPChange};

/* D_800C2DAC */
Callback g_BossStepHandlers[3]          = {Boss_ShakeBarrier, Boss_DoNothing_800C2064, Boss_DoNothing_800C206C};
/* D_800C2DB8 */
Callback g_BossBarrierScriptHandlers[3] = {Boss_ClearAction, Boss_PlayBarrierHitSE, Boss_DoNothing_800C210C};

/* D_800C2DC4 */
Cell2 g_BossBarrierTileOrigins[2] = {{199, 15}, {193, 15}};

/* D_800C2DC8 */
u32 g_BossBarrierTilePatterns[3] = {0x10101010, 0xA0A0A0A, 0x6060606};
