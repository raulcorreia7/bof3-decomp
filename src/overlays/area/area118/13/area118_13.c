/* area118: the overlay's own code, ahead of the first recurring or proven edge. */
#include "area118_13.h"

/* func_801F2C04 */
MATCH static s32 Area_FactoryClockUpdate(void) {
    SYS_DISPATCH_BYTE(D_801F511C + 0x8, SELF(Actor)->header.mode);
}

MATCH void func_801F2C48(void) {
    D_801F59E4 = 0;
    SELF(Actor)->header.mode += 1;
}

/* Runs the scene clock while the field is free: a tick every 30 frames (40 in phase 1); 15 ticks step the task. */
/* func_801F2C6C */
MATCH static void Area_FactoryClockTick(void) {
    u16 clock;
    u8  phase;
    u8  frames;
    u8  tick;
    if (g_GameStateIndex == GAME_REQUEST_MESSAGE) {
        return;
    }
    if (g_GameEntryState == GAME_MODE_MESSAGE) {
        return;
    }
    if ((u8)g_Game.members[2].u.field.mode.value == 2) {
        return;
    }
    if (g_GameStateIndex == GAME_REQUEST_MENU) {
        return;
    }
    if (g_GameEntryState == GAME_MODE_MENU) {
        return;
    }
    if ((g_PadStates[0].pressed & g_InputMasks[FIELD_INPUT_MENU]) != 0) {
        return;
    }

    /* The packed word stays raw: bit-fields write each field back and grow the body. */
    clock  = D_801F59E4;
    phase  = clock >> 15;
    frames = (clock & 0x7F00) >> 8;
    tick   = clock;
    frames++;
    if ((phase == 0 && frames >= 30) || (phase != 0 && frames >= 40)) {
        frames = 0;
        tick++;
    }
    clock      = (phase << 15) | (frames << 8) | tick;
    D_801F59E4 = clock;
    if ((clock & BYTE_MASK) >= 15) {
        SELF(Actor)->header.mode++;
    }
}

/* func_801F2D78 */
MATCH static void Area_FactoryClockStop(void) {
    if (g_GameStateIndex != GAME_REQUEST_MESSAGE && g_GameEntryState != GAME_MODE_MESSAGE && g_Game.members[0].u.field.mode.unsigned_value != 2 && g_GameStateIndex != GAME_REQUEST_MENU &&
        g_GameEntryState != GAME_MODE_MENU && (g_PadStates[0].pressed & g_InputMasks[FIELD_INPUT_MENU]) == 0) {
        Game_SetScriptActive();
        g_ScenarioState.sub_step = 5;
        g_ScenarioState.step     = 7;
        Actor_Clear();
    }
}

/* func_801F2E20 */
MATCH static void Area_FactoryPulseUpdate(void) {
    SYS_DISPATCH_BYTE(D_801F511C + 0x14, SELF(Actor)->header.mode);
}

/* func_801F2E64 */
MATCH static void Area_FactoryPulseStart(void) {
    SELF(Actor)->timer       = 0;
    SELF(Actor)->header.mode = 1;
    D_801F59EC               = 0xF;
    D_801F59E8               = 0;
}

/* func_801F2EA0 */
MATCH static void Area_FactoryPulsePulse(void) {
    POLY_G4* prim;

    if (SELF(Actor)->timer++ >= 16) {
        D_801F59EC         = D_801F511C[D_801F59E8];
        SELF(Actor)->timer = 0;
        if (D_801F59E8++ >= 7) {
            D_801F59E8 = 0;
        }
    }
    GFX_AddDitheredDrawMode(GFX_LAYER_FIELD_SCENE, GetTPage(TPAGE_DEPTH_15BIT, TPAGE_ABR_SUB, 320, 320) & HALF_MASK);
    prim = GFX_CURSOR(POLY_G4);
    SetPolyG4(prim);
    setRGB0(prim, prim->r1 = D_801F59EC, prim->g1 = 0, prim->b1 = D_801F59EC);
    setRGB2(prim, prim->r3 = D_801F59EC, prim->g3 = 0, prim->b3 = D_801F59EC);
    setXY4(prim, 0, 0, SCREEN_WIDTH, 0, 0, 320, SCREEN_WIDTH, 320);
    SetSemiTrans(GFX_CURSOR(POLY_G4), 1);
    GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(POLY_G4));
}

