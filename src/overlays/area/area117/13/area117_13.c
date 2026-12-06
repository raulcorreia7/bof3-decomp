/* area117: one source file; the bytes show no boundary inside this image. */
#include "area117_13.h"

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
    RotTransPers3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (long*)&prim->x0, (long*)&prim->x1, (long*)g_ScratchPad.unk_34, &depth, &flag);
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
    g_SceneEventState.selection = 5;
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/UI_MessageClearRequest.inc.c"

/* func_801F3FF0 */
MATCH static void Area_AnswerPickMessageScript(void) {
    s8 choice;

    choice             = g_UIMessageChoice;
    g_UIMessageRequest = D_801F55D8[choice];
    if (choice >= 0) {
        if (choice < 5) {
            g_ScriptVars[0] = 10;
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 5));
        }
    }
}

MATCH static void func_801F4048(void) {
    s8 choice = g_UIMessageChoice;

    g_UIMessageRequest = D_801F55E4[choice];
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
                if (SYS_TestFlag(g_SceneEventFlags, D_801F5591[bounds * 6]) != 0) {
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
                if (SYS_TestFlag(g_SceneEventFlags, D_801F5591[bounds * 6]) != 0) {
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
    if (SYS_TestFlag(g_SceneEventFlags, 0x1C) != 0) {
        return 0;
    }
    SYS_ToggleFlag(g_SceneEventFlags, D_801F55F3[i * 4]);
    Scene_StartToggleLock(0xF);
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
    return 1;
}
