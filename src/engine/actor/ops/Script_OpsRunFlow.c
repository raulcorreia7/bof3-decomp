#include "engine/game/00/game_00.h"

/* The message ids of one talk, one per character. */
typedef struct TalkMessageRow {
    u8 ids[11];
} TalkMessageRow;

/* func_801A8F94 */
MATCH u8 Script_OpsRunFlow(ScriptState* state, ScriptStream base, s32 seed) {
    s32       left;
    s32       sel;
    s8        arg_size;
    u8        group;
    AreaLoad* area;

    sel = seed;
    for (;;) {
        group = base[state->cursor] & ACTOR_SCRIPT_GROUP_MASK;
        if (!(group < ACTOR_SCRIPT_GROUP_WALK_FACING_0_1 || group == ACTOR_SCRIPT_GROUP_VAR || group == ACTOR_SCRIPT_GROUP_SOUND))
            break;
        if (group < ACTOR_SCRIPT_GROUP_WALK_FACING_0_1) {
            switch (base[state->cursor]) {
                case ACTOR_SCRIPT_FLOW_JUMP:
                    if ((base[state->cursor + 1] & ACTOR_SCRIPT_TARGET_HI_MASK) == ACTOR_SCRIPT_TARGET_HI_LABEL) {
                        state->cursor = (u16)(base[state->cursor + 1] << 8 | base[state->cursor + 2]);
                        state->cursor = Script_FindLabel(state, (u8)state->cursor, base);
                    } else {
                        state->cursor += (u16)(base[state->cursor + 1] << 8 | base[state->cursor + 2]);
                    }
                    break;
                case ACTOR_SCRIPT_FLOW_LOOP:
                    if (state->count != 0) {
                        if (--state->count == 0) {
                            state->cursor += 3;
                            break;
                        }
                        state->cursor += (s8)base[state->cursor + 1];
                    } else {
                        state->count = base[state->cursor + 2];
                        state->cursor += (s8)base[state->cursor + 1];
                    }
                    break;
                case ACTOR_SCRIPT_FLOW_IF_VAR_EQUALS:
                    left = base[state->cursor + 1];
                    goto if_equal;
                case ACTOR_SCRIPT_FLOW_IF_VARS_EQUAL:
                    left = Script_ReadValue(base[state->cursor + 1]);
                if_equal:
                    if (Script_ReadValue(base[state->cursor + 2]) == left)
                        state->cursor = (u16)((base + state->cursor)[3] << 8 | (base + state->cursor)[4]);
                    else
                        state->cursor = (u16)((base + state->cursor)[5] << 8 | (base + state->cursor)[6]);
                    state->cursor = Script_FindLabel(state, (u8)state->cursor, base);
                    break;
                case ACTOR_SCRIPT_FLOW_IF_VAR_LESS:
                    left = base[state->cursor + 1];
                    goto if_less;
                case ACTOR_SCRIPT_FLOW_IF_VARS_LESS:
                    left = Script_ReadValue(base[state->cursor + 1]);
                if_less:
                    if (Script_ReadValue(base[state->cursor + 2]) < left)
                        state->cursor = (u16)((base + state->cursor)[3] << 8 | (base + state->cursor)[4]);
                    else
                        state->cursor = (u16)((base + state->cursor)[5] << 8 | (base + state->cursor)[6]);
                    state->cursor = Script_FindLabel(state, (u8)state->cursor, base);
                    break;
                case ACTOR_SCRIPT_FLOW_IF_VAR_MASK:
                    left = base[state->cursor + 1];
                    goto if_mask;
                case ACTOR_SCRIPT_FLOW_IF_VARS_MASK:
                    left = Script_ReadValue(base[state->cursor + 1]);
                if_mask:
                    if (Script_ReadValue(base[state->cursor + 2]) & left)
                        state->cursor = (u16)((base + state->cursor)[3] << 8 | (base + state->cursor)[4]);
                    else
                        state->cursor = (u16)((base + state->cursor)[5] << 8 | (base + state->cursor)[6]);
                    state->cursor = Script_FindLabel(state, (u8)state->cursor, base);
                    break;
                case ACTOR_SCRIPT_FLOW_CALL_AREA_SCRIPT:
                    area = g_AreaLoads[g_GameAreaId];
                    ((AreaScriptCallback*)area->unk_3C)[(base + state->cursor)[1]](area);
                    sel = SELF(Actor)->direction;
                    state->cursor += 2;
                    break;
                case ACTOR_SCRIPT_FLOW_SKIP:
                    state->cursor += 2;
                    break;
                case ACTOR_SCRIPT_FLOW_END:
                    state->cursor = 0;
                    break;
                case ACTOR_SCRIPT_FLOW_SHOW_BATTLERS:
                    if (base[state->cursor + 1] != 0)
                        Party_BattlersShow();
                    else
                        Party_BattlersHide();
                    state->cursor += 2;
                    break;
                case ACTOR_SCRIPT_FLOW_SET_POSITION:
                    if (Actor_GetOwner() == 2) {
                        COORD_INT(g_PartyPos.x)  = (base + state->cursor)[1];
                        COORD_FRAC(g_PartyPos.x) = ((base + state->cursor)[2] != 0) << 0xF;
                        COORD_INT(g_PartyPos.y)  = (base + state->cursor)[3];
                        COORD_FRAC(g_PartyPos.y) = ((base + state->cursor)[4] != 0) << 0xF;
                        g_ScrollHeight           = Area_HeightSample(g_PartyPos.x.fixed, g_PartyPos.y.fixed);
                        sel                      = 0xFF;
                    } else {
                        COORD_INT(SELF(Actor)->pos.x)  = (base + state->cursor)[1];
                        COORD_FRAC(SELF(Actor)->pos.x) = ((base + state->cursor)[2] != 0) << 0xF;
                        COORD_INT(SELF(Actor)->pos.y)  = (base + state->cursor)[3];
                        COORD_FRAC(SELF(Actor)->pos.y) = ((base + state->cursor)[4] != 0) << 0xF;
                        COORD_INT(SELF(Actor)->pos.z)  = Area_HeightSample(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed);
                    }
                    state->cursor += 5;
                    break;
                case ACTOR_SCRIPT_FLOW_RUN_SCRIPT:
                    left = base[state->cursor + 1];
                    goto run_script;
                case ACTOR_SCRIPT_FLOW_RUN_TALK_SCRIPT:
                    left = ((TalkMessageRow*)s_TalkMessageIds)[base[state->cursor + 1]].ids[g_GameState->chr.character_id];
                run_script:
                    state->flags |= 0x40;
                    SELF(Actor)->option_flags |= ACTOR_OPT_ROUTE_LOCKED;
                    if ((base[state->cursor + 3] & 1) != 0)
                        SELF(Actor)->header.flags |= ACTOR_FLAG_STEP_MOVE;
                    else
                        SELF(Actor)->header.flags &= ~ACTOR_FLAG_STEP_MOVE;
                    SELF(Actor)->mirror = base[state->cursor + 2];
                    if ((base[state->cursor + 3] & 2) != 0) {
                        Script_Begin((u8)(left & BYTE_MASK), base[state->cursor + 4]);
                        state->cursor += 1;
                    } else {
                        Script_Select((u8)(left & BYTE_MASK));
                    }
                    state->cursor += 4;
                    break;
            }
        } else if (group == ACTOR_SCRIPT_GROUP_VAR) {
            arg_size = D_801821C0[base[state->cursor] & 3](base + state->cursor);
            if (arg_size < 0)
                break;
            state->cursor += arg_size + 1;
        } else {
            Script_OpsRunSound(state, base);
            state->cursor += 1;
        }
    }
    return sel;
}