/* func_801F3014 */
MATCH static void Area_FactoryGateUpdate(void) {
    SYS_DISPATCH_BYTE(D_801F511C + 0x50, SELF(Actor)->header.step);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/func_801F2C48.inc.c"

static void Area_FactoryDrawGate(s32 sample_height);
static void Area_FactoryWallShine(void);
static void Area_FactoryWallWaitSet(void);
static void Area_FactoryDrawWall(s32, s32);
static void Area_FactoryDrawWallLine(void);

/* Places the gate at its entry cell and height, marks its two cells closed (0x52) or, once its scene flag is set, open (0xA1), and starts the away step when the party stands in it. */
/* func_801F3058 */
MATCH static void Area_FactoryGateStart(void) {
    Actor* work;
    Actor* cell;
    Actor* gate;
    Actor* actor;
    s32    entry;
    s32    pair;
    s16    screen_y;
    s32    height;

    work                          = SELF(Actor);
    work->counter                 = COORD_INT(work->pos.y) + 1;
    cell                          = SELF(Actor);
    entry                         = COORD_INT(work->pos.x);
    cell->param.value             = D_801F5138[COORD_INT(cell->pos.y)];
    pair                          = entry * 2;
    gate                          = SELF(Actor);
    COORD_INT(gate->pos.x)        = D_801F515C[pair];
    COORD_INT(gate->pos.y)        = D_801F515D[pair];
    gate->direction               = entry == 0;
    height                        = Area_HeightSample(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed);
    COORD_INT(SELF(Actor)->pos.z) = -height / 2 - D_801F513C[entry];
    SELF(Actor)->sort_key         = D_801F513C[entry];
    SELF(Actor)->screen_x         = D_801F514C[entry];
    SELF(Actor)->screen_y         = 0;
    if (!SYS_TestFlag(D_80144ED0, SELF(Actor)->param.value)) {
        (g_AreaCellCodes + COORD_INT(SELF(Actor)->pos.y) * AREA_MAP_BUNDLE->width)[COORD_INT(SELF(Actor)->pos.x)]                                                                         = 0x52;
        (g_AreaCellCodes + (COORD_INT(SELF(Actor)->pos.y) + (SELF(Actor)->direction == FACING_UP_LEFT)) * AREA_MAP_BUNDLE->width)[COORD_INT(SELF(Actor)->pos.x) + SELF(Actor)->direction] = 0x52;
        SELF(Actor)->header.step                                                                                                                                                          = 5;
    } else {
        (g_AreaCellCodes + COORD_INT(SELF(Actor)->pos.y) * AREA_MAP_BUNDLE->width)[COORD_INT(SELF(Actor)->pos.x)]                                                                         = 0xA1;
        (g_AreaCellCodes + (COORD_INT(SELF(Actor)->pos.y) + (SELF(Actor)->direction == FACING_UP_LEFT)) * AREA_MAP_BUNDLE->width)[COORD_INT(SELF(Actor)->pos.x) + SELF(Actor)->direction] = 0xA1;
        SELF(Actor)->header.step++;
        AREA_ENTRY_CELL_AWAY_STEP(-0x100, 1)
    }
    Area_FactoryDrawGate(0);
}

/* func_801F33A4 */
MATCH static void Area_FactoryGateWait(void) {
    if (g_GameCellType == 0) {
        if (g_AreaSceneMode == SELF(Actor)->counter) {
            if (g_GameStateIndex == GAME_REQUEST_IDLE) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x00));
            }
            SELF(Actor)->header.step = 2;
        }
    }
    if (SELF(Actor)->direction != FACING_UP_LEFT) {
        if (abs(g_Game.members[0].pos.y.fixed - (TO_COORD(COORD_INT(SELF(Actor)->pos.y) + 1) | COORD_HALF)) <= COORD_HALF) {
            if (abs(g_Game.members[0].pos.x.fixed - TO_COORD(COORD_INT(SELF(Actor)->pos.x))) <= TO_COORD(1) ||
                abs(g_Game.members[0].pos.x.fixed - TO_COORD(COORD_INT(SELF(Actor)->pos.x) + 1)) <= TO_COORD(1)) {
                if (g_GameStateIndex == GAME_REQUEST_IDLE) {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x00));
                }
                SELF(Actor)->header.step = 2;
            }
        }
    } else {
        if (abs(g_Game.members[0].pos.x.fixed - (TO_COORD(COORD_INT(SELF(Actor)->pos.x) + 1) | COORD_HALF)) <= COORD_HALF) {
            if (abs(g_Game.members[0].pos.y.fixed - TO_COORD(COORD_INT(SELF(Actor)->pos.y))) <= TO_COORD(1) ||
                abs(g_Game.members[0].pos.y.fixed - TO_COORD(COORD_INT(SELF(Actor)->pos.y) + 1)) <= TO_COORD(1)) {
                if (g_GameStateIndex == GAME_REQUEST_IDLE) {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x00));
                }
                SELF(Actor)->header.step = 2;
            }
        }
    }
    Area_FactoryDrawGate(1);
}

