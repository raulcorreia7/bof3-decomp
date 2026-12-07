/* boss013: one source file; the bytes show no boundary inside this image. */
#include "boss013_16.h"
#include "menu/save_data.h"

static void Boss_EnemyScriptMode(s32 mode);
static void Boss_EnemyScriptModeEnemy2(s32 mode);
static u8   Boss_RunBattleEvent(u32 mode);
static void Boss_ChooseBattleEnding(void);
static void Boss_EndBattle(void);
static void func_800C2348(void);
static void func_800C243C(void);
static u8   func_800C2138(u32 mode);

/* func_800C181C */
#include "overlays/boss/shared/Boss_RunMode.inc.c"

MATCH void func_800C1860(void) {
    g_BattleCurrentEnemy->script         = D_800C25D8;
    g_BattleCurrentEnemy->script_handler = func_800C18FC;
    g_BattleCurrentEnemy->sound_ids      = D_800C2608;
    SELF(PartyMember)->header.mode       = 2;
    if (g_Battle.encounter == 0xD) {
        g_BattleCurrentEnemy->base.max_hp  = 0xFFFF;
        g_BattleCurrentEnemy->stats.max_hp = 0xFFFF;
        g_BattleCurrentEnemy->hp           = 65535;
    }
    Area_SceneSelectRecord(0xEE);
    Script_Select(0U);
    SELF(PartyMember)->unk_2A = 1;
}

/* func_800C18FC */
MATCH void func_800C18FC(s32 mode) {
    D_800C2650[(u8)mode]();
}

MATCH static void func_800C1934(void) {
    register u8* flags;

    if (g_Battle.encounter != 0x10) {
        return;
    }
    if ((g_Battle.boss_flags & 0x1) && !(g_Battle.boss_flags & 0x2)) {
        g_Battle.action_type = 0;
        g_UIPanelMode        = 2;
        UI_MessageStartArea(MSG_BOSS013_038);
        g_Battle.boss_flags |= 2;
    }
    flags = &g_Battle.boss_flags;
    if (!(*flags & 0x10)) {
        return;
    }
    if (*flags & 0x20) {
        return;
    }
    g_Battle.action_type = 3;
    g_UIPanelMode        = 2;
    UI_MessageStartArea(MSG_BOSS013_041);
    *flags |= 0x20;
}

MATCH void func_800C1A04(void) {
    EnemyBattler* work;

    work = g_BattleCurrentEnemy;
    if (work->hp == 0) {
        work->hp = 1;
    }
}

/* func_800C1A2C */
MATCH void Boss_DoNothing(void) {
}

/* func_800C1A34 */
MATCH static void Boss_UpdateMode_800C1A34(void) {
    SYS_DISPATCH_TASK(D_800C265C, mode, g_Self);
}

MATCH static void func_800C1A78(void) {
    g_BattleCurrentEnemy->script         = D_800C25E4;
    g_BattleCurrentEnemy->script_handler = Boss_EnemyScriptMode;
    g_BattleCurrentEnemy->sound_ids      = D_800C2610;
    SELF(PartyMember)->header.mode       = 2;
    if (g_Battle.encounter == 0xD) {
        g_BattleCurrentEnemy->base.max_hp  = 0xFFFF;
        g_BattleCurrentEnemy->stats.max_hp = 0xFFFF;
        g_BattleCurrentEnemy->hp           = 65535;
    }
    Area_SceneSelectRecord(0xEF);
    Script_Select(0U);
    SELF(PartyMember)->unk_2A = 1;
}

