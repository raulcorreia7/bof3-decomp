/* area104: code that recurs in other area overlays. */
#include "area104_14.h"
#include "area/map.h"

#include "overlays/area/shared/world_cloud.h"

#define WORLD_CLOUD_BRIGHT_PART_WORD ((0xBB28u << 16) | 0xA100u)
#define WORLD_CLOUD_DIM_PART_WORD    ((0xBB50u << 16) | 0x9100u)

MATCH void func_801F4238(void) {
    POLY_FT4* prim;
    SVECTOR*  quad;
    SVECTOR*  q1;
    SVECTOR*  q2;
    SVECTOR*  q3;
    long      depth;
    long      flag;
    s32       width;
    s32       base_size;
    s32       size;
    s32       x_high;
    s32       y_high;

    if (SELF(Actor)->header.step == 0) {
        COORD_INT(SELF(Actor)->pos.y) += g_FrameCount & 0xF;
        SELF(Actor)->header.step++;
    }
    if ((g_AreaDrawFlags & AREA_DRAW_CELL_LAYERS) == 0) {
        return;
    }

    width = SELF(Actor)->param.cloud_layer - 2;
    SELF(Actor)->pos.y.fixed += 0x800 + (width << 10);
    if (g_AreaMapBundle.height + 8 < COORD_INT(SELF(Actor)->pos.y)) {
        COORD_INT(SELF(Actor)->pos.y) = -8;
    }

    if (abs(g_AreaCamera.scroll_x.part.integer - COORD_INT(SELF(Actor)->pos.x)) >= WORLDMAP_CLOUD_DRAW_RANGE &&
        abs(g_AreaCamera.scroll_y.part.integer - COORD_INT(SELF(Actor)->pos.y)) >= WORLDMAP_CLOUD_DRAW_RANGE) {
        return;
    }

    prim   = (POLY_FT4*)g_GfxPrimCursor;
    x_high = (SELF(Actor)->pos.x.fixed >> 9) - (AREA_CELL_ORIGIN - AREA_CELL_HALF);
    y_high = (SELF(Actor)->pos.y.fixed >> 9) - (AREA_CELL_ORIGIN - AREA_CELL_HALF);
    SetPolyFT4(prim);
    SetShadeTex(prim, 0);
    quad      = g_ScratchPadVectors;
    q1        = quad + 1;
    q2        = quad + 2;
    q3        = quad + 3;
    base_size = (2 - width) << 8;
    size      = base_size;
    setVector(quad, x_high - size, y_high - size, 0);
    setVector(q1, x_high + size, y_high - size, 0);
    setVector(q2, x_high - size, y_high + size, 0);
    setVector(q3, x_high + size, y_high + size, 0);
    RotTransPers4(quad, q1, q2, q3, (long*)&prim->x0, (long*)&prim->x1, (long*)&prim->x2, (long*)&prim->x3, &depth, &flag);
    Area_ApplyTileToQuad(width | WORLD_CLOUD_BRIGHT_PART_WORD, prim, 1);
    GFX_AddPrim(GFX_LAYER_SCENE_BACK, sizeof(POLY_FT4));

    prim = (POLY_FT4*)g_GfxPrimCursor;
    SetPolyFT4(prim);
    SetShadeTex(prim, 0);
    size = base_size + abs(0xF - (g_FrameCount & 0x1F));
    setVector(quad, x_high - size, y_high - size, WORLD_CLOUD_DEPTH);
    setVector(q1, x_high + size, y_high - size, WORLD_CLOUD_DEPTH);
    setVector(q2, x_high - size, y_high + size, WORLD_CLOUD_DEPTH);
    setVector(q3, x_high + size, y_high + size, WORLD_CLOUD_DEPTH);
    RotTransPers4(quad, q1, q2, q3, (long*)&prim->x0, (long*)&prim->x1, (long*)&prim->x2, (long*)&prim->x3, &depth, &flag);
    Area_ApplyTileToQuad(width | WORLD_CLOUD_DIM_PART_WORD, prim, 1);
    GFX_AddPrim(4, sizeof(POLY_FT4));
}

/* func_801F45BC */
MATCH void Area_RunStepGauge(void) {
    u8* work = SELF(u8);

    ((Callback*)D_801F6B10)[FIELD(u8, work, 0x2u)]();
    Area_UpdateRunGauge();
}

#include "overlays/area/shared/Area_WalkByPad.h"

