/* The message window: area start, request, layout, script run and the choice ramp. */
#include "engine/slus/slus.h"
#include "engine/slus/func_80151C00.h"

/* func_80150224 */
MATCH void UI_MessageStartArea(s32 message_index) {
    u32 handle;

    handle = *(u16*)(SLUS_LOAD_ADDRESS + (s16)message_index * 2);
    handle += SLUS_LOAD_ADDRESS;
    g_UIMessageScript = handle;
    D_801490B0        = (u8*)handle;
    UI_MessageReset();
    g_UIMessageRequest = message_index;
}

/* Resolves the requested area resource into the shared handle pair. */
/* func_80150284 */
MATCH void UI_MessageRequest(s32 request_id) {
    u8* handle;

    handle             = UI_MessageGetText(request_id & HALF_MASK);
    g_UIMessageScript  = handle;
    D_801490B0         = handle;
    g_UIMessageRequest = request_id;
    UI_MessageReset();
}

/* Returns the string a resource id selects. */
/* func_801502D0 */
MATCH u8* UI_MessageGetText(u32 resource_id) {
    u8*           base;
    volatile u32* entry;
    u8*           ptr;
    u16           offset;

    base   = (u8*)RESOURCE_TABLE_BASE;
    entry  = (volatile u32*)(base + (RESOURCE_ID_GROUP_WORD(resource_id)));
    ptr    = base + *entry;
    offset = *(u16*)(ptr + (RESOURCE_ID_INDEX(resource_id) * 2));
    return ptr + offset;
}

/* Resets the front-end selection state: clears the area request handshake, keeps only the pending bit of the flags word, consumes one byte from a type-12 resource stream, then requests menu 0 mode 0 and arms the front-end entry. */
MATCH void UI_MessageReset(void) {
    u8* base;
    u8* cursor;
    u8  value;
    u8* stream;

    base = (u8*)&g_UIWindowChannel;
    /* FAKE: opaque base keeps one register for the -4..0x2A record accesses (match.h operand fake-match helper). */
    FAKE_OPAQUE(base);
    base[-4]               = 0;
    g_UIMessageStep        = 0;
    g_UIMessageChoiceMode  = 0;
    g_UIMessageChoiceStep  = 0;
    *D_801490BA            = 0;
    *D_801490BB            = 0;
    g_UIMessageChoiceTimer = 0;
    stream                 = D_801490B0;
    *(u16*)base &= 0x40;
    if (*stream == 0xC) {
        cursor              = *(u8**)(base + 0xC);
        *(u8**)(base + 0xC) = cursor + 1;
        value               = cursor[1];
        *(u8**)(base + 0xC) = cursor + 2;
        base[0x2A]          = value;
    } else {
        g_UIPanelPlacement = 0;
    }
    g_UIMessageStateTimer[0] = 0;
    g_UIMessageState.index   = 0;
    D_801490C8               = 0;
    D_801490B8[0]            = 0;
    UI_PanelOpenTask(0U, 0U);
    g_UIPanelTasks[0].layer = 2;
}

/* Rebuilds the two window cells from the packed halfwords D_80148334/D_80148336. */
MATCH s32 UI_MessageUpdateLayout(void) {
    u16 confirm;

    /* D_80148334/D_80148336 stay address symbols: a g_UIPanelTasks[0].pos view changes the code. */
    g_UIMessageWindow.origin.x = (D_80148334 >> 4) + 10;
    g_UIMessageWindow.origin.y = (g_UIPanelTasks[0].pos.vy >> 4) + 6;
    UI_MessageDispatchState();
    UI_MessageDispatchChoiceMode();
    if ((g_UIWindowChannel & FRONTEND_FLAG_SELECTION) == 0) {
        UI_MessageDrawScript();
    }
    confirm = g_UIWindowChannel & FRONTEND_FLAG_CONFIRM;
    return confirm == 0;
}

/* The window state block whose flags word sits at g_UIWindowChannel; the palette and glyph deltas follow, then the x/y cursor the script advances. */
typedef struct GameUITextState {
    volatile u16 flags; /* 0x00 */
    u8           unk_02[0x12];
    u8           palette; /* 0x14 */
    u8           unk_15;  /* 0x15 */
    s8           dx;      /* 0x16 */
    s8           dy;      /* 0x17 */
    u16          x;       /* 0x18 */
    u16          y;       /* 0x1A */
} GameUITextState;

