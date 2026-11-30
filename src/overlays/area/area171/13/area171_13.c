/* area171: one source file; the bytes show no boundary inside this image. */
#include "area171_13.h"

/* func_801F2C5C */
MATCH static void Area_RunStep(void) {
    SYS_DISPATCH_BYTE(D_801F3F5C, SELF(Actor)->header.step);
}

/* func_801F2CA0 */
MATCH static void Area_StartEntryCell(void) {
    Actor* work;
    Actor* cell;
    Actor* actor;
    u16*   point;
    s32    entry;
    s32    pair;
    s32    height;
    s32    z;

    work                   = SELF(Actor);
    entry                  = COORD_INT(work->pos.x);
    pair                   = entry * 2;
    COORD_INT(work->pos.x) = AREA_PAYLOAD_FIELD(D_801F3F5C, u8, 0x20, pair);
    COORD_INT(work->pos.y) = AREA_PAYLOAD_FIELD(D_801F3F5C, u8, 0x21, pair);
    height                 = Area_HeightSample(work->pos.x.fixed, work->pos.y.fixed);

    z                      = -height / 2;
    point                  = (u16*)&D_801F3F5C[0x14 + pair];
    cell                   = SELF(Actor);
    COORD_INT(cell->pos.z) = z - *point;
    cell->sort_key         = *point;
    cell->vel.x            = (s32)(AREA_PAYLOAD_FIELD(D_801F3F5C, u8, 0x1C, entry) << 24);
    cell->header.step += 1;
    cell->screen_y = 0;

    actor = SELF(Actor);
    if (abs(g_Game.members[0].pos.x.fixed - (TO_COORD(COORD_INT(actor->pos.x) + 1) | COORD_HALF)) <= COORD_HALF) {
        if (abs(g_Game.members[0].pos.y.fixed - TO_COORD(COORD_INT(actor->pos.y))) <= TO_COORD(1) || abs(g_Game.members[0].pos.y.fixed - TO_COORD(COORD_INT(actor->pos.y) + 1)) <= TO_COORD(1)) {
            actor->screen_y    = 0xC0;
            actor->header.step = 3;
        }
    }

    Area_DrawEntryCellQuads(1);
}

MATCH void Area_PlantDoorWait(void) {
    if (abs(g_Game.members[0].pos.x.fixed - (TO_COORD((s32)COORD_INT(SELF(Actor)->pos.x) + 1) | COORD_HALF)) <= COORD_HALF) {
        if (abs(g_Game.members[0].pos.y.fixed - ((s32)COORD_INT(SELF(Actor)->pos.y) << 16)) <= TO_COORD(1) ||
            abs(g_Game.members[0].pos.y.fixed - TO_COORD((s32)COORD_INT(SELF(Actor)->pos.y) + 1)) <= TO_COORD(1)) {
            if (g_GameStateIndex == GAME_REQUEST_IDLE) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0));
            }
            SELF(Actor)->header.step++;
        }
    }
    Area_DrawEntryCellQuads(1);
}

/* Draft matches; shared slide body needs typed origin and update. */
MATCH static void Area_PlantDoorOpen(void) {
    u16 screen_y;

    screen_y              = SELF(Actor)->screen_y + 0x10;
    SELF(Actor)->screen_y = screen_y;
    if ((s16)screen_y >= 0xC0) {
        SELF(Actor)->header.step += 1;
    }
    Area_DrawEntryCellQuads(0);
}

MATCH static void func_801F2F5C(void) {
    Actor* work;

    work = SELF(Actor);
    if (abs(g_Game.members[0].pos.x.fixed - (TO_COORD((s32)COORD_INT(work->pos.x) + 1) | COORD_HALF)) > TO_COORD(2)) {
        goto advance;
    }
    if (abs(g_Game.members[0].pos.y.fixed - ((s32)COORD_INT(work->pos.y) << 16)) <= TO_COORD(2)) {
        return;
    }
    if (abs(g_Game.members[0].pos.y.fixed - TO_COORD((s32)COORD_INT(work->pos.y) + 1)) <= TO_COORD(2)) {
        return;
    }
advance:
    work->header.step++;
}

MATCH static void Area_PlantDoorClose(void) {
    Actor* work;

    work = SELF(Actor);
    work->screen_y -= 0x10;
    if (work->screen_y <= 0) {
        if (g_GameStateIndex == GAME_REQUEST_IDLE) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 1));
        }
        SELF(Actor)->header.step = 1;
    }
    Area_DrawEntryCellQuads(0);
}