/* func_801F4608 */
MATCH void Area_TidalCavesWalkLeaderByPad(s32 input) {
    AREA_WALK_BY_PAD(Area_ProbeStep, Area_TestViewInput, Area_InteractStep);
}

#include "overlays/area/shared/Actor_FacingToward.h"

/* The probe loop matches area121 func_801F5028 but keeps a separate body: the functions have different names, addresses and parameter forms. */
/* func_801F4AE4 */
MATCH u8 Area_TurnToFreeFacing(s32 x, s32 y, s32 dir) {
    s32 tries;

    if ((u8)dir != 0xFF) {
        tries                  = 0;
        SELF(Actor)->direction = CALL_AS(s32 (*)(), Actor_FacingToward)();
        do {
            if (func_801B0E44() == 0 && Actor_FindInRange(x, y, 0) == -1) {
                break;
            }
            SELF(Actor)->direction = (SELF(Actor)->direction + 1) & 0x7;
            tries++;
        } while (tries < 8);
        if (tries < 8) {
            return 1;
        }
    }
    return 0;
}

#include "overlays/area/shared/Area_SteelBeachInteractStep.h"

/* func_801F4BB0 */
MATCH void Area_InteractStep(void) {
    AREA_STEEL_BEACH_INTERACT_STEP(Area_TurnToFreeFacing);
}

#include "overlays/area/shared/Area_SteelBeachProbeStep.h"

/* func_801F4D24 */
MATCH bool Area_ProbeStep(void) {
    AREA_STEEL_BEACH_PROBE_STEP(Area_TurnToFreeFacing);
}

MATCH void func_801F4DE0(void) {
    u8 count;

    g_Game.current->u.field.mode.unsigned_value = 1;
    count                                       = SELF(Actor)->timer;
    if (count == 0) {
        Area_TidalCavesWalkLeaderStep();
    } else {
        SELF(Actor)->timer = count - 1;
        Actor_MovementUpdate();
    }
}

#include "overlays/area/shared/Area_WalkStep.h"

/* func_801F4E3C */
MATCH void Area_TidalCavesWalkLeaderStep(void) {
    AREA_WALK_STEP(Area_TidalCavesWalkLeaderByPad);
}

#include "overlays/area/shared/Game_RequestMenuOnInput.h"

/* func_801F50A8 */
MATCH bool Area_TestViewInput(void) {
    if ((g_Game.flags & 0x2000) != 0) {
        return 0;
    }
    if ((g_Game.input & g_InputMasks[WORLD_INPUT_VIEW]) == 0) {
        return 0;
    }
    g_GameStateIndex         = 4;
    SELF(Actor)->header.step = 0;
    return 1;
}

#include "overlays/area/shared/Actor_StopMoving.h"

#include "overlays/area/shared/Actor_TurnByPad.h"

#include "overlays/area/shared/Area_UpdatePanelRun.h"

#include "overlays/area/shared/Area_UpdateRunGauge.h"

/* func_801F53D4 */
MATCH void Area_RunMode_801F53D4(void) {
    SYS_DISPATCH_BYTE(D_801F6B18, SELF(Actor)->header.mode);
}

/* kept: area121/14 func_801F595C holds the same torch gauge body; the two
 * images keep their own copy. */
/* Appends one textured torch gauge bar to the primitive cursor. */
/* func_801F5418 */
MATCH void Area_TorchGaugeDrawBar(s32 width, s32 palette) {
    POLY_FT4*       prim;
    TorchGaugeCells cells;

    prim  = (POLY_FT4*)g_GfxPrimCursor;
    cells = D_801F2C04;
    SetPolyFT4(prim);
    prim->tpage = getTPage(0, 0, 960, 0);
    prim->clut  = (cells.rows[(u8)palette].clut >> 4) | 0x7800;
    prim->x0    = 0xE4;
    prim->x1    = (u8)width + 0xE4;
    prim->y0    = 0x1D;
    prim->y1    = 0x1D;
    prim->x2    = prim->x0;
    prim->x3    = prim->x1;
    prim->y2    = prim->y0 + 0xA;
    prim->y3    = prim->y2;
    prim->u0    = cells.rows[(u8)palette].u;
    prim->u1    = prim->u0 + 4;
    prim->u2    = prim->u0;
    prim->u3    = prim->u1;
    prim->v0    = 0xD8;
    prim->v1    = 0xD8;
    setRGB0(prim, 0x80, 0x80, 0x80);
    prim->v2 = prim->v0 + 8;
    prim->v3 = prim->v2;
    GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, 0x28);
}