/* Walks the message script at g_UIMessageScript, drawing each glyph through func_8014F800 until D_801490B9 characters were drawn. */
MATCH void UI_MessageDrawScript(void) {
    u8*              p;
    u8*              saved;
    u8*              base;
    u16*             cursor;
    GameUITextState* state;
    u8               flags;
    u8               count;
    u8               color;
    u8               drawn;

    flags                    = 0;
    saved                    = NULL;
    count                    = 0;
    drawn                    = 0;
    base                     = (u8*)&g_UIMessageScript;
    p                        = *(u8**)base;
    g_UIMessageWindow.text.x = g_UIMessageWindow.origin.x;
    g_UIMessageWindow.text.y = g_UIMessageWindow.origin.y;
    color                    = 0;
    if (g_UIMessageState.index != 0) {
        cursor = (u16*)(base + 0x10);
        state  = (GameUITextState*)(base - 8);
        do {
            if (flags & 0x1) {
                if (--count == 0) {
                    p = saved + 1;
                    flags &= 0xFE;
                }
            }
            switch (*p) {
                case STRING_SE:
                case STRING_BOX:
                case STRING_STYLE:
                case STRING_CHOICE:
                    p++;
                    break;
                case STRING_END:
                    if (flags & 0x1) {
                        p = saved++;
                        flags &= 0xFE;
                    }
                    break;
                case STRING_NEWLINE:
                    cursor[0] = cursor[2];
                    cursor[1] += 0xE;
                    break;
                case STRING_VAR:
                    flags |= 1;
                    p++;
                    saved = p;
                    count = 33;
                    p     = (u8*)&D_801490D7 + (*p << 5);
                    break;
                case STRING_GOTO:
                    flags |= 1;
                    saved = p;
                    count = 6;
                    p     = (u8*)&D_80144967 + g_CharSlot[g_Game.members[0].chr.character_id] * PARTY_RECORD_STRIDE;
                    break;
                case STRING_INSERT:
                    flags |= 1;
                    p++;
                    saved = p;
                    count = 6;
                    p     = (u8*)&D_80144967 + *p * PARTY_RECORD_STRIDE;
                    break;
                case STRING_COLOR:
                    p++;
                    color = *p;
                    break;
                case STRING_NOCOLOR:
                    color = 0;
                    break;
                case STRING_LINK:
                    flags |= 1;
                    p++;
                    saved = p;
                    count = 17;
                    {
                        u8 index;

                        index = *p;
                        p     = (u8*)(D_80010004 + SLUS_LOAD_ADDRESS);
                        p += *(u16*)((index << 1) + (u32)p);
                    }
                    break;
                case STRING_PAGE:
                case STRING_NOP:
                case STRING_GAP:
                case STRING_STYLE_ALT:
                case STRING_WAIT:
                case STRING_BOXEND:
                    break;
                case STRING_OFFSET:
                    flags |= 0x20;
                    break;
                case STRING_CURSOR:
                    flags &= 0xDF;
                    break;
                default:
                    if (*p == STRING_BACKSPACE && cursor[0] == cursor[2]) {
                        cursor[0] -= 8;
                    }
                    /* The flagged path offsets the state cursor by its deltas; the other reads the cursor signed and its palette from the byte before it. */
                    if (flags & 0x20) {
                        if (state->flags & FRONTEND_FLAG_REQUEST_PENDING) {
                            UI_TextDrawGlyph(color, p);
                        } else {
                            UI_TextDraw(state->x + state->dx, state->y + state->dy, (color + state->palette * 0x10) & BYTE_MASK, 1, p);
                        }
                    } else {
                        UI_TextDraw(((s16*)cursor)[0], ((s16*)cursor)[1], (color + ((u8*)cursor)[-4] * 0x10) & BYTE_MASK, 1, p);
                    }
                    if (*p == STRING_SKIP || *p == STRING_SKIP_ALT || *p == STRING_NUM) {
                        p++;
                    }
                    drawn++;
                    cursor[0] += 8;
                    break;
            }
            p++;
        } while (g_UIMessageState.index != (drawn & BYTE_MASK));
    }
}

/* Copies the eight-entry table at g_UIMessageStateStepRoutines to the stack and dispatches the entry selected by the selection byte g_UIMessageState. */
/* func_801507BC */
MATCH void UI_MessageDispatchState(void) {
    StepRoutines8 handlers;

    handlers = g_UIMessageStateStepRoutines;
    handlers.steps[g_UIMessageState.state]();
}

/* The channel record at g_UIWindowChannel is addressed by byte offsets from its flag halfword: +0 flags, +2 a result byte, +3 a repeat count, +0xC the script cursor, +0x10 the return cursor. */
#define CHAN_CURSOR(base)  (*(u8**)((base) + 0xC))
#define CHAN_RETURN(base)  (*(u8**)((base) + 0x10))
#define CHAN_FLAGS(base)   (*(u16*)(base))
#define CHAN_STATE(base)   ((base)[-4])
/* the halfword at a byte offset from a script or channel byte pointer */
#define HALF_AT(base, off) (*(u16*)((base) + (off)))

