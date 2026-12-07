/* boss018: one source file; the bytes show no boundary inside this image. */
#include "boss018_16.h"

static void Boss_EnemyScriptMode(s32 mode);
static void Boss_EnemyScriptMode2(s32 mode);
static void Boss_EnemyScriptMode3(s32 mode);
static void Boss_EnemyScriptMode4(s32 mode);
static void func_800C29AC(s32 base, s32 pattern);
static u8   Boss_RunBattleEvent(u32 mode);
static void Boss_ChooseBattleEnding(void);
static void Boss_EndBattle(void);
static u8   Boss_RunBattleEventSet2(u32 mode);
static void Boss_ChooseBattleEndingSet2(void);
static void Boss_EndBattleSet2(void);
static u8   Boss_RunBattleEventSet3(u32 mode);
static void Boss_ChooseBattleEndingSet3(void);
static void Boss_EndBattleSet3(void);
static void func_800C2AA4(void);
static void Boss_SetCharacterId(void);

/* func_800C184C */
#include "overlays/boss/shared/Boss_RunMode.inc.c"

MATCH static void func_800C1890(void) {
    EnemyBattler* work;

    if (SYS_TestFlag(g_SceneFlags, 53) != 0) {
        g_BattleCurrentEnemy->hp = D_801FD700;
        g_BattleCurrentEnemy->ap = D_801FD6FE;
    } else {
        SYS_SetFlag(g_SceneFlags, 53);
    }
    work = g_BattleCurrentEnemy;
    EnemyBattler_SetScript(work, D_800C2C38, Boss_EnemyScriptMode, D_800C2C8C);
    ACTOR_SET_MODE(1);
    Script_Request(2);
    Script_AnimStepLoop();
}

/* func_800C1940 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_EndEntrance.inc.c"

/* func_800C197C */
#include "overlays/boss/shared/Boss_EnemyScriptMode.inc.c"