/* func_801F555C */
MATCH void Area_TorchGaugeDrawSprite(s16 x, s16 y, u8 row) {
    SPRT* sprite;

    GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_EFFECT_FRONT, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 768, 256));
    sprite = GFX_CURSOR(SPRT);
    SetSprt(sprite);
    setWH(sprite, 0x50, 0x20);
    sprite->clut = WORLD_SPRITE_CLUT;
    setXY0(sprite, x, y);
    setUV0(sprite, 0, row * 0x20 + 0x78);
    setRGB0(sprite, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL);
    GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(SPRT));
}

#include "overlays/area/shared/Area_UpdateTorchGauge.h"

/* func_801F564C */
MATCH void Area_TorchGaugeUpdate(void) {
    AREA_UPDATE_TORCH_GAUGE(!(g_ScenarioState.flags_01 & SCENARIO_STATE_SCRIPT_ACTIVE), (g_Game.members[0].timer == 0), Area_TorchGaugeDrawSprite, Area_TorchGaugeDrawBar);
}

/* func_801F5738 */
MATCH void Area_FollowLeaderDraw(void) {
    SELF(Actor)->pos.x.fixed      = g_Game.members[0].pos.x.fixed;
    SELF(Actor)->pos.y.fixed      = g_Game.members[0].pos.y.fixed;
    COORD_INT(SELF(Actor)->pos.z) = COORD_INT(g_Game.members[0].pos.z);
    Actor_ProjectForDraw();
    Area_TorchGaugeUpdate();
}

#include "overlays/area/shared/Area_SpawnSpinEffect.h"

#include "overlays/area/shared/Area_EndTurn.h"

#include "overlays/area/shared/Area_StartTurn.h"

#include "overlays/area/shared/Area_UpdateTurn.h"

MATCH void func_801F5B24(void) {
    Actor* work;
    u8     count;

    work  = SELF(Actor);
    count = work->unk_0A;
    if (count == 0) {
        work->pos.x.fixed = g_Game.members[0].pos.x.fixed;
        work->pos.y.fixed = g_Game.members[0].pos.y.fixed;
        work->pos.z.fixed = g_Game.members[0].pos.z.fixed + TO_COORD(128);
        Area_DrawRisingGroundQuad(work);
        SELF(Actor)->header.mode += 1;
        return;
    }
    work->unk_0A = count - 1;
}

#include "overlays/area/shared/Area_DrawRisingGroundQuad.h"

/* func_801F5BB0 */
MATCH void Area_DrawRisingGroundQuad(s32 actor) {
    AREA_DRAW_RISING_GROUND_QUAD();
}