/* func_801F3534 */
MATCH static void Area_FactoryGateLower(void) {
    SELF(Actor)->screen_y -= 0x20;
    if (SELF(Actor)->screen_y < -0xFF) {
        SELF(Actor)->header.step++;
    }
    Area_FactoryDrawGate(0);
}

MATCH static void func_801F3590(void) {
    Actor* work;

    if (g_GameCellType == 0 && g_AreaSceneMode == SELF(Actor)->counter) {
        return;
    }
    work = SELF(Actor);
    /* FAKE: keeps the work pseudo first in allocation, so the task pointer stays in a1 as retail has it. */
    FAKE_USE(work);
    if (work->direction != 0) {
        if (abs(g_Game.members[0].pos.y.fixed - (TO_COORD(COORD_INT(work->pos.y) + 1) | COORD_HALF)) > TO_COORD(2)) {
            goto advance;
        }
        if (abs(g_Game.members[0].pos.x.fixed - TO_COORD(COORD_INT(work->pos.x))) <= TO_COORD(2)) {
            return;
        }
        if (abs(g_Game.members[0].pos.x.fixed - TO_COORD(COORD_INT(work->pos.x) + 1)) <= TO_COORD(2)) {
            return;
        }
    } else {
        if (abs(g_Game.members[0].pos.x.fixed - (TO_COORD(COORD_INT(work->pos.x) + 1) | COORD_HALF)) > TO_COORD(2)) {
            goto advance;
        }
        if (abs(g_Game.members[0].pos.y.fixed - TO_COORD(COORD_INT(work->pos.y))) <= TO_COORD(2)) {
            return;
        }
        if (abs(g_Game.members[0].pos.y.fixed - TO_COORD(COORD_INT(work->pos.y) + 1)) <= TO_COORD(2)) {
            return;
        }
    }
advance:
    work->header.step = 4;
}

/* func_801F36B4 */
MATCH static void Area_FactoryGateRaise(void) {
    u16 count;

    count                 = SELF(Actor)->screen_y + 0x20;
    SELF(Actor)->screen_y = count;
    if ((s16)count >= 0) {
        Area_FactoryGateWait();
        if (SELF(Actor)->header.step == 2) {
            return;
        }
        if (g_GameStateIndex == GAME_REQUEST_IDLE) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x01));
        }
        SELF(Actor)->header.step = 1;
    }
    Area_FactoryDrawGate(0);
}

/* func_801F3748 */
MATCH static void Area_FactoryGateClosed(void) {
    if (SYS_TestFlag(D_80144ED0, SELF(Actor)->param.value)) {
        (g_AreaCellCodes + COORD_INT(SELF(Actor)->pos.y) * AREA_MAP_BUNDLE->width)[COORD_INT(SELF(Actor)->pos.x)]                                                                         = 0xA1;
        (g_AreaCellCodes + (COORD_INT(SELF(Actor)->pos.y) + (SELF(Actor)->direction == FACING_UP_LEFT)) * AREA_MAP_BUNDLE->width)[COORD_INT(SELF(Actor)->pos.x) + SELF(Actor)->direction] = 0xA1;
        SELF(Actor)->header.step                                                                                                                                                          = 1;
    }
    Area_FactoryDrawGate(1);
}