/* Draws the entry cell's two quads along the floor. */
/* func_801F3070 */
MATCH void Area_DrawEntryCellQuads(s32 sample_ground) {
    POLY_FT4* prim;
    long      depth;
    long      flag;
    void*     xy0;
    void*     xy1;
    void*     xy2;
    void*     xy3;
    s32       i;
    s32       x;
    s32       y;
    s32       far_y;
    s32       far_row;
    s32       tpage;
    s32       row_offset;

    x                         = ((COORD_INT(SELF(Actor)->pos.x) - 0x80) << 7) + 0x40;
    g_ScratchPadVectors[0].vx = g_ScratchPadVectors[1].vx = g_ScratchPadVectors[2].vx = g_ScratchPadVectors[3].vx = x;

    tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_FIELD_SCENE, tpage);

    for (i = 0; i < 2; i++) {
        prim = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(prim);
        SetShadeTex(prim, 0);
        /* FAKE: keeps the step load unsigned until the multiply (26 rows with plain C). */
        row_offset                = (u16)SELF(Actor)->screen_y * (s8)FAKE_VOLATILE(u8, D_801F3F84[i]) + 0x40;
        y                         = ((COORD_INT(SELF(Actor)->pos.y) - 0x7F) << 7) + row_offset;
        g_ScratchPadVectors[0].vy = g_ScratchPadVectors[2].vy = y;

        /* FAKE: keeps the second step load unsigned until the multiply (26 rows with plain C). */
        row_offset                = (u16)SELF(Actor)->screen_y * (s8)FAKE_VOLATILE(u8, D_801F3F84[i]) - 0x40;
        far_y                     = ((COORD_INT(SELF(Actor)->pos.y) - 0x80) << 7) + row_offset;
        g_ScratchPadVectors[1].vy = g_ScratchPadVectors[3].vy = far_y;

        if (sample_ground != 0) {
            x = g_ScratchPadVectors[0].vx;
            x += 0x4000;
            x <<= 9;
            y <<= 16;
            y >>= 16;
            y += 0x4000;
            y <<= 9;
            g_ScratchPadVectors[0].vz = -Area_HeightSample(x, y) / 2 - COORD_INT(SELF(Actor)->pos.z) - 0x180;
            g_ScratchPadVectors[2].vz = -Area_HeightSample(x, y) / 2 - COORD_INT(SELF(Actor)->pos.z);
            y                         = g_ScratchPadVectors[1].vx;
            y += 0x4000;
            y <<= 9;
            far_row                   = g_ScratchPadVectors[1].vy;
            g_ScratchPadVectors[1].vz = -Area_HeightSample(y, (far_row + 0x4000) << 9) / 2 - COORD_INT(SELF(Actor)->pos.z) - 0x180;
            g_ScratchPadVectors[3].vz = -Area_HeightSample(y, (far_row + 0x4000) << 9) / 2 - COORD_INT(SELF(Actor)->pos.z);
        } else {
            g_ScratchPadVectors[0].vz = g_ScratchPadVectors[1].vz = SELF(Actor)->sort_key - 0x180;
            g_ScratchPadVectors[2].vz = g_ScratchPadVectors[3].vz = SELF(Actor)->sort_key;
        }
        xy0 = &prim->x0;
        xy1 = &prim->x1;
        xy2 = &prim->x2;
        xy3 = &prim->x3;
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], &g_ScratchPadVectors[3], xy0, xy1, xy2, xy3, &depth, &flag);
        Area_ApplyTileToQuad((SELF(Actor)->vel.x | (0x169 << 16)) | (0x130 - i), prim, 1);
        GFX_AddPrim(GFX_LAYER_FIELD_SCENE, sizeof(POLY_FT4));
    }
}

MATCH void Area_PlantPulseDraw(void) {
    POLY_F4* prim;
    s32      mode;

    mode = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_EFFECT, mode);
    prim = GFX_CURSOR(POLY_F4);
    SetPolyF4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    setXY4(prim, 0, 0, SCREEN_WIDTH, 0, 0, SCREEN_HEIGHT, SCREEN_WIDTH, SCREEN_HEIGHT);
    setRGB0(prim, 0, 0x30, D_801F3F88[SELF(Actor)->header.step] * 8);
    GFX_AddPrim(GFX_LAYER_EFFECT, sizeof(POLY_F4));
    if ((g_FrameCount & 7) == 0) {
        SELF(Actor)->header.step = (SELF(Actor)->header.step + 1) & 3;
    }
}

