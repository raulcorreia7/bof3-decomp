#include "battle_15.h"
#include "hooks/mods.h"
#include "hooks/viewport.h"
#include "platform/port.h"

/* The attack command: choosing the attack, its target and its confirmation. */

static void Battle_ClearMenuPanels(void);

/* Close the command panels once the selection panel is idle. */
static inline void Battle_ResetSelectionState(void) {
    if (g_UIPanelTasks[16].state != 0u) {
        return;
    }

    g_Battle.phase.step     = 1u;
    g_Battle.phase.sub_step = 0u;
    g_Battle.ui_step        = 0u;
    Battle_ClearMenuPanels();
}

static inline void Battle_InitTargetSide(u32 enemy_mask) {
    if (enemy_mask) {
        g_BattleActorTurn->command.target = BATTLE_TARGET_ENEMY_SIDE;
    } else {
        g_BattleActorTurn->command.target = BATTLE_TARGET_PARTY_SIDE;
    }
    g_Battle.ui_mode         = 1;
    g_InputRepeatButtons     = 0;
    g_Battle.selection_latch = 1;
}

static inline void Battle_QueueCommandMessage(void) {
    u8* text = UI_MessageGetText(GAME_TEXT_BLANK);
    Battle_AddMessage(2, 0xFF, text);
}

/* func_80096A74 */
MATCH void Battle_UpdateAttackCommand(void) {
    g_BattleAttackCommandStepHandlers[g_Battle.ui_step]();
}

/* func_80096AB0 */
MATCH static void Battle_ShowAttackName(void) {
    Battle_SetTextActionName(0, 0);
    g_Battle.ui_step += 1;
}

/* func_80096AE8 */
MATCH static void Battle_UpdateAttackCommandMode(void) {
    g_BattleAttackCommandStepHandlers[g_Battle.ui_mode + 2]();
}

/* func_80096B24 */
MATCH static void Battle_StartAttackTarget(void) {
    u8 ui_state;

    g_BattleActorTurn->command.target = Battle_TargetNext(BATTLE_PARTY_CHARACTERS_COUNT);
    ui_state                          = g_BattleUIState;
    g_Battle.selection_latch          = 1;
    g_InputRepeatButtons              = 0;
    g_Battle.ui_mode                  = ui_state + 1;
}

/* func_80096B7C */
MATCH static void Battle_SelectAttackEnemyTarget(void) {
    u16 held;
    s32 trigger;

    BATTLE_CHECK_TARGET_CONFIRM_CANCEL(held, ui_mode, 4u, 3u);
    trigger = INPUT_REPEATED(held, INPUT_DIRECTIONAL);
    if ((trigger & (PADLup | PADLdown)) != 0) {
        g_BattleActorTurn->command.target = Battle_TargetNext(0);
        g_Battle.ui_mode += 1u;
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        return;
    }
    Battle_StepEnemyTarget(trigger);
}

/* func_80096CC8 */
MATCH static void Battle_SelectAttackPartyTarget(void) {
    u16 held;
    s32 trigger;

    BATTLE_CHECK_TARGET_CONFIRM_CANCEL(held, ui_mode, 4u, 3u);
    trigger = INPUT_REPEATED(held, INPUT_DIRECTIONAL);
    if ((trigger & (PADLup | PADLdown)) != 0) {
        g_BattleActorTurn->command.target = Battle_TargetNext(BATTLE_PARTY_CHARACTERS_COUNT);
        g_Battle.ui_mode -= 1u;
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        return;
    }
    if ((trigger & PADLright) != 0) {
        g_BattleActorTurn->command.target =
            Battle_TargetNext(Battle_WrapTargetIndex(g_Battle.party_count - 1, 0, ACTOR_TARGET_STEP(+1)) & BYTE_MASK);
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
    }
    if ((trigger & PADLleft) != 0) {
        g_BattleActorTurn->command.target =
            Battle_TargetPrev(Battle_WrapTargetIndex(g_Battle.party_count - 1, 0, ACTOR_TARGET_STEP(-1)) & BYTE_MASK);
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
    }
}

/* func_80096E14 */
MATCH static void Battle_ConfirmAttack(void) {
    u8 counter;

    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
    g_Battle.selection_latch        = 0;
    g_BattleActorTurn->command.type = BATTLE_COMMAND_ATTACK;

    g_BattleMessageSlot->header.mode = 2;
    counter                          = g_Battle.command_count;
    Battle_ResetCommandPhase();
    g_Battle.command_count = counter + 1;
}

/* func_80096E90 */
MATCH static void Battle_CancelAttack(void) {
    Battle_CancelCommandTarget();
    g_Battle.ui_mode = 0u;
}

/* D_800B43B8 */
PORT(const)
Callback g_BattleAttackCommandStepHandlers[BATTLE_ATTACK_COMMAND_STEP_COUNT] = {Battle_ShowAttackName,
                                                                                Battle_UpdateAttackCommandMode,
                                                                                Battle_StartAttackTarget,
                                                                                Battle_SelectAttackEnemyTarget,
                                                                                Battle_SelectAttackPartyTarget,
                                                                                Battle_ConfirmAttack,
                                                                                Battle_CancelAttack};

/* The ability command: choosing the ability and its target. */

static void Battle_InitAbilityPanel(void);
static bool Battle_IsAbilityLocked(void);

/* func_80096F00 */
MATCH void Battle_UpdateAbilityCommand(void) {
    g_BattleAbilityCommandStepHandlers[g_Battle.ui_step]();
}

/* func_80096F3C */
MATCH static void Battle_UpdateAbilityCommandMode(void) {
    g_BattleAbilityCommandStepHandlers[g_Battle.ui_mode + 6u]();
}

/* func_80096F78 */
MATCH static void Battle_ShowAbilityMessage(void) {
    Battle_QueueCommandMessage();
    g_Battle.ui_mode += 1;
}

/* func_80096FBC */
MATCH static void Battle_SetCommandType(void) {
    u32 flags;
    u8  stage;
    u8  message_slot;

    g_BattleActorTurn->command.type = BATTLE_COMMAND_ABILITY;
    Battle_InitAbilityPanel();
    flags = g_BattleActorTurn->action_flags.value;
    if (flags & BATTLER_ACTION_DRAGON_FORM) {
        if (!(flags & BATTLER_ACTION_DRAGON_FORM_CONTROLLED)) {
            g_BattleChoicePanel.abilities.ability_type = 2u;
        }
    }
    stage                 = g_BattleUIStep;
    message_slot          = g_BattleMessageSlot->slot;
    g_Battle.ui_mode      = 0u;
    g_Battle.ui_step      = (stage + 1u);
    g_InoculationState[0] = message_slot;
}

/* Group index/cursor pair inside the primary battle-selection scratch block. */
typedef struct BattleSelectionGroup {
    u8 index;
    u8 cursor;
} BattleSelectionGroup;

/* func_8009704C */
MATCH static void Battle_ChooseAbility(void) {
    u8*                   phase;
    BattleAbilityPanel*   sel;
    BattleSelectionGroup* group;
    u8*                   message;
    u8*                   entry;
    s32                   trigger;
    s32                   ring_index;
    u8*                   handle;
    u8                    type;
    s32                   cursor;
    u16                   pressed;

    phase = &g_BattleChoicePanel.abilities.state;
    if (*phase != 0) {
        return;
    }
    pressed               = g_PadStates[0].pressed;
    sel                   = (BattleAbilityPanel*)(phase - DECOMP_OFFSETOF(BattleAbilityPanel, state));
    g_UICursorFrameActive = 1u;
    g_UICursorFrameX      = g_UIPanelTasks[16].pos.vx + 7u;
    g_UICursorFrameY =
        g_UIPanelTasks[16].pos.vy + ((g_UIPanelTasks[16].v.abilities.cursor - sel->first_row) * 13 + 0x1A);
    /* FAKE: keep the button mask in the call's delay slot, after the position stores. */
    FAKE_OPAQUE(pressed);
    trigger = INPUT_REPEATED(pressed, INPUT_DIRECTIONAL | PADL1 | PADR1);
    if ((g_BattleActorTurn->action_flags.value &
         (BATTLER_ACTION_DRAGON_FORM | BATTLER_ACTION_DRAGON_FORM_CONTROLLED)) != (u32)BATTLER_ACTION_DRAGON_FORM) {
        if ((trigger & PADLleft) != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
            g_UIPanelTasks[16].v.abilities.tabs = 0x32u;
            if ((s8)--g_UIPanelTasks[16].v.abilities.ability_type < 0) {
                g_UIPanelTasks[16].v.abilities.ability_type = 3u;
            }
        } else if ((trigger & PADLright) != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
            g_UIPanelTasks[16].v.abilities.tabs = 0x31u;
            if (++g_UIPanelTasks[16].v.abilities.ability_type >= 4u) {
                g_UIPanelTasks[16].v.abilities.ability_type = 0u;
            }
        }
    }
    cursor = sel->cursor;
    if ((trigger & PADLup) != 0) {
        if (cursor != 0) {
            sel->cursor = cursor - 1;
        }
        if ((s32)sel->cursor < sel->first_row) {
            sel->scroll = 0xF0;
        }
    } else if ((trigger & PADLdown) != 0) {
        if (cursor < 9u) {
            sel->cursor = cursor + 1;
        }
        if ((s32)sel->cursor >= sel->first_row + 7) {
            sel->scroll = 0x10;
        }
    } else if ((trigger & 4) != 0) {
        s16 base = sel->first_row;

        if (base == 0) {
            sel->cursor = 0;
        } else if (base < 7) {
            sel->cursor    = cursor - base;
            sel->first_row = 0;
        } else {
            sel->cursor    = cursor - 7;
            sel->first_row = (u16)sel->first_row - 7;
        }
    } else if ((trigger & 8) != 0) {
        s16 base = sel->first_row;

        if (base == 3) {
            sel->cursor = 9;
        } else if (base >= -3) {
            sel->cursor    = cursor - (base - 3);
            sel->first_row = 3;
        } else {
            sel->cursor    = cursor + 7;
            sel->first_row = (u16)sel->first_row + 7;
        }
    }
    if (cursor != sel->cursor) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
    }
    message = &g_InoculationState[0];
    /* FAKE: materialize the message address before the group address. */
    FAKE_ORDER_FENCE();
    group = (BattleSelectionGroup*)&g_BattleChoicePanel.abilities.ability_type;
    /* FAKE: keep the group pointer across Party_GetAbilities so the cursor load uses it. */
    FAKE_OPAQUE(group);
    entry                             = Party_GetAbilities(message[0], group->index, 1);
    type                              = entry[group->cursor];
    handle                            = UI_MessageGetText(g_Abilities[type].description);
    ring_index                        = (g_BattleMessageWriteIndex - 1) & 0xF;
    g_BattleMessages[ring_index].text = handle;
    if ((s16)g_UIPanelTasks[16].u.addr.cells[1] != 0) {
        return;
    }
    if ((g_PadStates[0].pressed & g_InputMasks[BATTLE_INPUT_CANCEL]) != 0u) {
        g_BattleChoicePhase                                                         = 1u;
        g_UICursorFrameActive                                                       = 0u;
        g_BattleMessages[ring_index].record_type                                    = 1u;
        g_SaveData.battle_ability_cursors[g_UIPanelTasks[16].v.abilities.member][0] = group->index;
        g_SaveData.battle_ability_cursors[g_UIPanelTasks[16].v.abilities.member][1] =
            g_UIPanelTasks[16].u.addr.cells[0];
        g_SaveData.battle_ability_cursors[g_UIPanelTasks[16].v.abilities.member][2] = group->cursor;
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        g_Battle.ui_step += 1;
        return;
    }
    if ((g_PadStates[0].pressed & g_InputMasks[BATTLE_INPUT_CONFIRM]) != 0u) {
        BattleTurn* turn;

        if ((Battle_IsAbilityLocked() & BYTE_MASK) != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
            return;
        }
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
        g_SaveData.battle_ability_cursors[g_UIPanelTasks[16].v.abilities.member][0] = group->index;
        g_SaveData.battle_ability_cursors[g_UIPanelTasks[16].v.abilities.member][1] =
            g_UIPanelTasks[16].u.addr.cells[0];
        g_SaveData.battle_ability_cursors[g_UIPanelTasks[16].v.abilities.member][2] = group->cursor;
        entry                               = Party_GetAbilities(message[0], group->index, 1);
        turn                                = g_BattleActorTurn;
        turn->command.id                    = entry[group->cursor];
        g_BattleChoicePanel.abilities.state = 1u;
        g_UIPanelTasks[19].active           = 0u;
        if (turn->command.id == ABILITY_ACCESSION) {
            g_BattleMessageState              = 2u;
            g_BattleActorTurn->command.target = g_BattleMessageSlot->slot;
            g_Battle.phase.sub_step           = 7u;
            g_Battle.ui_step                  = 0u;
            return;
        }
        g_Battle.ui_step = 3u;
    }
}