/* The tile row the actor's facing picks and the page word Area_ApplyTileToQuad
 * stamps into the quad; the page's low half is the actor's screen x. */
#define AREA118_FLOOR_QUAD_DIRECTION_STEP 0x29
#define AREA118_FLOOR_QUAD_SPRITE_WORD    (0x2650 << 16)

/* Lay the actor's floor quad on the cell: its long side follows the facing, and
 * the flag picks sampled terrain heights over the actor's cached height. */
/* func_801F381C */
MATCH static void Area_FactoryDrawGate(s32 sample_height) {
    POLY_FT4* prim;
    long      depth;
    long      flag;
    s32       x;
    s32       y;
    s32       x1;
    s32       y1;

    if ((g_AreaDrawFlags & AREA_DRAW_CELL_LAYERS) == 0) {
        return;
    }
    GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_FIELD_SCENE, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256));
    prim = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    SetShadeTex(prim, 0);
    if (SELF(Actor)->direction != 0) {
        g_ScratchPadVectors[0].vy = g_ScratchPadVectors[1].vy = g_ScratchPadVectors[2].vy = g_ScratchPadVectors[3].vy = ((FIX_INT(SELF(Actor)->pos.y.fixed) - 0x80) << 7) | 0x40;
        g_ScratchPadVectors[0].vx = g_ScratchPadVectors[2].vx = ((FIX_INT(SELF(Actor)->pos.x.fixed) - 0x7F) << 7) - ((u16)SELF(Actor)->screen_y - 0x40);
        g_ScratchPadVectors[1].vx = g_ScratchPadVectors[3].vx = ((FIX_INT(SELF(Actor)->pos.x.fixed) - 0x80) << 7) - ((u16)SELF(Actor)->screen_y + 0x40);
    } else {
        g_ScratchPadVectors[0].vx = g_ScratchPadVectors[1].vx = g_ScratchPadVectors[2].vx = g_ScratchPadVectors[3].vx = ((FIX_INT(SELF(Actor)->pos.x.fixed) - 0x80) << 7) | 0x40;
        g_ScratchPadVectors[0].vy = g_ScratchPadVectors[2].vy = ((FIX_INT(SELF(Actor)->pos.y.fixed) - 0x7F) << 7) + ((u16)SELF(Actor)->screen_y + 0x40);
        g_ScratchPadVectors[1].vy = g_ScratchPadVectors[3].vy = ((FIX_INT(SELF(Actor)->pos.y.fixed) - 0x80) << 7) + (s16)(SELF(Actor)->screen_y - 0x40);
    }
    if (sample_height != 0) {
        x                         = (g_ScratchPadVectors[0].vx + 0x4000) << 9;
        y                         = (g_ScratchPadVectors[0].vy + 0x4000) << 9;
        g_ScratchPadVectors[0].vz = -Area_HeightSample(x, y) / 2 - (u16)COORD_INT(SELF(Actor)->pos.z) - 0x140;
        g_ScratchPadVectors[2].vz = -Area_HeightSample(x, y) / 2 - (u16)COORD_INT(SELF(Actor)->pos.z);
        x1                        = (g_ScratchPadVectors[1].vx + 0x4000) << 9;
        y1                        = (g_ScratchPadVectors[1].vy + 0x4000) << 9;
        g_ScratchPadVectors[1].vz = -Area_HeightSample(x1, y1) / 2 - (u16)COORD_INT(SELF(Actor)->pos.z) - 0x140;
        g_ScratchPadVectors[3].vz = -Area_HeightSample(x1, y1) / 2 - (u16)COORD_INT(SELF(Actor)->pos.z);
    } else {
        g_ScratchPadVectors[0].vz = g_ScratchPadVectors[1].vz = (u16)SELF(Actor)->sort_key - 0x140;
        g_ScratchPadVectors[2].vz = g_ScratchPadVectors[3].vz = (u16)SELF(Actor)->sort_key;
    }
    RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], &g_ScratchPadVectors[3], (long*)&prim->x0, (long*)&prim->x1, (long*)&prim->x2, (long*)&prim->x3, &depth,
                  &flag);
    Area_ApplyTileToQuad((SELF(Actor)->direction * AREA118_FLOOR_QUAD_DIRECTION_STEP << 16) | AREA118_FLOOR_QUAD_SPRITE_WORD | (s16)SELF(Actor)->screen_x, prim, 1);
    GFX_AddPrim(GFX_LAYER_FIELD_SCENE, sizeof(POLY_FT4));
}

