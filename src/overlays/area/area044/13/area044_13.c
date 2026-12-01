/* area044: the overlay's own code, ahead of the first recurring or proven edge. */
#include "area044_13.h"

/* Place the first two work records at the script row's cells; states 0 and 2 clear the vars and flags. */
MATCH static void func_801F2CB0(void) {
    u8  mode;
    u8  index;
    u8  row;
    u8* flags;

    mode = g_GameCellType;
    if (mode == 0 || mode == 2) {
        flags           = g_SceneEventFlags;
        g_ScriptVars[2] = 0;
        g_ScriptVars[3] = 0;
        SYS_ClearFlag(flags, 0x16);
        SYS_ClearFlag(flags, 0x17);
    } else if (mode == 1) {
        index = (g_ScriptVars[3] & 3) * 2;
        row   = (g_ScriptVars[3] & 0x30) >> 3;

        COORD_INT(g_PartyActors[0].pos.x)  = D_801F3FB4[index];
        COORD_FRAC(g_PartyActors[0].pos.x) = COORD_HALF;
        COORD_INT(g_PartyActors[0].pos.y)  = D_801F3FB4[index + 1];
        COORD_FRAC(g_PartyActors[0].pos.y) = COORD_HALF;
        COORD_INT(g_PartyActors[0].pos.z)  = 0x80;
        g_PartyActors[0].interaction_flags |= 0x80;

        COORD_INT(g_PartyActors[1].pos.x)  = D_801F3FBC[row];
        COORD_FRAC(g_PartyActors[1].pos.x) = COORD_HALF;
        COORD_INT(g_PartyActors[1].pos.y)  = D_801F3FBC[row + 1];
        COORD_FRAC(g_PartyActors[1].pos.y) = COORD_HALF;
        COORD_INT(g_PartyActors[1].pos.z)  = 0x80;
        g_PartyActors[1].interaction_flags |= 0x80;
        func_801F2DF4();
    }
}

MATCH void func_801F2DF4(void) {
    u8  state;
    u8  variant;
    u8  i;
    s32 x;
    s32 column;

    state   = g_ScriptVars[3];
    variant = (state & 0x30) >> 4;
    if ((state & 3) == 0) {
        i = 0;
        do {
            x      = i;
            column = x + 0x3C;
            Area_CellSetCode(column, 0xA, 0);
            Area_CellSetCode(column, 0xB, 0);
            x += 0x40;
            Area_CellSetCode(x, 0xA, 0x10);
            Area_CellSetCode(x, 0xB, 0x10);
            Area_CellSetCode(column, 0xE, 0x10);
            Area_CellSetCode(column, 0xF, 0x10);
            i++;
        } while (i < 2);
    } else if ((state & 3) == 1) {
        i = 0;
        do {
            x      = i;
            column = x + 0x40;
            Area_CellSetCode(column, 0xA, 0);
            Area_CellSetCode(column, 0xB, 0);
            x += 0x3C;
            Area_CellSetCode(x, 0xA, 0x10);
            Area_CellSetCode(x, 0xB, 0x10);
            Area_CellSetCode(x, 0xE, 0x10);
            Area_CellSetCode(x, 0xF, 0x10);
            i++;
        } while (i < 2);
    } else {
        i = 0;
        do {
            x      = i;
            column = x + 0x3C;
            Area_CellSetCode(column, 0xE, 0);
            Area_CellSetCode(column, 0xF, 0);
            x += 0x40;
            Area_CellSetCode(x, 0xA, 0x10);
            Area_CellSetCode(x, 0xB, 0x10);
            Area_CellSetCode(column, 0xA, 0x10);
            Area_CellSetCode(column, 0xB, 0x10);
            i++;
        } while (i < 2);
    }
    if (variant == 0) {
        s32 x0;
        s32 column0;

        i = 0;
        do {
            x0      = i;
            column0 = x0 + 0x3E;
            Area_CellSetCode(column0, 0xC, 0);
            Area_CellSetCode(column0, 0xD, 0);
            Area_CellSetCode(column0, 0x8, 0x10);
            Area_CellSetCode(column0, 0x9, 0x10);
            x0 += 0x3A;
            Area_CellSetCode(x0, 0xC, 0x10);
            Area_CellSetCode(x0, 0xD, 0x10);
            i++;
        } while (i < 2);
    } else if (variant == 1) {
        s32 x1;
        s32 column1;

        i = 0;
        do {
            x1      = i;
            column1 = x1 + 0x3E;
            Area_CellSetCode(column1, 0x8, 0);
            Area_CellSetCode(column1, 0x9, 0);
            Area_CellSetCode(column1, 0xC, 0x10);
            Area_CellSetCode(column1, 0xD, 0x10);
            x1 += 0x3A;
            Area_CellSetCode(x1, 0xC, 0x10);
            Area_CellSetCode(x1, 0xD, 0x10);
            i++;
        } while (i < 2);
    } else {
        i = 0;
        do {
            x      = i;
            column = x + 0x3A;
            Area_CellSetCode(column, 0xC, 0);
            Area_CellSetCode(column, 0xD, 0);
            x += 0x3E;
            Area_CellSetCode(x, 0xC, 0x10);
            Area_CellSetCode(x, 0xD, 0x10);
            Area_CellSetCode(x, 0x8, 0x10);
            Area_CellSetCode(x, 0x9, 0x10);
            i++;
        } while (i < 2);
    }
}

