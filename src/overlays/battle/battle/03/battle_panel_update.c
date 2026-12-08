/* The battle panels: party, enemy, member, event and message panels. */
#include "battle_03.h"

static void Battle_DispatchPanelTaskStep(void* panel_arg0, void* panel_arg1, void* panel_arg2, void* panel_arg3,
                                         void* panel_arg4, void* panel_arg5, void* panel_arg6, u8* selector);

static u8   Battle_CountMessageChars(u8* message);
static void Battle_DispatchPanelTaskStep(void* panel_arg0, void* panel_arg1, void* panel_arg2, void* panel_arg3,
                                         void* panel_arg4, void* panel_arg5, void* panel_arg6, u8* selector);
static void Battle_LightPanel(void);
static void Battle_DimPanel(void);
static void Battle_DrawMessagePanel(void);
static u8   Battle_AdvanceMessage(void);

/* func_801E9074 */
MATCH void Battle_UpdatePanel(void) {
    ModeHandlers8 handlers;

    handlers = g_BattlePanelModeHandlers;
    handlers.modes[g_UIPanelCurrent->mode]();
}

/* func_801E90FC */
MATCH void Battle_UpdatePartyPanel(void) {
    StepHandlers3 handlers;

    handlers = g_BattlePartyPanelStepHandlers;
    handlers.steps[BATTLE_PANEL_TASK->state]();
}

/* func_801E915C */
MATCH void Battle_SlideInPartyPanel(void) {
    MenuPanelTask* panel;
    s16            y;

    panel = g_UIPanelCurrent;
    y     = panel->pos.vy;
    if (y < 0xC9) {
        panel->pos.vy = 200;
        panel->state += 1;
    } else {
        panel->pos.vy = (y - 4);
    }
    Battle_DrawPartyPanel(g_UIPanelCurrent->pos.vx, g_UIPanelCurrent->pos.vy);
}

/* func_801E91CC */
MATCH void Battle_HoldPartyPanel(void) {
    MenuPanelTask* panel = g_UIPanelCurrent;

    Battle_DrawPartyPanel(panel->pos.vx, panel->pos.vy);
}

/* func_801E91FC */
MATCH void Battle_UpdateMenuRowsPanel(void) {
    StepHandlers3 handlers;

    handlers = g_BattleMenuRowsPanelStepHandlers;
    handlers.steps[BATTLE_PANEL_TASK->state]();
}

/* func_801E925C */
MATCH static void Battle_PanelAdvanceState(void) {
    g_UIPanelCurrent->state += 1;
}

/* Per-panel (x, y) offsets of the five panels. */

/* draws the five panels at the panel position plus the per-panel offsets, then ages the panel widths or
 * advances the panel state when the first panel width has run out.
 */
/* func_801E927C */
MATCH void Battle_DrawMenuPanels(void) {
    u8 i;
    u8 size;
    u8 xoff;
    u8 yoff;

    for (i = 0; i < 5; i++) {
        size = g_Battle.panel_widths[i];
        xoff = s_BattlePanelOffsets[i][0];
        yoff = s_BattlePanelOffsets[i][1];
        UI_IconDrawCell(i, (u16)((size >> 1) + (g_UIPanelCurrent->pos.vx + xoff)),
                        (u16)((size >> 1) + (g_UIPanelCurrent->pos.vy + yoff)), (u8)(0x10 - size), (u8)(0x10 - size),
                        GFX_COLOR_NEUTRAL);
    }
    i = 0;
    if (g_Battle.panel_widths[0] == 0) {
        g_UIPanelCurrent->state++;
    } else {
        do {
            g_Battle.panel_widths[i]--;
            i++;
        } while (i < 7);
    }
}

/* func_801E9390 */
MATCH void Battle_AnimatePanels(void) {
    u8*            mode;
    s32            i;
    s32            index;
    u8             grow;
    u8             decay;
    MenuPanelTask* task;

    i    = 0;
    /* Retail materialises &g_Battle.panel_slot once before the loop and reloads the
     * byte on every iteration; a plain scalar read repeats lui plus the load. */
    mode = &g_Battle.panel_slot;
    do {
        index = i & BYTE_MASK;
        if (*mode == index) {
            grow = g_Battle.panel_widths[index];
            if (grow < 8u) {
                g_Battle.panel_widths[index] = grow + 2;
            }
        } else {
            decay = g_Battle.panel_widths[index];
            if (decay != 0) {
                g_Battle.panel_widths[index] = decay - 2;
            }
        }
        i += 1;
    } while ((i & BYTE_MASK) < 7u);
    task = g_UIPanelCurrent;
    Battle_DrawPanels(task->pos.vx, task->pos.vy);
}