/* Runs the channel script at the cursor until an opcode ends the step: 0 returns or ends the step in state 2, 2 ends it in state 3, 3/4/7/8 call a sub-script (with its return cursor kept), 0xA queues a cue, 0xB ends the step in state 1, 0xF/0x14/0x16 load per-channel fields, 0x10/0x11 toggle bit 0x10. */
/* func_8015083C */
MATCH void UI_MessageRunScript(void) {
    u8   loop;
    u8*  chan;
    u8*  s2;
    u8*  s3;
    u8*  s4;
    u8** s5;
    u8   count;
    s32  v;
    u16  flags;
    u8*  p;
    u8*  step_cursor;
    u8*  pair_cursor;
    u8*  entry_cursor;
    u8*  base8;
    u8   entry;
    u8   hi;
    s32  block;
    u8*  next7;
    u8*  next4;
    s32  idx;
    u16  timer_flags;

    loop = 1;
    chan = (u8*)&g_UIMessageState.flags;
    s5   = (u8**)(chan + 0xC);
    s4   = chan + 2;
    s2   = chan + 0x20;
    s3   = chan - 2;
    do {
        flags = CHAN_FLAGS(chan);
        if (flags & FRONTEND_FLAG_TIMER_ACTIVE) {
            if (--chan[3] == 0) {
                CHAN_FLAGS(chan)  = flags & ~FRONTEND_FLAG_TIMER_ACTIVE;
                CHAN_CURSOR(chan) = CHAN_RETURN(chan) + 1;
            }
        }
        switch (*g_UIMessageState.cursor) {
            case 1:
            case 6:
            case 9:
            case 0xD:
            case 0xE:
                break;
            case 0x100:
                CHAN_FLAGS(chan) |= 0x100;
                break;
            case 0xA:
                *s5 += 1;
                SND_SEPlay(*g_UIMessageState.cursor | 0x200);
                break;
            case 0:
                if (CHAN_FLAGS(chan) & FRONTEND_FLAG_TIMER_ACTIVE) {
                    CHAN_FLAGS(chan) &= ~FRONTEND_FLAG_TIMER_ACTIVE;
                    CHAN_CURSOR(chan) = CHAN_RETURN(chan);
                } else {
                    loop             = 0;
                    CHAN_STATE(chan) = 2;
                }
                break;
            case 0x16:
                step_cursor       = *(u8**)(s4 + 0xA);
                loop              = 0;
                *(u8**)(s4 + 0xA) = step_cursor + 1;
                s4[0]             = step_cursor[1];
                s4[-6]            = 7;
                break;
            case 0xB:
                loop   = 0;
                s4[-6] = 1;
                s4[0] += 8;
                break;
            case 2:
                g_UIMessageState.state = 3;
                loop                   = 0;
                break;
            case 0x14:
                pair_cursor        = *(u8**)(s2 - 0x14);
                *(u8**)(s2 - 0x14) = pair_cursor + 1;
                count              = pair_cursor[1];
                *(u8**)(s2 - 0x14) = pair_cursor + 3;
                p                  = g_UIMessageState.cursor;
                s2[0]              = count;
                s2[2]              = (*p & 0xF) - 1;
                loop               = 0;
                hi                 = *p >> 4;
                s2[1]              = hi;
                if (hi == 0) {
                    s2[-0x24] = 5;
                } else {
                    s2[-0x24] = 4;
                }
                break;
            case 7:
                loop              = 0;
                next7             = CHAN_CURSOR(chan) + 1;
                CHAN_CURSOR(chan) = next7;
                CHAN_FLAGS(chan) |= FRONTEND_FLAG_TIMER_ACTIVE;
                CHAN_RETURN(chan) = next7;
                block             = *g_UIMessageState.cursor;
                chan[3]           = 0x21;
                CHAN_CURSOR(chan) = (u8*)&D_801490D7 + (block << 5);
                break;
            case 3:
                CHAN_FLAGS(chan) |= FRONTEND_FLAG_TIMER_ACTIVE;
                CHAN_RETURN(chan) = CHAN_CURSOR(chan);
                idx               = g_CharSlot[g_Game.members[0].chr.character_id];
                loop              = 0;
                chan[3]           = 6;
                CHAN_CURSOR(chan) = (u8*)&D_80144967 + idx * PARTY_RECORD_STRIDE;
                break;
            case 4:
                loop              = 0;
                next4             = CHAN_CURSOR(chan) + 1;
                CHAN_CURSOR(chan) = next4;
                CHAN_FLAGS(chan) |= FRONTEND_FLAG_TIMER_ACTIVE;
                CHAN_RETURN(chan) = next4;
                idx               = *g_UIMessageState.cursor;
                chan[3]           = 6;
                CHAN_CURSOR(chan) = (u8*)&D_80144967 + idx * PARTY_RECORD_STRIDE;
                break;
            case 0xF:
                entry_cursor      = *(u8**)(s3 + 0xE);
                *(u8**)(s3 + 0xE) = entry_cursor + 1;
                p                 = g_UIMessageState.cursor;
                entry             = D_8017F5B8[entry_cursor[1]].unk_00;
                s3[1]             = 0;
                s3[-1]            = 0;
                s3[0]             = entry;
                HALF_AT(s3, 8)    = D_8017F5B8[*p].unk_02;
                HALF_AT(s3, 0x26) = (s8)D_8017F5B8[*p].unk_01;
                break;
            case 5:
            case 0xC:
                *s5 += 1;
                break;
            case 8:
                timer_flags = CHAN_FLAGS(chan);
                p           = CHAN_CURSOR(chan);
                base8       = (u8*)D_80010004;
                timer_flags |= FRONTEND_FLAG_TIMER_ACTIVE;
                p += 1;
                CHAN_FLAGS(chan)  = timer_flags;
                CHAN_CURSOR(chan) = p;
                CHAN_RETURN(chan) = p;
                v                 = *g_UIMessageState.cursor;
                base8 += SLUS_LOAD_ADDRESS;
                CHAN_CURSOR(chan) = base8;
                CHAN_CURSOR(chan) = base8 + HALF_AT(g_UIMessageState.cursor, v * 2);
                chan[3]           = 0x11;
                break;
            case 0x10:
            case 0x11:
                CHAN_FLAGS(chan) ^= FRONTEND_FLAG_NO_INPUT_WAIT;
                break;
            case 0x12:
            case 0x13:
            case 0x15:
                *s5 += 1;
                /* fallthrough */
            default:
                if (!(CHAN_FLAGS(chan) & FRONTEND_FLAG_NO_INPUT_WAIT)) {
                    if (g_PadStates[0].held & g_InputMasks[MESSAGE_INPUT_SPEED_UP]) {
                        chan[2] = D_8017F5B4[g_MessageSpeed];
                    } else {
                        chan[2] = D_8017F5B4[g_MessageSpeed + 1];
                    }
                    if (CHAN_FLAGS(chan) & FRONTEND_FLAG_FORCE_STEP) {
                        chan[2] = 3;
                    }
                    if (chan[2] == 0) {
                        CHAN_STATE(chan) = 0;
                    } else {
                        CHAN_STATE(chan) = 1;
                    }
                    loop = 0;
                }
                g_UIMessageState.index += 1;
                break;
        }
        if (CHAN_FLAGS(chan) & FRONTEND_FLAG_NO_INPUT_WAIT) {
            loop = 1;
        }
        CHAN_CURSOR(chan) += 1;
    } while (loop);
}