/* func_801F3C10 */
MATCH static void Area_FactoryMirrorGateUpdate(void) {
    SYS_DISPATCH_BYTE(D_801F511C + 0x68, SELF(Actor)->header.step);
}

/* func_801F3C54 */
MATCH static void Area_FactoryMirrorGateStart(void) {
    s32 entry;
    s32 pair;
    s32 height;
    s32 z;
    s16 screen_y;

    entry                         = COORD_INT(SELF(Actor)->pos.x);
    SELF(Actor)->counter          = 8 - entry;
    SELF(Actor)->param.value      = D_801F5138[COORD_INT(SELF(Actor)->pos.y)];
    pair                          = entry * 2;
    COORD_INT(SELF(Actor)->pos.x) = D_801F515C[pair];
    COORD_INT(SELF(Actor)->pos.y) = D_801F515D[pair];
    SELF(Actor)->direction        = entry == 0;

    height                        = Area_HeightSample(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed);
    z                             = -height / 2;
    COORD_INT(SELF(Actor)->pos.z) = z - D_801F513C[entry];
    SELF(Actor)->sort_key         = D_801F513C[entry];
    SELF(Actor)->screen_x         = D_801F514C[entry];
    SELF(Actor)->screen_y         = 0;

    (g_AreaCellCodes + COORD_INT(SELF(Actor)->pos.y) * AREA_MAP_BUNDLE->width)[COORD_INT(SELF(Actor)->pos.x)]       = 0x52;
    (g_AreaCellCodes + (COORD_INT(SELF(Actor)->pos.y) + 1) * AREA_MAP_BUNDLE->width)[COORD_INT(SELF(Actor)->pos.x)] = 0x52;
    SELF(Actor)->header.step++;

    if (abs(g_Game.members[0].pos.x.fixed - (TO_COORD(COORD_INT(SELF(Actor)->pos.x) + 1) | COORD_HALF)) <= COORD_HALF) {
        if (abs(g_Game.members[0].pos.y.fixed - TO_COORD(COORD_INT(SELF(Actor)->pos.y))) <= TO_COORD(1) ||
            abs(g_Game.members[0].pos.y.fixed - TO_COORD(COORD_INT(SELF(Actor)->pos.y) + 1)) <= TO_COORD(1)) {
            (g_AreaCellCodes + COORD_INT(SELF(Actor)->pos.y) * AREA_MAP_BUNDLE->width)[COORD_INT(SELF(Actor)->pos.x)]       = 0xA1;
            (g_AreaCellCodes + (COORD_INT(SELF(Actor)->pos.y) + 1) * AREA_MAP_BUNDLE->width)[COORD_INT(SELF(Actor)->pos.x)] = 0xA1;
            screen_y                                                                                                        = -0x100;
            SELF(Actor)->screen_y                                                                                           = screen_y;
            SELF(Actor)->header.step                                                                                        = 3;
        }
    }
    Area_FactoryDrawGate(0);
}

/* func_801F3EEC */
MATCH static void Area_FactoryMirrorGateWait(void) {
    if (g_AreaSceneMode == SELF(Actor)->counter) {
        if (g_GameStateIndex == GAME_REQUEST_IDLE) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x00));
        }
        (g_AreaCellCodes + COORD_INT(SELF(Actor)->pos.y) * AREA_MAP_BUNDLE->width)[COORD_INT(SELF(Actor)->pos.x)]       = 0xA1;
        (g_AreaCellCodes + (COORD_INT(SELF(Actor)->pos.y) + 1) * AREA_MAP_BUNDLE->width)[COORD_INT(SELF(Actor)->pos.x)] = 0xA1;
        SELF(Actor)->header.step                                                                                        = 2;
    }
    Area_FactoryDrawGate(1);
}