MATCH void func_801E943C(void) {
    StepHandlers3 handlers;

    handlers = D_801D0FB8;
    handlers.steps[BATTLE_PANEL_TASK->state]();
}

MATCH void func_801E949C(void) {
    if (D_80144955 == 0) {
        func_801D8450(g_Battle.panel_slot);
    }
}

MATCH void func_801E94D0(void) {
    StepHandlers3 handlers;

    handlers = D_801D0FC4;
    handlers.steps[BATTLE_PANEL_TASK->state]();
}

/* func_801E9530 */
MATCH void Battle_DoNothing_801E9530(void) {
}

/* func_801E9538 */
MATCH void Battle_DrawEventPanelMessage(void) {
    u8 index;
    u8 count;

    index = BATTLE_PANEL_TASK->selection.slot;
    count = Battle_CountMessageChars(g_BattleEventSlots[index].payload);
    Battle_DrawEventPanelFrame(g_UIPanelCurrent->pos.vx - 0x10, g_UIPanelCurrent->pos.vy);
    index = BATTLE_PANEL_TASK->selection.slot;
    UI_TextDraw((g_UIPanelCurrent->pos.vx - count * 4 + 38), (g_UIPanelCurrent->pos.vy + 3),
                g_BattleEventSlots[index].text_style, 18u, g_BattleEventSlots[index].payload);
}

/* Four state handlers; the binary keeps the table at this address and no
 * header declares it. */

/* BATTLE_ENEMY_STRIDE-byte enemy work records; the records are anchors that the code addresses by
 * byte offset. The record's action points and cap are read through the
 * EnemyBattler record. */

/* advances the battle menu panel: dispatches the state handler,
 * copies the selected enemy's figures and the panel fields into the panel
 * record, closes the panel when the slot becomes blocked, and toggles the
 * enemy record's 0x2000 flag from the record's shutter counters.
 */
/* func_801E960C */
MATCH void Battle_UpdateEnemyPanel(void) {
    BattlePanelTask* task;
    BattlePanelTask* panel;
    u8*              cell;
    u32              slot;
    u32              offset;
    u16              flags;
    Callback         handlers[4];

    memcpy(handlers, g_BattleEnemyPanelStepHandlers, sizeof(handlers));

    handlers[BATTLE_PANEL_TASK->state]();

    task = BATTLE_PANEL_TASK;
    cell = D_801EB35C + task->selection.slot * BATTLE_ENEMY_STRIDE;
    Battle_DispatchPanelTaskStep(&task->hp_bar, (cell + 0x2C), &task->max_hp, &task->hp, (cell + 0x20), &task->cursor,
                                 &task->pad_16[2], &task->w);

    if (Battle_SlotIsBlocked(BATTLE_PANEL_TASK->selection.slot) != 0) {
        panel = BATTLE_PANEL_TASK;
        if (panel->cursor == 0) {
            panel->state = 3;
        }
    }

    slot   = BATTLE_PANEL_TASK->selection.slot - 3;
    offset = slot * BATTLE_ENEMY_STRIDE;
    if (g_BattleEnemyBattlers[slot].hp < (g_BattleEnemyBattlers[slot].stats.max_hp >> 2)) {
        /* Retail reads the status through its own address, not the EnemyBattler row. */
        flags = *(u16*)(D_801EB6B2 + offset) | 0x2000;
    } else {
        flags = *(u16*)(D_801EB6B2 + offset) & 0xDFFF;
    }
    *(u16*)(D_801EB6B2 + offset) = flags;
}

