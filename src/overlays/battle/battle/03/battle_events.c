/* The event slots and the messages queued by scripts. */
#include "battle_03.h"

static u8 Battle_IsEventIdle(s8 event_type);

/* func_801DE43C */
MATCH void Battle_UpdateEvents(void) {
    StepHandlers5    handlers;
    u8               group;
    s8               event_slot;
    BattleEventSlot* slot;
    ScratchPad*      sp;

    handlers                     = g_BattleEvents;
    g_Battle.outcome.event_flags = 0u;
    for (group = 0u; group < 2u; group++) {
        for (event_slot = 0; event_slot < 8; event_slot++) {
            slot       = &g_BattleEventSlots[event_slot];
            D_801EB4DC = slot;
            if ((slot->active != 0u) && (slot->group == group) &&
                ((slot->event_type & g_Battle.outcome.event_flags) == 0u)) {
                sp                 = SPAD(0u);
                sp->cells.bytes[0] = event_slot;
                handlers.steps[slot->event_type]();
            }
        }
    }
}

/* func_801DE560 */
MATCH void Battle_QueueEvent(u8 event_type, u8 event_value, u8 group, u8 timer, u8* payload) {
    u8 index;
    u8 active;

    index = 2u;
    while (index < 8u) {
        active = g_BattleEventSlots[index].active;
        if (active == 0u) {
            g_BattleEventSlots[index].active     = active | 0x1u;
            g_BattleEventSlots[index].event_type = event_type;
            g_BattleEventSlots[index].value      = event_value;
            g_BattleEventSlots[index].group      = group;
            g_BattleEventSlots[index].timer      = timer;
            g_BattleEventSlots[index].payload    = payload;
            g_BattleEventSlots[index].text_style = 0u;
            return;
        }
        index += 1u;
    }
}

/* func_801DE60C */
MATCH void Battle_SetSlotEvent(u32 slot, u8 event_type, u8 event_value, u8 group, u8 timer, u8* payload) {
    u32 offset;
    u8  flag;
    u16 half;

    offset = (slot & BYTE_MASK) * sizeof(BattleEventSlot);
    half   = timer;
    flag   = g_BattleEventSlotBytes[offset];
    g_BattleEventSlotBytes[offset + DECOMP_OFFSETOF(BattleEventSlot, event_type)]        = event_type;
    g_BattleEventSlotBytes[offset + DECOMP_OFFSETOF(BattleEventSlot, value)]             = event_value;
    g_BattleEventSlotBytes[offset + DECOMP_OFFSETOF(BattleEventSlot, group)]             = group;
    g_BattleEventSlotBytes[offset + DECOMP_OFFSETOF(BattleEventSlot, text_style)]        = 0u;
    g_BattleEventSlotBytes[offset]                                                       = flag | 0x1u;
    *(u16*)(g_BattleEventSlotBytes + offset + DECOMP_OFFSETOF(BattleEventSlot, timer))   = half;
    *(u8**)(g_BattleEventSlotBytes + offset + DECOMP_OFFSETOF(BattleEventSlot, payload)) = payload;
}

/* func_801DE690 */
MATCH void Battle_DoNothing_801DE690(void) {
}

MATCH void func_801DE698(void) {
    BattleEventSlot* work;
    u8*              mask;
    u16              count;

    work = D_801EB4DC;
    if (work->timer != GAME_NONE) {
        mask = &g_Battle.outcome.event_flags;
        *mask |= work->event_type;
        count       = work->timer - 1;
        work->timer = count;
        if (count == 0) {
            work->active = 0;
            *mask &= ~D_801EB4DC->event_type;
            if ((Battle_IsEventIdle(1) & BYTE_MASK) != 0) {
                g_BattleMessageState = 0;
            }
            return;
        }
    }
    g_UIPanelTasks[4].v.vars[2] = g_ScratchPad.cells.bytes[0];
}

MATCH void func_801DE754(void) {
    volatile u8*     gate;
    BattleEventSlot* panel;
    BattleEventSlot* panel2;
    u16              half;
    ScratchPad*      sp;

    panel = D_801EB4DC;
    gate  = &g_Battle.outcome.event_flags;
    *gate |= panel->event_type;
    half = panel->timer;
    if (half != 0xFFu) {
        panel->timer = half - 1;
    }
    panel2 = D_801EB4DC;
    if (panel2->timer == 0u) {
        panel2->active = 0;
        if (Battle_IsEventIdle(4) != 0u) {
            g_UIPanelTasks[0].state = 2;
        }
    } else {
        sp                 = SPAD(0u);
        D_8014833A[0].type = sp->cells.bytes[0];
    }
}

/* func_801DE7FC */
MATCH void Battle_DoNothing_801DE7FC(void) {
}

/* func_801DE804 */
MATCH void Battle_ClearEventSlots(void) {
    u8  index;
    u32 offset;

    for (index = 0u; index < 8u; index++) {
        offset                                      = index * sizeof(BattleEventSlot);
        ((u8*)g_BattleEventSlots)[offset]           = 0u;
        ((u8*)g_BattleEventSlots + 1)[offset]       = 0u;
        ((s8*)&g_BattleEventSlots[0].value)[offset] = 0;
    }
}

/* event-queue slot array: stride 12 (0xC); byte 0 = active flag, byte 1 = event
 * type. */