/* reports whether the current character may select the type stored in
 * the active selection-scratch entry.
 */
/* func_80097574 */
MATCH static bool Battle_IsAbilityLocked(void) {
    u8* slot = &g_InoculationState[0];
    u8* entry;

    entry = Party_GetAbilities(*slot, g_UIPanelTasks[16].v.abilities.ability_type, 1);
    return (Char_CanUseAbility(2, *slot, entry[g_UIPanelTasks[16].v.abilities.cursor]) & BYTE_MASK) == 0;
}

/* func_800975D4 */
MATCH static void Battle_ResetAbilitySelection(void) {
    Battle_ResetSelectionState();
}

/* func_8009761C */
MATCH static void Battle_RouteAbilityTarget(void) {
    u8* entry;
    u8  flags;

    entry = Party_GetAbilities(g_InoculationState[0], g_UIPanelTasks[16].v.abilities.ability_type, 1);
    flags = g_Abilities[entry[g_UIPanelTasks[16].v.abilities.cursor]].targeting_flags;
    if ((flags & ABILITY_TARGET_FLAG_SELECT) != 0u) {
        if ((flags & ABILITY_TARGET_FLAG_ALL) != 0u) {
            g_Battle.ui_step = 5u;
        } else {
            g_Battle.ui_step = 4u;
        }
        return;
    }
    if ((flags & ABILITY_TARGET_FLAG_BOTH_SIDES) != 0u) {
        g_BattleActorTurn->command.target = BATTLE_TARGET_BOTH_SIDES;
    } else if ((flags & ABILITY_TARGET_FLAG_ALL) != 0u) {
        if ((flags & ABILITY_TARGET_FLAG_OPPONENT) != 0u) {
            g_BattleActorTurn->command.target = BATTLE_TARGET_ENEMY_SIDE;
        } else {
            g_BattleActorTurn->command.target = BATTLE_TARGET_PARTY_SIDE;
        }
    } else {
        g_BattleActorTurn->command.target = g_BattleMessageSlot->slot;
    }
    g_Battle.ui_step = 4u;
    g_Battle.ui_mode = 3u;
}

/* func_8009773C */
MATCH static void Battle_UpdateAbilityCommandSubstate(void) {
    g_BattleAbilityCommandStepHandlers[g_Battle.ui_mode + 8u]();
}

/* func_80097778 */
MATCH static void Battle_SetCommandId(void) {
    u16 type;

    type = g_BattleActorTurn->command.id;
    if ((g_Abilities[type].targeting_flags & ABILITY_TARGET_FLAG_OPPONENT) != 0) {
        g_BattleActorTurn->command.target = Battle_TargetNext(BATTLE_PARTY_CHARACTERS_COUNT);
        g_Battle.ui_mode                  = 1u;
    } else {
        if (Battle_AbilityAllowsAnyTarget() != 0u) {
            g_BattleActorTurn->command.target = 0u;
        } else {
            g_BattleActorTurn->command.target = Battle_TargetNext(0);
        }
        g_Battle.ui_mode = 2u;
    }
    g_InputRepeatButtons     = 0u;
    g_Battle.selection_latch = 1u;
}

/* func_80097844 */
MATCH static void Battle_SelectAbilityEnemyTarget(void) {
    u16 held;
    s32 trigger;
    u8* message;
    u8* entry;

    BATTLE_CHECK_TARGET_CONFIRM_CANCEL(held, ui_mode, 4u, 3u);
    message = &g_InoculationState[0];
    trigger = INPUT_REPEATED(held, INPUT_DIRECTIONAL);
    entry   = Party_GetAbilities(message[0], g_UIPanelTasks[16].v.abilities.ability_type, 1);
    if ((g_Abilities[entry[g_UIPanelTasks[16].v.abilities.cursor]].targeting_flags & ABILITY_TARGET_FLAG_BOTH_SIDES) !=
            0u &&
        (trigger & (PADLup | PADLdown)) != 0) {
        g_BattleActorTurn->command.target = Battle_TargetNext(0);
        g_Battle.ui_mode += 1u;
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        return;
    }
    Battle_StepEnemyTarget(trigger);
}

/* func_800979E4 */
MATCH static void Battle_SelectAbilityPartyTarget(void) {
    u16 held;
    s32 trigger;
    u8* message;
    u8* entry;

    BATTLE_CHECK_TARGET_CONFIRM_CANCEL(held, ui_mode, 4u, 3u);
    message = &g_InoculationState[0];
    trigger = INPUT_REPEATED(held, INPUT_DIRECTIONAL);
    entry   = Party_GetAbilities(message[0], g_UIPanelTasks[16].v.abilities.ability_type, 1);
    if ((g_Abilities[entry[g_UIPanelTasks[16].v.abilities.cursor]].targeting_flags & ABILITY_TARGET_FLAG_BOTH_SIDES) !=
            0u &&
        (trigger & (PADLup | PADLdown)) != 0) {
        g_BattleActorTurn->command.target = Battle_TargetNext(BATTLE_PARTY_CHARACTERS_COUNT);
        g_Battle.ui_mode -= 1u;
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        return;
    }
    BATTLE_STEP_PARTY_TARGET_COND(trigger, Battle_AbilityAllowsAnyTarget() != 0u);
}

/* func_80097C0C */
MATCH static void Battle_ResetSelectionLatch(void) {
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
    g_Battle.selection_latch         = 0;
    g_BattleActorTurn->command.type  = BATTLE_COMMAND_ABILITY;
    g_BattleMessageSlot->header.mode = 2;

    g_Battle.command_count += 1u;
    g_BattleMessages[((g_BattleMessageWriteIndex - 1) & 0xF)].record_type = 1u;
    Battle_ClearMenuPanels();
    Battle_ResetCommandPhase();
}

/* func_80097CBC */
MATCH static void Battle_SetPhaseStep(void) {
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
    Battle_ShowMessage(g_BattleMessageSlot);
    g_Battle.phase.step      = 4u;
    g_Battle.selection_latch = 0u;

    g_Battle.phase.sub_step = 1u;
    g_Battle.ui_step        = 0u;
    g_Battle.ui_mode        = 1u;
}

/* func_80097D1C */
MATCH static void Battle_UpdateExamineCommandMode(void) {
    g_BattleAbilityCommandStepHandlers[g_Battle.ui_mode + 13]();
}

/* func_80097D58 */
MATCH static void Battle_SetAbilityTargetSide(void) {
    u16 type;

    type = g_BattleActorTurn->command.id;
    Battle_InitTargetSide(g_Abilities[type].targeting_flags & ABILITY_TARGET_FLAG_OPPONENT);
}

/* func_80097DC0 */
MATCH static void Battle_ToggleAbilityTargetSide(void) {
    u16 held;
    u8* message;
    u8* entry;

    held = g_PadStates[0].pressed;
    if ((held & g_InputMasks[BATTLE_INPUT_CANCEL]) != 0u) {
        g_Battle.ui_mode = 3u;
    } else if ((held & g_InputMasks[BATTLE_INPUT_CONFIRM]) != 0u) {
        g_Battle.ui_mode = 2u;
    } else if ((INPUT_REPEATED(held, INPUT_DIRECTIONAL) & INPUT_DIRECTIONAL) != 0) {
        message = &g_InoculationState[0];
        entry   = Party_GetAbilities(message[0], g_UIPanelTasks[16].v.abilities.ability_type, 1);
        if ((g_Abilities[entry[g_UIPanelTasks[16].v.abilities.cursor]].targeting_flags &
             ABILITY_TARGET_FLAG_BOTH_SIDES) != 0u) {
            g_BattleActorTurn->command.target ^= BATTLE_TARGET_BOTH_SIDES;
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        }
    }
}

/* func_80097EB8 */
MATCH u8 Battle_AbilityAllowsAnyTarget(void) {
    return true;
}

/* func_80097EC0 */
MATCH static void Battle_InitAbilityPanel(void) {
    BattleAbilityPanel* panel;
    BattleTurn*         actor_turn;
    u32                 flags;
    u8                  entry_index;
    u8                  cursor;
    u8                  tail;

    panel               = &g_BattleChoicePanel.abilities;
    panel->active       = 1;
    panel->panel        = 8;
    panel->mode         = 2;
    panel->state        = 2;
    entry_index         = g_BattleMessageSlot->slot;
    actor_turn          = g_BattleActorTurn;
    panel->member       = entry_index;
    panel->ability_type = g_SaveData.battle_ability_cursors[entry_index][0];
    panel->first_row    = g_SaveData.battle_ability_cursors[entry_index][1];
    cursor              = g_SaveData.battle_ability_cursors[entry_index][2];
    panel->drawn_cursor = GAME_NONE;
    panel->type         = 2;
    panel->tabs         = 0;
    panel->cursor       = cursor;
    flags               = actor_turn->action_flags.value;
    if ((flags & 0x20002) != 2) {
        panel->tab_switchable = 0;
    } else {
        panel->tab_switchable = flags & 2;
    }
    panel->pos.vx             = VIEWPORT_PANEL_OFF_RIGHT();
    panel->pos.vy             = 0x3F;
    tail                      = g_BattleMessageSlot->slot;
    g_UIPanelTasks[19].active = 0;
    g_UIPanelTasks[19].panel  = 8;
    g_UIPanelTasks[19].mode   = 0;
    g_InoculationState[0]     = tail;
}

/* Opens the battle choice panel (panel task 16) and its cursor frame (panel task 19). */
/* func_80097FE8 */
MATCH void Battle_OpenChoicePanel(void) {
    BattleAbilityPanel* panel;
    PartyMember*        message_slot;
    BattleTurn*         actor_turn;
    u32                 flags;
    u8                  entry_index;
    u8                  eight;

    panel                 = &g_BattleChoicePanel.abilities;
    panel->active         = 1;
    eight                 = 8;
    panel->panel          = eight;
    panel->mode           = 2;
    panel->state          = 2;
    message_slot          = g_BattleMessageSlot;
    panel->ability_type   = 2;
    entry_index           = message_slot->slot;
    actor_turn            = g_BattleActorTurn;
    panel->drawn_cursor   = GAME_NONE;
    panel->type           = 2;
    panel->tabs           = 0;
    panel->member         = entry_index;
    flags                 = actor_turn->action_flags.value;
    panel->pos.vx         = VIEWPORT_PANEL_OFF_RIGHT();
    panel->pos.vy         = 0x3F;
    panel->tab_switchable = flags & 2;
    g_InoculationState[0] = message_slot->slot;
    panel += 3;
    panel->active = 0;
    panel->panel  = eight;
    panel->mode   = 0;
}

