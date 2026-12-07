/* area117: one source file; the bytes show no boundary inside this image. */
#include "area117_13.h"
#include "menu/save_data.h"

static void Area_FactoryEntranceDrawGate(void);

/* func_801F2C1C */
MATCH static void Area_FactoryEntranceGateUpdate(void) {
    SYS_DISPATCH_BYTE(D_801F4624, SELF(Actor)->header.step);
}

/* func_801F2C60 */
MATCH static void Area_FactoryEntranceGateStart(void) {
    s16 screen_y;

    SELF(Actor)->screen_y = 0;
    if (!SYS_TestFlag(D_80144ED0, 0xC)) {
        g_AreaCellCodes[AREA_MAP_BUNDLE->width * 21 + 1] = 0x50;
        g_AreaCellCodes[AREA_MAP_BUNDLE->width * 22 + 1] = 0x50;
        SELF(Actor)->header.step                         = 5;
    } else {
        g_AreaCellCodes[AREA_MAP_BUNDLE->width * 21 + 1] = 0xA1;
        g_AreaCellCodes[AREA_MAP_BUNDLE->width * 22 + 1] = 0xA1;
        SELF(Actor)->header.step += 1;
        if (abs(g_Game.members[0].pos.x.fixed - TO_COORD_HALF(2)) <= COORD_HALF) {
            if (abs(g_Game.members[0].pos.y.fixed - TO_COORD(21)) <= TO_COORD(1) || abs(g_Game.members[0].pos.y.fixed - TO_COORD(22)) <= TO_COORD(1)) {
                screen_y                 = -0x100;
                SELF(Actor)->screen_y    = screen_y;
                SELF(Actor)->header.step = 3;
            }
        }
    }
    Area_FactoryEntranceDrawGate();
}

/* func_801F2E08 */
MATCH static void Area_FactoryEntranceGateWait(void) {
    if (g_AreaSceneMode != 0) {
        if (g_GameStateIndex == GAME_REQUEST_IDLE) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x00));
        }
        SELF(Actor)->header.step = 2;
    }

    if (abs(g_Game.members[0].pos.x.fixed - TO_COORD_HALF(2)) <= COORD_HALF) {
        if (abs(g_Game.members[0].pos.y.fixed - TO_COORD(0x15)) <= TO_COORD(1) || abs(g_Game.members[0].pos.y.fixed - TO_COORD(0x16)) <= TO_COORD(1)) {
            if (g_GameStateIndex == GAME_REQUEST_IDLE) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x00));
            }
            SELF(Actor)->header.step = 2;
        }
    }

    Area_FactoryEntranceDrawGate();
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_ScreenSlideUpStep.inc.c"

/* func_801F2F00 */
MATCH static void Area_FactoryEntranceGateSlideOut(void) {
    AREA_SCREEN_SLIDE_UP_STEP(Area_FactoryEntranceDrawGate);
}

/* func_801F2F5C */
MATCH static void Area_FactoryEntranceGateOpen(void) {
    if (abs(g_Game.members[0].pos.x.fixed - TO_COORD_HALF(2)) > TO_COORD_HALF(1)) {
        goto set;
    }
    if (abs(g_Game.members[0].pos.y.fixed - TO_COORD(0x15)) <= TO_COORD_HALF(1)) {
        goto done;
    }
    if (abs(g_Game.members[0].pos.y.fixed - TO_COORD(0x16)) <= TO_COORD_HALF(1)) {
        goto done;
    }
set:
    SELF(Actor)->header.step = 4;
done:
    if (g_AreaSceneMode != 0) {
        SELF(Actor)->header.step = 3;
    }
    Area_FactoryEntranceDrawGate();
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_ScreenSlideDownStep.inc.c"

static void Area_FactoryEntrancePanelShown(void);
static void Area_FactoryEntrancePanelHidden(void);
static void Area_FactoryEntranceDrawPanel(s32 tile, s32 offset);
static void Area_FactoryEntranceDrawPanelLine(void);

/* func_801F3024 */
MATCH static void Area_FactoryEntranceGateRaise(void) {
    AREA_SCREEN_SLIDE_DOWN_STEP(Area_FactoryEntranceGateWait, Area_FactoryEntranceDrawGate);
}

/* func_801F30AC */
MATCH static void Area_FactoryEntranceGateClosed(void) {
    if (SYS_TestFlag(D_80144ED0, 12) != 0) {
        /* The map bundle's width byte, include/area/area.h. */
        *(g_AreaCellCodes + AREA_MAP_BUNDLE->width * 21 + 1) = 0xA1;
        *(g_AreaCellCodes + AREA_MAP_BUNDLE->width * 22 + 1) = 0xA1;
        SELF(Actor)->header.step                             = 1;
    }
    Area_FactoryEntranceDrawGate();
}

/* func_801F314C */
MATCH static void Area_FactoryEntranceDrawGate(void) {
    POLY_FT4* prim;
    long      depth;
    long      flag;
    s32       y;
    s32       x;
    s32       y1;
    s32       x1;

    if ((g_AreaDrawFlags & 0x4) == 0) {
        return;
    }
    GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_FIELD_SCENE, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256));
    prim = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    SetShadeTex(prim, 0);
    g_ScratchPadVectors[0].vx = g_ScratchPadVectors[1].vx = g_ScratchPadVectors[2].vx = g_ScratchPadVectors[3].vx = -0x3F40;
    g_ScratchPadVectors[0].vy = g_ScratchPadVectors[2].vy = SELF(Actor)->screen_y - 0x34C0;
    g_ScratchPadVectors[1].vy = g_ScratchPadVectors[3].vy = SELF(Actor)->screen_y - 0x35C0;
    x                                                     = (g_ScratchPadVectors[0].vx + 0x4000) << 9;
    y                                                     = (g_ScratchPadVectors[0].vy + 0x4000) << 9;
    g_ScratchPadVectors[0].vz                             = -Area_HeightSample(x, y) / 2 + 0x40;
    g_ScratchPadVectors[2].vz                             = -Area_HeightSample(x, y) / 2 + 0x180;
    x1                                                    = (g_ScratchPadVectors[1].vx + 0x4000) << 9;
    y1                                                    = (g_ScratchPadVectors[1].vy + 0x4000) << 9;
    g_ScratchPadVectors[1].vz                             = -Area_HeightSample(x1, y1) / 2 + 0x40;
    g_ScratchPadVectors[3].vz                             = -Area_HeightSample(x1, y1) / 2 + 0x180;
    RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], &g_ScratchPadVectors[3], (long*)&prim->x0, (long*)&prim->x1, (long*)&prim->x2, (long*)&prim->x3, &depth,
                  &flag);
    Area_ApplyTileToQuad((0x2550 << 16) | 0x123, prim, 1);
    GFX_AddPrim(GFX_LAYER_FIELD_SCENE, sizeof(POLY_FT4));
}