/* func_801DE858 */
MATCH static u8 Battle_IsEventIdle(s8 event_type) {
    u8  index;
    u32 offset;

    index = 0u;
    while (index < 8u) {
        offset = index * sizeof(BattleEventSlot);
        if ((((u8*)g_BattleEventSlots)[offset] != 0u) && (((u8*)g_BattleEventSlots + 1)[offset] == (u8)event_type)) {
            return false;
        }
        index += 1u;
    }
    return true;
}

/* func_801DE8C0 */
MATCH void Battle_AddMessage(s8 index, s8 record_type, u8* text) {
    u8 i;

    i                               = D_801EC328;
    g_BattleMessages[i].flags       = index;
    i                               = D_801EC328;
    g_BattleMessages[i].record_type = record_type;
    i                               = D_801EC328;
    g_BattleMessages[i].text        = text;
    D_801EC328                      = (i + 1u) & 0xFu;
}

/* func_801DE92C */
MATCH u8 Battle_HasPendingMessages(void) {
    s16 target_offset;
    s16 index_offset;
    u8  index;
    u8  target;

    target_offset = 0xC328u;
    index_offset  = 0xBF04u;
    target        = D_801F0000[target_offset];
    index         = D_801F0000[index_offset];
    return index != target;
}

/* func_801DE94C */
MATCH void Battle_SetTextActionName(u32 action_index, s8 queue_type) {
    SYS_CopyString(&D_801492B8, s_BattleActionNames[action_index & BYTE_MASK], 12u);
    g_BattleEventSlots[0].value = queue_type;
}

/* Per-battler selector byte table and ability-template records (stride 0xA4).
 */

/* func_801DE9A8 */
MATCH void Battle_SetTextPartyName(u32 party_slot) {
    SYS_CopyString(
        g_TextVariables[0],
        (u8*)g_SaveData.characters[g_CharSlot[g_Game.members[(party_slot & BYTE_MASK)].chr.character_id]].name, 5u);
}

/* func_801DEA18 */
MATCH void Battle_SetTextEnemyName(u32 enemy_index) {
    SYS_CopyString(g_TextVariables[0], ENEMY_COMBATANT(enemy_index & BYTE_MASK).name, 8u);
}

/* func_801DEA64 */
MATCH void Battle_ShowMessage(u8* message_slot) {
    void* table;

    table = &D_801492B8;
    SYS_CopyString(table, message_slot + 0x74, 5u);
    if (D_801463BA != 0u) {
        strcat((char*)table, (char*)D_801EB00D);
    }
    Battle_SetSlotEvent(0u, 1u, 1u, 0u, 255u, table);
}

/* func_801DEAE0 */
MATCH void Battle_PlayVictorySE(void) {
    u8  local_18[6];
    u32 x;
    u32 mode;

    memcpy(local_18, s_BattleSEIds, sizeof(local_18));
    mode = D_801463D0;
    switch (mode) {
        case 1u:
            x = local_18[RANDOM_MASK(1u)];
            break;
        case 0u:
            x = local_18[4u + RANDOM_MASK(1u)];
            break;
        case 2u:
        case 3u:
        case 4u:
            x = local_18[2u + RANDOM_MASK(1u)];
            break;
        default:
            x = local_18[4u + RANDOM_MASK(1u)];
            break;
    }

    /* FAKE: keeps a1 staged before arg4. */
    FAKE_CLOBBER("a1");
    /* FAKE: keeps a2 staged before arg4. */
    FAKE_CLOBBER("a2");
    /* FAKE: keeps a3 staged before arg4. */
    FAKE_CLOBBER("a3");
    Battle_SetSlotEvent(0u, 2u, 0u, 0u, 255u, UI_MessageGetText(x));
}

/* func_801DEBC4 */
MATCH void Battle_QueueScriptMessage(u32 script_index, u32 event_index) {
    u16 event_id;

    event_id = D_801EB09C[script_index & BYTE_MASK][event_index & BYTE_MASK];
    Battle_QueueEvent(2u, 0u, 0u, 45u, UI_MessageGetText(event_id));
}

/* func_801DEC28 */
MATCH static void Battle_CopyTextPadded(u8* out, u8* text, s32 width, s32 max_chars) {
    s32 used;
    s32 pad;
    u32 copy_len;
    u32 max_len;
    u8* text_start;
    u8* dest;
    u8* src;
    u8  ch;

    dest       = out;
    src        = text;
    used       = 0;
    max_len    = max_chars & BYTE_MASK;
    text_start = src;
    if (max_len != 0) {
    count_next:
        if (*src++ != 0) {
            used += 1;
            if ((used & BYTE_MASK) < max_len) {
                /* next source byte */
                goto count_next;
            }
        }
    }
    pad = (((width & BYTE_MASK) - (used & BYTE_MASK)) / 2) + (used & 0x1);
    if (pad & BYTE_MASK) {
        do {
            dest += 1;
            pad -= 1;
            *dest = 0xFF;
        } while (pad & BYTE_MASK);
    }
    src      = text_start;
    copy_len = max_chars & BYTE_MASK;
    used     = 0;
    if (copy_len != 0) {
    copy_next:
        ch = *src;
        if (ch != 0) {
            *dest = ch;
            src += 1;
            used += 1;
            dest += 1;
            if ((used & BYTE_MASK) < copy_len) {
                /* next copied byte */
                goto copy_next;
            }
        }
    }
    *dest = 0;
}
