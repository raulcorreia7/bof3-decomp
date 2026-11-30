#include "engine/game/00/game_00.h"

/* func_801AA470 */
/* Runs one wait or camera opcode. */
MATCH u8 Script_OpsRunWait(ScriptState* state, ScriptStream base, u8 value) {
    u8*       cmd;
    u8        frames;
    u16       pc;
    u32       index;
    AreaLoad* area;

    switch (base[state->cursor]) {
        case ACTOR_SCRIPT_WAIT_SNAP_PARTY_TO_SCROLL:
            g_PartyX       = g_AreaScrollTargetX;
            g_PartyY       = g_AreaScrollTargetY;
            g_ScrollHeight = Area_HeightSample(g_PartyX, g_PartyY);
            return value;
        case ACTOR_SCRIPT_WAIT_PLAY_CUE_ON_SCRIPT:
            if (g_GameStateIndex != GAME_REQUEST_BATTLE) {
                pc                        = Actor_ReadState();
                SPAD(0u)->cells.halves[0] = pc;
                if (SELF(Actor)->script_pc != pc) {
                    cmd = base + state->cursor;
                    if (pc == cmd[3])
                        Actor_PlayCueByDistance(cmd[1] << 8 | cmd[2], cmd[4]);
                }
            }
            state->cursor += 4;
            break;
        case ACTOR_SCRIPT_WAIT_TOGGLE_ROUTE_STEP:
            SELF(Actor)->option_flags ^= 0x40;
            if (SELF(Actor)->option_flags & 0x40)
                SELF(Actor)->unk_48 = 0;
            else
                SELF(Actor)->unk_48 = 1;
            break;
        case ACTOR_SCRIPT_WAIT_TOGGLE_NO_TARGET:
            SELF(Actor)->option_flags ^= ACTOR_OPT_NO_TARGET;
            break;
        case ACTOR_SCRIPT_WAIT_SET_PARTY_SLOT_MOVE:
            g_ScratchPad.cells.bytes[1] = g_CurrentActor - g_PartyActors;
            if (g_ScratchPad.cells.bytes[1] >= 5)
                g_ScratchPad.cells.bytes[1] = 4;
            frames = (base + state->cursor)[7];
            if (frames != 0) {
                g_ActorTurnRamps[g_ScratchPad.cells.bytes[1]].frames_z = g_ActorTurnRamps[g_ScratchPad.cells.bytes[1]].frames_xy = frames;
                g_ActorTurnRamps[g_ScratchPad.cells.bytes[1]].delta.z = (s16)((base + state->cursor)[5] << 8 | (base + state->cursor)[6]) / g_ActorTurnRamps[g_ScratchPad.cells.bytes[1]].frames_z;
                g_ActorTurnRamps[g_ScratchPad.cells.bytes[1]].delta.y = (s16)((base + state->cursor)[3] << 8 | (base + state->cursor)[4]) / g_ActorTurnRamps[g_ScratchPad.cells.bytes[1]].frames_z;
                g_ActorTurnRamps[g_ScratchPad.cells.bytes[1]].delta.x = (s16)((base + state->cursor)[1] << 8 | (base + state->cursor)[2]) / g_ActorTurnRamps[g_ScratchPad.cells.bytes[1]].frames_z;
            } else {
                SELF(Actor)->angle.z = (s16)((base + state->cursor)[5] << 8 | (base + state->cursor)[6]);
                SELF(Actor)->angle.y = (s16)((base + state->cursor)[3] << 8 | (base + state->cursor)[4]);
                SELF(Actor)->angle.x = (s16)((base + state->cursor)[1] << 8 | (base + state->cursor)[2]);
            }
            state->flags |= 8;
            state->cursor += 7;
            break;
        case ACTOR_SCRIPT_WAIT_WAIT_PARTY_SLOT_MOVE:
            D_1F800001 = g_CurrentActor - g_PartyActors;
            index      = D_1F800001;
            if (index < 4) {
                if (g_ActorTurnRamps[index].frames_z + g_ActorTurnRamps[index].frames_xy == 0)
                    return value;
                state->cursor--;
            }
            break;
        case ACTOR_SCRIPT_WAIT_TOGGLE_PARTY_SLOT:
            g_ScratchPad.cells.bytes[1] = g_CurrentActor - g_PartyActors;
            if ((s8)g_ScratchPad.cells.bytes[1] < 0)
                g_ScratchPad.cells.bytes[1] = 4;
            g_ActorTurnRamps[(s8)g_ScratchPad.cells.bytes[1]].flags ^= 1;
            break;
        case ACTOR_SCRIPT_WAIT_SET_UNK_06:
            state->callback_index = (base + state->cursor)[1];
            state->cursor += 1;
            break;
        case ACTOR_SCRIPT_WAIT_UNLOCK_SCROLL:
            g_GameFlags &= ~GAME_FLAG_SCROLL_LOCK;
            state->flags |= 8;
            break;
        case ACTOR_SCRIPT_WAIT_WAIT_MESSAGE:
            if (g_GameStateIndex != GAME_REQUEST_MESSAGE)
                return value;
            state->cursor--;
            break;
        case ACTOR_SCRIPT_WAIT_WAIT_WINDOW_EFFECT:
            if (!WINDOW_EFFECT_BUSY())
                return value;
            state->cursor--;
            break;
        case ACTOR_SCRIPT_WAIT_MOVE_AND_SET_CELL_PALETTE:
            Actor_ApplyVelocity();
            COORD_INT(SELF(Actor)->pos.z) = Area_HeightSample(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed);
            /* fallthrough */
        case ACTOR_SCRIPT_WAIT_SET_CELL_PALETTE:
            Area_CellSetPalette(COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.y));
            return value;
        case ACTOR_SCRIPT_WAIT_CLEAR_CELL_PALETTE:
            Area_CellClearPalette(COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.y));
            return value;
        case ACTOR_SCRIPT_WAIT_CALL_AREA_SCRIPT:
            area = g_AreaLoads[g_GameAreaId];
            ((AreaScriptCallback*)area->unk_3C)[(base + state->cursor)[1]](area);
            value = SELF(Actor)->direction;
            state->cursor += 1;
            break;
        case ACTOR_SCRIPT_WAIT_WAIT_BATTLE:
            if (g_GameStateIndex != GAME_REQUEST_BATTLE)
                return value;
            state->cursor--;
            break;
    }
    return value;
}