/* func_801E97A8 */
MATCH void Battle_StartEnemyPanel(void) {
    BattlePanelTask* task;

    BATTLE_PANEL_TASK->hp_bar = (ENEMY_COMBATANT(BATTLE_PANEL_TASK->selection.slot).hp * 0x37 /
                                 ENEMY_COMBATANT(BATTLE_PANEL_TASK->selection.slot).stats.max_hp);
    if (ENEMY_COMBATANT(BATTLE_PANEL_TASK->selection.slot).hp != 0 && BATTLE_PANEL_TASK->hp_bar == 0) {
        BATTLE_PANEL_TASK->hp_bar = 1;
    }
    task         = BATTLE_PANEL_TASK;
    task->hp     = ENEMY_COMBATANT(task->selection.slot).hp;
    task->max_hp = ENEMY_COMBATANT(task->selection.slot).stats.max_hp;
    task->cursor = 0;
    BATTLE_PANEL_TASK->state += 1;
}

/* func_801E9910 */
MATCH void Battle_ShowEnemyPanel(void) {
    MenuPanelTask* panel;

    panel = g_UIPanelCurrent;
    Battle_DrawEnemyNamePanel(panel->pos.vx, panel->pos.vy, panel->v.gauge.slot);
    if (g_Battle.selection_latch != 0u) {
        if (g_BattleActorTurn->command.target == BATTLE_PANEL_TASK->selection.slot) {
            Battle_LightPanel();
        }
        if ((g_BattleActorTurn->command.target & BATTLE_TARGET_ENEMY_SIDE) != 0u) {
            Battle_LightPanel();
        }
    }
}

/* positions the panel task from the selected enemy record's base and
 * value offsets, draws it, then drops the panel when the active selection slot
 * disagrees with the panel's slot.
 */
/* func_801E99AC */
MATCH void Battle_PlaceEnemyPanel(void) {
    BattlePanelTask* panel;
    u8               enemy_slot;
    s32              base;
    u8               type;
    s32              adj;
    u16              y;
    u8               slot;

    panel          = BATTLE_PANEL_TASK;
    enemy_slot     = panel->selection.slot - 3;
    base           = g_BattleEnemyBattlers[enemy_slot].screen_x + g_BattleEnemyBattlers[enemy_slot].panel_offset_x;
    type           = g_BattleEnemyBattlers[enemy_slot].facing;
    adj            = ((type == 0) || (type == 3)) ? D_801EAEA4[0] : D_801EAEA4[2];
    panel->x.value = base + adj;
    /* FAKE: retail keeps the second slot read after the x store. */
    FAKE_BARRIER();
    y = g_BattleEnemyBattlers[enemy_slot].screen_y + g_BattleEnemyBattlers[enemy_slot].panel_offset_y + 0xC;
    BATTLE_PANEL_TASK->y.value = y;
    Battle_DrawEnemyPanel((s16)BATTLE_PANEL_TASK->x.value, (s16)y, BATTLE_PANEL_TASK->selection.slot);
    if (g_Battle.selection_latch != 0) {
        slot = g_BattleActorTurn->command.target;
        if ((slot & 0xC0) == 0) {
            if (slot == BATTLE_PANEL_TASK->selection.slot) {
                return;
            }
        } else if ((slot & 0x40) != 0) {
            return;
        }
    }
    Battle_DimPanel();
}

/* dispatches one of three panel-task handlers by battle state byte +0x03, draws the selected battler record's
 * two bars and sets or clears its 0x2000 bit from the gauge fraction.
 */