/* D_800B43D4 */
PORT(const)
Callback g_BattleAbilityCommandStepHandlers[BATTLE_ABILITY_COMMAND_STEP_COUNT] = {Battle_UpdateAbilityCommandMode,
                                                                                  Battle_ChooseAbility,
                                                                                  Battle_ResetAbilitySelection,
                                                                                  Battle_RouteAbilityTarget,
                                                                                  Battle_UpdateAbilityCommandSubstate,
                                                                                  Battle_UpdateExamineCommandMode,
                                                                                  Battle_ShowAbilityMessage,
                                                                                  Battle_SetCommandType,
                                                                                  Battle_SetCommandId,
                                                                                  Battle_SelectAbilityEnemyTarget,
                                                                                  Battle_SelectAbilityPartyTarget,
                                                                                  Battle_ResetSelectionLatch,
                                                                                  Battle_SetPhaseStep,
                                                                                  Battle_SetAbilityTargetSide,
                                                                                  Battle_ToggleAbilityTargetSide,
                                                                                  Battle_ResetSelectionLatch,
                                                                                  Battle_SetPhaseStep};

/* The examine command: choosing the enemy to examine. */

/* func_800980A8 */
MATCH void Battle_UpdateExamineCommand(void) {
    g_BattleExamineStepHandlers[g_Battle.ui_step]();
}

/* func_800980E4 */
MATCH static void Battle_StartExamineTarget(void) {
    u8 result;

    result                            = Battle_TargetNext(BATTLE_PARTY_CHARACTERS_COUNT);
    g_BattleActorTurn->command.target = result;

    Battle_SetTextActionName(2, 0);

    g_Battle.selection_latch = 1;
    g_InputRepeatButtons     = 0;
    g_Battle.ui_step         = (g_Battle.ui_step + 1u);
}

/* func_80098144 */
MATCH static void Battle_SelectExamineEnemyTarget(void) {
    u16 held;
    s32 trigger;

    held = g_PadStates[0].pressed;
    if ((held & g_InputMasks[BATTLE_INPUT_CANCEL]) != 0u) {
        g_Battle.ui_step = 3u;
        return;
    }
    if ((held & g_InputMasks[BATTLE_INPUT_CONFIRM]) != 0u) {
        g_Battle.ui_step = 2u;
        return;
    }
    trigger = INPUT_REPEATED(held, INPUT_DIRECTIONAL);
    Battle_StepEnemyTarget(trigger);
}

/* func_80098254 */
MATCH static void Battle_ConfirmExamine(void) {
    u8 counter;

    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
    g_Battle.selection_latch        = 0;
    g_BattleActorTurn->command.type = BATTLE_COMMAND_EXAMINE;
    g_BattleActorTurn->damage_flags.value |= BATTLER_DAMAGE_EXAMINING;

    g_BattleMessageSlot->header.mode = 2;
    counter                          = g_Battle.command_count;
    g_Battle.phase.step              = 1;
    g_Battle.phase.sub_step          = 0;
    g_Battle.ui_step                 = 0;
    g_Battle.command_count           = counter + 1;
}

/* func_800982E4 */
MATCH static void Battle_CancelExamine(void) {
    Battle_CancelCommandTarget();
}

/* D_800B4418 */
PORT(const)
Callback g_BattleExamineStepHandlers[BATTLE_EXAMINE_STEP_COUNT] = {
    Battle_StartExamineTarget, Battle_SelectExamineEnemyTarget, Battle_ConfirmExamine, Battle_CancelExamine};

/* The item command: choosing the item and its target. */

static void Battle_InitItemPanel(void);

/* func_8009834C */
MATCH void Battle_UpdateItemCommand(void) {
    g_BattleItemCommandStepHandlers[g_Battle.ui_step]();
}

/* func_80098388 */
MATCH static void Battle_UpdateItemCommandMode(void) {
    g_BattleItemCommandStepHandlers[g_Battle.ui_mode + 10]();
}

/* func_800983C4 */
MATCH static void Battle_ShowItemMessage(void) {
    Battle_QueueCommandMessage();
    g_Battle.ui_mode += 1;
}

/* func_80098408 */
MATCH static void Battle_StartItemCommand(void) {
    BattleTurn* actor_turn;

    actor_turn               = g_BattleActorTurn;
    actor_turn->command.type = BATTLE_COMMAND_ITEM;
    Battle_InitItemPanel();
    g_Battle.ui_mode = 0u;
    g_Battle.ui_step = g_Battle.ui_step + 1u;
}

/* Drives the primary battle-selection panel: seeds the scroll band, reads the 0xF00C triggers (group cycle,
 * cursor walk, page up and down over seven-entry pages), restages the ring handle, then commits the selection,
 * opens the confirm prompt or pages the group entry. The selection work is a MenuChoicePanel; the confirm gate and
 * the commit group are read through the global, not the panel pointer, because the original reloads them by
 * absolute address after the pointer is dead.
 */
/* g_UIChoicePanelGroup stays an address symbol at the cursor steps: a g_UIPanelTasks[16] view changes the code. */
/* func_80098450 */
MATCH static void Battle_SelectItem(void) {
    MenuChoicePanel* panel;
    s32              trigger;
    u8               old_cursor;
    u32              slot;
    u8*              handle;
    u32              value;

    if (g_BattleChoicePanel.items.state != 0u) {
        return;
    }
    slot = g_BattleMessageSlot->slot;
    g_Game.members[slot].u.turn.damage_flags.volatile_value &= 0xBFFFu;
    if (g_BattleChoicePanel.items.state == 0u) {
        g_UICursorFrameActive = 1u;
        g_UICursorFrameX      = (g_UIPanelTasks[16].pos.vx + 7);
        g_UICursorFrameY      = (g_UIPanelTasks[16].pos.vy +
                                 ((g_UIPanelTasks[16].v.items.cursor - g_UIPanelTasks[16].v.items.first) * 0xD + 0x1A));
    }
    panel   = &g_BattleChoicePanel.items;
    trigger = INPUT_REPEATED(g_PadStates[0].pressed, (INPUT_DIRECTIONAL | PADL1 | PADR1));
    if ((trigger & PADLleft) != 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        g_UIPanelTasks[16].u.message.id = 0x32;
        g_UIChoicePanelGroup -= 1;
        if ((s8)g_UIChoicePanelGroup < 0) {
            g_UIPanelTasks[16].v.items.group = ITEM_CATEGORY_ACCESSORY;
        }
    } else if ((trigger & PADLright) != 0) {
        g_UIPanelTasks[16].u.message.id = 0x31;
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        g_UIChoicePanelGroup += 1;
        if (g_UIChoicePanelGroup >= 4u) {
            g_UIPanelTasks[16].v.items.group = ITEM_CATEGORY_ITEM;
        }
    }
    old_cursor = panel->group_cursor;
    if ((trigger & PADLup) != 0) {
        if (old_cursor != 0u) {
            panel->group_cursor = (old_cursor - 1);
        }
        if (panel->group_cursor < panel->group_first) {
            panel->confirm_timer = MENU_LIST_SCROLL_UP_STEP;
        }
    } else if ((trigger & PADLdown) != 0) {
        if (old_cursor < 0x7Fu) {
            panel->group_cursor = (old_cursor + 1);
        }
        if (panel->group_first + 7 <= panel->group_cursor) {
            panel->confirm_timer = MENU_LIST_SCROLL_DOWN_STEP;
        }
    } else if ((trigger & PADL1) != 0) {
        if (panel->group_first == 0u) {
            panel->group_cursor = 0u;
        } else if (panel->group_first < 7u) {
            panel->group_cursor = (old_cursor - panel->group_first);
            panel->group_first  = 0u;
        } else {
            panel->group_cursor = (old_cursor - 7);
            panel->group_first -= 7;
        }
    } else if ((trigger & PADR1) != 0) {
        if (panel->group_first == 0x79u) {
            panel->group_cursor = 0x7Fu;
        } else if (panel->group_first >= 0x73u) {
            panel->group_cursor = (old_cursor + (0x79 - panel->group_first));
            panel->group_first  = 0x79u;
        } else {
            panel->group_cursor = (old_cursor + 7);
            panel->group_first += 7;
        }
    }
    if (old_cursor != panel->group_cursor) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
    }
    handle = UI_MessageGetText(
        Item_GetDescription(g_UIPanelTasks[16].v.items.group,
                            g_ItemCategoryIds[g_UIPanelTasks[16].v.items.group][g_UIPanelTasks[16].v.items.cursor]) &
        HALF_MASK);
    g_BattleMessages[((g_BattleMessageWriteIndex - 1) & 0xF)].text = handle;
    if (g_BattleChoicePanel.items.confirm_timer != 0) {
        return;
    }
    if ((trigger & PADLup) != 0 && old_cursor == 0u) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        g_UICursorPanelId            = 8u;
        g_UICursorPanelMode          = 5u;
        g_UICursorPanelActive        = 1u;
        g_UIPanelTasks[21].v.vars[3] = 0xFFu;
        g_Battle.ui_step             = 6u;
        g_BattleEquipChoiceCursor    = 0u;
        g_BattleMessagePanelActive   = 0u;
        g_UICursorPanelX             = (g_UIPanelTasks[16].pos.vx + 0x20);
        g_UICursorPanelY             = (g_UIPanelTasks[16].pos.vy - 0x16);
        return;
    }
    if ((g_PadStates[0].pressed & g_InputMasks[BATTLE_INPUT_CANCEL]) != 0u) {
        g_BattleChoicePhase                                                   = 1u;
        g_UICursorFrameActive                                                 = 0u;
        g_BattleMessages[((g_BattleMessageWriteIndex - 1) & 0xF)].record_type = 1u;
        g_BattleItemCategory                                                  = g_UIPanelTasks[16].v.items.group;
        g_BattleItemPage                                                      = g_UIPanelTasks[16].v.items.first;
        g_BattleItemCursor                                                    = g_UIPanelTasks[16].v.items.cursor;
        g_BattleMessageSlot->u.turn.command.type                              = BATTLE_COMMAND_EXAMINE;
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        g_Battle.ui_step += 1u;
        return;
    }
    if ((g_PadStates[0].pressed & g_InputMasks[BATTLE_INPUT_CONFIRM]) != 0u) {
        value = g_ItemCategoryIds[g_UIPanelTasks[16].v.items.group][g_UIPanelTasks[16].v.items.cursor] +
                (g_UIPanelTasks[16].v.items.group << 8);
        g_BattleActorTurn->command.id = value;
        if ((Item_PassesTest(g_UIPanelTasks[16].v.items.type, CHAR_ID_RYU_YOUNG, g_BattleChoicePanel.items.group,
                             value) &
             BYTE_MASK) == 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
            return;
        }
        g_BattleItemCategory = g_UIChoicePanelGroup;
        g_BattleItemPage     = g_UIPanelTasks[16].v.items.first;
        g_BattleItemCursor   = g_UIPanelTasks[16].v.items.cursor;
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
        g_BattleChoicePhase   = 1u;
        g_UICursorFrameActive = 0u;
        g_Battle.ui_step      = 3u;
    }
}

/* func_800989B4 */
MATCH static void Battle_ResetItemSelection(void) {
    Battle_ResetSelectionState();
}

/* func_800989FC */
MATCH static void Battle_RouteItemTarget(void) {
    u32 flags;

    flags = Item_GetFlags(g_UIPanelTasks[16].v.items.group,
                          g_ItemCategoryIds[g_UIPanelTasks[16].v.items.group][g_UIPanelTasks[16].v.items.cursor]);
    if ((flags & ITEM_SHOW_ANIMATION) != 0u) {
        if ((flags & ITEM_STORY_ITEM) != 0u) {
            g_Battle.ui_step = 5u;
        } else {
            g_Battle.ui_step = 4u;
        }
        return;
    }
    if ((flags & ITEM_USABLE_MENU) != 0u) {
        g_BattleActorTurn->command.target = BATTLE_TARGET_BOTH_SIDES;
    } else if ((flags & ITEM_STORY_ITEM) != 0u) {
        if ((flags & ITEM_SHOW_NAME) != 0u) {
            g_BattleActorTurn->command.target = BATTLE_TARGET_ENEMY_SIDE;
        } else {
            g_BattleActorTurn->command.target = BATTLE_TARGET_PARTY_SIDE;
        }
    } else {
        g_BattleActorTurn->command.target = g_BattleMessageSlot->slot;
    }
    g_Battle.ui_step = 4u;
    g_Battle.ui_mode = 3u;
}