/* Decrements g_UIMessageStateTimer and clears g_UIMessageState when it reaches zero. */
MATCH void UI_MessageTickChoiceTimer(void) {
    u8 value;

    value                    = g_UIMessageStateTimer[0] - 1;
    g_UIMessageStateTimer[0] = value;
    if ((value & BYTE_MASK) == 0) {
        g_UIMessageState.state = 0;
    }
}

/* Runs the message end step that g_UIMessageStep selects: wait for input, then confirm. */
MATCH void UI_MessageRunEnd(void) {
    void (*table[2])(void) = {UI_MessageWaitEndInput, UI_MessageConfirmWhenClosed};

    table[g_UIMessageStep]();
}

/* On a pad press or an advance or latch request, moves the message panel and the step on and sets FRONTEND_FLAG_SELECTION. */
MATCH void UI_MessageWaitEndInput(void) {
    u8  panel_state;
    u8  step;
    u16 window_flags;

    if ((g_PadStates[0].pressed != 0) || ((*(s32*)&g_UIWindowChannel & (FRONTEND_FLAG_ADVANCE_REQUEST | FRONTEND_FLAG_MODE_LATCH)) != 0)) {
        panel_state  = g_UIPanelTasks[0].state;
        /* FAKE: g_UIMessageStep is a one-byte scalar elsewhere; this unit reads it as an array element. */
        step         = MEM(u8, (u32)&g_UIMessageStep);
        window_flags = g_UIWindowChannel;
        panel_state += 1;
        step += 1;
        window_flags |= FRONTEND_FLAG_SELECTION;
        g_UIPanelTasks[0].state        = panel_state;
        MEM(u8, (u32)&g_UIMessageStep) = step;
        g_UIWindowChannel              = window_flags;
    }
}

/* Sets FRONTEND_FLAG_CONFIRM once the message panel is closed. */
MATCH void UI_MessageConfirmWhenClosed(void) {
    if (g_UIPanelTasks[0].state == 4) {
        volatile u16* window_flags = &g_UIWindowChannel;
        *window_flags |= FRONTEND_FLAG_CONFIRM;
    }
}

/* Runs the page step that g_UIMessageStep selects: wait for input, then the phase ticker. */
MATCH void UI_MessageRunPage(void) {
    void (*table[2])(void) = {UI_MessageWaitInput, func_8015102C};

    table[g_UIMessageStep]();
}