MATCH void func_800C19B4(void) {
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
MATCH void func_800C19E8(void) {
    SYS_DISPATCH_TASK(D_800C2CE8, mode, g_Self);
}

MATCH static void func_800C1A2C(void) {
    EnemyBattler* work;

    if (SYS_TestFlag(g_SceneFlags, 54) != 0) {
        g_BattleCurrentEnemy->hp = D_801FD700;
        g_BattleCurrentEnemy->ap = D_801FD6FE;
    } else {
        SYS_SetFlag(g_SceneFlags, 54);
    }
    work = g_BattleCurrentEnemy;
    EnemyBattler_SetScript(work, D_800C2C44, Boss_EnemyScriptMode2, D_800C2C94);
    ACTOR_SET_MODE(1);
    Script_Request(2);
    Script_AnimStepLoop();
}

/* func_800C1ADC */
MATCH static void Boss_EndEntrance2(void) {
    if (Script_AnimStepOnce() != 0) {
        ACTOR_SET_MODE(2);
    }
}

/* func_800C1B18 */
MATCH static void Boss_EnemyScriptMode2(s32 mode) {
    D_800C2D18[(u8)mode]();
}

MATCH static void func_800C1B50(void) {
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
MATCH static void Boss_UpdateMode2(void) {
    SYS_DISPATCH_TASK(D_800C2D24, mode, g_Self);
}

MATCH static void func_800C1BC8(void) {
    if (SYS_TestFlag(g_SceneFlags, 55) != 0) {
        g_BattleCurrentEnemy->hp = D_801FD700;
        g_BattleCurrentEnemy->ap = D_801FD6FE;
    } else {
        SYS_SetFlag(g_SceneFlags, 55U);
    }
    g_BattleCurrentEnemy->script         = D_800C2C50;
    g_BattleCurrentEnemy->script_handler = Boss_EnemyScriptMode3;
    g_BattleCurrentEnemy->sound_ids      = D_800C2C9C;
    SELF(PartyMember)->header.mode       = 2;
    Script_AnimStepLoop();
}

/* func_800C1C6C */
MATCH static void Boss_EnemyScriptMode3(s32 mode) {
    D_800C2D54[(u8)mode]();
}

MATCH static void func_800C1CA4(void) {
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

MATCH void func_800C1CD8(void) {
    if (SELF(Actor)->vars[2] == 4) {
        if (SYS_TestFlag(g_SceneFlags, 52)) {
            g_BattleCurrentEnemy->script = D_800C2C68;
        } else {
            g_BattleCurrentEnemy->script = D_800C2C5C;
        }
    } else {
        if (SYS_TestFlag(g_SceneFlags, 51)) {
            g_BattleCurrentEnemy->script = D_800C2C80;
        } else {
            g_BattleCurrentEnemy->script = D_800C2C74;
        }
    }
    D_800C2D60[SELF(Actor)->header.mode]();
}

MATCH void func_800C1DC4(void) {
    if ((SYS_TestFlag(g_SceneFlags, 30) != 0) || (SYS_TestFlag(g_SceneFlags, 35) != 0)) {
        if (SELF(PartyMember)->slot == 4) {
            g_BattleCurrentEnemy->hp = D_801FD702;
        } else {
            g_BattleCurrentEnemy->hp = D_801FD6FC;
        }
    }
    if (SELF(PartyMember)->slot == 5) {
        SELF(PartyMember)->facing |= 2;
        g_BattleCurrentEnemy->script = D_800C2C74;
    } else {
        g_BattleCurrentEnemy->script = D_800C2C5C;
    }
    g_BattleCurrentEnemy->script_handler = Boss_EnemyScriptMode4;
    g_BattleCurrentEnemy->sound_ids      = D_800C2CA4;
    SELF(PartyMember)->header.mode       = 2;
    Script_AnimStepLoop();
}

/* func_800C1EE4 */
MATCH static void Boss_UpdateStep_800C1EE4(void) {
    SYS_DISPATCH_TASK(D_800C2D94, step, g_Self);
}

MATCH static void func_800C1F28(void) {
    Script_Select(4);
    Battle_DefeatEnemy();
    if (SELF(PartyMember)->slot == 4) {
        func_800C29AC(1, 2);
    } else {
        func_800C29AC(0, 2);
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

MATCH static void func_800C203C(void) {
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
MATCH static void Boss_EnemyScriptMode4(s32 mode) {
    D_800C2DB8[(u8)mode]();
}

/* func_800C20AC */
MATCH static void Boss_ClearAction(void) {
    g_Battle.action_type = BATTLE_ACTION_NONE;
}

MATCH static void func_800C20BC(void) {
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
#include "overlays/boss/shared/Boss_InstallBattleHooksSet2.inc.c"

/* func_800C2430 */
MATCH static u8 Boss_RunBattleEventSet2(u32 mode) {
    BOSS_RUN_BATTLE_EVENT_BODY(mode);
}

/* func_800C253C */
MATCH static void Boss_ChooseBattleEndingSet2(void) {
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
MATCH static void Boss_EndBattleSet2(void) {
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
#include "overlays/boss/shared/Boss_InstallBattleHooksSet3.inc.c"

/* func_800C2714 */
MATCH static u8 Boss_RunBattleEventSet3(u32 mode) {
    BOSS_RUN_BATTLE_EVENT_BODY(mode);
}

/* func_800C2820 */
MATCH static void Boss_ChooseBattleEndingSet3(void) {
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
MATCH static void Boss_EndBattleSet3(void) {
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

MATCH static void func_800C29AC(s32 base, s32 pattern) {
    s32 row;
    s32 col;

    for (row = 0; row < 2; row++) {
        for (col = 0; col < 2; col++) {
            MEM_PTR(u32, MAP_BUNDLE_BASE + AREA_MAP_BUNDLE_SIZE)[(D_800C2DC4[base].y + row) * AREA_MAP_BUNDLE->width + (D_800C2DC4[base].x + col)] = D_800C2DC8[pattern];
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

MATCH static void func_800C2AA4(void) {
    if (!(g_BattleEnemyBattlers[1].status & STATUS_KO)) {
        if (g_BattleEnemyBattlers[1].status & STATUS_LOW_HP) {
            SYS_SetFlag(g_SceneFlags, 52);
            SELF_SET(&g_BattleEnemyBattlers[1]);
            Script_Request(3);
            func_800C29AC(1, 1);
        } else {
            SYS_ClearFlag(g_SceneFlags, 52);
            SELF_SET(&g_BattleEnemyBattlers[1]);
            Script_Request(2);
            func_800C29AC(1, 0);
        }
    }
    if (!(g_BattleEnemyBattlers[2].status & STATUS_KO)) {
        if (g_BattleEnemyBattlers[2].status & STATUS_LOW_HP) {
            SYS_SetFlag(g_SceneFlags, 51);
            SELF_SET(&g_BattleEnemyBattlers[2]);
            Script_Request(3);
            func_800C29AC(0, 1);
        } else {
            SYS_ClearFlag(g_SceneFlags, 51);
            SELF_SET(&g_BattleEnemyBattlers[2]);
            Script_Request(2);
            func_800C29AC(0, 0);
        }
    }
    D_801EB66E                         = Area_HeightSample(D_801EB664, D_801EB668);
    COORD_INT(g_Game.members[0].pos.z) = Area_HeightSample(g_Game.members[0].pos.x.fixed, g_Game.members[0].pos.y.fixed);
    if (g_Game.members[0].u.turn.action_flags.value & 2) {
        D_801EBF5C = g_Game.members[0].pos.z.fixed;
    }
}

u8 D_800C2C38[12] = {0x03, 0x83, 0x04, 0x84, 0x05, 0x85, 0x04, 0x84, 0x03, 0x83, 0x00, 0x00};

u8 D_800C2C44[12] = {0x03, 0x83, 0x04, 0x84, 0x05, 0x85, 0x04, 0x84, 0x03, 0x83, 0x00, 0x00};

u8 D_800C2C50[12] = {0x03, 0x83, 0x04, 0x84, 0x05, 0x85, 0x04, 0x84, 0x03, 0x83, 0x00, 0x00};

u8 D_800C2C5C[12] = {0x82, 0x02, 0x82, 0x02, 0x82, 0x02, 0x82, 0x02, 0x82, 0x02, 0x00, 0x00};

u8 D_800C2C68[12] = {0x83, 0x03, 0x83, 0x03, 0x83, 0x03, 0x83, 0x03, 0x83, 0x03, 0x00, 0x00};

u8 D_800C2C74[12] = {0x02, 0x82, 0x02, 0x82, 0x02, 0x82, 0x02, 0x82, 0x02, 0x82, 0x00, 0x00};

u8 D_800C2C80[12] = {0x03, 0x83, 0x03, 0x83, 0x03, 0x83, 0x03, 0x83, 0x02, 0x82, 0x00, 0x00};

u16 D_800C2C8C[4] = {0x0602, 0x0602, 0xFFFF, 0xFFFF};

u16 D_800C2C94[4] = {0x0602, 0x0602, 0xFFFF, 0xFFFF};

u16 D_800C2C9C[4] = {0x0602, 0x0602, 0xFFFF, 0xFFFF};

u16 D_800C2CA4[4] = {0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF};

/* D_800C2CAC */
Callback g_BossModeHandlers[12] = {func_800C1890,         Boss_EndEntrance,       Battle_EnemyRequestStance, Battle_EnemyUpdateIdle,    Battle_EnemyModeStartAction, Battle_EnemyUpdateStrike,
                                   Battle_EnemyUpdateHit, Battle_EnemyUpdateCast, Battle_EnemyUpdateAction,  Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,       func_801E5288};

/* D_800C2CDC */
Callback g_BossEnemyScriptModeHandlers[3] = {func_800C19B4, Boss_DoNothing, Boss_DoNothing_800C19E0};

Callback D_800C2CE8[12] = {func_800C1A2C,         Boss_EndEntrance2,      Battle_EnemyRequestStance, Battle_EnemyUpdateIdle,    Battle_EnemyModeStartAction, Battle_EnemyUpdateStrike,
                           Battle_EnemyUpdateHit, Battle_EnemyUpdateCast, Battle_EnemyUpdateAction,  Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,       func_801E5288};

Callback D_800C2D18[3] = {func_800C1B50, Boss_DoNothing_800C1B74, Boss_DoNothing_800C1B7C};

Callback D_800C2D24[12] = {func_800C1BC8,         Battle_EnemyDoNothing,  Battle_EnemyRequestStance, Battle_EnemyUpdateIdle,    Battle_EnemyModeStartAction, Battle_EnemyUpdateStrike,
                           Battle_EnemyUpdateHit, Battle_EnemyUpdateCast, Battle_EnemyUpdateAction,  Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,       func_801E5288};

Callback D_800C2D54[3] = {func_800C1CA4, Boss_DoNothing_800C1CC8, Boss_DoNothing_800C1CD0};

Callback D_800C2D60[13] = {func_800C1DC4,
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

Callback D_800C2D94[6] = {Battle_EnemyEnterStep1, Battle_EnemyUpdateDamage, Battle_EnemyEnterStep1, Battle_EnemyUpdateRecoil, func_800C1F28, Battle_EnemyRunHPChange};

/* D_800C2DAC */
Callback g_BossStepHandlers[3] = {func_800C203C, Boss_DoNothing_800C2064, Boss_DoNothing_800C206C};
Callback D_800C2DB8[3]         = {Boss_ClearAction, func_800C20BC, Boss_DoNothing_800C210C};

Cell2 D_800C2DC4[2] = {{199, 15}, {193, 15}};

u32 D_800C2DC8[3] = {0x10101010, 0xA0A0A0A, 0x6060606};