MATCH static void func_801F3FD0(void) {
    if (g_AreaSceneMode != SELF(Actor)->counter) {
        if (abs(g_Game.members[0].pos.x.fixed - (TO_COORD((s32)COORD_INT(SELF(Actor)->pos.x) + 1) | COORD_HALF)) > TO_COORD(2) ||
            (abs(g_Game.members[0].pos.y.fixed - TO_COORD((s32)COORD_INT(SELF(Actor)->pos.y))) > TO_COORD(2) &&
             abs(g_Game.members[0].pos.y.fixed - TO_COORD((s32)COORD_INT(SELF(Actor)->pos.y) + 1)) > TO_COORD(2))) {
            (g_AreaCellCodes + COORD_INT(SELF(Actor)->pos.y) * AREA_MAP_BUNDLE->width)[COORD_INT(SELF(Actor)->pos.x)]       = 0x52;
            (g_AreaCellCodes + (COORD_INT(SELF(Actor)->pos.y) + 1) * AREA_MAP_BUNDLE->width)[COORD_INT(SELF(Actor)->pos.x)] = 0x52;
            SELF(Actor)->header.step                                                                                        = 4;
        }
    }
    Area_FactoryDrawGate(0);
}

/* func_801F410C */
MATCH static void Area_FactoryWallUpdate(void) {
    SYS_DISPATCH_BYTE(D_801F511C + 0x80, SELF(Actor)->header.step);
}

/* func_801F4150 */
MATCH static void Area_FactoryWallStart(void) {
    s16 distance;
    s32 y;

    SELF(Actor)->param.value      = COORD_INT(SELF(Actor)->pos.x);
    SELF(Actor)->pos.x.fixed      = TO_COORD((s32)D_801F51B0[SELF(Actor)->param.value * 2]);
    y                             = (s32)D_801F51B1[SELF(Actor)->param.value * 2] << 16;
    SELF(Actor)->pos.y.fixed      = y;
    distance                      = Area_HeightSample(SELF(Actor)->pos.x.fixed, y);
    COORD_INT(SELF(Actor)->pos.z) = -distance / 2 - D_801F51B4[SELF(Actor)->param.value];
    SELF(Actor)->param.value++;
    if (SYS_TestFlag(D_80144ED0, D_801F5198[SELF(Actor)->param.value]) != 0) {
        SELF(Actor)->header.step++;
        Area_FactoryWallShine();
    } else {
        SELF(Actor)->header.step = 3;
        Area_FactoryWallWaitSet();
    }
}

/* func_801F4278 */
MATCH static void Area_FactoryWallShine(void) {
    u8* flags;

    flags = D_80144ED0;
    if (!SYS_TestFlag(flags, D_801F5198[SELF(Actor)->param.value])) {
        SELF(Actor)->timer = 9;
        SELF(Actor)->header.step++;
    }
    Area_FactoryDrawWall(SELF(Actor)->param.value + SYS_TestFlag(flags, D_801F5138[SELF(Actor)->param.value]) * 4 + 1, 0x40);
    Area_FactoryDrawWallLine();
}

/* func_801F4340 */
MATCH static void Area_FactoryWallSink(void) {
    SELF(Actor)->timer--;
    if (SELF(Actor)->timer == 0) {
        SELF(Actor)->header.step++;
    }
    Area_FactoryDrawWall(0, 0x40);
    Area_FactoryDrawWall(SELF(Actor)->param.value + SYS_TestFlag(D_80144ED0, D_801F5138[SELF(Actor)->param.value]) * 4 + 1, SELF(Actor)->timer << 3);
    Area_FactoryDrawWallLine();
}