/* Draws the wait marker and steps on at a pad press or an advance request. */
MATCH void UI_MessageWaitInput(void) {
    if (g_PadStates[0].pressed != 0 || (g_UIWindowChannel & FRONTEND_FLAG_ADVANCE_REQUEST) != 0) {
        D_801490B8[0] = 0;
        g_UIMessageStep++;
    }
    /* FAKE: retail reads D_8014833A as u8. */
    UI_MessageDrawWaitMarker((g_UIMessageWindow.origin.x + ((*(u8*)D_8014833A) >> 1) - 0xE), (D_801490C8 + (g_UIMessageWindow.text.y + 0xC)));
}

/* At phase 7 it calls UI_MessageStartRequest for state 4 or 5, otherwise resets the cursor, state and count fields and masks the +0x04 flags with 0xFFF3. */
MATCH void func_8015102C(void) {
    u8  one;
    u8  count;
    u8  phase;
    u16 flags;
    u8* cursor;

    count                  = g_UIMessageState.count;
    g_UIMessageState.count = count + 0xFF;
    if (count != 0) {
        return;
    }
    one                    = 1;
    g_UIMessageState.count = one;
    phase                  = g_UIMessageState.phase + 1;
    g_UIMessageState.phase = phase;
    if ((phase & BYTE_MASK) == 7) {
        if ((g_UIMessageState.state == 4) || (g_UIMessageState.state == 5)) {
            UI_MessageStartRequest();
        } else {
            g_UIMessageState.step   = 0;
            g_UIMessageState.state  = one;
            cursor                  = g_UIMessageState.cursor;
            g_UIMessageState.count  = 8;
            g_UIMessageState.scroll = 0;
            g_UIMessageState.index  = 0;
            g_UIMessageState.phase  = 0;
            g_UIMessageState.entry  = cursor;
            g_UIMessageState.flags &= 0xFFF3;
        }
    }
}

/* Runs the choice step that g_UIMessageStep selects from g_UIMessageChoiceStateStepRoutines. */
MATCH void UI_MessageRunChoice(void) {
    StepRoutines8 handlers;

    handlers = g_UIMessageChoiceStateStepRoutines;
    handlers.steps[g_UIMessageStep]();
}

/* Opens the choice panel, starts the message panel closing and steps on. */
MATCH void UI_MessageOpenChoice(void) {
    u8 next_step;

    g_UIMessageWindow.selection_index = 0;
    UI_PanelOpenTask(1, 0);
    next_step               = g_UIMessageStep;
    next_step               = next_step + 1;
    g_UIPanelTasks[1].mode  = 1;
    g_UIPanelTasks[0].state = 3;
    g_UIWindowChannel |= FRONTEND_FLAG_SELECTION;
    g_UIMessageStep = next_step;
}

/* Steps on once the choice panel is open and the message panel is closed. */
MATCH void UI_MessageWaitChoiceReady(void) {
    if ((g_UIPanelTasks[1].state == 2) && (g_UIPanelTasks[0].state == 4)) {
        /* FAKE: retail addresses g_UIMessageStep as an array element; the scalar spelling folds the address. */
        MEM(u8, (u32)&g_UIMessageStep) += 1;
    }
}

/* Otherwise repeat-decoded input moves the choice cursor, wrapping at zero through D_801490C6. */
MATCH void UI_MessageUpdateChoiceInput(void) {
    s32 action;

    if ((g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) != 0) {
        u8* step;

        g_UIPanelTasks[1].state = 3;
        g_UIPanelTasks[0].state = 1;
        step                    = &g_UIMessageStep;
        *step                   = *step + 1;
        return;
    }
    if ((g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) != 0) {
        u8* step;

        step  = &g_UIMessageStep;
        *step = *step + 2;
        return;
    }
    action = INPUT_GetRepeatedButtons(g_PadStates[0].pressed);
    if ((action & PADLup) != 0) {
        u8* index;

        index  = (u8*)&g_UIMessageWindow.selection_index;
        *index = *index - 1;
        if ((s8)*index < 0) {
            *index = g_UIMessageWindow.last_row;
        }
    }
    if ((action & PADLdown) != 0) {
        u8* index;

        index  = (u8*)&g_UIMessageWindow.selection_index;
        *index = *index + 1;
        if (g_UIMessageWindow.last_row < (s8)*index) {
            *index = 0;
        }
    }
}

/* func_80151334 */
/* Clears the message step and toggles the selection flag of the window channel while the panel task is in state 2. */
MATCH void UI_MessageToggleChoiceWindow(void) {
    if (g_UIPanelTasks[0].state == 2) {
        g_UIMessageStep = 0;
        g_UIWindowChannel ^= FRONTEND_FLAG_SELECTION;
    }
}