/* func_80098B08 */
MATCH static void Battle_UpdateItemTargetMode(void) {
    g_BattleItemTargetModeHandlers[g_Battle.ui_mode]();
}

/* func_80098B44 */
MATCH static void Battle_StartItemTarget(void) {
    u32 flags;

    flags = Item_GetFlags(g_UIPanelTasks[16].v.items.group,
                          g_ItemCategoryIds[g_UIPanelTasks[16].v.items.group][g_UIPanelTasks[16].v.items.cursor]);
    if ((flags & ITEM_SHOW_NAME) != 0u) {
        g_BattleActorTurn->command.target = Battle_TargetNext(BATTLE_PARTY_CHARACTERS_COUNT);
        g_Battle.ui_mode                  = 1u;
    } else if (Battle_ReturnTrue() != 0u) {
        g_BattleActorTurn->command.target = 0u;
        g_Battle.ui_mode                  = 2u;
    } else {
        g_BattleActorTurn->command.target = Battle_TargetNext(0);
        g_Battle.ui_mode                  = 2u;
    }
    g_InputRepeatButtons     = 0;
    g_Battle.selection_latch = 1u;
}

/* func_80098C18 */
MATCH static void Battle_SelectItemEnemyTarget(void) {
    u16 held;
    s32 trigger;

    held = g_PadStates[0].pressed;
    if ((held & g_InputMasks[BATTLE_INPUT_CANCEL]) != 0u) {
        g_Battle.ui_mode = 4u;
        return;
    }
    if ((held & g_InputMasks[BATTLE_INPUT_CONFIRM]) != 0u) {
        g_Battle.ui_mode = 3u;
        return;
    }
    trigger = INPUT_REPEATED(held, INPUT_DIRECTIONAL);
    if ((trigger & (PADLup | PADLdown)) != 0) {
        if ((Item_GetFlags(g_UIPanelTasks[16].v.items.group,
                           g_ItemCategoryIds[g_UIPanelTasks[16].v.items.group][g_UIPanelTasks[16].v.items.cursor]) &
             ITEM_USABLE_MENU) != 0u) {
            if (Battle_ReturnTrue() != 0u) {
                g_BattleActorTurn->command.target = 0u;
            } else {
                g_BattleActorTurn->command.target = Battle_TargetNext(0);
            }
            /* FAKE: byte pointer access keeps the address in a register so the
             * store merges into the shared SND_SEPlay delay slot. */
            g_Battle.ui_mode += 1;
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
            return;
        }
    }
    Battle_StepEnemyTarget(trigger);
}

/* applies battle-selection cursor input: a held confirm/cancel pair jumps to a selection phase, a flagged
 * secondary-panel entry consumes the 0x5000 triggers, and the D-pad scrolls the active slot with the move cue.
 */
/* func_80098DC4 */
MATCH static void Battle_SelectItemPartyTarget(void) {
    u16 held;
    s32 trigger;

    held = g_PadStates[0].pressed;
    if ((held & g_InputMasks[BATTLE_INPUT_CANCEL]) != 0u) {
        g_Battle.ui_mode = 4u;
        return;
    }
    if ((held & g_InputMasks[BATTLE_INPUT_CONFIRM]) != 0u) {
        g_Battle.ui_mode = 3u;
        return;
    }
    trigger = INPUT_REPEATED(held, INPUT_DIRECTIONAL);
    if ((trigger & (PADLup | PADLdown)) != 0) {
        if ((Item_GetFlags(g_UIPanelTasks[16].v.items.group,
                           g_ItemCategoryIds[g_UIPanelTasks[16].v.items.group][g_UIPanelTasks[16].v.items.cursor]) &
             ITEM_USABLE_MENU) != 0u) {
            g_BattleActorTurn->command.target = Battle_TargetNext(BATTLE_PARTY_CHARACTERS_COUNT);
            g_Battle.ui_mode -= 1u;
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
            return;
        }
    }
    BATTLE_STEP_PARTY_TARGET_COND(trigger, (Battle_ReturnTrue() & BYTE_MASK) != 0u);
}

/* func_80098FD4 */
MATCH static void Battle_ConfirmItem(void) {
    u8* cursor;
    u8* group;

    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
    cursor                           = &g_UIPanelTasks[16].v.items.cursor;
    group                            = cursor - 2;
    g_Battle.selection_latch         = 0u;
    g_BattleActorTurn->command.type  = BATTLE_COMMAND_ITEM;
    g_BattleMessageSlot->header.mode = 2u;

    g_Battle.command_count += 1u;
    g_BattleMessages[((g_BattleMessageWriteIndex - 1) & 0xF)].record_type = 1u;
    g_BattleActorTurn->choice                                             = *cursor;
    if (g_ItemCategoryCounts[*group][*cursor] >= 2u) {
        g_ItemCategoryCounts[*group][*cursor] -= 1u;
    } else {
        /* FAKE: block boundary keeps the group read base-relative off the cursor la. */
        FAKE_ORDER_FENCE();
        g_ItemCategoryIds[*group][*cursor]    = 0;
        g_ItemCategoryCounts[*group][*cursor] = 0;
    }
    Battle_ClearMenuPanels();
    Battle_ResetCommandPhase();
}

/* func_80099114 */
MATCH static void Battle_CancelItem(void) {
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
    Battle_ShowMessage(g_BattleMessageSlot);
    g_Battle.phase.step      = 4u;
    g_Battle.phase.sub_step  = 2u;
    g_Battle.selection_latch = 0u;

    g_Battle.ui_step = 0u;
    g_Battle.ui_mode = 1u;
}

/* func_80099178 */
MATCH static void Battle_UpdateItemTargetSideMode(void) {
    g_BattleItemTargetSideModeHandlers[g_Battle.ui_mode]();
}

/* func_800991B4 */
MATCH static void Battle_SetItemTargetSide(void) {
    Battle_InitTargetSide(
        Item_GetFlags(g_UIPanelTasks[16].v.items.group,
                      g_ItemCategoryIds[g_UIPanelTasks[16].v.items.group][g_UIPanelTasks[16].v.items.cursor]) &
        ITEM_SHOW_NAME);
}

/* func_80099248 */
MATCH static void Battle_ToggleItemTargetSide(void) {
    u16 held;

    held = g_PadStates[0].pressed;
    if ((held & g_InputMasks[BATTLE_INPUT_CANCEL]) != 0u) {
        g_Battle.ui_mode = 3u;
        return;
    }
    if ((held & g_InputMasks[BATTLE_INPUT_CONFIRM]) != 0u) {
        g_Battle.ui_mode = 2u;
        return;
    }
    if ((INPUT_REPEATED(held, INPUT_DIRECTIONAL) & INPUT_DIRECTIONAL) == 0) {
        return;
    }
    if ((Item_GetFlags(g_UIPanelTasks[16].v.items.group,
                       g_ItemCategoryIds[g_UIPanelTasks[16].v.items.group][g_UIPanelTasks[16].v.items.cursor]) &
         ITEM_USABLE_MENU) != 0u) {
        g_BattleActorTurn->command.target ^= BATTLE_TARGET_BOTH_SIDES;
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
    }
}

/* func_80099328 */
MATCH static void Battle_UpdateEquipChoiceMode(void) {
    g_BattleEquipChoiceModeHandlers[g_Battle.ui_mode]();
}

static void Battle_ChooseEquipAction(void);
static void Battle_SelectEquipSlot(void);
static void Battle_SelectEquipChoice(void);
static void Battle_SelectEquipItem(void);
static void Battle_RouteEquipItem(void);
static void Battle_UpdateEquipItemMode(void);
static void Battle_UpdateEquipCommandMode(void);

/* D_800B4428 */
PORT(const)
Callback g_BattleItemCommandStepHandlers[BATTLE_ITEM_COMMAND_STEP_COUNT] = {
    Battle_UpdateItemCommandMode,  Battle_SelectItem,           Battle_ResetItemSelection,
    Battle_RouteItemTarget,        Battle_UpdateItemTargetMode, Battle_UpdateItemTargetSideMode,
    Battle_UpdateEquipChoiceMode,  Battle_RouteEquipItem,       Battle_UpdateEquipItemMode,
    Battle_UpdateEquipCommandMode, Battle_ShowItemMessage,      Battle_StartItemCommand};
/* D_800B4458 */
PORT(const)
Callback g_BattleItemTargetModeHandlers[BATTLE_ITEM_TARGET_MODE_COUNT] = {
    Battle_StartItemTarget, Battle_SelectItemEnemyTarget, Battle_SelectItemPartyTarget, Battle_ConfirmItem,
    Battle_CancelItem};
/* D_800B446C */
PORT(const)
Callback g_BattleItemTargetSideModeHandlers[BATTLE_ITEM_TARGET_SIDE_MODE_COUNT] = {
    Battle_SetItemTargetSide, Battle_ToggleItemTargetSide, Battle_ConfirmItem, Battle_CancelItem};
/* D_800B447C */
PORT(const)
Callback g_BattleEquipChoiceModeHandlers[BATTLE_EQUIP_CHOICE_MODE_COUNT] = {
    Battle_ChooseEquipAction, Battle_SelectEquipSlot, Battle_SelectEquipChoice, Battle_SelectEquipItem};

/* The equip command: choosing the slot and the item, the preview and the menu panels. */

static void Battle_InitEquipUsePanel(void);
static void Battle_InitEquipChangePanel(void);
static void Battle_PreviewEquipment(void);
static void Battle_ApplyEquipment(void);

/* func_80099364 */
MATCH static void Battle_ChooseEquipAction(void) {
    u8* option;
    u8* choice;
    u8  mode;

    option = &g_UIPanelTasks[21].v.selection.cursor;
    g_BattleMessages[(g_BattleMessageWriteIndex - 1) & 0xF].text =
        UI_MessageGetText(*option == 0 ? BATTLE_TEXT_USE_EQUIPPED_ITEM : BATTLE_TEXT_CHANGE_EQUIP_ITEMS);
    if (g_UIPanelTasks[21].state == 0) {
        g_UIPanelTasks[19].active = 1;
        g_UIPanelTasks[19].pos.vx = g_UIPanelTasks[21].pos.vx + *option * 48;
        g_UIPanelTasks[19].pos.vy = g_UIPanelTasks[21].pos.vy + 4;
    } else {
        g_UIPanelTasks[19].active = 0;
    }
    choice  = &g_UIPanelTasks[21].v.selection.selected;
    *choice = 0xFF;
    if ((g_PadStates[0].pressed & (PADLleft | PADLright)) != 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        g_UIPanelTasks[21].v.selection.cursor ^= 1;
    }
    if ((g_PadStates[0].pressed & g_InputMasks[BATTLE_INPUT_CANCEL]) != 0) {
        g_UIPanelTasks[21].active = 0;
        g_UIPanelTasks[4].active  = 1;
        g_Battle.phase.sub_step   = 2;
        g_Battle.ui_step          = 1;
    } else if ((g_PadStates[0].pressed & g_InputMasks[BATTLE_INPUT_CONFIRM]) != 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
        *choice = g_UIPanelTasks[21].v.selection.cursor;
        if (g_UIPanelTasks[21].v.selection.cursor == 0) {
            Battle_InitEquipUsePanel();
            g_Battle.ui_mode += 3;
        } else {
            Battle_InitEquipChangePanel();
            mode                              = g_Battle.ui_mode;
            g_UIPanelTasks[17].v.equip.slot   = g_BattleEquipSlot;
            g_UIPanelTasks[17].v.equip.member = g_UIPanelTasks[18].v.selection.member;
            g_Battle.ui_mode                  = mode + 1;
        }
    } else if ((g_PadStates[0].pressed & PADLdown) != 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        g_UIPanelTasks[21].active = 0;
        g_UIPanelTasks[4].active  = 1;
        g_Battle.phase.sub_step   = 2;
        g_Battle.ui_step          = 1;
    }
}