/* Starts a party actor walking along a facing; a member already bound to it catches up first. */
MATCH void func_801F318C(u8 facing, u8 actor_index) {
    Actor* actor;
    u8     i;
    s8     slot;
    s32    step_y;

    g_PartyActors[actor_index].vel.x = ((Offset2*)g_FacingStepOffsets)[facing].x >> 2;
    step_y                           = g_FacingStepY[facing * 2];
    g_PartyActors[actor_index].vel.z = 0;
    g_PartyActors[actor_index].timer = 0x20;
    g_PartyActors[actor_index].vel.y = step_y >> 2;
    for (i = 1; i < g_Game.party_size; i++) {
        SELF_SET(&g_Game.members[i]);
        slot = Area_FindOverlappingActor() - 0x1E;
        if (slot != actor_index) {
            continue;
        }
        actor = SELF(Actor);
        if (actor->timer != 0) {
            actor->pos.x.fixed += actor->vel.x * actor->timer;
            actor->pos.y.fixed += actor->vel.y * actor->timer;
            actor->pos.z.fixed += actor->vel.z * actor->timer;
        }
        SELF(Actor)->vel.x       = g_PartyActors[actor_index].vel.x;
        SELF(Actor)->vel.y       = g_PartyActors[actor_index].vel.y;
        SELF(Actor)->vel.z       = g_PartyActors[actor_index].vel.z;
        SELF(Actor)->timer       = 0x20;
        SELF(Actor)->header.mode = 1;
        SELF(Actor)->header.step = 1;
    }
}

/* Sets the flag bit of the trigger record that matches the two cell coordinates and queues its cue. */
MATCH s32 func_801F33A8(s32 x, s32 y) {
    s32 i;
    s32 off;
    u8* mode;
    u8  next_mode;

    i    = 0;
    x    = x & BYTE_MASK;
    y    = y & BYTE_MASK;
    mode = &g_Game.members[0].facing;
    off  = 0;
    for (; i < 4; i++, off += 5) {
        if (x == D_801F3FC4[off] && y == D_801F3FC5[off] && (D_801F3FC6[off] & 0xF) == *mode) {
            break;
        }
    }
    if (i == 4) {
        return 0;
    }
    SYS_ToggleFlag(g_SceneEventFlags, D_801F3FC7[i * 5]);
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0));
    Game_SetScriptActive();
    next_mode              = D_801F3FC8[i * 5];
    g_SceneEventState.step = 0;
    g_SceneEventState.mode = next_mode;
    return 1;
}

#include "menu/save_data.h"
#include "common.h"

/* FAKE: the scene event reads stay on the symbol cells; as record members they moved the schedule. */
MATCH void func_801F34A0(void) {
    u8 state;
    u8 state_type;
    u8 slot;

    state      = g_ScriptVars[3];
    state_type = state & 3;
    slot       = (state & 0x30) >> 4;

    switch (g_SceneEventStep) {
        case 0:
            if (state_type == 0) {
                if (SYS_TestFlag(g_SaveData.scene_event_flags, 0x16) != 0) {
                    func_801F318C(FACING_RIGHT, 0);
                    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 1));
                    g_ScriptVars[3]  = (g_ScriptVars[3] & 0xF0) | 1;
                    g_SceneEventStep = 1;
                    break;
                }
            } else if (state_type == 1) {
                if (SYS_TestFlag(g_SaveData.scene_event_flags, 0x16) == 0) {
                    func_801F318C(FACING_LEFT, 0);
                    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 1));
                    g_ScriptVars[3] &= 0xF0;
                    g_SceneEventStep = 1;
                    break;
                }
            }
            g_SceneEventStep = 10;
            break;

        case 1:
            if (g_PartyActors[0].timer != 0) {
                break;
            }
            func_801F2DF4();
            /* fallthrough */
        case 10: {
            s8* step;

            if (slot == 0) {
                if (SYS_TestFlag(g_SaveData.scene_event_flags, 0x16) != 0) {
                    func_801F318C(FACING_UP, 1);
                    SND_SEPlay((g_SceneEventStep == 1) ? EMI_SE_ID(SND_BANK_AREA, 0x0E) : EMI_SE_ID(SND_BANK_AREA, 1));
                    g_ScriptVars[3]  = (g_ScriptVars[3] & 0x0F) | 0x10;
                    g_SceneEventStep = 11;
                }
            } else if (slot == 1) {
                if (SYS_TestFlag(g_SaveData.scene_event_flags, 0x16) == 0) {
                    func_801F318C(FACING_DOWN, 1);
                    SND_SEPlay((g_SceneEventStep == 1) ? EMI_SE_ID(SND_BANK_AREA, 0x0E) : EMI_SE_ID(SND_BANK_AREA, 1));
                    g_ScriptVars[3] &= 0x0F;
                    g_SceneEventStep = 11;
                }
            }
            step = &g_SceneEventStep;
            if (*step != 11) {
                if (*step == 1) {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 2));
                }
                *step = 20;
            }
        } break;

        case 11:
            if (g_PartyActors[1].timer == 0) {
                func_801F2DF4();
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 2));
                g_SceneEventStep = 20;
            }
            break;

        case 20:
            g_SceneEventMode = SCENE_EVENT_NONE;
            g_SceneEventStep = 0;
            Game_ClearScriptActive();
            break;
    }
}

/* The 4 bytes from 0x801F2C58 to 0x801F2C5C. */
const u8 D_801F2C58[4] = {
    0x00,
    0x00,
    0x00,
    0x00,
};
