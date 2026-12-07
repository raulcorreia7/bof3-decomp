/* area049: one source file; the bytes show no boundary inside this image. */
#include "area049_14.h"

/* func_801F2C04 */
MATCH static void Area_AnswerPickMessageFlag59(void) {
    s8 sel;

    sel                = g_UIMessageChoice;
    g_UIMessageRequest = D_801F5CD4[sel];
    if (sel == 0) {
        SYS_SetFlag(g_SceneFlags, 59);
    }
}

/* func_801F2C54 */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/UI_MessageAnswerSetFromAnswerMessages.inc.c"

/* func_801F2C80 */
MATCH static void Area_MoveEventFlag2To3(void) {
    SYS_ClearFlag(g_SceneEventFlags, 2U);
    SYS_SetFlag(g_SceneEventFlags, 3U);
}

void Area_MoveEventFlag2To3(void); /* extern */

/* func_801F2CC0 */
MATCH static s32 Area_TestEntryTrigger(s32 entry_x) {
    if ((entry_x == TO_COORD(77) + COORD_HALF) && (g_GameCellType == 0)) {
        Area_MoveEventFlag2To3();
    }
    return 0;
}

#include "overlays/area/shared/Area_FindTriggerBox.h"

/* func_801F2D00 */
MATCH static s32 Area_TestTriggerBoxes(u8 member) {
    AREA_FIND_TRIGGER_BOX_WHILE(member, D_801F5C08, 7);
}

MATCH void func_801F2DCC(void) {
    PartyMember* saved;
    PartyMember* record;
    u32          index;
    s32          i;
    u8           bounds;
    u8           type;
    u16          one;

    if (g_GameStateIndex == GAME_REQUEST_AREA_CHANGE && g_GameAreaId != g_GameEntryAreaId) {
        Area_MoveEventFlag2To3();
        return;
    }

    g_GameFlags &= 0xDFFF;
    saved = SELF(PartyMember);
    i     = 0;
    if (g_PartySize != 0) {
        do {
            one         = 1;
            index       = i & BYTE_MASK;
            record      = &g_Game.members[index];
            g_GameState = record;
            SELF_SET(record);
            if (SYS_TestFlag(&g_Scenario2Flags[0x38], 0x25) != 0 || SYS_TestFlag(&g_Scenario2Flags[0x18], 0x3A) != 0 || (bounds = Area_TestTriggerBoxes((u8)index)) == 0xFF) {
                if (((saved->param.vars >> index) & 1) != 0) {
                    /* FAKE: the loop weight lifts the mask 1 over the flag table base in the allocator (s3 above s4); pure C best 10 rows. */
                    do {
                        do {
                            do {
                                do {
                                    saved->param.vars &= ~(one << index);
                                    g_AreaWalkFlags &= ~(one << index);
                                } while (0);
                            } while (0);
                        } while (0);
                    } while (0);
                }
                goto next_record;
            }
            if (((saved->param.vars >> index) & 1) == 0) {
                if ((((g_GameFlags | g_AreaWalkFlags) >> index) & 1) != 0) {
                    goto next_record;
                }
                g_GameState->u.field.counter.unsigned_value = 2;
                SELF(PartyMember)->arg.count                = 0;
                saved->param.vars |= (one << index);
                g_AreaWalkFlags |= (one << index);
                SELF(PartyMember)->facing = D_801F5C0C[bounds * 6];
                if (SYS_TestFlag(&g_Scenario2Flags[0x90], D_801F5C0D[bounds * 6]) != 0) {
                    SELF(PartyMember)->facing ^= 4;
                }
                Script_Request(SELF(PartyMember)->facing);
                goto next_record;
            }
            if (SELF(PartyMember)->arg.count == 0) {
                Area_SetWalkVelocity();
                if (index == 0) {
                    Area_ScrollUpdateWalk();
                }
            } else {
                type = D_801F5C08[bounds * 6 + 4];
                if (SYS_TestFlag(&g_Scenario2Flags[0x90], D_801F5C0D[bounds * 6]) != 0) {
                    type ^= 4;
                }
                if (SELF(PartyMember)->facing != type) {
                    SELF(PartyMember)->facing    = type;
                    SELF(PartyMember)->vars[0]   = -SELF(PartyMember)->vars[0];
                    SELF(PartyMember)->vars[1]   = -SELF(PartyMember)->vars[1];
                    SELF(PartyMember)->vars[2]   = -SELF(PartyMember)->vars[2];
                    SELF(PartyMember)->arg.count = 8 - SELF(PartyMember)->arg.count;
                }
            }
            Actor_MovementUpdate();
            SELF(PartyMember)->arg.count--;
            Script_AnimStepLoop();
            g_GameFlags |= 0x2000;
        next_record:
            i++;
        } while ((u32)(i & BYTE_MASK) < g_PartySize);
    }

    if (g_GameStateIndex == GAME_REQUEST_AREA_CHANGE) {
        g_GameFlags &= 0xDFFF;
    }

    SELF_SET(saved);
}

MATCH s32 func_801F3194(s32 x, s32 y) {
    s32 i;
    s32 off;
    u8* mode;

    i    = 0;
    x    = x & BYTE_MASK;
    y    = y & BYTE_MASK;
    mode = &g_Game.members[0].facing;
    off  = 0;
    for (; i < 9; i++, off += 4) {
        if (x == D_801F5CDC[off] && y == D_801F5CDD[off] && D_801F5CDE[off] == *mode) {
            break;
        }
    }
    if (i == 9) {
        return 0;
    }
    if (SYS_TestFlag(g_SceneEventFlags, 0x1C) != 0) {
        return 0;
    }
    SYS_ToggleFlag(g_SceneEventFlags, D_801F5CDF[i * 4]);
    Scene_StartToggleLock(0xF);
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 2));
    return 1;
}