/* func_800C1B14 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_EnemyScriptMode.inc.c"

MATCH static void func_800C1B4C(void) {
    u8           flags;
    volatile u8* live;

    if (g_Battle.encounter == 16) {
        flags = g_Battle.boss_flags;
        if (flags & 1) {
            if (!(flags & 4)) {
                g_Battle.action_type = 0;
                g_UIPanelMode        = 2;
                UI_MessageStartArea(MSG_BOSS013_037);
                g_Battle.boss_flags |= 4;
                live  = &g_Battle.boss_flags;
                flags = *live;
            }
            if (flags & 8) {
                if (!(flags & 0x10)) {
                    g_Battle.action_type = 0;
                    g_UIPanelMode        = 2;
                    UI_MessageStartArea(MSG_BOSS013_040);
                    g_Battle.boss_flags |= 0x10;
                }
            }
            if (g_Battle.boss_flags & 0x20) {
                g_Battle.action_type = 3;
                g_UIPanelMode        = 2;
                UI_MessageStartArea(MSG_BOSS013_042);
            }
        }
    }
}

MATCH static void func_800C1C4C(void) {
    EnemyBattler* work;

    if ((g_Battle.encounter == 16) && (g_Battle.active_battler == 8)) {
        work = g_BattleCurrentEnemy;
        if (work->turn.hp_change == 0) {
            work->turn.hp_change = 1;
        }
    }
    work = g_BattleCurrentEnemy;
    if (work->hp == 0) {
        work->hp = 1;
    }
}

/* func_800C1CBC */
MATCH static void Boss_DoNothing_800C1CBC(void) {
}

/* func_800C1CC4 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_UpdateModeEnemy2.inc.c"

MATCH static void func_800C1D08(void) {
    EnemyBattler* work;

    work                           = g_BattleCurrentEnemy;
    work->script                   = D_800C25F0;
    work->script_handler           = Boss_EnemyScriptModeEnemy2;
    work->sound_ids                = D_800C2618;
    SELF(PartyMember)->facing      = FACING_UP;
    SELF(PartyMember)->header.mode = 2;
}

/* func_800C1D58 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_UpdateStepEnemy2.inc.c"

MATCH static void func_800C1D9C(void) {
    Area_SceneSelectRecord(0xF9);
    SELF(PartyMember)->unk_24 &= 0xFE;
    Script_Select(2);
    SELF(PartyMember)->header.step++;
}

MATCH static void func_800C1DF4(void) {
    PartyMember* work;

    work = SELF(PartyMember);
    if (work->header.flags & 0x80) {
        work->header.step++;
    } else {
        work->pos.x.fixed += COORD_HALF;
        Script_AnimStepLoop();
        Script_AnimStepLoop();
    }
}

/* func_800C1E58 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_EnemyScriptModeEnemy2.inc.c"

MATCH static void func_800C1E90(void) {
    u8* flags;

    flags = &g_Battle.boss_flags;
    if (*flags & 0x1) {
        g_Battle.action_type = 3;
    } else if (D_800C26E0 != 0) {
        D_800C26E0--;
        g_Battle.action_type = BATTLE_ACTION_NONE;
    } else {
        g_Battle.action_type     = BATTLE_ACTION_ATTACK;
        g_Battle.target_selector = 4;
        *flags |= 1;
        D_80146322--;
    }
}

MATCH static void func_800C1F24(void) {
    u8* flags;

    func_801D9484();
    SYS_CopyString(*g_TextVariables, g_SaveData.characters[D_80181B11].name, 8);
    func_801DE560(2, 0, 0, 45, UI_MessageGetText(0x25U));
    D_800C26E0 = 0;
    Party_MemberLoadSprite(CHAR_ID_NINA_YOUNG, 1);
    SELF(PartyMember)->unk_29    = 4;
    g_BattleCurrentEnemy->script = D_800C25FC;
    Script_Select((SELF(PartyMember)->facing + 4) & BYTE_MASK);
    flags = &g_Battle.boss_flags;
    *flags |= 0x40;
}

/* func_800C2004 */
MATCH static void Boss_DoNothing_800C2004(void) {
}

/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_InstallBattleHooks.inc.c"

/* func_800C2044 */
MATCH static u8 Boss_RunBattleEvent(u32 mode) {
    return 0;
}