/* func_801F33B4 */
MATCH static void Area_FactoryEntrancePanelUpdate(void) {
    SYS_DISPATCH_BYTE(D_801F4624 + 0x20, SELF(Actor)->header.step);
}

/* func_801F33F8 */
MATCH static void Area_FactoryEntrancePanelStart(void) {
    SELF(Actor)->param.value = COORD_INT(SELF(Actor)->pos.x);
    SELF(Actor)->pos.x.fixed = TO_COORD(D_801F4658[SELF(Actor)->param.value * 2]);
    SELF(Actor)->pos.y.fixed = TO_COORD(D_801F4659[SELF(Actor)->param.value * 2]);
    if (SYS_TestFlag(D_80144ED0, D_801F463C[SELF(Actor)->param.value])) {
        SELF(Actor)->header.step++;
        Area_FactoryEntrancePanelShown();
    } else {
        SELF(Actor)->header.step = 3;
        Area_FactoryEntrancePanelHidden();
    }
}

/* func_801F34C8 */
MATCH static void Area_FactoryEntrancePanelShown(void) {
    u8* flags;

    flags = D_80144ED0;
    if (!SYS_TestFlag(flags, D_801F463C[SELF(Actor)->param.value])) {
        SELF(Actor)->timer = 9;
        SELF(Actor)->header.step++;
    }
    Area_FactoryEntranceDrawPanel(SELF(Actor)->param.value + SYS_TestFlag(flags, D_801F4640[SELF(Actor)->param.value]) * 4 + 1, 0x40);
    Area_FactoryEntranceDrawPanelLine();
}

/* func_801F3590 */
MATCH static void Area_FactoryEntrancePanelFall(void) {
    SELF(Actor)->timer--;
    if (SELF(Actor)->timer == 0) {
        SELF(Actor)->header.step++;
    }
    Area_FactoryEntranceDrawPanel(0, 0x40);
    Area_FactoryEntranceDrawPanel(SELF(Actor)->param.value + SYS_TestFlag(D_80144ED0, D_801F4640[SELF(Actor)->param.value]) * 4 + 1, SELF(Actor)->timer << 3);
    Area_FactoryEntranceDrawPanelLine();
}

/* func_801F364C */
MATCH static void Area_FactoryEntrancePanelHidden(void) {
    if (SYS_TestFlag(D_80144ED0, D_801F463C[SELF(Actor)->param.value])) {
        SELF(Actor)->timer = 9;
        SELF(Actor)->header.step++;
    }
    Area_FactoryEntranceDrawPanel(0, 64);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_FadingCellStep.inc.c"

/* func_801F36CC */
MATCH static void Area_FactoryEntrancePanelRise(void) {
    AREA_FADING_CELL_STEP(D_801F4640, Area_FactoryEntranceDrawPanel, Area_FactoryEntranceDrawPanelLine);
}

/* Lays the textured quad over the neighbouring cells at the actor's position. */
/* func_801F3884 */
MATCH static void Area_FactoryEntranceDrawPanel(s32 tile, s32 offset) {
    POLY_FT4* prim;
    long      depth;
    long      flag;
    s32       x;
    s32       y;
    s32       x1;
    s32       y1;
    s32       lower;
    s32       upper;
    SVECTOR*  vectors;

    vectors       = g_ScratchPadVectors;
    vectors[0].vx = vectors[1].vx = vectors[2].vx = vectors[3].vx = ((FIX_INT(SELF(Actor)->pos.x.fixed) - 0x80) << 7) + 0x40;
    vectors[0].vy = vectors[2].vy = ((FIX_INT(SELF(Actor)->pos.y.fixed) - 0x80) << 7) + offset - 8;
    vectors[1].vy = vectors[3].vy = ((FIX_INT(SELF(Actor)->pos.y.fixed) - 0x80) << 7) - offset + 8;
    x                             = (vectors[0].vx + 0x4000) << 9;
    y                             = (vectors[0].vy + 0x4000) << 9;
    vectors[0].vz                 = -Area_HeightSample(x, y) / 2 - (lower = offset - 0x40) + 8;
    vectors[2].vz                 = -Area_HeightSample(x, y) / 2 + (upper = offset + 0x40);
    x1                            = (vectors[1].vx + 0x4000) << 9;
    y1                            = (vectors[1].vy + 0x4000) << 9;
    vectors[1].vz                 = -Area_HeightSample(x1, y1) / 2 - lower + 8;
    vectors[3].vz                 = -Area_HeightSample(x1, y1) / 2 + upper;
    prim                          = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    SetShadeTex(prim, 0);
    RotTransPers4(&vectors[0], &vectors[1], &vectors[2], &vectors[3], (long*)&prim->x0, (long*)&prim->x1, (long*)&prim->x2, (long*)&prim->x3, &depth, &flag);
    Area_ApplyTileToQuad(((0x2750 << 16) | 0xF3) + tile, prim, 1);
    Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 1, sizeof(POLY_FT4));
}

/* Draws the actor's cell outline with a projected line and resets its draw mode. */
/* func_801F3AF8 */
MATCH static void Area_FactoryEntranceDrawPanelLine(void) {
    LINE_F2* prim;
    long     depth;
    long     flag;
    s32      shade;
    s32      tpage;

    tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
    Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 1, sizeof(DR_MODE));
    prim = GFX_CURSOR(LINE_F2);
    SetLineF2(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    shade                     = (g_FrameCount & 1) << 7;
    prim->b0                  = shade;
    prim->g0                  = shade;
    prim->r0                  = shade;
    g_ScratchPadVectors[0].vz = -Area_HeightSample((g_ScratchPadVectors[0].vx + 0x4000) << 9, (g_ScratchPadVectors[0].vy + 0x4000) << 9) / 2 + 4 + (g_FrameCount % 48) * 2;
    g_ScratchPadVectors[1].vz = -Area_HeightSample((g_ScratchPadVectors[1].vx + 0x4000) << 9, (g_ScratchPadVectors[1].vy + 0x4000) << 9) / 2 + 4 + (g_FrameCount % 48) * 2;
    RotTransPers3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (long*)&prim->x0, (long*)&prim->x1, (long*)g_ScratchPad.screen, &depth, &flag);
    Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 1, sizeof(LINE_F2));

    tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, tpage, NULL);
    Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 1, sizeof(DR_MODE));
}