/* func_801E9B18 */
MATCH void Battle_UpdateMemberPanel(void) {
    StepHandlers3 handlers;
    u16           flags;
    u32           offset;
    u32           slot;
    u8*           cell;

    handlers = g_BattleMemberPanelStepHandlers;
    handlers.steps[BATTLE_PANEL_TASK->state]();
    cell = g_Game.members[0].chr.name + BATTLE_PANEL_TASK->selection.slot * BATTLE_PARTY_STRIDE;
    Battle_DispatchPanelTaskStep((((u8*)g_UIPanelCurrent) + 0xB), (cell + 0x1C), (((u8*)g_UIPanelCurrent) + 0x1C),
                                 (((u8*)g_UIPanelCurrent) + 0x14), (cell + 0x14), (((u8*)g_UIPanelCurrent) + 0xD),
                                 (((u8*)g_UIPanelCurrent) + 0x18), ((u8*)g_UIPanelCurrent) + 0x8);
    cell = g_Game.members[0].chr.name + BATTLE_PANEL_TASK->selection.slot * BATTLE_PARTY_STRIDE;
    Battle_DispatchPanelTaskStep((((u8*)g_UIPanelCurrent) + 0xC), (cell + 0x1E), (((u8*)g_UIPanelCurrent) + 0x1E),
                                 (((u8*)g_UIPanelCurrent) + 0x16), (cell + 0x16), (((u8*)g_UIPanelCurrent) + 0xE),
                                 (((u8*)g_UIPanelCurrent) + 0x1A), ((u8*)g_UIPanelCurrent) + 0x9);
    /* The chr.status view changes the schedule and size, so the flags keep the D_80145F10 address view. */
    slot   = BATTLE_PANEL_TASK->selection.slot;
    offset = slot * BATTLE_PARTY_STRIDE;
    if (g_Game.members[slot].chr.hp < (g_Game.members[slot].chr.stats.max_hp >> 2)) {
        flags = *(u16*)(D_80145F10 + offset) | 0x2000;
    } else {
        flags = *(u16*)(D_80145F10 + offset) & 0xDFFF;
    }
    *(u16*)(D_80145F10 + offset) = flags;
}

/* loads the active menu panel's gauge fraction and caps for both
 * bars from its entry, clamping each to one, and advances the panel.
 */
/* func_801E9CA8 */
MATCH void Battle_SetPanelGauges(void) {
    MenuPanelTask* p1;
    MenuPanelTask* p2;
    MenuPanelTask* p3;
    MenuPanelTask* p4;
    u32            slot;

    p1 = g_UIPanelCurrent;
    p1->v.gauge.hp_bar =
        (g_Game.members[p1->v.gauge.slot].chr.hp * 0x37) / g_Game.members[p1->v.gauge.slot].chr.stats.max_hp;
    p2   = g_UIPanelCurrent;
    slot = p2->v.gauge.slot;
    if (g_Game.members[slot].chr.hp != 0) {
        if (p2->v.gauge.hp_bar == 0) {
            p2->v.gauge.hp_bar = 1;
            p2                 = g_UIPanelCurrent;
            slot               = p2->v.gauge.slot;
        }
    }
    p2->u.battle.hp     = g_Game.members[slot].chr.hp;
    p2->u.battle.max_hp = g_Game.members[p2->v.gauge.slot].chr.stats.max_hp;
    p2->flags           = 0;
    p3                  = g_UIPanelCurrent;
    slot                = p3->v.gauge.slot;
    if (g_Game.members[slot].chr.stats.max_ap != 0) {
        p3->v.gauge.ap_bar = (g_Game.members[slot].chr.ap * 0x37) / g_Game.members[slot].chr.stats.max_ap;
        p4                 = g_UIPanelCurrent;
        slot               = p4->v.gauge.slot;
        if (g_Game.members[slot].chr.ap != 0) {
            if (p4->v.gauge.ap_bar == 0) {
                p4->v.gauge.ap_bar = 1;
            }
        }
    } else {
        p3->v.gauge.ap_bar = 0;
    }
    p4                  = g_UIPanelCurrent;
    slot                = p4->v.gauge.slot;
    p4->u.battle.ap     = g_Game.members[slot].chr.ap;
    p4->u.battle.max_ap = g_Game.members[p4->v.gauge.slot].chr.stats.max_ap;
    p4->ap_extra_bar    = 0;
    g_UIPanelCurrent->state += 1;
}

/* func_801E9F18 */
MATCH void Battle_ShowMemberPanel(void) {
    if ((g_Battle.selection_latch != 0) &&
        (((Battle_SlotIsBlocked(g_UIPanelCurrent->v.gauge.slot) & BYTE_MASK) == 0) ||
         (Battle_ReturnTrue_80097EB8() & BYTE_MASK) || (Battle_ReturnTrue() & BYTE_MASK))) {
        if (g_BattleActorTurn->command.target == g_UIPanelCurrent->v.gauge.slot) {
            Battle_LightPanel();
        }
        if ((g_BattleActorTurn->command.target & BATTLE_TARGET_PARTY_SIDE) != 0) {
            Battle_LightPanel();
        }
    }
}

/* positions the active menu panel from its entry's script offsets and
 * the cursor state, then either reports the hit to the script handler or walks
 * the panel one state down.
 */