MATCH void func_801F5E4C(void) {
    s8* state;
    s8* step;
    s8* flags;
    u8* request;
    s8  actor_index;
    s32 message;

    state = &g_SceneEventStep;
    switch (*state) {
        case 0:
            request = &g_GameStateIndex;
            if (*request == GAME_REQUEST_IDLE) {
                UI_MessageStartArea(MSG_AREA104_TIDE_BLOCKS_PATH);
                *request = GAME_REQUEST_MESSAGE;
                (*state)++;
            }
            break;
        case 1:
            if (g_GameStateIndex == GAME_REQUEST_IDLE) {
                Game_RequestAreaChange(AREA_ID_STEEL_BEACH_MAP, TO_COORD(25), TO_COORD(45), FACING_LEFT);
                g_GameFlags &= ~(GAME_FLAG_SCRIPT_ACTIVE | GAME_FLAG_MENU_LOCK);
                g_SceneEventMode = SCENE_EVENT_NONE;
                *state           = 0;
            }
            break;
        case 2:
            if (g_GameStateIndex == GAME_REQUEST_IDLE) {
                flags = &state[0x63C];
                if (SYS_TestFlag(flags, 0x5B) == 0) {
                    SYS_SetFlag(flags, 0x5B);
                    message = 2;
                } else {
                    message = 3;
                }
                MESSAGE_START_WAIT(message);
                step = &g_SceneEventStep;
                (*step)++;
            }
            break;
        case 3:
            if (g_GameStateIndex == GAME_REQUEST_IDLE) {
                g_GameFlags &= ~GAME_FLAG_SCRIPT_ACTIVE;
                actor_index = Actor_FindFreeSpawned();
                if (actor_index != (s8)GAME_NONE) {
                    g_SpawnedActors[actor_index].header.flags++;
                    g_SpawnedActors[actor_index].type               = 0x6A;
                    g_SpawnedActors[actor_index].layer              = 0x19;
                    g_SpawnedActors[actor_index].unk_0A             = 0;
                    g_SpawnedActors[actor_index].pos.x.part.integer = g_Game.members[0].pos.x.part.integer;
                    g_SpawnedActors[actor_index].pos.y.part.integer = g_Game.members[0].pos.y.part.integer;
                }
                SND_SeqStop(g_BGMTracks[g_SndBGMId].sep_slot, g_BGMTracks[g_SndBGMId].sequence);
                SND_BGMPlay(0x94, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
                g_SceneEventMode = SCENE_EVENT_NONE;
                *state           = 0;
            }
            break;
    }
}

/* Counts the timer down, changes area at zero and draws the seconds, tenths and a jittering last digit. */
MATCH void func_801F60C0(void) {
    s8 digit;

    if (g_GameStateIndex == GAME_REQUEST_AREA_CHANGE) {
        g_GameFlags &= ~GAME_FLAG_MENU_LOCK;
        Actor_Clear();
    } else if (g_GameStateIndex == GAME_REQUEST_IDLE && g_Game.members[0].header.mode == 0xC) {
        if (SELF(Actor)->unk_0A == 0) {
            if (SELF(Actor)->timer == 0) {
                Game_RequestAreaChange(AREA_ID_STEEL_BEACH_MAP, 0x190000, 0x2D0000, FACING_LEFT);
                g_GameFlags &= ~GAME_FLAG_MENU_LOCK;
                Actor_Clear();
                return;
            }
            SELF(Actor)->timer--;
            SELF(Actor)->unk_0A = 0x1D;
        } else {
            SELF(Actor)->unk_0A--;
        }
    }
    /* FAKE: the prototype takes u8, which zero-extends; retail calls without it and sign-extends. */
    ((void (*)())UI_WindowDraw)(0x7E, 0x2E, 0x48, 0x11, 0xF2, (s8)g_WindowStyle);
    UI_WindowDrawFrame(0x80, 0x30, 0x44, 0xD, 2);
    if (g_GameStateIndex == GAME_REQUEST_IDLE) {
        digit = RANDOM_MASK(3);
        digit = digit < 0 ? 0 : digit < 3 ? digit : 2;
    } else {
        digit = 0;
    }
    digit += (u8)(SELF(Actor)->unk_0A % 3) * 3;
    digit = digit < 0 ? 0 : digit < 10 ? digit : 9;
    sprintf(g_UITextFormatBuffer, D_801F2C08, SELF(Actor)->timer, (u8)(SELF(Actor)->unk_0A / 3), digit);
    g_UITextFormatBuffer[2] = 0x8F;
    if (SELF(Actor)->timer < 10 && (g_FrameCount & 4)) {
        UI_TextDrawAscii(0x8E, 0x30, UI_TEXT_HIGHLIGHT, g_UITextFormatBuffer);
    } else {
        UI_TextDrawAscii(0x8E, 0x30, UI_TEXT_NORMAL, g_UITextFormatBuffer);
    }
    func_801F6774();
    func_801F6368();
}

/* Draws a pulsing fan of 24 translucent red triangles around the leader's screen position. */
MATCH void func_801F6368(void) {
    POLY_F3* prim;
    s32      angle;
    s32      i;
    s32      centre_x;
    s32      centre_y;
    s32      x;
    s32      y;
    s32      radius;
    s32      shade;
    s32      tpage;

    x        = g_Game.members[0].pos.x.part.integer - 0x25;
    y        = g_Game.members[0].pos.y.part.integer - 0x2D;
    centre_x = FIXED_MUL((x - y), rcos(ANGLE_45)) + 0xFA;
    centre_y = FIXED_MUL((x + y), rcos(ANGLE_45)) + 0xAF;

    tpage = getTPage(0, 1, 896, 256);
    GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_EFFECT_FRONT, tpage);

    radius = 8 - ((g_FrameCount >> 1) & 7);
    shade  = ~(radius * 0x1E);
    i      = 0;
loop:
    prim = (POLY_F3*)g_GfxPrimCursor;
    setPolyF3(prim);
    SetSemiTrans(prim, 1);
    angle = i * 0xAA;
    setXY2(prim, centre_x, centre_y, centre_x + FIXED_MUL(radius, rcos(angle)), centre_y + FIXED_MUL(radius, rsin(angle)));
    i++;
    angle    = i * 0xAA;
    prim->x2 = centre_x + FIXED_MUL(radius, rcos(angle));
    prim->y2 = centre_y + FIXED_MUL(radius, rsin(angle));
    setRGB0(prim, shade, 0, 0);
    GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(POLY_F3));
    if (i < 0x18) {
        goto loop;
    }
}