static bool Battle_Unequip(void);

/* func_80099568 */
MATCH static void Battle_SelectEquipSlot(void) {
    /* FAKE: stack_scratch reserves the retail 0x28 frame; no instruction
     * references it — keep the slot so the frame layout matches. */
    u8            stack_scratch[BATTLE_EQUIP_STACK_SCRATCH_BYTES];
    volatile u16* input;
    u8*           counter;
    u8            cursor_value;
    u8            selection_value;
    u8            counter_value;
    u16           held;
    s32           trigger;

    (void)stack_scratch;
    if (g_BattlePanelMode == 0) {
        g_UICursorFrameActive = 1;
        g_UICursorFrameX      = g_BattleEquipPanelX + 6;
        g_UICursorFrameY      = g_BattleEquipPanelY + (g_BattleEquipSlot * 13 + 0x57);
    } else {
        g_UICursorFrameActive = 0;
    }
    g_BattleMessages[((g_BattleMessageWriteIndex - 1) & 0xF)].text = UI_MessageGetText(
        g_BattleEquipChoiceCursor == 0 ? BATTLE_TEXT_CHOOSE_ITEM_EQUIP : BATTLE_TEXT_CHOOSE_ITEM_CHANGE);
    input   = &g_PadStates[0].pressed;
    trigger = INPUT_REPEATED(*input, (PADLup | PADLdown));
    held    = *input;
    if ((held & g_InputMasks[BATTLE_INPUT_CANCEL]) != 0u) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        g_BattlePanelMode                = 1;
        g_BattleChoicePhase              = 3;
        g_BattleChoicePanel.items.active = 1;
        g_BattleListPanelActive          = 0;
        g_UIPanelTasks[21].active        = 0;
        g_UIPanelTasks[4].active         = 1;
        g_UICursorFrameActive            = 0;
        g_Battle.ui_step                 = 1;
        g_Battle.ui_mode                 = 0;
        g_UIPanelTasks[16].pos.vx        = g_BattleListPanelX;
        g_UIPanelTasks[16].pos.vy        = g_BattleListPanelY;
        return;
    }
    if ((held & PADRleft) != 0u) {
        if ((Battle_Unequip() & BYTE_MASK) != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
            return;
        }
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
        return;
    }
    if ((held & g_InputMasks[BATTLE_INPUT_CONFIRM]) != 0u) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
        cursor_value                            = g_UIPanelTasks[17].v.equip.first;
        g_UIPanelTasks[17].v.equip.category     = ITEM_CATEGORY_ITEM;
        g_UIPanelTasks[17].flags                = 0;
        g_MenuSelectValue                       = 0;
        counter                                 = (u8*)&g_Battle.ui_mode;
        counter_value                           = *counter + 1;
        selection_value                         = g_BattleEquipSlot;
        g_BattleListCursor                      = cursor_value;
        g_UIPanelTasks[18].v.selection.selected = selection_value;
        *counter                                = counter_value;
        return;
    }
    if ((trigger & PADLup) != 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        g_BattleEquipSlot = g_BattleEquipSlot - 1;
        if ((s8)g_BattleEquipSlot < 0) {
            g_BattleEquipSlot = 5;
        }
    }
    if ((trigger & PADLdown) != 0) {
        u8* equip_slot;

        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        equip_slot = &g_BattleEquipSlot;
        *equip_slot += 1;
        if ((s8)*equip_slot >= 6) {
            *equip_slot = 0;
        }
    }
    g_UIPanelTasks[17].v.equip.slot = g_BattleEquipSlot;
}

/* Runs the equipment choice list: moves the cursor by row or page, shows the item description and applies or cancels the choice. */
/* func_80099830 */
MATCH static void Battle_SelectEquipChoice(void) {
    u16*           pad_state;
    MenuPanelTask* panel;
    s32            buttons;
    u8             old_cursor;
    u8             item_id;
    u8             first_row;
    u8             last_row;
    u8             next;

    if (g_UIPanelTasks[17].state == 0) {
        g_UIPanelTasks[19].active = 1;
        g_UIPanelTasks[19].pos.vx = g_UIPanelTasks[17].pos.vx + 7;
        g_UIPanelTasks[19].pos.vy =
            (u16)(g_UIPanelTasks[17].pos.vy +
                  ((g_UIPanelTasks[17].v.equip.cursor - g_UIPanelTasks[17].v.equip.first) * 13 + 26));
    } else {
        g_UIPanelTasks[19].active = 0;
    }
    pad_state = &g_PadStates[0].pressed;
    INPUT_REPEATED(*pad_state, (INPUT_DIRECTIONAL | PADL1 | PADR1));
    panel      = &g_UIPanelTasks[17];
    buttons    = INPUT_REPEATED(*pad_state, (PADLup | PADLdown | PADL1 | PADR1));
    old_cursor = g_UIPanelTasks[17].v.equip.cursor;
    if (buttons & PADLup) {
        if (old_cursor != 0) {
            g_UIPanelTasks[17].v.equip.cursor = old_cursor - 1;
        }
        if (g_UIPanelTasks[17].v.equip.cursor < g_UIPanelTasks[17].v.equip.first) {
            g_UIPanelTasks[17].u.addr.cells[0] = 0xF0;
        }
    } else if (buttons & PADLdown) {
        if (old_cursor < 0x7F) {
            g_UIPanelTasks[17].v.equip.cursor = old_cursor + 1;
        }
        if (g_UIPanelTasks[17].v.equip.cursor >= g_UIPanelTasks[17].v.equip.first + 7) {
            g_UIPanelTasks[17].u.addr.cells[0] = 0x10;
        }
    } else if (buttons & PADL1) {
        first_row = g_UIPanelTasks[17].v.equip.first;
        if (first_row == 0) {
            g_UIPanelTasks[17].v.equip.cursor = 0;
        } else if (first_row < 7) {
            g_UIPanelTasks[17].v.equip.cursor = old_cursor - first_row;
            g_UIPanelTasks[17].v.equip.first  = 0;
        } else {
            g_UIPanelTasks[17].v.equip.cursor = old_cursor - 7;
            g_UIPanelTasks[17].v.equip.first  = first_row - 7;
        }
    } else if (buttons & PADR1) {
        last_row = g_UIPanelTasks[17].v.equip.first;
        if (last_row == 0x79) {
            g_UIPanelTasks[17].v.equip.cursor = 0x7F;
        } else if (last_row >= 0x73) {
            next                              = old_cursor + 0x79;
            g_UIPanelTasks[17].v.equip.cursor = next - last_row;
            g_UIPanelTasks[17].v.equip.first  = 0x79;
        } else {
            g_UIPanelTasks[17].v.equip.cursor = old_cursor + 7;
            g_UIPanelTasks[17].v.equip.first  = last_row + 7;
        }
    }
    if (old_cursor != panel->v.equip.cursor) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
    }
    item_id = g_UIPanelTasks[17].flags;
    g_BattleMessages[((g_BattleMessageWriteIndex - 1) & 0xF)].text =
        UI_MessageGetText(Item_GetDescription(g_UIPanelTasks[17].v.equip.category, item_id) & HALF_MASK);
    pad_state = &g_PadStates[0].pressed;
    if (*pad_state & g_InputMasks[BATTLE_INPUT_CANCEL]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        goto equip_exit; /* cancel and a confirmed choice share the panel exit */
    }
    Battle_PreviewEquipment();
    if (*pad_state & g_InputMasks[BATTLE_INPUT_CONFIRM]) {
        if (item_id != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
            Battle_ApplyEquipment();
        equip_exit:
            g_UIPanelTasks[17].v.equip.cursor       = 0xFF;
            g_UIPanelTasks[18].v.selection.selected = GAME_NONE;
            g_UIPanelTasks[18].flags                = 1;
            g_Battle.ui_mode -= 1;
            return;
        }
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
    }
}

/* The command ring holds sixteen handles. */
#define BATTLE_RING_SLOT_MASK 0xF

/* Runs the equipment slot list: steps the slot cursor with wrap, queues the chosen item for the active member or backs out to the command ring. */
/* func_80099B74 */
MATCH static void Battle_SelectEquipItem(void) {
    s32  repeated;
    u16* pad_state;
    u16  pressed;
    u16  choice;
    u8   unused[BATTLE_EQUIP_FRAME_PAD_BYTES]; /* 40 bytes of frame the function never touches */

    if (g_UIPanelTasks[18].state == 0) {
        g_UIPanelTasks[19].active = 1;
        g_UIPanelTasks[19].pos.vx = g_UIPanelTasks[18].pos.vx + 6;
        g_UIPanelTasks[19].pos.vy =
            (u16)(g_UIPanelTasks[18].pos.vy + ((g_UIPanelTasks[18].v.selection.cursor * 0xD) + 0x57));
    } else {
        g_UIPanelTasks[19].active = 0;
    }
    g_BattleMessages[((g_BattleMessageWriteIndex - 1) & BATTLE_RING_SLOT_MASK)].text = UI_MessageGetText(
        g_UIPanelTasks[21].v.selection.cursor == 0 ? BATTLE_TEXT_CHOOSE_ITEM_EQUIP : BATTLE_TEXT_CHOOSE_ITEM_CHANGE);
    pad_state = &g_PadStates[0].pressed;
    repeated  = INPUT_REPEATED(*pad_state, (PADLup | PADLdown));
    pressed   = *pad_state;
    if (pressed & g_InputMasks[BATTLE_INPUT_CANCEL]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        g_UIPanelTasks[18].state  = 1;
        g_UIPanelTasks[16].state  = 3;
        g_UIPanelTasks[21].active = 0;
        g_UIPanelTasks[4].active  = 1;
        g_UIPanelTasks[19].active = 0;
        g_Battle.ui_step          = 1;
        g_Battle.ui_mode          = 0;
        return;
    }
    if (pressed & g_InputMasks[BATTLE_INPUT_CONFIRM]) {
        if (g_BattleTargetCursorCol != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
            g_Game.members[g_BattleMessageSlot->slot].u.turn.damage_flags.value |= BATTLER_DAMAGE_EQUIP_ITEM_USE;
            g_Game.members[g_BattleMessageSlot->slot].u.turn.command.id = g_BattleTargetCursorCol;
            /* g_BattleTargetCursorCol is this panel cell. */
            choice                                                      = g_UIPanelTasks[18].u.battle.cursor;
            g_BattleActorTurn->command.id                               = choice;
            g_BattleMessages[((g_BattleMessageWriteIndex - 1) & BATTLE_RING_SLOT_MASK)].text =
                UI_MessageGetText(Item_GetDescription(choice >> 8, choice & BYTE_MASK) & HALF_MASK);
            g_UIPanelTasks[18].state  = 1;
            g_UIPanelTasks[17].state  = 2;
            g_UIPanelTasks[19].active = 0;
            g_UIPanelTasks[21].active = 0;
            g_UIPanelTasks[4].active  = 1;
            g_Battle.ui_step          = 7;
        } else {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
        }
    }
    if (repeated & PADLup) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        g_UIPanelTasks[18].v.selection.cursor--;
        if ((s8)g_UIPanelTasks[18].v.selection.cursor < 0) {
            g_UIPanelTasks[18].v.selection.cursor = 5;
        }
    }
    if (repeated & PADLdown) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        g_UIPanelTasks[18].v.selection.cursor++;
        if ((s8)g_UIPanelTasks[18].v.selection.cursor >= 6) {
            g_UIPanelTasks[18].v.selection.cursor = 0;
        }
    }
}