/* Area_ClaimPartySlot2Type3 */
/* Area_ClaimPartySlot2Type3 */
/* func_801F3D70 */
MATCH static void Area_ClaimPartySlot2Type3(void) {
    Area_ClaimPartyActor(2, (D_801F4624 + 0x3Cu), 3);
}

/* Area_ClaimPartySlot2Type4 */
/* Area_ClaimPartySlot2Type4 */
/* func_801F3DF0 */
MATCH static void Area_ClaimPartySlot2Type4(void) {
    Area_ClaimPartyActor(2, (D_801F4624 + 0x48u), 4);
}

/* Area_ClaimPartySlot2Type5 */
/* Area_ClaimPartySlot2Type5 */
/* func_801F3E70 */
MATCH static void Area_ClaimPartySlot2Type5(void) {
    Area_ClaimPartyActor(2, (D_801F4624 + 0x48u), 5);
}

/* Area_ClaimPartySlot2Type2 */
/* Area_ClaimPartySlot2Type2 */
/* func_801F3EF0 */
MATCH static void Area_ClaimPartySlot2Type2(void) {
    Area_ClaimPartyActor(2, (D_801F4624 + 0x54u), 2);
}

/* func_801F3F70 */
MATCH static void Area_HiddenFactoryStartEvent2CSelection5(void) {
    Scene_StartEvent(0x2C, 0);
    g_SaveData.scene_event.selection = 5;
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/UI_MessageClearRequest.inc.c"

/* func_801F3FF0 */
MATCH static void Area_AnswerPickMessageScript(void) {
    s8 choice;

    choice                   = g_UIMessageChoice;
    g_UIMessageState.request = D_801F55D8[choice];
    if (choice >= 0) {
        if (choice < 5) {
            g_ScriptVars[0] = 10;
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 5));
        }
    }
}

MATCH static void func_801F4048(void) {
    s8 choice = g_UIMessageChoice;

    g_UIMessageState.request = D_801F55E4[choice];
    switch (choice) {
        case 0:
        case 1:
        case 3:
        case 4:
            g_ScriptVars[0] = 10;
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 5));
            break;
        case 2:
            g_ScriptVars[0] = 20;
            break;
        case 5:
            break;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/UI_MessageClear.inc.c"

#include "overlays/area/shared/Area_FindTriggerBox.h"

MATCH static u8 func_801F4110(u8 member) {
    AREA_FIND_TRIGGER_BOX_DO(member, D_801F558C, 0);
}

/* Rebuilds the party rows in this area from the cell bounds the walk step
 * returns, keeping each member's facing and walk flag in step. */