/* func_801F34F8 */
MATCH static void Area_AnswerStartInn(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_IDLE()) {
        Scene_StartEvent(SCENE_EVENT_INN, 5);
        g_SceneEventState.selection = 0xFF;
    }
}

MATCH static void func_801F3558(void) {
    u8* state;

    g_CurrentActor->interaction_flags &= 0xFE;

    if (g_Game.members[0].chr.character_id == CHAR_ID_MOMO) {
        state = &g_Characters[5].equip.weapon;
        if (*state != 0x4B) {
            return;
        }
        SYS_SetFlag(state + 0x27E, 115);
        func_801A4BC0(2, 33, 0xC0);
        func_801A4BC0(2, 34, 0xC0);
        func_801A4BC0(3, 33, 0);
        func_801A4BC0(3, 34, 0);
        g_CurrentActor->unk_7E += 1;
    }

    if (g_Game.members[0].chr.character_id == CHAR_ID_RYU_ADULT) {
        Scene_StartEvent(0x30, 0xA);
    }
}

MATCH static void func_801F3650(void) {
    s32 index;

    index = func_8019601C() & 0xFF;
    if (index != 0xFF) {
        g_SpawnedActors[index].header.flags = 1;
        g_SpawnedActors[index].type         = 0x92;
        g_SpawnedActors[index].screen_y     = -30;
        g_SpawnedActors[index].unk_29       = 6;
        g_SpawnedActors[index].screen_x     = 0;
        g_SpawnedActors[index].link         = g_CurrentActor - g_Actors;
    }
    func_801A4BC0(2, 0x21, 0x89);
    func_801A4BC0(2, 0x22, 0x89);
    func_801A4BC0(3, 0x21, 0x89);
    func_801A4BC0(3, 0x22, 0x89);
}

/* func_801F3764 */
MATCH static void Area_ClearCellEventFlag(void) {
    if (g_GameCellType != 3) {
        SYS_ClearFlag(g_SceneEventFlags, 116);
    }
}

#include "overlays/area/shared/Area_FindTriggerBox.h"

MATCH static u8 func_801F379C(u8 member) {
    AREA_FIND_TRIGGER_BOX_FOR(member, D_801F4188, 2);
}

MATCH void func_801F3868(void) {
    PartyMember* saved;
    PartyMember* record;
    u32          index;
    s32          i;
    u8           bounds;
    u8           type;

    g_GameFlags &= 0xDFFF;
    saved = SELF(PartyMember);
    i     = 0;
    if (g_PartySize != 0) {
        do {
            index       = i & 0xFF;
            record      = &g_Game.members[index];
            g_GameState = record;
            SELF_SET(record);
            if ((bounds = func_801F379C((u8)index)) == 0xFF) {
                if (((saved->param.work >> index) & 1) != 0) {
                    saved->param.work &= ~BIT(index);
                    g_AreaWalkFlags &= ~BIT(index);
                }
                goto next_record;
            }
            if (((saved->param.work >> index) & 1) == 0) {
                if ((((g_GameFlags | g_AreaWalkFlags) >> index) & 1) != 0) {
                    goto next_record;
                }
                saved->param.work |= BIT(index);
                g_AreaWalkFlags |= BIT(index);
                g_GameState->u.field.counter.unsigned_value = 2;
                SELF(PartyMember)->arg.count                = 0;
                SELF(PartyMember)->facing                   = D_801F4188[bounds].unk_04;
                Script_Request(SELF(PartyMember)->facing);
                goto next_record;
            }
            if (SELF(PartyMember)->arg.count == 0) {
                func_801C2538();
                if (index == 0) {
                    func_801C2710();
                }
            } else {
                type = D_801F4188[bounds].unk_04;
                if (SELF(PartyMember)->facing != type) {
                    SELF(PartyMember)->facing    = type;
                    SELF(PartyMember)->work[0]   = -SELF(PartyMember)->work[0];
                    SELF(PartyMember)->work[1]   = -SELF(PartyMember)->work[1];
                    SELF(PartyMember)->work[2]   = -SELF(PartyMember)->work[2];
                    SELF(PartyMember)->arg.count = 8 - SELF(PartyMember)->arg.count;
                }
            }
            func_801B0DFC();
            SELF(PartyMember)->arg.count--;
            Script_AnimStepLoop();
            g_GameFlags |= 0x2000;
        next_record:
            i++;
        } while ((u32)(i & 0xFF) < g_PartySize);
    }
    if (g_GameStateIndex == GAME_REQUEST_AREA_CHANGE) {
        g_GameFlags &= 0xDFFF;
    }
    SELF_SET(saved);
}