/* func_80099E80 */
MATCH static void Battle_RouteEquipItem(void) {
    u16 packed;
    s32 flags;

    packed = g_Game.members[g_BattleMessageSlot->slot].u.turn.command.id;
    flags  = Item_GetFlags(packed >> 8, packed & BYTE_MASK);
    if ((flags & ITEM_SHOW_ANIMATION) != 0) {
        if ((flags & ITEM_STORY_ITEM) != 0) {
            g_Battle.ui_step = 9;
        } else {
            g_Battle.ui_step = 8;
        }
        g_Battle.ui_mode = 0;
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
        return;
    }
    if ((flags & ITEM_USABLE_MENU) != 0) {
        g_BattleActorTurn->command.target = BATTLE_TARGET_BOTH_SIDES;
    } else if ((flags & ITEM_STORY_ITEM) != 0) {
        if ((flags & ITEM_SHOW_NAME) != 0) {
            g_BattleActorTurn->command.target = BATTLE_TARGET_ENEMY_SIDE;
        } else {
            g_BattleActorTurn->command.target = BATTLE_TARGET_PARTY_SIDE;
        }
    } else {
        g_BattleActorTurn->command.target = g_BattleMessageSlot->slot;
    }
    g_Battle.ui_step = 8;
    g_Battle.ui_mode = 3;
}

/* func_80099F90 */
MATCH static void Battle_UpdateEquipItemMode(void) {
    g_BattleEquipItemModeHandlers[g_Battle.ui_mode]();
}

/* func_80099FCC */
MATCH static void Battle_SetEquipTarget(void) {
    u16 packed;
    u32 flags;

    packed = g_Game.members[g_BattleMessageSlot->slot].u.turn.command.id;
    flags  = Item_GetFlags(packed >> 8, packed & BYTE_MASK);
    if ((flags & ITEM_SHOW_NAME) != 0) {
        g_BattleActorTurn->command.target = Battle_TargetNext(BATTLE_PARTY_CHARACTERS_COUNT);
        g_Battle.ui_mode                  = 1;
    } else {
        if (Battle_ReturnTrue() != 0u) {
            g_BattleActorTurn->command.target = 0u;
        } else {
            g_BattleActorTurn->command.target = Battle_TargetNext(0);
        }
        g_Battle.ui_mode = 2;
    }
    g_InputRepeatButtons     = 0;
    g_Battle.selection_latch = 1;
}

/* func_8009A0A4 */
MATCH static void Battle_SelectEquipEnemyTarget(void) {
    s32          buttons;
    u16          type_index;
    volatile u8* dest;
    u8           value;

    type_index = g_Game.members[g_BattleMessageSlot->slot].u.turn.command.id;
    if (g_PadStates[0].pressed & g_InputMasks[BATTLE_INPUT_CANCEL]) {
        g_Battle.ui_mode = 4;
        return;
    }
    if (g_PadStates[0].pressed & g_InputMasks[BATTLE_INPUT_CONFIRM]) {
        g_Battle.ui_mode = 3;
        return;
    }
    buttons = INPUT_REPEATED(g_PadStates[0].pressed, INPUT_DIRECTIONAL);
    if (buttons & (PADLup | PADLdown)) {
        if (Item_GetFlags(type_index >> 8, type_index & BYTE_MASK) & ITEM_USABLE_MENU) {
            if (Battle_ReturnTrue() & BYTE_MASK) {
                g_BattleActorTurn->command.target = 0;
            } else {
                g_BattleActorTurn->command.target = Battle_TargetNext(0);
            }
            dest  = &g_Battle.ui_mode;
            value = *dest + 1;
            *dest = value;
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
            return;
        }
    }
    Battle_StepEnemyTarget(buttons);
}

/* func_8009A254 */
MATCH static void Battle_SelectEquipPartyTarget(void) {
    u16 slot_data;
    s32 input;

    /* First word of the record of the slot that owns the message panel. */
    slot_data = g_Game.members[g_BattleMessageSlot->slot].u.turn.command.id;
    if (g_PadStates[0].pressed & g_InputMasks[BATTLE_INPUT_CANCEL]) {
        g_Battle.ui_mode = 4;
        return;
    }
    if (g_PadStates[0].pressed & g_InputMasks[BATTLE_INPUT_CONFIRM]) {
        g_Battle.ui_mode = 3;
        return;
    }
    input = INPUT_REPEATED(g_PadStates[0].pressed, INPUT_DIRECTIONAL);
    if (input & (PADLup | PADLdown)) {
        if (Item_GetFlags(slot_data >> 8, slot_data & BYTE_MASK) & ITEM_USABLE_MENU) {
            g_BattleActorTurn->command.target = Battle_TargetNext(BATTLE_PARTY_CHARACTERS_COUNT);
            {
                u8* state = (u8*)&g_Battle.ui_mode;

                *state -= 1;
            }
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
            return;
        }
    }
    BATTLE_STEP_PARTY_TARGET_COND(input, Battle_ReturnTrue() & BYTE_MASK);
}

/* func_8009A468 */
MATCH static void Battle_ConfirmEquipItem(void) {
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
    g_Battle.selection_latch        = 0;
    g_BattleActorTurn->command.type = BATTLE_COMMAND_ITEM;

    g_BattleMessageSlot->header.mode = 2;
    g_Battle.command_count += 1u;
    g_BattleMessages[((g_BattleMessageWriteIndex - 1) & 0xF)].record_type = 1u;
    Battle_ClearMenuPanels();
    Battle_ResetCommandPhase();
}

/* func_8009A518 */
MATCH static void Battle_CancelEquipItem(void) {
    u8 mode;

    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
    Battle_ShowMessage(g_BattleMessageSlot);
    mode                      = 2;
    g_Battle.selection_latch  = 0;
    g_BattleChoicePhase       = mode;
    /* g_UIPanelTasks[16].pos.vx stays an address symbol here: a g_UIPanelTasks[16] view changes the code. */
    g_UIPanelTasks[16].pos.vx = VIEWPORT_PANEL_OFF_LEFT(-200);
    g_Battle.phase.step       = 4;
    g_Battle.phase.sub_step   = mode;
    g_Battle.ui_step          = 1;
    g_Battle.ui_mode          = 0;
}

/* func_8009A590 */
MATCH static void Battle_UpdateEquipCommandMode(void) {
    g_BattleEquipCommandModeHandlers[g_Battle.ui_mode]();
}

/* func_8009A5CC */
MATCH static void Battle_SetItemCommandTarget(void) {
    u16 packed;
    u32 flags;

    packed = g_Game.members[g_BattleMessageSlot->slot].u.turn.command.id;
    flags  = Item_GetFlags(packed >> 8, packed & BYTE_MASK);
    Battle_InitTargetSide(flags & ITEM_SHOW_NAME);
}

/* func_8009A664 */
MATCH static void Battle_ToggleEquipTargetSide(void) {
    u16 entry;

    entry = g_Game.members[g_BattleMessageSlot->slot].u.turn.command.id;
    if (g_PadStates[0].pressed & g_InputMasks[BATTLE_INPUT_CANCEL]) {
        g_Battle.ui_mode = 3;
        return;
    }
    if (g_PadStates[0].pressed & g_InputMasks[BATTLE_INPUT_CONFIRM]) {
        g_Battle.ui_mode = 2;
        return;
    }
    if ((INPUT_REPEATED(g_PadStates[0].pressed, INPUT_DIRECTIONAL) & INPUT_DIRECTIONAL) &&
        (Item_GetFlags(entry >> 8, entry & BYTE_MASK) & ITEM_USABLE_MENU)) {
        g_BattleActorTurn->command.target ^= BATTLE_TARGET_BOTH_SIDES;
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
    }
}

/* Reapplies formation stats, copies base stats to active stats for live party members, and rescales battle stats. */
#define BATTLE_REBUILD_PARTY_STATS_TAIL()                                                                             \
    Battle_ApplyFormationStats();                                                                                     \
    {                                                                                                                 \
        u8* dest_base = (u8*)&g_Game.members[0].chr.stats;                                                            \
        u8* src_base  = dest_base + sizeof(Stats);                                                                    \
                                                                                                                      \
        i = 0;                                                                                                        \
        do {                                                                                                          \
            member_offset = (u8)i * sizeof(PartyMember);                                                              \
            if (ACTOR_IN_USE(g_Game.members[(u8)i])) {                                                                \
                memcpy((u8*)(member_offset + (uptr)dest_base), (u8*)(member_offset + (uptr)src_base), sizeof(Stats)); \
            }                                                                                                         \
            i++;                                                                                                      \
        } while ((u8)i < PARTY_SLOT_COUNT);                                                                           \
    }                                                                                                                 \
    i = 0;                                                                                                            \
    Battle_ResetPartyStats();                                                                                         \
    if (g_BattlePartyCount != 0) {                                                                                    \
        do {                                                                                                          \
            Battle_RescaleStats((u8)i);                                                                               \
            i++;                                                                                                      \
        } while ((u8)i < g_BattlePartyCount);                                                                         \
    }

/* Applies the equipment chosen in the item list: moves the six slots through Item_Remove and Item_Add and rebuilds the stats. */
/* func_8009A744 */
MATCH static void Battle_ApplyEquipment(void) {
    u8* slots[EQUIP_SLOT_COUNT];
    u8* record;
    u8* cell;
    u8  character_index;
    u8  value;
    u32 i;
    u32 slot;
    u32 member_offset;
    u32 party_slot;

    record =
        (u8*)&g_SaveData
            .characters[g_CharSlot[g_SaveData.party.order[PARTY_ORDER_BATTLE][g_UIPanelTasks[18].v.selection.member]]];
    slots[0] = record + 0xE;
    slots[1] = record + 0xF;
    slots[2] = record + 0x10;
    slots[3] = record + 0x11;
    slots[4] = record + 0x12;
    slots[5] = record + 0x13;
    for (i = 0; (u8)i < EQUIP_SLOT_COUNT; i++) {
        slot  = (u8)i;
        value = s_BattleEquipment[slot];
        if (value != 0 && value != *slots[slot]) {
            Item_Remove(g_BattleEquipSlotCategories[slot], value, 1, 0);
            Item_Add(g_BattleEquipSlotCategories[slot], *slots[slot], 1, 0);
            *slots[slot] = s_BattleEquipment[slot];
        }
    }
    Char_RebuildStats((Character*)record);
    {
        u8* count = &g_BattlePartyCount;

        i = 0;
        if (*count != 0) {
            do {
                party_slot      = (u8)i;
                record          = (u8*)&g_Game.members[party_slot].chr;
                character_index = g_Game.members[party_slot].character_index;
                cell            = (u8*)&g_SaveData.characters[character_index];
                Battle_CopyEquipSlots((Character*)record, (Character*)cell);
                memcpy(record + DECOMP_OFFSETOF(Character, base), cell + DECOMP_OFFSETOF(Character, stats), 0x10);
                memcpy(record + DECOMP_OFFSETOF(Character, base) + 0x10,
                       cell + DECOMP_OFFSETOF(Character, stats) + 0x10, 0x10);
                i++;
            } while ((u8)i < *count);
        }
    }
    BATTLE_REBUILD_PARTY_STATS_TAIL();
    (void)HOOK_EVENT(HOOK_EQUIP,
                     g_CharSlot[g_SaveData.party.order[PARTY_ORDER_BATTLE][g_UIPanelTasks[18].v.selection.member]]);
}

/* func_8009AAE8 */
MATCH static void Battle_PreviewEquipment(void) {
    s32 bit_index;
    s32 record;
    u8  save_buffer;
    u32 select_bit;

    save_buffer = g_UIPanelTasks[17].flags;
    select_bit  = g_CharSlot[g_SaveData.party.order[PARTY_ORDER_BATTLE][g_UIPanelTasks[18].v.selection.member]];
    if (((Item_GetEquipability(g_UIPanelTasks[17].v.equip.category, save_buffer) & BYTE_MASK) >>
         ShiftMask(select_bit)) &
        0x1) {
        g_UIPanelTasks[18].flags = 0;
        bit_index                = select_bit & BYTE_MASK;
    } else {
        g_UIPanelTasks[18].flags = 1;
        bit_index                = select_bit & BYTE_MASK;
    }
    record                               = bit_index;
    s_BattleEquipment[0]                 = g_SaveData.characters[record].equip.weapon;
    s_BattleEquipment[1]                 = g_SaveData.characters[record].equip.shield;
    s_BattleEquipment[2]                 = g_SaveData.characters[record].equip.helmet;
    s_BattleEquipment[3]                 = g_SaveData.characters[record].equip.armor;
    s_BattleEquipment[4]                 = g_SaveData.characters[record].equip.accessories[0];
    s_BattleEquipment[5]                 = g_SaveData.characters[record].equip.accessories[1];
    s_BattleEquipment[g_BattleEquipSlot] = save_buffer;
}