/* Dispatches the selection byte g_UIMessageWindow.step_id through the handler table at 0x34 of the current g_AreaLoads bank record (ids below 0x80) or UI_MessageDispatchStep, then sets owner mode 3: a pending area request latches mode 1 and advances g_UIMessageStep, a cleared one latches 7. */
MATCH void UI_MessageDispatchAnswerStep(void) {
    u8 id;

    id = g_UIMessageWindow.step_id;
    if (id < 0x80u) {
        ((AreaLoad*)g_AreaLoads[g_GameAreaId])->steps[id]();
    } else {
        UI_MessageDispatchStep();
    }

    g_UIPanelTasks[1].state = 3;
    if (g_UIMessageRequest != MESSAGE_NONE) {
        g_UIPanelTasks[0].state = 1;
        g_UIMessageStep         = g_UIMessageStep + 1;
    } else {
        g_UIMessageStep = 7;
    }
    D_801490B8[0] = 0;
}

/* When the owner mode byte the message panel state is 2, marks the shared record byte g_UIMessageStateTimer with 0x10, re-initialises the shared record through UI_MessageStartRequest, and toggles bit 2 of the shared selection word g_UIWindowChannel. */
/* func_8015142C */
MATCH void UI_MessageRestartRequest(void) {
    if (g_UIPanelTasks[0].state == 2) {
        g_UIMessageStateTimer[0] = 0x10;
        UI_MessageStartRequest();
        g_UIWindowChannel ^= FRONTEND_FLAG_SELECTION;
    }
}

/* Once the choice panel is closed, closes the message panel, sets the end state at its confirm step and sets FRONTEND_FLAG_MODE_LATCH. */
MATCH void UI_MessageEndAfterChoice(void) {
    volatile u16* window_flags;

    if (g_UIPanelTasks[1].state == 4) {
        g_UIPanelTasks[0].state = 4;
        g_UIMessageState.state  = 2;
        g_UIMessageStep         = 1;
        window_flags            = &g_UIWindowChannel;
        *window_flags |= FRONTEND_FLAG_MODE_LATCH;
    }
}

/* Initializes the record header bytes and resolves the halfword at SLUS_LOAD_ADDRESS indexed by g_UIMessageRequest into the two record pointers. */
MATCH void UI_MessageStartRequest(void) {
    s32 entry;

    entry                    = *(u16*)(SLUS_LOAD_ADDRESS + g_UIMessageRequest * 2);
    g_UIMessageStateTimer[0] = 8;
    g_UIMessageState.state   = 1;
    g_UIMessageState.index   = 0;
    g_UIMessageStep          = 0;
    entry += SLUS_LOAD_ADDRESS;
    g_UIMessageScript = entry;
    D_801490B0        = (u8*)entry;
}

/* Runs the scrolling choice step that g_UIMessageStep selects from g_UIMessageScrollStateStepRoutines. */
MATCH void UI_MessageRunScrollChoice(void) {
    StepRoutines6 handlers;

    handlers = g_UIMessageScrollStateStepRoutines;
    handlers.steps[g_UIMessageStep]();
}

/* Closes the front-end panel. */
MATCH void UI_MessageClosePanel(void) {
    u8 count;

    g_UIMessageWindow.selection_index = 0;
    UI_PanelOpenTask(1, 0);
    count                  = g_UIMessageStep;
    g_UIPanelTasks[1].mode = 2;
    g_UIMessageStep        = count + 1;
}

/* Steps on once the choice panel is open. */
MATCH void UI_MessageWaitChoiceOpen(void) {
    if (g_UIPanelTasks[1].state == 2) {
        /* FAKE: retail addresses g_UIMessageStep as an array element; the scalar spelling folds the address. */
        MEM(u8, (u32)&g_UIMessageStep) += 1;
    }
}

/* Advances the front-end step counter while the pad holds the cue mask, then moves the choice cursor on repeat input. */
MATCH void UI_MessageScrollChoice(void) {
    volatile u16* pad;
    s32           action;
    s8            cursor;

    pad = &g_PadStates[0].pressed;
    if ((*pad & g_InputMasks[MENU_INPUT_CONFIRM]) != 0) {
        u8* step;

        step  = &g_UIMessageStep;
        *step = *step + 1;
    }
    action = INPUT_REPEATED(*pad, (PADLup | PADLdown));
    if ((action & PADLup) != 0) {
        s8* index;

        index  = &g_UIMessageWindow.selection_index;
        cursor = *index - 1;
        *index = cursor;
        if (cursor < 0) {
            *index = g_UIMessageWindow.last_row;
        }
    }
    if ((action & PADLdown) != 0) {
        s8* index;

        index  = &g_UIMessageWindow.selection_index;
        cursor = *index + 1;
        *index = cursor;
        if (g_UIMessageWindow.last_row < cursor) {
            *index = 0;
        }
    }
}

/* Runs the step handler of g_UIMessageWindow.step_id (the area table below 0x80, else UI_MessageDispatchStep) and starts the choice panel closing. */
MATCH void UI_MessageRunStepCloseChoice(void) {
    u32       step_id;
    u8        next_step;
    Callback* handlers;

    step_id = g_UIMessageWindow.step_id;
    if (step_id < 128) {
        handlers = ((AreaLoad*)g_AreaLoads[g_GameAreaId])->steps;
        handlers[step_id]();
    } else {
        UI_MessageDispatchStep();
    }
    next_step               = g_UIMessageStep;
    D_801490B8[0]           = 0;
    g_UIPanelTasks[1].state = 3;
    g_UIMessageStep         = next_step + 1;
}