/* func_801F3288 */
MATCH static void Area_SetSceneFlag63(void) {
    SYS_SetFlag(g_SceneFlags, 63U);
}

/* func_801F32B0 */
MATCH static void Area_ClearCellCodes(void) {
    Area_CellSetCode(41, 91, 0);
    Area_CellSetCode(42, 91, 0);
    Area_CellSetCode(43, 91, 0);
    Area_CellSetCode(41, 92, 0);
    Area_CellSetCode(42, 92, 0);
    Area_CellSetCode(43, 92, 0);
}

/* func_801F3328 */
MATCH static void Area_SetCellCodes(void) {
    Area_CellSetCode(41, 91, 192);
    Area_CellSetCode(42, 91, 192);
    Area_CellSetCode(43, 91, 192);
    Area_CellSetCode(41, 92, 161);
    Area_CellSetCode(42, 92, 161);
    Area_CellSetCode(43, 92, 161);
}

MATCH static void func_801F33A0(void) {
    if (g_PartyFieldOrder[1] == CHAR_ID_REI) {
        g_ScriptVars[1] = 1;
    }
}

MATCH static void func_801F33C4(void) {
    if (g_PartyFieldOrder[2] == CHAR_ID_REI) {
        g_ScriptVars[2] = 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_AddCameraOffsetY20.inc.c"

#include "overlays/area/shared/Area_SubCameraOffsetY20.inc.c"

#include "overlays/area/shared/Area_ResetCameraOffsetY.inc.c"

/* Area_ClaimPartySlot0Type4 */
/* Area_ClaimPartySlot0Type4 */
/* func_801F3454 */
MATCH static void Area_ClaimPartySlot0Type4(void) {
    Area_ClaimPartyActor(0, D_801F398C, 4);
}

/* Area_ClaimPartySlot1Type4 */
/* Area_ClaimPartySlot1Type4 */
/* func_801F34D4 */
MATCH static void Area_ClaimPartySlot1Type4(void) {
    Area_ClaimPartyActor(1, D_801F398C, 4);
}

/* Area_ClaimPartySlot2Type4 */
/* Area_ClaimPartySlot2Type4 */
/* func_801F3554 */
MATCH static void Area_ClaimPartySlot2Type4(void) {
    Area_ClaimPartyActor(2, D_801F398C, 4);
}

/* func_801F35D4 */
MATCH static void Area_ClearCellCodes_801F35D4(void) {
    Area_CellSetCode(11, 85, 0);
    Area_CellSetCode(12, 85, 0);
}

/* func_801F360C */
MATCH static void Area_SpawnSparksForMomo(void) {
    SpawnedActor* actor_slot;
    s32           actor_index;

    if (g_Game.members[0].chr.character_id == CHAR_ID_MOMO) {
        actor_index = Actor_FindFreeSpawned() & BYTE_MASK;
        if (actor_index != GAME_NONE) {
            actor_slot               = &g_SpawnedActors[actor_index];
            actor_slot->header.flags = ACTOR_FLAG_IN_USE;
            actor_slot->type         = 0x6C;
        }
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x09));
        g_CurrentActor->interaction_flags &= ~ACTOR_INTERACTION_PENDING;
        Area_CellSetCode(11, 85, 0xC0);
        Area_CellSetCode(12, 85, 0xC0);
        g_ScenarioState.step     = 4;
        *g_ScriptVars            = 0;
        g_ScenarioState.sub_step = 0x1E;
        return;
    }
    g_CurrentActor->interaction_flags &= ~ACTOR_INTERACTION_PENDING;
}

/* func_801F36F8 */
MATCH static void Area_DoNothing(void) {
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_SubCameraOffsetY4.inc.c"

#include "overlays/area/shared/Area_AddCameraOffsetY4.inc.c"

#include "overlays/area/shared/Area_ResetCameraOffsetYStatements.inc.c"

/* func_801F3750 */
MATCH static void Area_ResetCameraOffsetY_801F3750(void) {
    AREA_RESET_CAMERA_OFFSET_Y();
}

/* Area_ClaimPartySlot2Type3 */
/* Area_ClaimPartySlot2Type3 */
/* func_801F376C */
MATCH static void Area_ClaimPartySlot2Type3(void) {
    Area_ClaimPartyActor(2, D_801F398C, 3);
}

/* func_801F37EC */
MATCH static void Area_ClearCellCodeBlock(void) {
    Area_CellSetCode(77, 34, 0);
    Area_CellSetCode(77, 35, 0);
    Area_CellSetCode(77, 36, 0);
    Area_CellSetCode(77, 37, 0);
    Area_CellSetCode(78, 34, 0);
    Area_CellSetCode(78, 35, 0);
    Area_CellSetCode(78, 36, 0);
    Area_CellSetCode(78, 37, 0);
}

/* Area_ConfirmInteract */
/* Area_ConfirmInteract */
/* func_801F3884 */
MATCH static void Area_ConfirmInteract(void) {
    AREA_INTERACT_CONFIRM(5);
}

/* Area_ConfirmInteract_801F3908 */
/* Area_ConfirmInteract_801F3908 */
/* func_801F3908 */
MATCH static void Area_ConfirmInteract_801F3908(void) {
    AREA_INTERACT_CONFIRM(6);
}