/* Ends the battle selection: hands the chosen slot to the sound request, clears it, then copies the battler
 * work records and resets the effect slots. */
/* func_8009AC18 */
MATCH static bool Battle_Unequip(void) {
    u8* slots[EQUIP_SLOT_COUNT];
    u8* record;
    u8* cell;
    u8  character_index;
    u32 i;
    u32 member_offset;
    u32 party_slot;
    record =
        (u8*)&g_SaveData
            .characters[g_CharSlot[g_SaveData.party.order[PARTY_ORDER_BATTLE][g_UIPanelTasks[18].v.selection.member]]];
    slots[0] = record + 0xE;
    slots[1] = record + 0xF;
    slots[2] = record + 0x10;
    slots[3] = record + 0x11;
    slots[4] = record + 0x12;
    slots[5] = record + 0x13;
    if ((*slots[g_BattleEquipSlot] == 0) || (g_BattleEquipSlot == 0)) {
        return 0;
    }
    Item_Add(g_BattleUnequipSlotCategories[g_BattleEquipSlot], *slots[g_BattleEquipSlot], 1, 0);
    *slots[g_BattleEquipSlot] = 0;
    Char_RebuildStats((Character*)record);
    {
        u8* count = &g_BattlePartyCount;

        i = 0;
        if (*count != 0) {
            do {
                party_slot      = (u8)i;
                record          = (u8*)&g_Game.members[party_slot].chr;
                character_index = g_Game.members[party_slot].character_index;
                cell            = (u8*)&g_SaveData.characters[character_index];
                Battle_CopyEquipSlots((Character*)record, (Character*)cell);
                memcpy(record + DECOMP_OFFSETOF(Character, base), cell + DECOMP_OFFSETOF(Character, stats),
                       sizeof(Stats));
                i++;
            } while ((u8)i < *count);
        }
    }
    BATTLE_REBUILD_PARTY_STATS_TAIL();
    return 1;
}

/* func_8009AF7C */
MATCH u8 Battle_ReturnTrue(void) {
    return true;
}

/* func_8009AF84 */
MATCH static void Battle_InitItemPanel(void) {
    MenuChoicePanel* panel;

    panel               = &g_BattleChoicePanel.items;
    panel->active       = 1;
    panel->panel        = 8;
    panel->state        = 2;
    panel->mode         = 1;
    panel->flags        = 0;
    panel->drawn_cursor = GAME_NONE;
    panel->type         = 2;
    panel->pos.vx       = VIEWPORT_PANEL_OFF_LEFT(-0xAA);
    panel->group        = g_BattleItemCategory;
    panel->message_id   = 0;
    panel->pos.vy       = 0x3F;
    panel->group_first  = g_BattleItemPage;
    panel->group_cursor = g_BattleItemCursor;
    panel               = (MenuChoicePanel*)&((MenuPanelTask*)panel)[3];
    panel->active       = 0;
    panel->panel        = 8;
    panel->mode         = 0;
}

/* Opens the equipment panel (panel task 18) and its list panel (panel task 17), keeping the choice panel's position. */
/* func_8009B03C */
MATCH static void Battle_InitEquipChangePanel(void) {
    MenuPanelTask* panel;
    PartyMember*   member;
    u16            saved_x;
    u16            saved_y;

    panel                       = &g_UIPanelTasks[18];
    panel->active               = 1;
    member                      = g_BattleMessageSlot;
    panel->panel                = 8;
    panel->mode                 = 3;
    panel->state                = 2;
    panel->v.selection.cursor   = 0;
    panel->v.selection.selected = GAME_NONE;
    panel->v.selection.member   = member->slot;
    g_BattleEquipPanelItems     = &s_BattleEquipment[0];
    panel->pos.vx               = VIEWPORT_PANEL_OFF_LEFT(-0xAA);
    panel->flags                = 1;
    panel->pos.vy               = 0x3F;
    panel--;
    panel->active                    = 1;
    saved_x                          = g_UIPanelTasks[16].pos.vx;
    panel->state                     = 1;
    saved_y                          = g_UIPanelTasks[16].pos.vy;
    panel->mode                      = 4;
    panel->panel                     = 8;
    panel->v.selection.member        = 0;
    panel->v.selection.cursor        = 0;
    panel->v.selection.selected      = 0;
    panel->v.vars[0]                 = 0;
    panel->flags                     = 0;
    panel->v.vars[1]                 = 0;
    g_BattleChoicePanel.items.active = 0;
    g_BattleChoicePanel.items.pos.vx = VIEWPORT_PANEL_OFF_RIGHT();
    panel->pos.vx                    = saved_x;
    panel->pos.vy                    = saved_y;
    g_InoculationState[0]            = member->slot;
}

/* func_8009B160 */
MATCH static void Battle_InitEquipUsePanel(void) {
    u8           one;
    u8           eight;
    PartyMember* member;
    u8           three;
    u8           entry_index;
    u8           tail_index;

    /* FAKE: without this block, li v0,8 replaces li a0,1 at +0x00. */
    do {
        one    = 1;
        eight  = 8;
        member = g_BattleMessageSlot;
        three  = 3;
    } while (0);

    g_UIPanelTasks[18].panel                = eight;
    g_UIPanelTasks[18].active               = one;
    g_UIPanelTasks[18].mode                 = three;
    g_BattlePanelMode                       = three;
    g_BattleEquipSlot                       = 0;
    g_UIPanelTasks[18].v.selection.selected = GAME_NONE;
    entry_index                             = member->slot;
    g_BattleEquipPanelItems                 = &s_BattleEquipment[0];
    g_UIPanelTasks[18].pos.vx               = VIEWPORT_PANEL_OFF_LEFT(-0xAA);
    g_UIPanelTasks[18].pos.vy               = 0x3F;
    g_UIPanelTasks[18].flags                = one;
    g_BattleChoicePhase                     = 4;
    g_UIPanelTasks[18].v.selection.member   = entry_index;
    tail_index                              = member->slot;
    g_UIPanelTasks[18].flags                = three;
    g_InoculationState[0]                   = tail_index;
}

/* func_8009B20C */
MATCH static void Battle_ClearMenuPanels(void) {
    u8  i;
    u8* base;
    u8* panel;

    i    = 0x10;
    base = (u8*)g_UIPanelTasks;
    do {
        panel            = (u8*)(i * sizeof(MenuPanelTask) + (uptr)base);
        g_UIPanelCurrent = (MenuPanelTask*)panel;
        i += 1;
        UI_PanelClear();
    } while (i < 20);
}

/* D_800B448C */
PORT(const)
Callback g_BattleEquipItemModeHandlers[BATTLE_EQUIP_ITEM_MODE_COUNT] = {
    Battle_SetEquipTarget, Battle_SelectEquipEnemyTarget, Battle_SelectEquipPartyTarget, Battle_ConfirmEquipItem,
    Battle_CancelEquipItem};
/* D_800B44A0 */
PORT(const)
Callback g_BattleEquipCommandModeHandlers[BATTLE_EQUIP_COMMAND_MODE_COUNT] = {
    Battle_SetItemCommandTarget, Battle_ToggleEquipTargetSide, Battle_ConfirmEquipItem, Battle_CancelEquipItem};
/* D_800B44B0 */
u8 g_BattleEquipSlotCategories[BATTLE_EQUIP_SLOT_CATEGORY_COUNT]   = {0x01, 0x02, 0x02, 0x02, 0x03, 0x03, 0x00, 0x00};
/* D_800B44B8 */
u8 g_BattleUnequipSlotCategories[BATTLE_EQUIP_SLOT_CATEGORY_COUNT] = {0x01, 0x02, 0x02, 0x02, 0x03, 0x03, 0x00, 0x00};

/* The escape command: the chance, the scroll out and back, success and failure. */

static u8 Battle_CalcEscapeChance(s32 diff);

/* func_8009B274 */
MATCH void Battle_RunEscapeCommand(void) {
    g_BattleEscapeCommandStepHandlers[g_Battle.ui_step]();
}

/* Non-volatile alias for the battler count at 0x801462F0, read as the player
 * loop bound. FAKE: the volatile read keeps the bound load behind the slot
 * increment, retail loads it first; pure C reached 85.71% with the volatile
 * symbol and 98.06% with the alias.
 */

/* func_8009B2B0 */
MATCH static void Battle_TryEscape(void) {
    u8* counter_byte;
    s32 slot;
    u32 player_sum;
    u32 enemy_sum;
    s32 roll;
    u8  counter;
    u32 divisor;

    HOOK_FUNC_VOID(HOOK_FUNC_BATTLE_TRY_ESCAPE);
    counter_byte  = &g_Battle.outcome.attempts;
    player_sum    = 0;
    enemy_sum     = 0;
    counter       = *counter_byte + 1;
    *counter_byte = counter;
    if (BATTLE_IS_SCRIPTED()) {
        g_Battle.ui_step = g_Battle.ui_step + 1;
    } else if (counter >= 3) {
        g_Battle.ui_step = 2;
    } else {
        for (slot = 3; slot < COMBATANT_COUNT; slot++) {
            if (Battle_SlotIsBlocked((u8)slot) == 0) {
                enemy_sum +=
                    g_BattleEnemyBattlers[Port_EnemyBattlerIndex(slot, BATTLE_PARTY_CHARACTERS_COUNT)].stats.agility;
            }
        }
        divisor = g_Battle.living_enemy_count;
        PORT_WHEN(divisor != 0)
        enemy_sum /= divisor;

        for (slot = 0; slot < g_Battle.party_count; slot++) {
            if (Battle_SlotIsBlocked((u8)slot) == 0) {
                player_sum += g_Game.members[slot].chr.stats.agility;
            }
        }
        PORT_WHEN(g_Battle.living_party_count != 0)
        player_sum /= g_Battle.living_party_count;

        roll = Battle_CalcEscapeChance(player_sum - enemy_sum) & BYTE_MASK;
        if (HOOK_VALUE(HOOK_ESCAPE_CHANCE, roll, g_Battle.outcome.attempts) >= RANDOM_MASK(0x3F)) {
            /* FAKE: keeps roll live across the compare so the slt result takes v0 as in retail; pure C best 98.06%,
             * no source spelling of the compare moves the result register. */
            FAKE_USE(roll);
            g_Battle.ui_step = 2;
        } else if (g_Battle.outcome.surprise == 1) {
            g_Battle.ui_step = 2;
        } else {
            g_Battle.ui_step = 1;
        }
    }
}

/* func_8009B44C */
MATCH static void Battle_RunEscapeFailMode(void) {
    g_BattleEscapeFailModeHandlers[g_Battle.ui_mode]();
}

/* Seeds the battle work rows for the next phase: resets the scratch markers, folds the speed table into the
 * phase words, records the damage-delta shift, streams the three enemy slots and clears every active row's action
 * bytes. */