MATCH void func_801F41D8(void) {
    /* kept: area118 func_801F4CD0 has the same party sync; this image keeps its own helper and table names. */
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
            index       = i & BYTE_MASK;
            record      = &g_Game.members[index];
            g_GameState = record;
            SELF_SET(record);
            if ((bounds = func_801F4110((u8)index)) == 0xFF) {
                if (((saved->param.vars >> index) & 1) != 0) {
                    saved->param.vars &= ~BIT(index);
                    g_AreaWalkFlags &= ~BIT(index);
                }
                goto next_record;
            }
            if (((saved->param.vars >> index) & 1) == 0) {
                if ((((g_GameFlags | g_AreaWalkFlags) >> index) & 1) != 0) {
                    goto next_record;
                }
                g_GameState->u.field.counter.unsigned_value = 2;
                SELF(PartyMember)->arg.count                = 0;
                saved->param.vars |= BIT(index);
                g_AreaWalkFlags |= BIT(index);
                SELF(PartyMember)->facing = D_801F5590[bounds * 6];
                if (SYS_TestFlag(g_SaveData.scene_event_flags, D_801F5591[bounds * 6]) != 0) {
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
                type = D_801F558C[bounds * 6 + 4];
                if (SYS_TestFlag(g_SaveData.scene_event_flags, D_801F5591[bounds * 6]) != 0) {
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

MATCH s32 func_801F4534(s32 x, s32 y) {
    s32 i;
    s32 off;
    u8* mode;

    i    = 0;
    x    = x & BYTE_MASK;
    y    = y & BYTE_MASK;
    mode = &g_Game.members[0].facing;
    off  = 0;
    for (; i <= 0; i++, off += 4) {
        if (x == D_801F55F0[off] && y == D_801F55F1[off] && D_801F55F2[off] == *mode) {
            break;
        }
    }
    if (i == 1) {
        return 0;
    }
    if (SYS_TestFlag(g_SaveData.scene_event_flags, 0x1C) != 0) {
        return 0;
    }
    SYS_ToggleFlag(g_SaveData.scene_event_flags, D_801F55F3[i * 4]);
    Scene_StartToggleLock(0xF);
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
    return 1;
}

u8 D_801F4624[12] = {96, 44, 31, 128, 8, 46, 31, 128, 0, 47, 31, 128};

u8 D_801F4630[12] = {92, 47, 31, 128, 36, 48, 31, 128, 172, 48, 31, 128};

u8 D_801F463C[20] = {0, 12, 13, 15, 12, 13, 15, 17, 248, 51, 31, 128, 200, 52, 31, 128, 144, 53, 31, 128};

u8 D_801F4650[52] = {76, 54, 31, 128, 204, 54, 31, 128, 84, 46, 84, 43, 81, 48, 81, 41, 0,  0, 40, 0,  40, 48, 28, 38, 38, 0,
                     0,  0,  0,  0,   40,  0,  38, 38,  18, 38, 38, 0,  0,  0,  0,  0,  40, 0, 38, 38, 18, 38, 38, 0,  0,  0};

u8 g_AreaExits[180] = {64, 9,  49,  0, 128, 11, 0,   85, 0, 2, 5,  0, 64, 5,  117, 0, 0,   14, 128, 20, 1, 2, 3,  0, 13, 20, 117, 0, 0, 63, 128, 5,  1, 2, 7, 0,
                       1,  21, 118, 0, 0,   14, 128, 8,  1, 2, 7,  0, 33, 19, 117, 0, 0,   10, 128, 70, 1, 2, 7,  0, 11, 70, 117, 0, 0, 34, 128, 19, 1, 2, 3, 0,
                       41, 6,  117, 0, 128, 94, 0,   42, 0, 2, 17, 0, 33, 36, 118, 0, 0,   17, 128, 66, 1, 2, 23, 0, 21, 30, 118, 0, 0, 7,  0,   59, 0, 3, 5, 0,
                       94, 43, 117, 0, 128, 41, 0,   7,  0, 2, 5,  0, 78, 44, 117, 0, 0,   92, 128, 9,  1, 2, 23, 0, 93, 9,  117, 0, 0, 79, 128, 44, 1, 2, 3, 0,
                       89, 7,  117, 0, 128, 94, 0,   76, 0, 2, 17, 0, 94, 77, 117, 0, 128, 89, 0,   8,  0, 2, 5,  0, 67, 75, 118, 0, 0, 11, 128, 3,  1, 2, 7, 0};

u8 g_AreaUnk2C[16] = {85, 9, 135, 2, 75, 3, 0, 0, 1, 21, 135, 2, 14, 128, 1, 0};

u8 g_AreaSetupStream[152] = {181, 1, 15, 1,  69,  6,   0,  0,   0, 0,  0,   0,   255, 255, 240, 8, 0,  224, 24,  0,  1,  0, 21, 14,  224, 112, 0,   0,   0,   0,  0, 254, 240, 8,   4, 224, 24, 0,
                             0,   0, 0,  19, 224, 24,  0,  1,   0, 0,  19,  224, 24,  0,   2,   0, 0,  19,  224, 24, 0,  3, 0,  0,   19,  254, 240, 8,   3,   54, 0, 2,   0,   3,   3, 1,   86, 1,
                             13,  6, 0,  0,  1,   128, 1,  0,   1, 54, 0,   2,   0,   3,   3,   1, 89, 1,   13,  6,  0,  0, 1,  128, 1,   0,   1,   254, 241, 16, 5, 0,   2,   121, 0, 3,   3,  0,
                             22,  0, 4,  4,  2,   0,   72, 192, 0, 0,  254, 144, 0,   79,  0,   0, 2,  0,   74,  79, 88, 0, 0,  1,   144, 0,   75,  0,   0,   34, 0, 29,  80,  74,  1, 0,   0,  255};

u8 g_AreaScript0[4] = {255, 0, 0, 0};

u8* g_AreaScripts[1] = {g_AreaScript0};

u8 g_AreaScript14_0[8] = {3, 5, 7, 128, 0, 1, 2, 0};

u8 g_AreaScript14_1[8] = {3, 5, 7, 128, 3, 4, 5, 0};

u8 g_AreaScript14_2[8] = {3, 5, 7, 128, 6, 7, 8, 0};

u8 g_AreaScript14_3[8] = {3, 5, 7, 128, 9, 10, 11, 0};

u8 g_AreaScript14_4[8] = {3, 5, 7, 128, 12, 13, 14, 0};

u8 g_AreaScript14_5[8] = {3, 5, 7, 128, 15, 16, 17, 0};

u8 g_AreaScript14_6[8] = {3, 5, 7, 128, 18, 19, 20, 0};

u8 g_AreaScript14_7[8] = {3, 5, 7, 128, 21, 22, 23, 0};

u8 g_AreaScript14_8[8] = {3, 5, 7, 128, 24, 25, 26, 0};

u8 g_AreaScript14_9[8] = {3, 5, 7, 128, 27, 28, 29, 0};

u8 g_AreaScript14_10[8] = {3, 5, 7, 128, 30, 31, 32, 0};

u8 g_AreaScript14_11[8] = {3, 5, 7, 128, 33, 34, 35, 0};

u8 g_AreaScript14_12[8] = {3, 5, 7, 128, 36, 37, 37, 0};

u8 g_AreaScript14_13[8] = {3, 5, 7, 128, 39, 40, 41, 0};

u8 g_AreaScript14_14[8] = {3, 5, 7, 128, 42, 43, 44, 0};

u8 g_AreaScript14_15[8] = {3, 5, 7, 128, 45, 46, 47, 0};

u8 g_AreaScript14_16[52] = {13, 64, 5,  9,  0,  24, 160, 0,   26,  162, 26, 161, 2,  146, 0,  38, 159, 227, 6,   75,  27, 40, 250, 3,   2,  1,
                            0,  48, 56, 14, 55, 0,  0,   253, 238, 244, 0,  128, 10, 162, 14, 60, 0,   1,   244, 253, 0,  30, 245, 161, 99, 239};

u8 g_AreaScript14_17[48] = {13, 65, 0, 9,   0,   24,  235, 161, 1,  235, 26, 161, 4, 76,  29,  40, 250, 3,   2,   1,   0,  48,  56, 14,
                            55, 0,  0, 253, 238, 244, 0,   128, 10, 14,  60, 0,   1, 244, 253, 0,  30,  245, 162, 161, 99, 239, 0,  0};

u8 g_AreaScript14_18[48] = {13, 64, 0, 9, 0,   24,  235, 161, 1,   235, 26,  162, 161, 3, 74, 29,  40,  250, 3,  2,   1,   0,  48,  56,
                            14, 55, 0, 0, 253, 238, 244, 0,   128, 10,  162, 14,  60,  0, 1,  244, 253, 0,   30, 245, 161, 99, 239, 0};

u8 g_AreaScript14_19[168] = {13,  14, 0,  20,  5,   72,  160, 0,   244, 5,   128, 0,   14,  60,  0,   1,   244, 3,   0,   30, 14, 7,   0,   0,   245, 228, 72,  80,  64,  80,  62,  162, 161, 3,
                             145, 0,  42, 159, 64,  72,  14,  27,  0,   0,   145, 0,   42,  159, 228, 64,  56,  14,  54,  0,  0,  253, 145, 252, 32,  159, 228, 48,  40,  14,  104, 0,   0,   253,
                             145, 0,  40, 159, 14,  83,  0,   0,   253, 227, 0,   228, 26,  227, 1,   162, 161, 5,   32,  40, 14, 17,  0,   0,   253, 227, 2,   162, 161, 7,   228, 48,  56,  14,
                             104, 0,  0,  253, 227, 3,   162, 161, 9,   145, 0,   40,  159, 14,  5,   0,   0,   162, 161, 11, 14, 33,  0,   0,   88,  14,  78,  0,   0,   253, 227, 4,   162, 161,
                             13,  14, 5,  0,   0,   148, 0,   38,  159, 228, 48,  40,  32,  24,  227, 5,   14,  29,  0,   0,  84, 14,  1,   0,   0,   82,  162, 161, 17,  239, 0,   0};

u8 g_AreaScript14_20[84] = {13,  14, 0,   20,  5,  72, 244, 5,  128, 0,  14, 60, 0,  1,   235, 161, 2,   235, 14, 60,  0,   1,   244, 3,   0,  30,  14,  7,
                            0,   0,  245, 228, 72, 80, 64,  80, 56,  80, 48, 80, 40, 162, 161, 4,   147, 0,   40, 159, 162, 161, 12,  146, 0,  34,  159, 162,
                            161, 14, 14,  31,  0,  0,  84,  14, 3,   0,  0,  82, 14, 31,  0,   0,   84,  14,  3,  0,   0,   82,  162, 161, 17, 239, 0,   0};

u8 g_AreaScript14_21[80] = {13,  14, 0,  20,  5,   72, 244, 5,   128, 0,  14, 60, 0,  1,  235, 161, 1, 235, 14, 60,  0,   1,  244, 3,  0,  30, 14,
                            7,   0,  0,  245, 228, 72, 80,  64,  80,  56, 80, 48, 80, 44, 162, 161, 6, 222, 0,  162, 161, 8,  32,  24, 16, 72, 162,
                            161, 10, 16, 24,  32,  40, 162, 161, 15,  14, 31, 0,  0,  84, 14,  3,   0, 0,   82, 162, 161, 17, 239, 0,  0,  0};

u8 g_AreaScript14_22[52] = {13, 64, 5,  9,  0,  24, 160, 0,   26,  162, 26, 161, 2,  146, 0,  38, 159, 227, 6,   75,  27, 40, 250, 3,   2,  1,
                            0,  48, 56, 14, 55, 0,  0,   253, 238, 244, 0,  128, 10, 162, 14, 60, 0,   1,   244, 253, 0,  30, 245, 161, 99, 239};

u8 g_AreaScript14_24[96] = {13, 65,  0,  9, 0, 24,  235, 161, 1,  235, 26,  161, 4,   76,  29,  40, 250, 3,  2,   1,  0,  48, 56,  14,  55,  0,   0,  253, 238, 244, 0,   128,
                            10, 14,  60, 0, 1, 244, 253, 0,   30, 245, 162, 161, 99,  239, 0,   0,  13,  64, 0,   9,  0,  24, 235, 161, 1,   235, 26, 162, 161, 3,   74,  29,
                            40, 250, 3,  2, 1, 0,   48,  56,  14, 55,  0,   0,   253, 238, 244, 0,  128, 10, 162, 14, 60, 0,  1,   244, 253, 0,   30, 245, 161, 99,  239, 0};

u8 g_AreaScript14_25[20] = {160, 0, 148, 0, 38, 159, 227, 16, 14, 27, 0, 0, 160, 1, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_26[4] = {161, 99, 239, 0};

u8 g_AreaScript14_27[4] = {161, 99, 239, 0};

u8 g_AreaScript14_28[16] = {13, 0, 0, 0, 0, 40, 95, 95, 227, 17, 160, 2, 161, 99, 239, 0};

u8 g_AreaScript14_29[12] = {13, 0, 0, 0, 0, 40, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_30[12] = {13, 0, 0, 0, 0, 40, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_31[152] = {13, 86,  0,   46, 0,  40, 95, 95, 160, 0,   14, 31,  0,  0,  84, 14, 3,   0,  0,  82, 227, 18,  162, 161, 2,   228, 48,  56, 14, 80,  0,   0,  253, 227, 19,  228, 56, 48,
                             40, 162, 161, 7,  14, 82, 0,  0,  253, 227, 21, 162, 14, 3,  0,  0,  161, 9,  14, 47, 0,   0,   84,  14,  3,   0,   0,   82, 14, 39,  0,   0,  84,  14,  3,   0,   0,  82,
                             14, 47,  0,   0,  84, 14, 3,  0,  0,   82,  14, 39,  0,  0,  84, 14, 3,   0,  0,  82, 227, 22,  228, 48,  56,  64,  72,  14, 35, 0,   0,   84, 14,  7,   0,   0,   82, 14,
                             35, 0,   0,   84, 14, 7,  0,  0,  82,  227, 23, 228, 64, 56, 48, 40, 14,  82, 0,  0,  253, 227, 24,  162, 161, 11,  145, 0,  40, 159, 160, 15, 161, 99,  239, 0,   0,  0};

u8 g_AreaScript14_32[76] = {13, 88, 5,   46, 5,   72, 161, 1,   14,  35, 0,  0, 84, 14, 7,   0, 0,  82, 161, 3, 14, 35,  0,   0, 84,  14, 7,  0,   0,   82, 14,  35, 0,  0,   84,  14, 7,   0,
                            0,  82, 161, 4,  148, 0,  34,  159, 162, 14, 43, 0, 0,  84, 161, 6, 14, 7,  0,   0, 82, 162, 161, 8, 147, 0,  38, 159, 161, 10, 149, 0,  38, 159, 161, 99, 239, 0};

u8 g_AreaScript14_33[76] = {13, 88, 5,  44,  5,  72,  161, 1, 14,  35, 0,  0,  84, 14, 7,  0,  0,  82,  162, 161, 3, 14, 35, 0,   0, 84,  14, 7,   0,   0,  82,  14, 35, 0,  0,   84,  14, 7,
                            0,  0,  82, 227, 20, 162, 222, 1, 161, 5,  14, 51, 0,  0,  84, 95, 95, 162, 14,  7,   0, 0,  82, 161, 8, 222, 0,  162, 161, 10, 222, 2,  95, 95, 162, 161, 99, 239};

u8 g_AreaScript14_34[20] = {13, 86, 0, 46, 0, 40, 160, 0, 95, 95, 95, 95, 160, 1, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_35[12] = {13, 88, 5, 46, 5, 72, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_36[12] = {13, 88, 5, 44, 5, 72, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_37[80] = {13, 86, 0,  46, 0, 72, 95, 95, 64, 56, 48, 40, 14, 83, 0, 0, 253, 227, 25, 162, 161, 2,  14, 3, 0, 0, 82, 14, 47,  0, 0, 84,  14,  3,  0,   0,   82, 14,  39, 0,
                            0,  84, 14, 3,  0, 0,  82, 14, 47, 0,  0,  84, 14, 3,  0, 0, 82,  14,  39, 0,   0,   84, 14, 3, 0, 0, 82, 14, 103, 0, 0, 253, 227, 26, 162, 161, 4,  239, 0,  0};

u8 g_AreaScript14_38[32] = {13, 88, 5, 46, 5, 72, 161, 1, 147, 0, 38, 159, 161, 3, 14, 35, 0, 0, 84, 14, 7, 0, 0, 82, 160, 4, 161, 4, 239, 0, 0, 0};

u8 g_AreaScript14_39[16] = {13, 88, 5, 44, 5, 72, 161, 1, 222, 0, 162, 161, 4, 239, 0, 0};

u8 g_AreaScript14_40[52] = {160, 0,  14, 51, 0, 0,  84, 14, 7, 0, 0,  82, 14, 43, 0, 0,  84, 14, 7,   0,  0,   82, 14,  51, 0,   0,
                            84,  14, 7,  0,  0, 82, 14, 43, 0, 0, 84, 14, 7,  0,  0, 82, 95, 95, 227, 32, 160, 1,  161, 99, 239, 0};

u8 g_AreaScript14_41[4] = {161, 99, 239, 0};

u8 g_AreaScript14_42[4] = {161, 99, 239, 0};

u8 g_AreaScript14_43[124] = {13, 86,  0,   43,  0,  40,  95,  95, 88, 14, 47, 0, 0,   84, 14, 3,  0,  0,  82,  14,  39, 0,   0,   84, 14,  3,   0,   0,   82, 14, 47,
                             0,  0,   84,  14,  3,  0,   0,   82, 14, 39, 0,  0, 84,  14, 3,  0,  0,  82, 227, 33,  14, 31,  0,   0,  84,  162, 161, 3,   14, 3,  0,
                             0,  162, 161, 6,   14, 31,  0,   0,  84, 14, 3,  0, 0,   82, 14, 80, 0,  0,  253, 227, 35, 14,  3,   0,  0,   228, 48,  56,  64, 72, 14,
                             35, 0,   0,   227, 36, 162, 161, 8,  14, 7,  0,  0, 228, 64, 56, 48, 40, 14, 82,  0,   0,  253, 227, 37, 162, 161, 9,   239, 0,  0,  0};

u8 g_AreaScript14_44[60] = {13, 87, 0,  43, 5, 72, 161, 1,   146, 0, 38,  159, 161, 2,   14,  43, 0,  0,  82, 161, 4,  14, 7, 0, 0, 161, 5,   14, 35,  0,
                            0,  84, 14, 7,  0, 0,  82,  162, 161, 7, 147, 0,   38,  159, 161, 9,  14, 35, 0,  0,   84, 14, 7, 0, 0, 82,  161, 9,  239, 0};

u8 g_AreaScript14_45[64] = {13, 87, 5, 41, 5,  72, 161, 1, 222, 3,  95,  95, 162, 161, 2,  14, 51,  0,   0, 82, 95, 95, 162, 161, 4,  14, 7, 0, 0,  227, 34, 162,
                            14, 35, 0, 0,  84, 14, 7,   0, 0,   82, 161, 7,  222, 0,   95, 95, 162, 161, 9, 14, 35, 0,  0,   84,  14, 7,  0, 0, 82, 161, 9,  239};

u8 g_AreaScript14_46[12] = {160, 0, 227, 38, 160, 1, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_47[4] = {161, 99, 239, 0};

u8 g_AreaScript14_48[4] = {161, 99, 239, 0};

u8 g_AreaScript14_49[100] = {13, 83, 0,   48,  0, 40, 95, 95, 95, 14, 31, 0,   0,  84, 14, 3,  0,  0,  82,  227, 39, 162, 161, 2, 14, 82,  0,  0,   253, 227, 40,  14, 3, 0,
                             0,  82, 162, 161, 4, 14, 47, 0,  0,  84, 14, 3,   0,  0,  82, 14, 39, 0,  0,   84,  14, 3,   0,   0, 82, 14,  47, 0,   0,   84,  14,  3,  0, 0,
                             82, 14, 39,  0,   0, 84, 14, 3,  0,  0,  82, 227, 41, 14, 31, 0,  0,  82, 162, 161, 6,  14,  3,   0, 0,  227, 42, 162, 161, 8,   239, 0};

u8 g_AreaScript14_50[88] = {13, 85, 0, 49, 0,   72,  161, 1,   14, 35, 0,   0,   84, 14, 7,  0,  0, 82, 162, 161, 3, 147, 0,  38,  14, 51,  0, 0,  84, 14,
                            7,  0,  0, 82, 14,  43,  0,   0,   84, 14, 7,   0,   0,  82, 14, 51, 0, 0,  84,  14,  7, 0,   0,  82,  14, 43,  0, 0,  84, 14,
                            7,  0,  0, 82, 162, 161, 5,   148, 0,  30, 159, 161, 7,  14, 35, 0,  0, 84, 14,  7,   0, 0,   82, 160, 8,  161, 8, 239};

u8 g_AreaScript14_51[20] = {13, 86, 5, 49, 0, 72, 161, 5, 222, 1, 95, 95, 88, 162, 161, 8, 239, 0, 0, 0};

u8 g_AreaScript14_52[20] = {147, 0, 40, 159, 64, 56, 48, 40, 14, 82, 0, 0, 253, 160, 1, 161, 1, 239, 0, 0};

u8 g_AreaScript14_53[4] = {161, 1, 239, 0};

u8 g_AreaScript14_54[4] = {161, 1, 239, 0};

u8 g_AreaScript14_55[48] = {13,  83, 0,   41,  0, 40,  95, 95, 88, 227, 45, 162, 161, 2,   14, 31,  0,   0, 84,  14, 3,  0,   0, 82,
                            227, 46, 162, 161, 4, 228, 48, 56, 14, 80,  0,  0,   253, 227, 47, 162, 161, 6, 228, 48, 40, 161, 7, 239};

u8 g_AreaScript14_56[64] = {13, 84, 5, 40, 5,  72, 161, 1, 14, 35,  0,   0, 84,  14, 7,  0,   0,   82, 14, 35, 0, 0,  84, 14, 7, 0, 0,  82,  162, 161, 3, 14,
                            35, 0,  0, 84, 14, 7,  0,   0, 82, 162, 161, 5, 148, 0,  30, 159, 162, 14, 35, 0,  0, 84, 14, 7,  0, 0, 82, 160, 7,   161, 7, 239};

u8 g_AreaScript14_57[12] = {13, 86, 0, 40, 5, 72, 161, 7, 239, 0, 0, 0};

u8 g_AreaScript14_58[4] = {161, 99, 239, 0};

u8 g_AreaScript14_59[4] = {161, 99, 239, 0};

u8 g_AreaScript14_60[4] = {161, 99, 239, 0};

u8 g_AreaScript14_61[4] = {161, 99, 239, 0};

u8 g_AreaScript14_62[4] = {161, 99, 239, 0};

u8 g_AreaScript14_63[4] = {161, 99, 239, 0};

u8* g_AreaScripts14[64] = {g_AreaScript14_0,  g_AreaScript14_1,  g_AreaScript14_2,  g_AreaScript14_3,  g_AreaScript14_4,  g_AreaScript14_5,  g_AreaScript14_6,  g_AreaScript14_7,
                           g_AreaScript14_8,  g_AreaScript14_9,  g_AreaScript14_10, g_AreaScript14_11, g_AreaScript14_12, g_AreaScript14_13, g_AreaScript14_14, g_AreaScript14_15,
                           g_AreaScript14_16, g_AreaScript14_17, g_AreaScript14_18, g_AreaScript14_19, g_AreaScript14_20, g_AreaScript14_21, g_AreaScript14_22, g_AreaScript14_22,
                           g_AreaScript14_24, g_AreaScript14_25, g_AreaScript14_26, g_AreaScript14_27, g_AreaScript14_28, g_AreaScript14_29, g_AreaScript14_30, g_AreaScript14_31,
                           g_AreaScript14_32, g_AreaScript14_33, g_AreaScript14_34, g_AreaScript14_35, g_AreaScript14_36, g_AreaScript14_37, g_AreaScript14_38, g_AreaScript14_39,
                           g_AreaScript14_40, g_AreaScript14_41, g_AreaScript14_42, g_AreaScript14_43, g_AreaScript14_44, g_AreaScript14_45, g_AreaScript14_46, g_AreaScript14_47,
                           g_AreaScript14_48, g_AreaScript14_49, g_AreaScript14_50, g_AreaScript14_51, g_AreaScript14_52, g_AreaScript14_53, g_AreaScript14_54, g_AreaScript14_55,
                           g_AreaScript14_56, g_AreaScript14_57, g_AreaScript14_58, g_AreaScript14_59, g_AreaScript14_60, g_AreaScript14_61, g_AreaScript14_62, g_AreaScript14_63};

u8 g_AreaCameraScript0[12] = {161, 16, 13, 14, 0, 22, 5, 131, 160, 17, 239, 0};

u8* g_AreaCameraScripts[1] = {g_AreaCameraScript0};

u8 g_AreaSetupChain0[32] = {241, 11, 7, 241, 11, 0, 208, 0, 32, 248, 253, 208, 0, 32, 249, 208, 8, 128, 33, 254, 253, 208, 0, 32, 249, 208, 8, 128, 33, 254, 255, 0};

u8 g_AreaSetupChain1[8] = {208, 0, 0, 27, 255, 0, 0, 0};

u8* g_AreaSetupLists[2] = {g_AreaSetupChain0, g_AreaSetupChain1};

u8 g_AreaDefTarget0[1120] = {
    9, 0, 64,  0,   112, 0,   0,   0,   64,  0,   208, 255, 0,   0,   64,  0,   64,  0,   144, 255, 64,  0,   0,   0,   144, 255, 0,   240, 10,  0,   246, 255, 94,  246, 64,  246, 83,  215, 71,  215,
    9, 0, 208, 255, 112, 0,   0,   0,   208, 255, 64,  0,   144, 255, 208, 255, 208, 255, 0,   0,   208, 255, 0,   0,   144, 255, 0,   16,  0,   0,   0,   0,   94,  246, 83,  215, 64,  246, 71,  215,
    9, 0, 64,  0,   160, 255, 0,   0,   64,  0,   208, 255, 0,   0,   208, 255, 160, 255, 0,   0,   208, 255, 208, 255, 0,   0,   0,   0,   0,   0,   0,   240, 120, 212, 131, 212, 120, 240, 131, 240,
    9, 0, 208, 255, 160, 255, 0,   0,   208, 255, 208, 255, 0,   0,   192, 255, 160, 255, 0,   0,   160, 255, 240, 255, 0,   0,   0,   0,   0,   0,   0,   240, 120, 240, 131, 240, 120, 243, 134, 253,
    9, 0, 64,  0,   160, 255, 0,   0,   64,  0,   160, 255, 0,   0,   64,  0,   208, 255, 0,   0,   96,  0,   240, 255, 0,   0,   68,  255, 111, 0,   6,   240, 120, 212, 120, 209, 131, 212, 134, 200,
    9, 0, 64,  0,   208, 255, 0,   0,   96,  0,   240, 255, 0,   0,   64,  0,   0,   0,   144, 255, 96,  0,   16,  0,   144, 255, 1,   6,   223, 241, 125, 251, 48,  173, 33,  173, 48,  140, 33,  140,
    9, 0, 208, 255, 208, 255, 0,   0,   208, 255, 0,   0,   144, 255, 160, 255, 240, 255, 0,   0,   160, 255, 16,  0,   144, 255, 248, 249, 228, 241, 120, 251, 31,  173, 31,  140, 46,  173, 46,  140,
    9, 0, 208, 255, 208, 255, 0,   0,   64,  0,   208, 255, 0,   0,   208, 255, 0,   0,   144, 255, 64,  0,   0,   0,   144, 255, 0,   0,   194, 240, 34,  251, 118, 252, 96,  252, 118, 216, 96,  216,
    9, 0, 208, 255, 32,  0,   144, 255, 208, 255, 0,   0,   144, 255, 64,  0,   32,  0,   144, 255, 64,  0,   0,   0,   144, 255, 0,   0,   0,   0,   0,   240, 111, 158, 103, 158, 111, 127, 103, 127,
    9, 0, 240, 255, 96,  1,   96,  255, 240, 255, 96,  1,   80,  255, 16,  0,   96,  1,   96,  255, 16,  0,   96,  1,   80,  255, 0,   0,   255, 15,  165, 255, 94,  190, 86,  190, 94,  175, 86,  175,
    9, 0, 96,  0,   64,  0,   144, 255, 64,  0,   64,  0,   144, 255, 96,  0,   16,  0,   144, 255, 64,  0,   0,   0,   144, 255, 0,   0,   0,   0,   0,   240, 158, 199, 158, 214, 148, 199, 144, 214,
    9, 0, 160, 255, 64,  0,   144, 255, 160, 255, 16,  0,   144, 255, 208, 255, 64,  0,   144, 255, 208, 255, 0,   0,   144, 255, 0,   0,   0,   0,   0,   240, 158, 214, 149, 214, 158, 199, 145, 199,
    9, 0, 96,  0,   112, 0,   0,   0,   64,  0,   112, 0,   0,   0,   96,  0,   64,  0,   144, 255, 64,  0,   64,  0,   144, 255, 0,   0,   133, 14,  71,  249, 175, 221, 160, 221, 175, 183, 160, 183,
    9, 0, 160, 255, 112, 0,   0,   0,   160, 255, 64,  0,   144, 255, 208, 255, 112, 0,   0,   0,   208, 255, 64,  0,   144, 255, 15,  0,   128, 14,  61,  249, 160, 221, 160, 183, 175, 221, 175, 183,
    9, 0, 96,  0,   112, 0,   0,   0,   96,  0,   64,  0,   144, 255, 96,  0,   240, 255, 0,   0,   96,  0,   16,  0,   144, 255, 0,   16,  0,   0,   0,   0,   31,  174, 18,  144, 1,   174, 10,  144,
    9, 0, 160, 255, 112, 0,   0,   0,   160, 255, 240, 255, 0,   0,   160, 255, 64,  0,   144, 255, 160, 255, 16,  0,   144, 255, 0,   240, 244, 255, 252, 255, 31,  173, 0,   173, 19,  142, 10,  142,
    9, 0, 240, 255, 32,  1,   64,  255, 224, 255, 32,  0,   144, 255, 16,  0,   32,  1,   64,  255, 48,  0,   32,  0,   144, 255, 0,   0,   95,  251, 175, 240, 94,  145, 48,  150, 94,  132, 48,  127,
    9, 0, 224, 255, 64,  0,   192, 255, 224, 255, 32,  0,   144, 255, 240, 255, 32,  1,   96,  255, 240, 255, 32,  1,   64,  255, 13,  240, 36,  1,   116, 255, 49,  166, 48,  151, 93,  159, 94,  151,
    9, 0, 48,  0,   64,  0,   192, 255, 16,  0,   32,  1,   96,  255, 48,  0,   32,  0,   144, 255, 16,  0,   32,  1,   64,  255, 239, 15,  116, 1,   0,   0,   50,  166, 93,  159, 48,  152, 94,  152,
    9, 0, 16,  0,   96,  1,   80,  255, 240, 255, 96,  1,   80,  255, 16,  0,   32,  1,   64,  255, 240, 255, 32,  1,   64,  255, 0,   0,   1,   3,   73,  240, 86,  175, 86,  190, 71,  175, 71,  190,
    9, 0, 240, 255, 96,  1,   80,  255, 240, 255, 96,  1,   96,  255, 240, 255, 32,  1,   64,  255, 240, 255, 32,  1,   96,  255, 0,   240, 0,   0,   0,   0,   86,  195, 86,  201, 71,  191, 71,  201,
    9, 0, 16,  0,   96,  1,   80,  255, 16,  0,   32,  1,   64,  255, 16,  0,   96,  1,   96,  255, 16,  0,   32,  1,   96,  255, 0,   16,  0,   0,   0,   0,   86,  195, 71,  191, 86,  201, 71,  201,
    9, 0, 0,   0,   96,  1,   208, 255, 0,   0,   32,  1,   208, 255, 0,   0,   96,  1,   96,  255, 0,   0,   32,  1,   96,  255, 0,   240, 248, 255, 0,   0,   111, 206, 96,  206, 111, 175, 96,  175,
    9, 0, 64,  0,   160, 255, 208, 255, 96,  0,   240, 255, 208, 255, 64,  0,   160, 255, 0,   0,   96,  0,   240, 255, 0,   0,   111, 14,  24,  249, 14,  0,   159, 224, 136, 224, 159, 239, 136, 239,
    9, 0, 192, 255, 160, 255, 224, 255, 160, 255, 240, 255, 208, 255, 192, 255, 160, 255, 0,   0,   160, 255, 240, 255, 0,   0,   131, 241, 55,  249, 29,  0,   136, 224, 159, 224, 136, 238, 159, 238,
    9, 0, 208, 255, 96,  0,   0,   0,   208, 255, 32,  0,   144, 255, 64,  0,   96,  0,   0,   0,   64,  0,   32,  0,   144, 255, 0,   0,   101, 14,  4,   249, 40,  245, 40,  207, 62,  245, 62,  207,
    9, 0, 208, 255, 112, 0,   0,   0,   208, 255, 96,  0,   0,   0,   64,  0,   112, 0,   0,   0,   64,  0,   96,  0,   0,   0,   0,   0,   0,   0,   0,   240, 87,  214, 87,  207, 64,  214, 64,  207,
    9, 0, 208, 255, 160, 255, 224, 255, 48,  0,   160, 255, 224, 255, 208, 255, 160, 255, 0,   0,   64,  0,   160, 255, 0,   0,   0,   0,   0,   240, 36,  0,   207, 224, 168, 224, 207, 239, 168, 239};

AreaDefRow g_AreaDefRows[1] = {{{28, 0, 1, 128}, g_AreaDefTarget0}};

Callback g_AreaAreaScripts[4] = {Area_ClaimPartySlot2Type3, Area_ClaimPartySlot2Type4, Area_ClaimPartySlot2Type5, Area_ClaimPartySlot2Type2};

Callback g_AreaSteps[4] = {UI_MessageClearRequest, Area_AnswerPickMessageScript, func_801F4048, UI_MessageClear};

u8 D_801F558C[8] = {38, 25, 39, 36, 1, 133, 0, 0};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       g_AreaSetupLists,
                       g_AreaDefRows,
                       NULL,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[16],
                       g_AreaCameraScripts,
                       g_AreaExits,
                       NULL,
                       NULL,
                       g_AreaUnk2C,
                       14,
                       1,
                       0,
                       0,
                       g_AreaSteps,
                       NULL,
                       g_AreaAreaScripts,
                       NULL};

u16 D_801F55D8[14] = {65535, 65535, 65535, 65535, 65535, 44, 65535, 65535, 65535, 65535, 65535, 43, 8738, 34055};