MATCH void Area_PlantHealPartyEvent(void) {
    switch (g_SceneEventState.step) {
        case 0:
            if (g_GameCellType == 3) {
                UI_ModeSet(UI_MODE_WHITE_OUT);
                g_SceneEventState.step = 1;
            } else {
                Game_ClearScriptActive();
                g_SceneEventState.mode = SCENE_EVENT_NONE;
                g_SceneEventState.step = 0;
            }
            break;
        case 1:
            if (!WINDOW_EFFECT_BUSY()) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 2));
                Char_RebuildPartyStats();
                UI_ModeSet(UI_MODE_WHITE_IN);
                g_SceneEventState.step = 2;
            }
            break;
        case 2:
            if (!WINDOW_EFFECT_BUSY()) {
                MESSAGE_START_WAIT(MSG_AREA171_PARTY_HEALED);
                g_SceneEventState.step = 3;
            }
            break;
        case 3:
            if (g_GameStateIndex != GAME_REQUEST_MESSAGE) {
                Game_ClearScriptActive();
                SYS_SetFlag(g_SceneEventFlags, 0x74);
                g_SceneEventState.mode = SCENE_EVENT_NONE;
                g_SceneEventState.step = 0;
            }
            break;
        case 10:
            if (g_Game.members[0].u.field.mode.unsigned_value == 0) {
                Game_ClearScriptActive();
                Scene_SetupParty(0);
                g_SceneEventState.mode = SCENE_EVENT_NONE;
                g_SceneEventState.step = 0;
            }
            break;
        case 20:
            MESSAGE_START_WAIT(MSG_AREA171_PLANT_BLOCKS_ENTRANCE);
            g_SceneEventState.step = 0x15;
            break;
        case 21:
            if (g_GameStateIndex != GAME_REQUEST_MESSAGE) {
                Game_ClearScriptActive();
                g_SceneEventState.mode = SCENE_EVENT_NONE;
                g_SceneEventState.step = 0;
            }
            break;
    }
}

MATCH u8 func_801F3CF0(s32 x, s32 y) {
    s32 cx;
    s32 cy;

    if (g_GameCellType == 2) {
        if (SYS_TestFlag(g_SceneEventFlags, 115) == 0) {
            g_ScratchPad.cells.bytes[0] = 0;
            cx                          = FIX_INT(x);
            cy                          = FIX_INT(y);
            if ((Area_CellGetCode(cx, cy) & BYTE_MASK) == 0x89) {
                g_ScratchPad.cells.bytes[0] += 1;
            }
            if ((x & HALF_MASK) != 0) {
                if ((Area_CellGetCode((s16)(cx + 1), cy) & BYTE_MASK) == 0x89) {
                    g_ScratchPad.cells.bytes[0] += 1;
                }
            }
            if ((y & HALF_MASK) != 0) {
                if ((Area_CellGetCode(FIX_INT(x), (s16)(FIX_INT(y) + 1)) & BYTE_MASK) == 0x89) {
                    g_ScratchPad.cells.bytes[0] += 1;
                }
            }
            if ((x & HALF_MASK) != 0 && (y & HALF_MASK) != 0) {
                if ((Area_CellGetCode((s16)(FIX_INT(x) + 1), (s16)(FIX_INT(y) + 1)) & BYTE_MASK) == 0x89) {
                    g_ScratchPad.cells.bytes[0] += 1;
                }
            }
            if (g_ScratchPad.cells.bytes[0] != 0) {
                Scene_StartEvent(0x30, 0x14);
            }
        }
    }
    return 0;
}

/* func_801F3EBC */
MATCH static s32 Area_TestCellEventTrigger(void) {
    if (g_GameCellType == 3) {
        if (!SYS_TestFlag(g_SceneEventFlags, 116)) {
            Scene_StartEvent(0x30, 0);
            return 1;
        }
    }
    return 0;
}

MATCH static void func_801F3F24(void) {
    g_AreaSceneMode = 1;
    Area_CellSetPalette(28, 74);
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 9));
}