/* Sign-extending the height moves the branch target at +0xBC by four bytes. */
/* func_8009B488 */
MATCH static void Battle_StartEscapeScroll(void) {
    s32          speed_offset;
    u8           value;
    s32          count;
    u8           index;
    u8           state;
    volatile u8* phase;

    index                        = 2;
    g_BattleEventSlots[0].active = 0;
    Battle_QueueEvent(1, 0, 0, 60, s_BattleActionNames[10]);
    g_BattleMessageState = 1;
    g_AreaCameraSpeed    = 0x20;
    LOHU(COORD_INT(g_AreaScrollTargetCoordX)) += g_BattleScrollDeltas[g_Battle.scroll_dir].x;
    value = g_BattleScrollDeltas[g_Battle.scroll_dir].y;
    LOHU(COORD_INT(g_AreaScrollTargetCoordY)) += (s8)value;
    if (g_Battle.ui_step == 2) {
        g_AreaCameraHeightDelta = (TO_COORD((FAKE_CALL_WORD2(Area_HeightSample)(g_AreaScrollTargetCoordX.fixed,
                                                                                g_AreaScrollTargetCoordY.fixed) -
                                             g_AreaCameraHeight)) >>
                                   21);
    } else {
        g_AreaCameraHeightDelta = 0;
    }
    EMI_ArchiveLoad(EMI_SLOT_BATL_SE);
    index = 5;
    if (g_Game.members[0].u.turn.command.type == BATTLE_COMMAND_ITEM) {
        Battle_RestoreItem(g_Game.members[0].u.turn.choice, g_Game.members[0].u.turn.command.id);
    }
    if (g_Game.members[1].u.turn.command.type == BATTLE_COMMAND_ITEM) {
        Battle_RestoreItem(g_Game.members[1].u.turn.choice, g_Game.members[1].u.turn.command.id);
    }
    if (g_Game.members[2].u.turn.command.type == BATTLE_COMMAND_ITEM) {
        Battle_RestoreItem(g_Game.members[2].u.turn.choice, g_Game.members[2].u.turn.command.id);
    }
    count = 0;
    if (g_Battle.party_count != 0) {
        do {
            index = count & BYTE_MASK;
            if (!(Battle_SlotIsBlocked(index) & BYTE_MASK)) {
                g_Game.members[index].u.turn.command.type = BATTLE_COMMAND_EXAMINE;
                g_Game.members[index].header.mode         = 2;
                state                                     = g_Game.members[index].facing;
                g_Game.members[index].header.step         = 0;
                g_Game.members[index].sub.sub_step        = 0;
                g_Game.members[index].pick.vars           = 0;
                g_Game.members[index].facing              = state ^ 0x2;
            }
            count++;
        } while ((u32)(count & BYTE_MASK) < g_Battle.party_count);
    }
    phase = &g_Battle.ui_mode;
    *phase += 1;
}

/* func_8009B700 */
MATCH static void Battle_ScrollEscapeOut(void) {
    volatile u16* scroll_a;
    volatile u16* scroll_b;
    u8            ui_mode;
    s8            delta;
    u32           index;

    if (g_AreaCameraMoving == 0) {
        index             = g_Battle.scroll_dir;
        g_AreaCameraSpeed = 0x80;
        scroll_a          = &COORD_INT(g_AreaScrollTargetCoordX);
        *scroll_a -= g_BattleScrollDeltas[index].x;
        ui_mode          = g_Battle.ui_mode;
        delta            = g_BattleScrollDeltas[index].y;
        g_Battle.ui_mode = ui_mode + 2;
        scroll_b         = &COORD_INT(g_AreaScrollTargetCoordY);
        *scroll_b -= delta;
    }
}

/* func_8009B794 */
MATCH static void Battle_ScrollEscapeBack(void) {
    volatile u16* scroll_a;
    volatile u16* scroll_b;
    u8            counter;
    s8            delta;
    u32           index;

    if (g_AreaCameraMoving == 0) {
        index             = g_Battle.scroll_dir;
        g_AreaCameraSpeed = 0x40;
        scroll_a          = &COORD_INT(g_AreaScrollTargetCoordX);
        *scroll_a += g_BattleScrollDeltas[index].x;
        counter          = g_Battle.ui_mode;
        delta            = g_BattleScrollDeltas[index].y;
        g_Battle.ui_mode = counter + 1;
        scroll_b         = &COORD_INT(g_AreaScrollTargetCoordY);
        *scroll_b += delta;
    }
}

/* arms every idle battler slot and starts the battle phase when the
 * battle scene has not been entered yet.
 */
/* FAKE: retail reads g_Battle.flags as volatile. */
/* func_8009B828 */
MATCH static void Battle_FailEscape(void) {
    u8 i;
    u8 flags;

    if (g_AreaCameraMoving == 0) {
        (void)HOOK_EVENT(HOOK_ESCAPE_RESULT, 0);
        Battle_BuildTurnOrder();
        i = 0;
        while (i < g_Battle.party_count) {
            if (!Battle_SlotIsBlocked(i)) {
                flags                         = g_Game.members[i].facing;
                g_Game.members[i].header.mode = 2;
                g_Game.members[i].facing      = flags ^ 0x2;
                Battle_RestoreQueuedItem(i);
                Battle_CancelTurn(i);
            }
            i++;
        }
        Battle_OpenPanel();
        Battle_QueueEvent(2, 0, 0, 45, UI_MessageGetText(BATTLE_TEXT_CANT_ESCAPE));
        g_BattleMode    = BATTLE_MODE_TURNS;
        g_BattleStep    = 0;
        g_BattleSubStep = 0;
        g_BattleUIStep  = 0;
        g_BattleUIState = 0;
        g_Battle.flags |= 8;
    }
}

/* func_8009B964 */
MATCH static void Battle_RunEscapeSuccessMode(void) {
    g_BattleEscapeScrollModeHandlers[g_Battle.ui_mode]();
}

/* func_8009B9A0 */
MATCH static void Battle_SucceedEscape(void) {
    s32          count;
    u8           index;
    volatile u8* cell;

    if (g_AreaCameraMoving == 0) {
        (void)HOOK_EVENT(HOOK_ESCAPE_RESULT, 1);
        count = 0;
        Area_ScrollAdvance(Area_HeightSample(g_AreaScrollTargetCoordX.fixed, g_AreaScrollTargetCoordY.fixed));
        do {
            index = (count & BYTE_MASK);
            GFX_PaletteFreeFadeTarget(&g_BattleEnemyBattlers[index]);
            count++;
        } while ((count & BYTE_MASK) < 8U);
        Battle_ClearEnemyBattlers();
        Battle_OpenPanel();
        Battle_QueueEvent(2u, 0u, 0u, 45u, UI_MessageGetText(BATTLE_TEXT_ESCAPED));
        cell = &g_Battle.ui_mode;
        cell[0] += 1;
    }
}

/* func_8009BA7C */
MATCH static void Battle_EndEscape(void) {
    if (g_Battle.outcome.event_flags == 0) {
        g_Battle.phase.mode     = BATTLE_MODE_RESULT;
        g_AreaCameraSpeed       = 0;
        g_Battle.phase.step     = 3;
        g_Battle.phase.sub_step = 0;
        g_Battle.ui_step        = 0;
        g_Battle.ui_mode        = 0;
    }
}

/* maps an agility difference to an escape threshold: table value for
 * the 16-wide bucket of diff + 0x20, +8 when the flag byte is 2, +8 when a live
 * slot has bit 0x2000 set, capped at 0x40.
 */
/* func_8009BACC */
MATCH static u8 Battle_CalcEscapeChance(s32 diff) {
    u8 result;
    u8 slot;

    result = 0;
    diff += 0x20;
    diff = diff / 16;
    if (diff < 0) {
        result = 0x1C;
    }
    if (diff >= 6) {
        result = 0x38;
    }
    if (result == 0) {
        result = g_BattleEscapeThresholds[diff];
    }
    if (g_Battle.outcome.attempts == 2) {
        result += 8;
    }
    for (slot = 0; slot < g_Battle.party_count; slot++) {
        if (!Battle_SlotIsBlocked(slot) && HAS_STATUS(g_Game.members[slot], 0x2000)) {
            result += 8;
            break;
        }
    }
    result = MIN(result, 0x40);
    return result;
}

/* D_800B44C0 */
BattleScrollDelta g_BattleScrollDeltas[BATTLE_SCROLL_DIR_COUNT] = {
    {-4, 0 },
    {0,  -4},
    {4,  0 },
    {0,  4 }
};
/* D_800B44C8 */
PORT(const)
Callback g_BattleEscapeCommandStepHandlers[BATTLE_ESCAPE_COMMAND_STEP_COUNT] = {
    Battle_TryEscape, Battle_RunEscapeFailMode, Battle_RunEscapeSuccessMode};
/* D_800B44D4 */
PORT(const)
Callback g_BattleEscapeFailModeHandlers[BATTLE_ESCAPE_FAIL_MODE_COUNT] = {
    Battle_StartEscapeScroll, Battle_ScrollEscapeOut, Battle_ScrollEscapeBack, Battle_FailEscape};
/* D_800B44E4 */
PORT(const)
Callback g_BattleEscapeScrollModeHandlers[BATTLE_ESCAPE_SCROLL_MODE_COUNT] = {Battle_StartEscapeScroll,
                                                                              Battle_SucceedEscape, Battle_EndEscape};
/* D_800B44F0 */
u8       g_BattleEscapeThresholds[BATTLE_ESCAPE_THRESHOLD_COUNT]           = {
    0x20, 0x24, 0x28, 0x2C, 0x30, 0x34, 0x00, 0x00,
};
/* D_800B44F8 */
u8 g_BattleAbilityEffectIds[BATTLE_ACTION_SELECTION_COUNT] = {
    0x00, 0x01, 0x26, 0x67, 0x02, 0x27, 0x28, 0x1F, 0x1E, 0x12, 0x00, 0x1F, 0x1F, 0x20, 0x29, 0x23, 0x21, 0x22,
    0x1F, 0x2A, 0x6A, 0x3E, 0x3F, 0x00, 0x00, 0x81, 0x6B, 0x1B, 0x16, 0x27, 0x00, 0x00, 0x07, 0x07, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x6C, 0x00, 0x79, 0x6E, 0x62, 0x43, 0x03, 0x40, 0x40, 0x1A, 0x44, 0x45, 0x46, 0x5A, 0x04,
    0x47, 0x04, 0x64, 0x69, 0x6F, 0x70, 0x00, 0x5E, 0x00, 0x5B, 0x4B, 0x1F, 0x59, 0x24, 0x00, 0x4A, 0x07, 0x07,
    0x07, 0x07, 0x07, 0x05, 0x1C, 0x1D, 0x17, 0x16, 0x00, 0x46, 0x00, 0x00, 0x00, 0x00, 0x2F, 0x2B, 0x00, 0x00,
    0x00, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x73, 0x5B, 0x1A,
    0x1B, 0x72, 0x68, 0x00, 0x00, 0x04, 0x04, 0x10, 0x04, 0x48, 0x04, 0x49, 0x06, 0x7C, 0x40, 0x40, 0x40, 0x40,
    0x5B, 0x40, 0x49, 0x04, 0x7A, 0x41, 0x42, 0x27, 0x27, 0x27, 0x27, 0x04, 0x04, 0x80, 0x00, 0x49, 0x16, 0x04,
    0x04, 0x00, 0x00, 0x00, 0x00, 0x5D, 0x04, 0x00, 0x4C, 0x71, 0x3F, 0x27, 0x27, 0x7F, 0x57, 0x78, 0x5C, 0x63,
    0x66, 0x6D, 0x00, 0x58, 0x75, 0x77, 0x65, 0x1C, 0x26, 0x22, 0x68, 0x60, 0x07, 0x07, 0x07, 0x07, 0x07, 0x05,
    0x1C, 0x1D, 0x17, 0x16, 0x00, 0x00, 0x00, 0x00, 0x2F, 0x2B, 0x00, 0x00, 0x00, 0x04, 0x04, 0x04, 0x04, 0x04,
    0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x73, 0x5B, 0x1A, 0x1B, 0x72, 0x68, 0x00, 0x00, 0x10,
    0x00, 0x00, 0x42, 0x42, 0x40, 0x42, 0x04, 0x40, 0x42, 0x1B, 0x7C, 0x7C, 0x00, 0x00, 0x00, 0x00,
};