/* func_801E9FDC */
MATCH void Battle_MovePanel(void) {
    MenuPanelTask* panel;
    u8             index;
    u8             b0;
    u8             b1;
    u8             flags;

    panel         = g_UIPanelCurrent;
    index         = panel->v.gauge.slot;
    b0            = g_Game.members[index].facing;
    b1            = g_Game.members[index].chr.character_id;
    panel->pos.vx = g_Game.members[index].screen_x.signed_value + LOB(g_BattlePanelOffsets[b1 * 8 + b0 * 2]) +
                    (b0 == 0 || b0 == 3 ? D_801EAEA4[0] : D_801EAEA4[2]);

    LOH(g_UIPanelCurrent->pos.vy) =
        g_Game.members[g_UIPanelCurrent->v.gauge.slot].screen_y.value + g_BattlePanelOffsets[b1 * 8 + b0 * 2 + 1] + 12;

    if (g_Battle.selection_latch != 0) {
        flags = g_BattleActorTurn->command.target;
        if ((flags & 0xC0) == 0) {
            if (flags != g_UIPanelCurrent->v.gauge.slot) {
                g_UIPanelCurrent->layer = 0;
                g_UIPanelCurrent->state -= 1;
                return;
            }
        } else if ((flags & 0x80) == 0) {
            g_UIPanelCurrent->layer = 0;
            g_UIPanelCurrent->state -= 1;
            return;
        }
    } else {
        g_UIPanelCurrent->layer = 0;
        g_UIPanelCurrent->state -= 1;
        return;
    }
    func_801D8DF8(g_UIPanelCurrent->pos.vx, g_UIPanelCurrent->pos.vy, g_UIPanelCurrent->v.gauge.slot);
}

/* func_801EA174 */
MATCH static void Battle_LightPanel(void) {
    u8* volatile* root = FAKE_PSX_EXPR(BATTLE_PANEL_ROOT_BASE, (u8* volatile*)NULL);
    u8*           task;

    FAKE_PSX_EXPR(root[-0x1E6E][0xF], g_UIPanelCurrent->layer) = 1u;
    task                                                       = FAKE_PSX_EXPR(root[-0x1E6E], (u8*)g_UIPanelCurrent);
    task[3]                                                    = (task[3] + 1u);
}

/* func_801EA1A4 */
MATCH static void Battle_DimPanel(void) {
    u8* volatile* root;
    u8*           task;
    u8*           task2;
    u16           value_10;
    u16           value_12;

    root                = FAKE_PSX_EXPR(BATTLE_PANEL_ROOT_BASE, (u8* volatile*)NULL);
    task                = FAKE_PSX_EXPR(root[-0x1E6E], (u8*)g_UIPanelCurrent);
    value_10            = *(u16*)((task + 0x10));
    value_12            = *(u16*)((task + 0x12));
    task[0xF]           = 0u;
    task2               = FAKE_PSX_EXPR(root[-0x1E6E], (u8*)g_UIPanelCurrent);
    *(u16*)((task + 4)) = value_10;
    *(u16*)((task + 6)) = value_12;
    task2[3]            = (task2[3] - 1u);
}

/* func_801EA1E0 */
MATCH static void Battle_DispatchPanelTaskStep(void* panel_arg0, void* panel_arg1, void* panel_arg2, void* panel_arg3,
                                               void* panel_arg4, void* panel_arg5, void* panel_arg6, u8* selector) {
    BattlePanelTaskStepHandlers local;

    local = g_BattlePanelTaskForwarders;
    local.steps[*selector](panel_arg0, panel_arg1, panel_arg2, panel_arg3, panel_arg4, panel_arg5, panel_arg6,
                           selector);
}

/* The bar's scale byte runs over this many steps of the 0x10-pixel bar. */
#define BATTLE_BAR_SCALE_MAX  55
/* The scale byte that marks a full bar. */
#define BATTLE_BAR_SCALE_FULL 0x38
/* Each step of the bar animation covers this many scale steps. */
#define BATTLE_BAR_STEP_SHIFT 4
/* The step count is rounded up to this many scale steps. */
#define BATTLE_BAR_STEP_ROUND 0xF