/* func_800C204C */
MATCH static void Boss_ChooseBattleEnding(void) {
    if BATTLE_IS_VICTORY () {
        g_ScriptVars[0] = 0x32;
        Battle_EndVictory();
    } else {
        g_ScriptVars[0] = 0x32;
        Battle_EndToArea();
        g_Game.battle_order = 3;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_EndBattle.inc.c"

MATCH static void func_800C20D8(void) {
    g_Battle.choose_ending_hook = func_800C2348;
    g_Battle.end_hook           = func_800C243C;
    g_Battle.boss_event_hook    = func_800C2138;
    D_800C26E0                  = RANDOM_MASK(2) + 8;
}

MATCH static u8 func_800C2138(u32 mode) {
    u8* flags;

    switch ((u8)mode) {
        case BOSS_EVENT_RESTART_BEGIN:
            if ((ENEMY_COMBATANT(3).status & STATUS_LOW_HP) || (ENEMY_COMBATANT(4).status & STATUS_LOW_HP)) {
                g_Battle.boss_flags |= 0x8;
            }
            break;
        case BOSS_EVENT_ACTION_START:
            if ((g_Battle.active_battler == 0) && (g_Battle.target_selector & BATTLE_TARGET_ENEMY_SIDE) && !(g_Battle.boss_flags & 0x1)) {
                g_Battle.action_type = BATTLE_ACTION_NONE;
                g_UIPanelMode        = 2;
                UI_MessageStartArea(MSG_BOSS013_039);
            }
            break;
        case BOSS_EVENT_TURN_END:
            flags = &g_Battle.boss_flags;
            if ((*flags & 0x40) || D_800C26E0) {
                break;
            }
            func_801D9484();
            SYS_CopyString(*g_TextVariables, g_SaveData.characters[D_80181B11].name, 8);
            func_801DE560(2, 0, 0, 0x2D, UI_MessageGetText(0x25U));
            D_800C26E0 = 0;
            SELF_SET(&D_801EB860);
            g_BattleCurrentEnemy = (EnemyBattler*)&D_801EB860;
            Party_MemberLoadSprite(1, 1);
            g_BattleCurrentEnemy->script = D_800C25FC;
            SELF(PartyMember)->unk_29    = 4;
            Script_Select((SELF(PartyMember)->facing + 4) & BYTE_MASK);
            *flags |= 0x40;
            break;
        case BOSS_EVENT_TICK:
        case BOSS_EVENT_EFFECTS_LOADED:
        case BOSS_EVENT_RESTART_END:
            break;
    }
    return 0;
}

MATCH static void func_800C2348(void) {
    if (g_Battle.outcome.result & BATTLE_RESULT_VICTORY) {
        *g_ScriptVars               = 0x14;
        g_Battle.outcome.reward_exp = ENEMY_COMBATANT(3).exp + ENEMY_COMBATANT(4).exp;
        Battle_EndVictory();
    } else {
        if (g_Battle.boss_flags & 0x40) {
            g_Self = &D_801EB860;
            Area_SceneSelectRecord(0xF9);
            SELF(PartyMember)->unk_24 &= 0xFE;
            SELF(PartyMember)->unk_2A = 1;
            Script_Select(1U);
        }
        *g_ScriptVars = 0x50;
        Battle_EndToArea();
    }
    g_SaveData.snd_bgm_id = 0x31;
    g_GameFlags &= 0xFF7F;
}

MATCH static void func_800C243C(void) {
    if (!(g_Battle.outcome.result & BATTLE_RESULT_VICTORY)) {
        if (!(g_Battle.boss_flags & 0x1)) {
            Battle_ShowActorEntry(2);
            SELF_SET(func_800AC754(2));
            Area_SceneSelectRecord(0xF9);
            SELF(PartyMember)->unk_24 &= 0xFE;
            if (g_Battle.boss_flags & 0x40) {
                Script_Select(1);
            } else {
                Script_Begin(5, 4);
            }
            SELF(PartyMember)->unk_2A = 1;
        }
        Battle_ShowActorEntry(1);
        SELF_SET(func_800AC754(1));
        Area_SceneSelectRecord(0xEF);
        Script_Select(0);
        SELF(PartyMember)->unk_58 = g_BattleEnemyBattlers[1].unk_58;
        SELF(PartyMember)->unk_5A = g_BattleEnemyBattlers[1].unk_5A;
        Battle_ShowActorEntry(0);
        SELF_SET(func_800AC754(0));
        Area_SceneSelectRecord(0xEE);
        Script_Select(0);
        SELF(PartyMember)->unk_58 = g_BattleEnemyBattlers[0].unk_58;
        SELF(PartyMember)->unk_5A = g_BattleEnemyBattlers[0].unk_5A;
    }
    Scene_RunScenario(1);
    g_Game.members[1].header.flags |= 0x40;
    if (*g_ScriptVars == 0x14) {
        g_Game.battle_order = 6;
    } else {
        g_Game.battle_order = 7;
    }
}

u8 D_800C25D8[12] = {0x00, 0x80, 0x01, 0x81, 0x02, 0x82, 0x01, 0x81, 0x00, 0x80, 0x00, 0x00};

u8 D_800C25E4[12] = {0x00, 0x80, 0x01, 0x81, 0x02, 0x82, 0x01, 0x81, 0x00, 0x80, 0x00, 0x00};

u8 D_800C25F0[12] = {0x05, 0x85, 0x01, 0x81, 0x05, 0x05, 0x01, 0x81, 0x05, 0x85, 0x00, 0x00};

u8 D_800C25FC[12] = {0x05, 0x05, 0x0D, 0x0D, 0x11, 0x11, 0x01, 0x01, 0x05, 0x05, 0x00, 0x00};

u16 D_800C2608[4] = {0x0600, 0x0600, 0x0602, 0xFFFF};

u16 D_800C2610[4] = {0x0600, 0x0600, 0x0603, 0xFFFF};

u16 D_800C2618[4] = {0x0601, 0x0601, 0x0400, 0xFFFF};

/* D_800C2620 */
Callback g_BossModeHandlers[12] = {func_800C1860,         Battle_EnemyDoNothing,  Battle_EnemyRequestStance, Battle_EnemyUpdateIdle,    Battle_EnemyModeStartAction, Battle_EnemyUpdateStrike,
                                   Battle_EnemyUpdateHit, Battle_EnemyUpdateCast, Battle_EnemyUpdateAction,  Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,       func_801E5288};

Callback D_800C2650[3] = {func_800C1934, func_800C1A04, Boss_DoNothing};

Callback D_800C265C[12] = {func_800C1A78,         Battle_EnemyDoNothing,  Battle_EnemyRequestStance, Battle_EnemyUpdateIdle,    Battle_EnemyModeStartAction, Battle_EnemyUpdateStrike,
                           Battle_EnemyUpdateHit, Battle_EnemyUpdateCast, Battle_EnemyUpdateAction,  Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,       func_801E5288};

/* D_800C268C */
Callback g_BossEnemyScriptModeHandlers[3] = {func_800C1B4C, func_800C1C4C, Boss_DoNothing_800C1CBC};

/* D_800C2698 */
Callback g_BossModeEnemy2Handlers[12] = {func_800C1D08,         Battle_EnemyDoNothing,  Battle_EnemyRequestStance, Battle_EnemyUpdateIdle, Battle_EnemyModeStartAction, Battle_EnemyUpdateStrike,
                                         Battle_EnemyUpdateHit, Battle_EnemyUpdateCast, Battle_EnemyUpdateAction,  Boss_UpdateStepEnemy2,  Battle_EnemyDoNothing,       func_801E5288};

/* D_800C26C8 */
Callback g_BossEnemy2StepHandlers[3] = {func_800C1D9C, func_800C1DF4, Battle_EnemyEndEscape};

/* D_800C26D4 */
Callback g_BossEnemyScriptEnemy2ModeHandlers[3] = {func_800C1E90, func_800C1F24, Boss_DoNothing_800C2004};

u8 D_800C26E0 = 0x00;