/* The flag word is reached through the non-volatile MessageState view; the volatile g_UIWindowChannel spelling changes the load/store sequence. */
/* Once the choice panel is closed, ends the message when no request is pending, else steps on. */
MATCH void UI_MessageWaitChoiceClosed(void) {
    if (g_UIPanelTasks[1].state == 4) {
        if (g_UIMessageRequest == MESSAGE_NONE) {
            g_UIMessageState.state = 2;
            g_UIMessageStep        = 0;
            g_UIMessageState.flags |= FRONTEND_FLAG_MODE_LATCH;
            return;
        }
        g_UIMessageStep += 1;
    }
}

/* Returns the message state to script running once the message panel is open. */
MATCH void UI_MessageResumeScript(void) {
    if (g_UIPanelTasks[0].state == 2) {
        g_UIMessageState.state = 0;
    }
}

/* Runs the box end step that g_UIMessageStep selects: tick the timer, then confirm. */
MATCH void UI_MessageRunBoxEnd(void) {
    void (*table[2])(void) = {UI_MessageTickBoxEnd, UI_MessageConfirmWhenClosed};

    table[g_UIMessageStep]();
}

/* Counts g_UIMessageStateTimer down, then moves the message panel and the step on and sets FRONTEND_FLAG_SELECTION. */
MATCH void UI_MessageTickBoxEnd(void) {
    u8  ticks;
    u8  panel_state;
    u8  next_step;
    int window_flags;
    u8  next_panel_state;

    ticks                    = g_UIMessageStateTimer[0];
    g_UIMessageStateTimer[0] = ticks + 0xFF;
    if (ticks == 0) {
        next_panel_state = g_UIPanelTasks[0].state + 1;
        next_step        = g_UIMessageStep + 1;
        panel_state      = next_panel_state;
        window_flags     = g_UIWindowChannel;
        window_flags |= FRONTEND_FLAG_SELECTION;
        g_UIPanelTasks[0].state = panel_state;
        g_UIMessageStep         = next_step;
        g_UIWindowChannel       = window_flags;
    }
}

/* Copies the six-entry table at g_UIMessageChoiceModeRoutines to the stack and dispatches the entry selected by the selection byte g_UIMessageChoiceMode. */
/* func_801518F4 */
MATCH void UI_MessageDispatchChoiceMode(void) {
    StepRoutines6 handlers;

    handlers = g_UIMessageChoiceModeRoutines;
    handlers.steps[g_UIMessageChoiceMode]();
}

/* The choice mode with no effect. */
MATCH void UI_MessageChoiceIdle(void) {
}

/* Dispatches the handler the pending step byte g_UIMessageChoiceStep selects through the two-entry table stored on the stack, then counts the pending halfword g_UIMessageChoiceTimer down unless it is 0xFFFF, and clears g_UIMessageChoiceMode when the count reaches zero. */
MATCH void UI_MessageUpdateChoice(void) {
    StepRoutines2 table = {{UI_MessageNextChoice, UI_MessagePrevChoice}};

    table.steps[g_UIMessageChoiceStep]();
    if (g_UIMessageChoiceTimer != 0xFFFFu) {
        g_UIMessageChoiceTimer -= 1;
    }
    if (g_UIMessageChoiceTimer == 0) {
        g_UIMessageChoiceMode = 0;
    }
}

/* func_801519F8 */
MATCH void UI_MessageNextChoice(void) {
    s8 value;

    value = D_801490BA[0];
    if (value == -2) {
        g_UIMessageChoiceStep = g_UIMessageChoiceStep + 1;
    } else {
        D_801490BA[0] = value - 2;
    }
}

/* Decrements g_UIMessageChoiceStep when the D_801490BA countdown is 2, and steps the countdown up by two otherwise. */
/* func_80151A48 */
MATCH void UI_MessagePrevChoice(void) {
    s8 value;

    value = D_801490BA[0];
    if (value == 2) {
        g_UIMessageChoiceStep = g_UIMessageChoiceStep - 1;
    } else {
        D_801490BA[0] = value + 2;
    }
}

/* FAKE: barrier holds the handler-pointer stores after the ra spill so the prologue store stays in the second slot. */
/* func_80151A98 */
/* Runs the ramp handler that the choice step selects, then counts the choice timer down unless it is 0xFFFF. */
MATCH void UI_MessageChoiceRampRun(void) {
    StepRoutines2 table = {{UI_MessageChoiceRampBegin, UI_MessageChoiceRampStep}};

    table.steps[g_UIMessageChoiceStep]();
    if (g_UIMessageChoiceTimer != 0xFFFFu) {
        g_UIMessageChoiceTimer -= 1;
    }
}