#ifdef NON_MATCHING
NON_MATCHING void func_801F656C(void) {
    u8* base;
    s32 col;
    s32 row;
    s16 y;
    s32 v;
    u8  index;
    u8  pending;
    u8  next;

    base                         = MEM_PTR(u8, AREA_CODE_BASE + 4);
    row                          = 13;
    MEM(u16, AREA_CODE_BASE)     = 20;
    MEM(u16, AREA_CODE_BASE + 2) = 68;
    do {
        col = 5;
        y   = row;
        do {
            v     = func_801F66D0(col, y);
            *base = v | (func_801F66D0(col + 1, y) << 4);
            col += 2;
            base++;
        } while (col < 0x55);
        row++;
    } while (row < 0x52);
    index                  = g_GfxTransferCount;
    next                   = index + 1;
    pending                = g_GfxPalettePending + 1;
    D_80145A54[index]      = 0x380;
    D_80145A54[index + 20] = 0x100;
    (&D_80145A04)[index]   = AREA_CODE_BASE;
    D_800396C0[0]          = 0xFE10;
    D_800396C0[1]          = 0xDC00;
    D_800396C0[2]          = 0x8908;
    g_GfxTransferCount     = next;
    D_800396C0[3]          = 0x85F;
    g_GfxPalettePending    = pending;
}
#else
INCLUDE_ASM(func_801F656C);
#endif

MATCH s32 func_801F66D0(s16 cell_x, s16 cell_y) {
    switch (Area_CellGetCode(cell_x, cell_y) & BYTE_MASK) {
        case 0x00:
        case 0xAF:
        case 0xC0:
            return 0;
        case 0x10:
        case 0x50:
            return 2;
        case 0x40:
            return 1;
        case 0x51: /* the switch tree splits here, so the blocked run needs a case */
            return 3;
        default:
            return 3;
    }
}

MATCH void func_801F6774(void) {
    POLY_FT4* prim;
    POLY_F3*  triangle;
    s32       i;
    u16       tpage;
    u32       layer;
    u32       size;

    prim = (POLY_FT4*)g_GfxPrimCursor;
    setPolyFT4(prim);
    SetSemiTrans(prim, 1);
    tpage       = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 896, 256);
    layer       = GFX_LAYER_EFFECT_FRONT;
    size        = sizeof(*prim);
    prim->tpage = tpage;
    prim->clut  = getClut(96, 495);
    prim->u1 = 0x40, prim->u3 = 0x40, prim->v2 = 0x40, prim->v3 = 0x40;
    prim->u0 = 0, prim->u2 = 0, prim->v0 = 0, prim->v1 = 0;
    prim->x0 = 255;
    prim->x1 = 300;
    prim->x2 = 210;
    prim->y0 = 134;
    prim->y2 = prim->y1 = 179;
    prim->y3            = 224;
    prim->x3            = 255;
    setRGB0(prim, 0x80, 0x80, 0x80);
    GFX_AddPrim(layer, size);

    for (i = 0; i < 4; i++) {
        triangle = (POLY_F3*)g_GfxPrimCursor;
        setPolyF3(triangle);
        SetSemiTrans(triangle, 1);
        triangle->x0 = D_801F6B2C[i][0];
        triangle->x1 = D_801F6B2C[i][1];
        triangle->x2 = D_801F6B2C[i][2];
        triangle->y0 = D_801F6B2C[i][3];
        triangle->y1 = D_801F6B2C[i][4];
        triangle->y2 = D_801F6B2C[i][5];
        setRGB0(triangle, 0, 0, 0xB8);
        GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, 0x14);
    }

    if ((g_FrameCount & 7) == 0) {
        if ((g_FrameCount & 8) == 0) {
            D_800396C6 = 8;
        } else {
            D_800396C6 = 0x109F;
        }
        g_GfxPalettePending++;
    }
}