/* func_801F43FC */
MATCH static void Area_FactoryWallWaitSet(void) {
    if (SYS_TestFlag(D_80144ED0, D_801F5198[SELF(Actor)->param.value])) {
        SELF(Actor)->timer = 9;
        SELF(Actor)->header.step++;
    }
    Area_FactoryDrawWall(0, 64);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_FadingCellStep.inc.c"

/* func_801F447C */
MATCH static void Area_FactoryWallFlash(void) {
    AREA_FADING_CELL_STEP(D_801F5138, Area_FactoryDrawWall, Area_FactoryDrawWallLine);
}

/* Lays the textured quad over the neighbouring cells at the actor's position. */
/* func_801F4634 */
MATCH static void Area_FactoryDrawWall(s32 tile, s32 height) {
    POLY_FT4* prim;
    long      depth;
    long      flag;
    s32       x;
    s32       y;
    s32       x1;
    s32       y1;
    SVECTOR*  vectors;

    vectors       = g_ScratchPadVectors;
    vectors[0].vx = vectors[1].vx = vectors[2].vx = vectors[3].vx = ((FIX_INT(SELF(Actor)->pos.x.fixed) - 0x80) << 7) + 0x40;
    vectors[0].vy = vectors[2].vy = ((FIX_INT(SELF(Actor)->pos.y.fixed) - 0x80) << 7) + height - 8;
    vectors[1].vy = vectors[3].vy = ((FIX_INT(SELF(Actor)->pos.y.fixed) - 0x80) << 7) - height + 8;
    x                             = (vectors[0].vx + 0x4000) << 9;
    y                             = (vectors[0].vy + 0x4000) << 9;
    vectors[0].vz                 = -Area_HeightSample(x, y) / 2 - COORD_INT(SELF(Actor)->pos.z) - height + 8;
    vectors[2].vz                 = -Area_HeightSample(x, y) / 2 - COORD_INT(SELF(Actor)->pos.z) + height;
    x1                            = (vectors[1].vx + 0x4000) << 9;
    y1                            = (vectors[1].vy + 0x4000) << 9;
    vectors[1].vz                 = -Area_HeightSample(x1, y1) / 2 - COORD_INT(SELF(Actor)->pos.z) - height + 8;
    vectors[3].vz                 = -Area_HeightSample(x1, y1) / 2 - COORD_INT(SELF(Actor)->pos.z) + height;
    prim                          = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    SetShadeTex(prim, 0);
    RotTransPers4(&vectors[0], &vectors[1], &vectors[2], &vectors[3], (long*)&prim->x0, (long*)&prim->x1, (long*)&prim->x2, (long*)&prim->x3, &depth, &flag);
    Area_ApplyTileToQuad(((0x2850 << 16) | 0xF3) + tile, prim, 1);
    Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 1, sizeof(POLY_FT4));
}

/* Draws the actor's cell outline as a projected line, with its vertex heights
 * lifted off the sampled ground and the actor's stage height. */
/* Area_FactoryDrawWallLine */
/* func_801F48E0 */
MATCH static void Area_FactoryDrawWallLine(void) {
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
    shade    = (g_FrameCount & 1) << 7;
    prim->b0 = shade;
    prim->g0 = shade;
    prim->r0 = shade;
    g_ScratchPadVectors[0].vz =
        -Area_HeightSample((g_ScratchPadVectors[0].vx + 0x4000) << 9, (g_ScratchPadVectors[0].vy + 0x4000) << 9) / 2 - COORD_INT(SELF(Actor)->pos.z) - 60 + (g_FrameCount % 48) * 2;
    g_ScratchPadVectors[1].vz =
        -Area_HeightSample((g_ScratchPadVectors[1].vx + 0x4000) << 9, (g_ScratchPadVectors[1].vy + 0x4000) << 9) / 2 - COORD_INT(SELF(Actor)->pos.z) - 60 + (g_FrameCount % 48) * 2;
    RotTransPers3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (long*)&prim->x0, (long*)&prim->x1, (long*)g_ScratchPad.unk_34, &depth, &flag);
    Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 1, sizeof(LINE_F2));

    tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, tpage, NULL);
    Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 1, sizeof(DR_MODE));
}

/* Area_ClaimPartySlot0Type1 */
/* Area_ClaimPartySlot0Type1 */
/* func_801F4B88 */
MATCH static void Area_ClaimPartySlot0Type1(void) {
    Area_ClaimPartyActor(0, (D_801F511C + 0x9Cu), 1);
}