/* func_80151B08 */
/* Raises the request-pending flag and, with no request pending, arms the choice timer and moves to the ramp step. */
MATCH void UI_MessageChoiceRampBegin(void) {
    u16* counter = (u16*)&g_UIWindowChannel;

    *counter |= FRONTEND_FLAG_REQUEST_PENDING;
    if (g_UIMessageChoiceTimer == 0) {
        g_UIMessageChoiceTimer = 1;
        g_UIMessageChoiceStep  = g_UIMessageChoiceStep + 1;
    }
}

/* func_80151B50 */
/* Moves the cue counter by 2 (down in choice mode 2, up otherwise) until it crosses zero, then clears the mode and the pending flag. */
MATCH void UI_MessageChoiceRampStep(void) {
    u16 value;

    if (g_UIMessageChoiceTimer == 0) {
        if (g_UIMessageChoiceMode == 2) {
            value      = D_801490C8 - 2;
            D_801490C8 = value;
            if ((value << 0x10) < 0) {
                D_801490C8            = 0;
                g_UIMessageChoiceMode = 0;
                g_UIWindowChannel &= ~FRONTEND_FLAG_REQUEST_PENDING;
            }
        } else {
            value      = D_801490C8 + 2;
            D_801490C8 = value;
            if ((value << 0x10) > 0) {
                D_801490C8            = 0;
                g_UIMessageChoiceMode = 0;
                g_UIWindowChannel &= ~FRONTEND_FLAG_REQUEST_PENDING;
            }
        }
        g_UIMessageChoiceTimer = 1;
    }
}

#define BOB   (D_801490BA_byte)
#define BLINK (D_801490BB_byte)

/* Steps the menu cursor bob and its blink timer. */
/* func_80151C00 */
MATCH void func_80151C00(void) {
    s8  pos;
    u16 timer;
    u8* step = &g_UIMessageChoiceStep;

    if (*step != 0) {
        if (BOB == 3) {
            *step -= 1;
            return;
        }
        pos = BOB + 1;
    } else {
        if (BOB == -3) {
            *step += 1;
            return;
        }
        pos = BOB - 1;
    }
    /* FAKE: the loop keeps the retail pos register and store order. */
    do {
        BOB = pos;
    } while (0);
    if (g_UIMessageWindow.cue_timer == 0) {
        BLINK += (u8)g_UIMessageWindow.cue_counter;
        switch ((s8)BLINK) {
            case 0:
                g_UIMessageWindow.cue_timer = 15;
                /* FAKE: the barrier keeps the timer load below the cue_timer store. */
                FAKE_BARRIER();
                timer                         = g_UIMessageChoiceTimer;
                g_UIMessageWindow.cue_counter = -1;
                if (timer != 0xFFFF) {
                    /* FAKE: 0xFFFF keeps retail's addu; the u16 store wraps it to timer - 1. */
                    g_UIMessageChoiceTimer = timer + 0xFFFF;
                    if (timer == 0) {
                        g_UIMessageChoiceMode = 0;
                        BLINK                 = 0;
                        BOB                   = 0;
                    }
                }
                break;
            case -10:
                g_UIMessageWindow.cue_timer   = 15;
                g_UIMessageWindow.cue_counter = 1;
                break;
            default:
                g_UIMessageWindow.cue_timer = 3;
                break;
        }
    } else {
        g_UIMessageWindow.cue_timer--;
    }
}

/* func_80151D3C */
/* Runs the shift handler that the choice step selects. */
MATCH void UI_MessageChoiceShiftRun(void) {
    void (*table[2])(void) = {UI_MessageChoiceShiftBegin, UI_MessageChoiceShiftStep};

    table[g_UIMessageChoiceStep]();
}

/* func_80151D8C */
/* Shifts the cue counter left by four, copies the choice timer beside it and moves to the shift step. */
MATCH void UI_MessageChoiceShiftBegin(void) {
    u16* counter;
    u16  value;
    u8   next;

    counter               = (u16*)&D_801490C8;
    next                  = g_UIMessageChoiceStep + 1;
    value                 = *counter << 4;
    *counter              = value;
    D_801490CA            = g_UIMessageChoiceTimer;
    g_UIMessageChoiceStep = next;
}

/* func_80151DCC */
/* Advances the second cue word by the counter and the carry byte by its high byte; once the byte is non-negative it clears it and the choice mode. */
MATCH void UI_MessageChoiceShiftStep(void) {
    u8* bb;
    s16 delta;
    u8  value;

    bb         = D_801490BB;
    value      = bb[0] + (D_801490CA >> 8);
    delta      = D_801490C8;
    bb[0]      = value;
    D_801490CA = D_801490CA + delta;
    if ((s8)value >= 0) {
        bb[0]                 = 0;
        g_UIMessageChoiceMode = 0;
    }
}