/* func_801EA254 */
MATCH void Battle_StepGaugeScale(u8* scale, s16* max_value, s16* last_max, s16* value, s16* target, u8* delta,
                                 s16* steps, s8* direction) {
    if (*last_max != *max_value) {
        if (*target >= *max_value) {
            *target = *max_value;
        }
        if (*value == *target) {
            *scale = (*value * BATTLE_BAR_SCALE_MAX / *max_value);
            if (*target != 0 && *scale == 0) {
                *scale = 1;
            }
        } else {
            *scale = (*value * BATTLE_BAR_SCALE_MAX / *max_value);
            if (*scale >= BATTLE_BAR_SCALE_FULL) {
                *scale = BATTLE_BAR_SCALE_MAX;
                *value = *target;
            }
        }
        *last_max = *max_value;
    }
    if (*value > *target) {
        if (*target == 0) {
            *delta = *scale;
            *scale = 0;
        } else {
            g_ScratchPad.cells.bytes[0] = *scale;
            *scale                      = (*target * BATTLE_BAR_SCALE_MAX / *max_value);
            if (*target != 0 && *scale == 0) {
                *scale = 1;
            }
            *delta = g_ScratchPad.cells.bytes[0] - *scale;
        }
        *steps     = *delta >> BATTLE_BAR_STEP_SHIFT;
        *direction = 1;
    } else if (*value < *target) {
        s32 step;

        step = (*target * BATTLE_BAR_SCALE_MAX / *max_value) - (*value * BATTLE_BAR_SCALE_MAX / *max_value);
        if (step < 0) {
            step += BATTLE_BAR_STEP_ROUND;
        }
        *steps     = step >> BATTLE_BAR_STEP_SHIFT;
        *direction = 2;
    } else {
        return;
    }
    if (*steps == 0) {
        *steps = 1;
    }
    *value = *target;
}

MATCH void func_801EA530(u8* active_flag, void* unused_a, void* unused_b, void* unused_c, s16* share, u8* budget,
                         s16* counter, u8* clear_flag) {
    s16 counter_value;
    u8  budget_value;

    counter_value = *counter;
    budget_value  = *budget;
    if (counter_value < budget_value) {
        *budget = budget_value - counter_value;
    } else {
        *budget     = 0u;
        *clear_flag = 0u;
    }
    if ((*share != 0) && (*active_flag == 0u)) {
        *active_flag = 1u;
    }
}

MATCH void func_801EA59C(u8* counter, s16* budget_max, void* unused_a, void* unused_b, s16* share, u8* budget,
                         s16* step, u8* clear_flag) {
    s32 limit;
    s16 step_value;
    u8  counter_value;

    limit         = (*share * 0x37) / *budget_max;
    step_value    = *step;
    counter_value = *counter;
    if (counter_value < (limit - step_value)) {
        *counter = step_value + counter_value;
    } else {
        *counter    = limit;
        *clear_flag = 0u;
    }
    if ((*share != 0) && (*counter == 0u)) {
        *counter = 1u;
    }
}

/* func_801EA650 */
MATCH void Battle_UpdateEventPanel(void) {
    StepHandlers3 handlers;
    u8            index;

    handlers = g_BattleEventPanelStepHandlers;
    handlers.steps[g_UIPanelCurrent->state]();
    Battle_DrawMessagePanelFrame(g_UIPanelCurrent->pos.vx, g_UIPanelCurrent->pos.vy);
    index = BATTLE_PANEL_TASK->selection.slot;
    UI_TextDraw((g_UIPanelCurrent->pos.vx + 4), (g_UIPanelCurrent->pos.vy + 3), g_BattleEventSlots[index].text_style,
                TEXT_LENGTH_MAX, g_BattleEventSlots[index].payload);
}

/* func_801EA728 */
MATCH void Battle_SlideInEventPanel(void) {
    MenuPanelTask* panel = g_UIPanelCurrent;
    s16            state = panel->pos.vy;

    if (state == 0x12) {
        panel->state++;
    } else {
        panel->pos.vy = state + 8;
    }
}

/* func_801EA76C */
MATCH void Battle_DoNothing_801EA76C(void) {
}

/* func_801EA774 */
MATCH void Battle_SlideOutEventPanel(void) {
    MenuPanelTask* panel = g_UIPanelCurrent;
    s16            state = panel->pos.vy;

    if (state == -0x16) {
        u8* gate = &g_Battle.outcome.event_flags;

        *gate &= ~D_801EB4DC->event_type;
        UI_PanelClear();
    } else {
        panel->pos.vy = state - 8;
    }
}

/* func_801EA7DC */
MATCH void Battle_UpdateMessagePanel(void) {
    StepHandlers4 table = g_BattleMessagePanelStepHandlers;

    table.steps[g_UIPanelCurrent->state]();
}

/* func_801EA848 */
MATCH void Battle_WaitMessage(void) {
    if (D_801EC328 != D_801EBF04) {
        BATTLE_PANEL_TASK->state++;
        D_801EC2E4 = 1;
    }
}

/* func_801EA894 */
MATCH void Battle_SlideInMessagePanel(void) {
    MenuPanelTask* panel;
    s16            state;

    panel      = g_UIPanelCurrent;
    D_801EC2E4 = 1u;
    state      = panel->pos.vy;
    if (state == 0x12) {
        panel->state++;
    } else {
        panel->pos.vy = state + 8;
    }
    Battle_DrawMessagePanel();
}

/* func_801EA8F4 */
MATCH void Battle_HoldMessagePanel(void) {
    s32 slot;
    u8  value;
    s8  next;

    Battle_DrawMessagePanel();
    if (((g_BattleMessages[D_801EBF04].flags & 0x1) != 0) && (g_PadStates[0].pressed != 0) &&
        ((Battle_AdvanceMessage() & BYTE_MASK) != 0)) {
        g_UIPanelCurrent->state = 3;
    }
    slot = D_801EBF04;
    if ((g_BattleMessages[slot].flags & 0x2) != 0) {
        value = g_BattleMessages[slot].record_type;
        if ((value & BYTE_MASK) != GAME_NONE) {
            next                               = value - 1;
            g_BattleMessages[slot].record_type = next;
            if (((next & BYTE_MASK) == 0) && ((Battle_AdvanceMessage() & BYTE_MASK) != 0)) {
                g_UIPanelCurrent->state = 3;
            }
        }
    }
}

/* func_801EA9FC */
MATCH void Battle_SlideOutMessagePanel(void) {
    s16 y;

    y = g_UIPanelCurrent->pos.vy;
    if (y == -22) {
        D_801EC2E4              = 0;
        g_UIPanelCurrent->state = 0;
    } else {
        g_UIPanelCurrent->pos.vy = y - 8;
    }
    Battle_DrawMessagePanelFrame(g_UIPanelCurrent->pos.vx, g_UIPanelCurrent->pos.vy);
    UI_TextDraw((g_UIPanelCurrent->pos.vx + 4), (g_UIPanelCurrent->pos.vy + 3), UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                g_BattleMessages[((D_801EBF04 - 1) & 0xF)].text);
}

/* func_801EAAB8 */
MATCH static void Battle_DrawMessagePanel(void) {
    Battle_DrawMessagePanelFrame(g_UIPanelCurrent->pos.vx, g_UIPanelCurrent->pos.vy);
    UI_TextDraw((g_UIPanelCurrent->pos.vx + 4u), (g_UIPanelCurrent->pos.vy + 3u), UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                g_BattleMessages[D_801EBF04].text);
}

/* func_801EAB38 */
MATCH static u8 Battle_AdvanceMessage(void) {
    u8* const base = ((u8*)&D_801F0000);
    s16       target_offset;
    s16       index_offset;
    u8        index;
    u8        target;

    target_offset      = 0xC328u;
    index_offset       = 0xBF04u;
    index              = base[index_offset];
    target             = base[target_offset];
    index              = (index + 1u) & 0xFu;
    base[index_offset] = index;
    return (target ^ index) == 0u;
}

/* func_801EAB64 */
MATCH void Battle_DoNothing(void) {
}

/* func_801EAB6C */
MATCH static u8 Battle_CountMessageChars(u8* message) {
    u8  count;
    u32 code;

    count = 0;
    code  = *message;
    while (code != 0u) {
        if (((code - 0x12u) < 2u) || (code == 0x15u)) {
            message += 1;
        }
        message += 1;
        count += 1;
        code = *message;
    }
    return count;
}
