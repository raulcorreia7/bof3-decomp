/* area077: one source file; the bytes show no boundary inside this image. */
/* The shared area.h gives this symbol no arguments; this image's function reads two. */
#define Area_LighthouseDrawPanel Area_SharedVoidProto
#include "area077_14.h"

/* D_801F2C00 */
const EMIModuleId g_AreaModuleId = AREA_MODULE_ID(77);

static void Area_LighthouseDrawTrace(s32 x, s32 y);
static void Area_LighthouseTrailPush(void);
static void Area_LighthouseDrawTrail(void);
static void Area_DrawSpinTriangle(const SpinEffect* spin);
static void Area_LighthouseDrawSpark(void);

static void Area_LighthouseDrawPanel(s16 x, s16 y);
static s16  Area_LighthouseTraceShift(s32 origin_x, s32 origin_y, s16 scroll_x, s16 scroll_y, s16 radius, s16 focus_x);
static void Area_LighthouseFillRect(s16 x, s16 y, s16 w, s16 h);
static void Area_LighthousePlotPoint(Pos2* pos, u8 shade);
static void Area_LighthouseDrawTraceLines(u8 count, Pos2* current, RECT* rect);
static void Area_DrawLine(Pos2 first, Pos2 second, u8 shade);
static void Area_LighthouseTrailClear(void);
static void Area_LighthouseDrawFan(s32* pos, s16 radius, u8 center_shade, u8 rim_shade);
static void Area_PaletteCopyRow(s32 src_x, s32 src_y, s32 dest_x, s32 dest_y);
static void Area_LighthouseSlideDraw(void);
static void Area_ActorInitSlot(s32 type);
#undef Area_LighthouseDrawPanel
static void Area_LighthouseDrawPanel(s16 x, s16 y);

/* func_801F2C04 */
MATCH static s32 Area_LighthouseTraceUpdate(void) {
    SYS_DISPATCH_BYTE(D_801F6250, SELF(Actor)->header.mode);
}

MATCH void func_801F2C48(void) {
    Pos2* points;
    u8    i;

    i      = 0;
    points = AREA_LIGHTHOUSE_TRACE;
    do {
        points[i].vx                = 0;
        /* The Y column is its own address in the original; the two halves load apart. */
        AREA_LIGHTHOUSE_TRACE[i].vy = 0;
        i++;
    } while (i < 32);

    g_GameFlags |= GAME_FLAG_SCRIPT_ACTIVE;
    SELF(Actor)->screen_x         = 0;
    SELF(Actor)->screen_y         = 2560;
    SELF(Actor)->sort_key         = 0;
    SELF(Actor)->tint.bytes.rgb.r = 0;
    SELF(Actor)->header.mode++;
    if (SYS_TestFlag(g_SceneFlags, 0x25) != 0) {
        SND_SeqStop(0, 0);
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
    }
}

/* Slides the HUD banner down while its scene flag is set and steps the task out
 * on a cancel press or when the banner reaches its stop line. */
/* func_801F2D0C */
MATCH static void Area_LighthouseTraceTune(void) {
    u8  i;
    s16 count;

    /* FAKE: Area_LighthouseDrawPanel reads two arguments; the shared area prototype gives none. */
    ((void (*)(s32, s32))Area_LighthouseDrawPanel)(130, 10);
    i = 0;
    do {
        SELF(Actor)->screen_x++;
        if ((s16)SELF(Actor)->screen_x >= 72) {
            SELF(Actor)->screen_x = 0;
        }
        if (SYS_TestFlag(g_SceneFlags, 0x25) != 0) {
            SELF(Actor)->screen_y -= 16;
            if (SELF(Actor)->screen_y < 512) {
                SELF(Actor)->screen_y = 512;
            }
            SELF(Actor)->sort_key = SELF(Actor)->sort_key + ((g_FrameCount & 3) == 0);
            if (SELF(Actor)->sort_key >= 25) {
                SELF(Actor)->sort_key = 24;
            }
            COORD_INT(SELF(Actor)->pos.x) = 0;
        }
        Area_LighthouseTraceShift(130, 10, SELF(Actor)->screen_x, SELF(Actor)->screen_y, SELF(Actor)->sort_key, COORD_INT(SELF(Actor)->pos.x));
        i++;
    } while (i < 2);

    Area_LighthouseDrawTrace(130, 10);
    if (LOW(SELF(Actor)->screen_y) == 0x180200) { /* screen_y 512 with the counter at 24 */
        SELF(Actor)->header.mode++;
    } else if (((g_PadStates[0].pressed & g_InputMasks[INPUT_SLOT_CANCEL]) != 0) || ((g_PadStates[0].pressed & g_InputMasks[INPUT_SLOT_CONFIRM]) != 0)) {
        SELF(Actor)->header.mode = 3;
    }
}

/* Slides and spins the banner at (130, 10) while its scene flag is set, then steps the task out
 * on a confirm press or when the banner stops on its line. */
/* func_801F2EC0 */
MATCH static void Area_LighthouseTraceAim(void) {
    u8 i;

    if ((COORD_INT(SELF(Actor)->pos.x) == 8) && ((s16)SELF(Actor)->screen_x == 0x20)) {
        SELF(Actor)->tint.steps.delta.r = -0x80;
    }
    /* FAKE: Area_LighthouseDrawPanel reads two arguments; the shared area prototype gives none. */
    ((void (*)(s32, s32))Area_LighthouseDrawPanel)(130, 10);
    i = 0;
    do {
        SELF(Actor)->screen_x++;
        if ((s16)SELF(Actor)->screen_x >= 72) {
            SELF(Actor)->screen_x         = 0;
            COORD_INT(SELF(Actor)->pos.x) = (COORD_INT(SELF(Actor)->pos.x) - 8) & 0x1F;
        }
        Area_LighthouseTraceShift(130, 10, SELF(Actor)->screen_x, SELF(Actor)->screen_y, SELF(Actor)->sort_key, COORD_INT(SELF(Actor)->pos.x));
        if ((s16)SELF(Actor)->screen_x == 2) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 5));
        }
        i++;
    } while (i < 2);

    Area_LighthouseDrawTrace(130, 10);
    if ((g_PadStates[0].pressed & g_InputMasks[INPUT_SLOT_CONFIRM]) != 0) {
        if ((COORD_INT(SELF(Actor)->pos.x) == 8) && ((u32)(SELF(Actor)->screen_x - 0x1C) < 9)) {
            SYS_SetFlag(g_SceneFlags, 0x26);
        } else {
            SYS_ClearFlag(g_SceneFlags, 0x26);
        }
        SELF(Actor)->header.mode = 3;
    } else if ((g_PadStates[0].pressed & g_InputMasks[INPUT_SLOT_CANCEL]) != 0) {
        SELF(Actor)->header.mode = 3;
    }
}

/* func_801F307C */
MATCH static void Area_LighthouseTraceEnd(void) {
    if (SYS_TestFlag(g_SceneFlags, 37)) {
        if (SYS_TestFlag(g_SceneFlags, 38)) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x06));
        } else {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x04));
        }
    }
    SYS_ClearFlag(g_SceneFlags, 45);
    Actor_Clear();
}

MATCH static void func_801F30E8(s16 x0, s16 y0, s16 x1, s16 y1) {
    LINE_F2* line = GFX_CURSOR(LINE_F2);

    SetLineF2(line);
    PSX_SET_SEMI_TRANSPARENT(line);
    line->r0 = D_801F6B6C;
    line->g0 = D_801F6B70;
    setXY2(line, x0, y0, x1, y1);
    line->b0 = D_801F6B74;
    GFX_AddPrim(GFX_LAYER_UI, 16);
}

/* func_801F3198 */
MATCH static void Area_AddBlendDrawMode(u8 blend_mode) {
    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, blend_mode, FONT_TPAGE_X, FONT_TPAGE_Y));
}

/* Draws the village panel at (x, y): the two blended fills, the raised and lowered edge rows, the
 * eight-pixel grid with the bright centre row, and the tinted marks; then the actor tint steps down. */
/* func_801F31EC */
MATCH static void Area_LighthouseDrawPanel(s16 x, s16 y) {
    s16 left;
    s16 top;
    s16 right;
    s16 bottom;
    s16 inner_left;
    s16 inner_top;
    s16 inner_right;
    s16 inner_bottom;
    s16 step;
    s16 r;
    s16 g;
    u8  tint;

    left   = x;
    top    = y;
    right  = x + 0x47;
    bottom = y + 0x47;
    Area_AddBlendDrawMode(2);
    D_801F6B74 = 0x40;
    D_801F6B70 = 0x40;
    D_801F6B6C = 0x40;
    Area_LighthouseFillRect(x, y, 0x48, 0x48);
    Area_AddBlendDrawMode(1);
    D_801F6B70 = 0x40;
    D_801F6B74 = 0;
    D_801F6B6C = 0;
    Area_LighthouseFillRect(x, y, 0x48, 0x48);
    Area_AddBlendDrawMode(1);
    D_801F6B70   = 0x40;
    D_801F6B74   = 0;
    D_801F6B6C   = 0;
    inner_left   = x + 3;
    inner_bottom = y + 0x44;
    inner_right  = x + 0x44;
    inner_top    = y + 3;
    func_801F30E8(left, top, right, top);
    func_801F30E8(left, top, left, bottom);
    func_801F30E8(inner_left, inner_bottom, inner_right, inner_bottom);
    func_801F30E8(inner_right, inner_top, inner_right, inner_bottom);
    Area_AddBlendDrawMode(2);
    func_801F30E8(left, bottom, right, bottom);
    func_801F30E8(right, top, right, bottom);
    func_801F30E8(inner_left, inner_top, inner_right, inner_top);
    func_801F30E8(inner_left, inner_top, inner_left, inner_bottom);
    Area_AddBlendDrawMode(1);
    for (step = 0xC; step < 0x44; step += 8) {
        if (step == 0x24) {
            r = 0x40;
            g = 0;
        } else {
            r = 0;
            g = 0x40;
        }
        D_801F6B6C = 0;
        D_801F6B70 = 0x40;
        func_801F30E8(x + 4, y + step, x + 0x44, y + step);
        D_801F6B6C = r;
        D_801F6B70 = g;
        func_801F30E8(x + step, y + 4, x + step, y + 0x44);
    }
    D_801F6B6C = 0x80;
    tint       = SELF(Actor)->tint.bytes.rgb.r;
    D_801F6B74 = tint;
    D_801F6B70 = tint;
    func_801F30E8(x + 4, y + 0x24, x + 0xA, y + 0x24);
    func_801F30E8(x + 0x3E, y + 0x24, x + 0x44, y + 0x24);
    func_801F30E8(x + 0x21, y + 0xC, x + 0x27, y + 0xC);
    func_801F30E8(x + 0x21, y + 0x3C, x + 0x27, y + 0x3C);
    if (SELF(Actor)->tint.bytes.rgb.r != 0) {
        SELF(Actor)->tint.bytes.rgb.r -= 0x10;
    }
}

/* Appends the banner's leading point to the trail and returns the point's sine offset. */
/* func_801F35E0 */
MATCH static s16 Area_LighthouseTraceShift(s32 origin_x, s32 origin_y, s16 scroll_x, s16 scroll_y, s16 radius, s16 focus_x) {
    Pos2* current;
    Pos2* next;
    s16   offset;
    s16   y;
    s32   angle;
    s8    i;

    i       = 0x22;
    next    = &AREA_LIGHTHOUSE_TRACE[1];
    current = AREA_LIGHTHOUSE_TRACE;
    do {
        next[i] = current[i];
        i--;
    } while (i >= 0);

    AREA_LIGHTHOUSE_TRACE[0].vx = origin_x + 4 + scroll_x;
    angle                       = ((s16)scroll_y << 4) * (scroll_x - focus_x - 0x20);
    if (angle < 0) {
        angle += 0x3F;
    }
    offset                      = FIXED_MUL((s16)radius, rsin((u16)((u32)angle >> 6)));
    y                           = offset + 0x24;
    AREA_LIGHTHOUSE_TRACE[0].vy = origin_y;
    AREA_LIGHTHOUSE_TRACE[0].vy += y;
    return offset;
}

/* func_801F36E8 */
MATCH static void Area_LighthouseDrawTrace(s32 x, s32 y) {
    RECT rect;

    setRECT(&rect, x + 4, y + 4, 64, 64);
    Area_AddBlendDrawMode(1);
    if (D_800E4800 >= rect.x && D_800E4800 < rect.x + rect.w) {
        Area_LighthousePlotPoint(AREA_LIGHTHOUSE_TRACE, 128);
    }
    Area_LighthouseDrawTraceLines(72, AREA_LIGHTHOUSE_TRACE, &rect);
}

/* func_801F3778 */
MATCH static void Area_LighthouseDrawTraceLines(u8 count, Pos2* current, RECT* rect) {
    u8 shade;
    u8 i;

    shade = 0x40;
    for (i = 0; i < count - 1; i++) {
        if (current[1].vx >= rect->x && current[1].vx < rect->x + rect->w) {
            if (current[0].vx >= current[1].vx) {
                Area_DrawLine(current[0], current[1], shade);
            } else {
                Area_LighthousePlotPoint(&current[1], shade);
            }
        }
        if (shade != 0) {
            shade -= 2;
        }
        current++;
    }
}

/* func_801F3898 */
MATCH static void Area_DrawLine(Pos2 first, Pos2 second, u8 shade) {
    Pos2 delta;
    Pos2 swap;
    s16  step;
    s16  error;
    u8   i;

    delta.vx = (second.vx > first.vx) ? second.vx - first.vx : first.vx - second.vx;
    delta.vy = (second.vy > first.vy) ? second.vy - first.vy : first.vy - second.vy;
    if (delta.vy < delta.vx || delta.vy == 0) {
        if (first.vx > second.vx) {
            swap   = first;
            first  = second;
            second = swap;
        }
        step  = (second.vy > first.vy) ? 1 : -1;
        error = -delta.vx;
        for (i = 0; i < delta.vx; i++) {
            Area_LighthousePlotPoint(&first, shade);
            first.vx++;
            error += (u16)delta.vy * 2;
            if (error > 0) {
                first.vy += step;
                error -= (u16)delta.vx * 2;
            }
        }
    } else {
        if (first.vy > second.vy) {
            swap   = first;
            first  = second;
            second = swap;
        }
        step  = (second.vx > first.vx) ? 1 : -1;
        error = -delta.vy;
        for (i = 0; i < delta.vy; i++) {
            Area_LighthousePlotPoint(&first, shade);
            first.vy++;
            error += (u16)delta.vx * 2;
            if (error > 0) {
                first.vx += step;
                error -= (u16)delta.vy * 2;
            }
        }
    }
}

/* func_801F3B48 */
MATCH static void Area_LighthousePlotPoint(Pos2* pos, u8 shade) {
    TILE_1* tile = GFX_CURSOR(TILE_1);

    SetTile1(tile);
    PSX_SET_SEMI_TRANSPARENT(tile);
    setXY0(tile, pos->vx, pos->vy);
    setRGB0(tile, shade, shade, shade);
    GFX_AddPrim(GFX_LAYER_UI, 12);
}

/* func_801F3BC4 */
MATCH static void Area_LighthouseFillRect(s16 x, s16 y, s16 w, s16 h) {
    TILE* tile = GFX_CURSOR(TILE);

    SetTile(tile);
    PSX_SET_SEMI_TRANSPARENT(tile);
    tile->r0 = D_801F6B6C;
    tile->g0 = D_801F6B70;
    setXY0(tile, x, y);
    setWH(tile, w, h);
    tile->b0 = D_801F6B74;
    GFX_AddPrim(GFX_LAYER_UI, 16);
}

/* func_801F3C74 */
MATCH static void Area_LighthouseTrailUpdate(void) {
    SYS_DISPATCH_BYTE(D_801F6250 + 0x10, SELF(Actor)->header.mode);
}

/* func_801F3CB8 */
MATCH static void Area_LighthouseTrailStart(void) {
    WorldPos_Copy(&SELF(Actor)->pos, &D_80146954);
    SELF(Actor)->vel.x = 180;
    Area_LighthouseTrailClear();
    SELF(Actor)->header.mode++;
}

/* func_801F3D24 */
MATCH static void Area_LighthouseTrailFollow(void) {
    Actor* task;

    PushMatrix();
    task = SELF(Actor);
    if (task->vel.x == 0xA5) {
        D_800E5502 = 1;
    }
    if (task->vel.x >= 0x5B) {
        task->pos.x.fixed = D_80146954.x.fixed;
        task->pos.y.fixed = D_80146954.y.fixed;
        task->pos.z.fixed = D_80146954.z.fixed;
    }
    Area_LighthouseTrailPush();
    Area_LighthouseDrawTrail();
    Area_LighthouseDrawFan((s32*)AREA_LIGHTHOUSE_TRAIL->slots, 128, 128, 0);
    PopMatrix();
    if (--SELF(Actor)->vel.x == 0) {
        Actor_Clear();
    }
}

/* func_801F3E04 */
MATCH static void Area_LighthouseScatterUpdate(void) {
    SYS_DISPATCH_BYTE(D_801F6250 + 0x18, SELF(Actor)->header.mode);
}

/* func_801F3E48 */
MATCH static void Area_LighthouseScatterStart(void) {
    u8* spin;
    s32 i;

    SELF(Actor)->pos.x.fixed = 0x738000;
    SELF(Actor)->pos.y.fixed = 0xB8000;
    {
        Coord sample_x = {SELF(Actor)->pos.x.fixed};
        Coord sample_y = {SELF(Actor)->pos.y.fixed};

        SELF(Actor)->pos.z.fixed = TO_COORD(Area_HeightSample(sample_x.fixed, sample_y.fixed)) + 0x800000;
    }
    PushMatrix();
    spin = (u8*)AREA_LIGHTHOUSE_TRAIL->spins;
    i    = 0;
    do {
        Area_InitSpin(spin);
        i += 1;
        spin += 0x2C;
    } while ((i & BYTE_MASK) < 0x20U);
    PopMatrix();
    SELF(Actor)->vel.x = 0;
    SELF(Actor)->header.mode += 1;
}

/* func_801F3F08 */
MATCH static void Area_LighthouseScatterSpread(void) {
    u8          scratch[0x20];
    SpinEffect* spin;
    Actor*      work;
    s32         frame;
    u8          index;

    GFX_ADD_DRAW_MODE(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 0x380, 0x100));
    PushMatrix();
    Camera_SetMatrix(scratch);
    spin  = AREA_LIGHTHOUSE_TRAIL->spins;
    index = 0;
    do {
        Area_DrawSpinTriangle(spin);
        work = SELF(Actor);
        spin->spin_angle += 0x10;
        if (work->timer < 4) {
            spin->fade += 0x20;
        } else {
            spin->fade -= 2;
        }
        spin++;
        index += 1;
    } while (index < 0x20);

    PopMatrix();
    work        = SELF(Actor);
    frame       = work->vel.x + 1;
    work->vel.x = frame;
    if (frame >= 0xB9) {
        Actor_Clear();
    }
}

/* func_801F4034 */
MATCH static void Area_DispatchMode(void) {
    SYS_DISPATCH_BYTE(D_801F6250 + 0x20, SELF(Actor)->header.mode);
}

MATCH static void func_801F4078(void) {
    SELF(Actor)->pos.x.fixed = TO_COORD(116);
    SELF(Actor)->pos.y.fixed = TO_COORD(6);
    {
        Coord sample_x = {SELF(Actor)->pos.x.fixed};
        Coord sample_y = {SELF(Actor)->pos.y.fixed};

        SELF(Actor)->pos.z.fixed = TO_COORD(Area_HeightSample(sample_x.fixed, sample_y.fixed));
    }
    SELF(Actor)->vel.x = 300;
    SELF(Actor)->header.mode++;
}

/* func_801F40D4 */
MATCH static void Area_LighthouseCrackle(void) {
    if (SELF(Actor)->vel.x % 30 == 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 11));
    }
    if (SELF(Actor)->vel.x % 30 < 15) {
        Area_LighthouseDrawSpark();
    }
    if (--SELF(Actor)->vel.x == 0) {
        Actor_Clear();
    }
}

/* func_801F41B4 */
MATCH static void Area_LighthouseTrailClear(void) {
    AreaSlot* slot = AREA_LIGHTHOUSE_TRAIL->slots;
    u8        i;

    D_800E5500 = 0;
    D_800E5502 = 0;
    for (i = 0; i < AREA_SLOT_COUNT; i++, slot++) {
        slot->pos.x = SELF(Actor)->pos.x.fixed;
        slot->pos.y = SELF(Actor)->pos.y.fixed;
        slot->pos.z = SELF(Actor)->pos.z.fixed;
        slot->angle = 0;
    }
}

/* func_801F4220 */
MATCH static void Area_LighthouseTrailPush(void) {
    AreaSlot* slot;
    s32       cos;
    s32       sin;
    u8        i;

    slot = AREA_LIGHTHOUSE_TRAIL->slots + (AREA_SLOT_COUNT - 2);
    i    = 0;
    do {
        slot[1] = slot[0];
        i++;
        slot--;
    } while (i < AREA_SLOT_COUNT - 1);

    slot        = AREA_LIGHTHOUSE_TRAIL->slots;
    slot->pos.x = SELF(Actor)->pos.x.fixed;
    slot->pos.y = SELF(Actor)->pos.y.fixed;
    slot->pos.z = SELF(Actor)->pos.z.fixed + (rsin((u16) ~(g_FrameCount << 7)) << 10);
    slot->angle = D_800E5500;
    if (D_800E5502 != 0) {
        D_800E5500 += 0x40;
        if (D_800E5500 == 0) {
            D_800E5502 = 0;
        }
    }

    i = 0;
    do {
        cos = rcos(slot->angle) << 3;
        sin = rsin(slot->angle) << 11;
        setVector(&slot->edges[0], slot->pos.x, slot->pos.y + cos, slot->pos.z + sin);
        setVector(&slot->edges[1], slot->pos.x, slot->pos.y - cos, slot->pos.z - sin);
        i++;
        slot++;
    } while (i < AREA_SLOT_COUNT);
}

/* Draws the trail ribbon: one fading quad per pair of neighbouring slot edges. */
/* func_801F43C8 */
MATCH static void Area_LighthouseDrawTrail(void) {
    DVECTOR   first;
    DVECTOR   second;
    MATRIX    matrix;
    POLY_G4*  prim;
    AreaSlot* slot;
    s32       tpage;
    u8        i;
    u8        shade;

    tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 960, 0);
    GFX_ADD_DITHERED_DRAW_MODE(GFX_LAYER_UI, tpage & HALF_MASK);
    Camera_SetMatrix(&matrix);
    Camera_ProjectPoint(&AREA_LIGHTHOUSE_TRAIL->slots->edges[0].vx, &first);
    Camera_ProjectPoint(&AREA_LIGHTHOUSE_TRAIL->slots->edges[1].vx, &second);

    slot  = AREA_LIGHTHOUSE_TRAIL->slots;
    shade = 0x40;
    i     = 0;
    do {
        prim = GFX_CURSOR(POLY_G4);
        slot++;
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        i++;
        setXY2(prim, first.vx, first.vy, second.vx, second.vy);
        prim->r0 = prim->r1 = shade;
        prim->g0 = prim->b0 = prim->g1 = prim->b1 = shade / 2;
        Camera_ProjectPoint(&slot->edges[0].vx, &first);
        Camera_ProjectPoint(&slot->edges[1].vx, &second);
        shade--;
        prim->x2 = first.vx;
        prim->y2 = first.vy;
        prim->x3 = second.vx;
        prim->y3 = second.vy;
        prim->r2 = prim->r3 = shade;
        prim->g2 = prim->b2 = prim->g3 = prim->b3 = shade / 2;
        GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G4));
    } while (i < AREA_SLOT_COUNT - 1);
}

/* func_801F4550 */
MATCH static void Area_LighthouseDrawGlow(s32* pos, s16 radius) {
    MATRIX matrix;

    GFX_AddDitheredDrawMode(GFX_LAYER_UI, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 0x380, 0x100));
    Camera_SetMatrix(&matrix);
    Area_LighthouseDrawFan(pos, radius >> 2, 0x20, 0);
    Area_LighthouseDrawFan(pos, (radius * 2) >> 2, 0x20, 0);
    Area_LighthouseDrawFan(pos, (radius * 3) >> 2, 0x20, 0);
    Area_LighthouseDrawFan(pos, radius, 0x20, 0);
}

/* Draw a shaded disc at a world position: the projected centre and radius scale a 32-segment fan. */
/* func_801F462C */
MATCH static void Area_LighthouseDrawFan(s32* pos, s16 radius, u8 center_shade, u8 rim_shade) {
    DVECTOR  screen;
    Pos2     size;
    Vec2U16  projected;
    POLY_G3* packet;
    u16      angle;
    u16      next;
    u16      other;
    s16      screen_radius;
    s32      scale;

    Camera_ProjectPoint(pos, &screen);
    size.vx = radius;
    Game_ProjectWorldPoint(pos, &size, &projected);

    screen_radius = projected.x + (g_FrameCount & 1);
    angle         = 0;
    do {
        packet = GFX_BeginPolyG3(1);
        next   = angle + ONE / 32;
        other  = next & ANGLE_MASK;
        setXY2(packet, screen.vx, screen.vy, (s16)(screen.vx + (FIXED_MUL(screen_radius, rcos(angle)))), (s16)(screen.vy + (FIXED_MUL(screen_radius, rsin(angle)))));
        packet->x2 = (s16)(screen.vx + (FIXED_MUL(screen_radius, rcos(other))));
        scale      = rsin(other);
        packet->y2 = (s16)(screen.vy + (FIXED_MUL(screen_radius, scale)));
        setRGB0(packet, center_shade, center_shade, center_shade);
        setRGB1(packet, rim_shade, rim_shade, rim_shade);
        setRGB2(packet, rim_shade, rim_shade, rim_shade);
        GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G3));
        angle = next;
    } while ((u16)angle < ONE);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_DrawSpinTriangle.inc.c"

MATCH static void Area_DrawSpinTriangle(const SpinEffect* spin) {
    Area_DrawSpinTriangleOn(spin, 1);
}

/* Shared code, placed here for link order. */
#include "shared/Area_InitSpin.inc.c"

/* func_801F4B80 */
MATCH static void Area_LighthouseDrawSpark(void) {
    VECTOR   first;
    VECTOR   second;
    DVECTOR  screen;
    MATRIX   camera;
    LINE_F2* line;

    second.vx = SELF(Actor)->pos.x.fixed;
    first.vx  = second.vx;
    second.vy = SELF(Actor)->pos.y.fixed;
    first.vy  = second.vy;
    second.vz = SELF(Actor)->pos.z.fixed;
    first.vz  = second.vz;

    first.vx += (RANDOM_MASK(0xFF) << 8) - 0x8000;
    first.vy += (RANDOM_MASK(0xFF) << 8) - 0x8000;
    second.vx += (RANDOM_MASK(0xFF) << 8) - 0x8000;
    second.vy += (RANDOM_MASK(0xFF) << 8) - 0x8000;

    PushMatrix();
    Camera_SetMatrix(&camera);
    line = GFX_CURSOR(LINE_F2);
    SetLineF2(line);
    SetSemiTrans(line, 0);
    Camera_ProjectPoint(&first.vx, &screen);
    setXY0(line, screen.vx, screen.vy);
    Camera_ProjectPoint(&second.vx, &screen);
    line->x1 = screen.vx;
    line->y1 = screen.vy;
    line->r0 = line->g0 = line->b0 = 0xC0;
    GFX_AddPrim(GFX_LAYER_UI, 0x10);
    PopMatrix();
}

/* func_801F4CDC */
MATCH static void Area_LighthousePaletteUpdate(void) {
    SYS_DISPATCH_BYTE(D_801F6250 + 0x34, SELF(Actor)->header.step);
}

/* func_801F4D20 */
MATCH static void Area_LighthousePaletteStart(void) {
    u16 tile;

    tile = COORD_INT(SELF(Actor)->pos.y);
    if (((FIELD(s32, g_SceneEventFlags, 0x0) >> 4) & ((tile >> 4) & 0xF)) == (tile & 0xF)) {
        SELF(Actor)->header.step = 3;
        Area_PaletteCopyRow(D_801F6278[COORD_INT(SELF(Actor)->pos.x)], 9, D_801F6278[COORD_INT(SELF(Actor)->pos.x)], 0);
    } else {
        SELF(Actor)->header.step += 1;
        Area_PaletteCopyRow(D_801F6278[COORD_INT(SELF(Actor)->pos.x)], 1, D_801F6278[COORD_INT(SELF(Actor)->pos.x)], 0);
    }
    Area_PaletteCopyRow(D_801F627D[COORD_INT(SELF(Actor)->pos.x)], 8, D_801F627D[COORD_INT(SELF(Actor)->pos.x)], 0);
}

/* func_801F4DF8 */
MATCH static void Area_LighthousePaletteIdle(void) {
    u16 tile;

    Area_PaletteCopyRow(D_801F6278[COORD_INT(SELF(Actor)->pos.x)], 1, D_801F6278[COORD_INT(SELF(Actor)->pos.x)], 0);
    Area_PaletteCopyRow(D_801F627D[COORD_INT(SELF(Actor)->pos.x)], 8, D_801F627D[COORD_INT(SELF(Actor)->pos.x)], 0);
    tile = COORD_INT(SELF(Actor)->pos.y);
    if (((FIELD(s32, g_SceneEventFlags, 0x0) >> 4) & ((tile >> 4) & 0xF)) == (tile & 0xF)) {
        SELF(Actor)->timer   = 0;
        SELF(Actor)->counter = 0;
        SELF(Actor)->header.step += 1;
    }
}

/* func_801F4EC4 */
MATCH static void Area_LighthousePaletteFadeIn(void) {
    u8  ticks;
    u8  count;
    s32 row;

    ticks = SELF(Actor)->timer;
    if ((ticks % 5) == 0) {
        count = ticks / 5;
        row   = D_801F627D[COORD_INT(SELF(Actor)->pos.x)];
        Area_PaletteCopyRow(row, 8 - count, row, 0);
    }
    SELF(Actor)->timer++;
    if (SELF(Actor)->counter < 9) {
        Area_PaletteCopyRow(D_801F6278[COORD_INT(SELF(Actor)->pos.x)], SELF(Actor)->counter + 1, D_801F6278[COORD_INT(SELF(Actor)->pos.x)], 0);
    }
    SELF(Actor)->counter++;
    if (SELF(Actor)->timer >= 31) {
        SELF(Actor)->timer   = 0;
        SELF(Actor)->counter = 0;
        SELF(Actor)->header.step += 1;
    }
}

/* func_801F4FFC */
MATCH static void Area_LighthousePalettePulse(void) {
    u16 tile;

    if ((SELF(Actor)->timer & 3) == 0) {
        Area_PaletteCopyRow(D_801F627D[COORD_INT(SELF(Actor)->pos.x)], D_801F6298[(SELF(Actor)->timer >> 2) % 6], D_801F627D[COORD_INT(SELF(Actor)->pos.x)], 0);
    }
    Area_PaletteCopyRow(D_801F6278[COORD_INT(SELF(Actor)->pos.x)], 9, D_801F6278[COORD_INT(SELF(Actor)->pos.x)], 0);
    tile = COORD_INT(SELF(Actor)->pos.y);
    if (((LOW(g_SceneEventFlags) >> 4) & ((tile >> 4) & 0xF)) != (tile & 0xF)) {
        if (((SELF(Actor)->timer >> 2) % 6) == 0) {
            SELF(Actor)->timer   = 0;
            SELF(Actor)->counter = 0;
            SELF(Actor)->header.step += 1;
        }
    }
    SELF(Actor)->timer++;
}

/* func_801F515C */
MATCH static void Area_LighthousePaletteFadeOut(void) {
    s32 row;
    u32 block;
    u32 count;
    u8  ticks;

    ticks = SELF(Actor)->timer;
    if ((u8)(ticks % 5) == 0) {
        row = D_801F627D[COORD_INT(SELF(Actor)->pos.x)];
        Area_PaletteCopyRow(row, (u8)(ticks / 5) + 2, row, 0);
    }
    SELF(Actor)->timer++;
    block = SELF(Actor)->counter;
    if ((block & 1) == 0) {
        count = (u8)block;
        if (count < 9) {
            Area_PaletteCopyRow(D_801F6278[COORD_INT(SELF(Actor)->pos.x)], D_801F62A0[count >> 1], D_801F6278[COORD_INT(SELF(Actor)->pos.x)], 0);
        }
    }
    SELF(Actor)->counter++;
    if (SELF(Actor)->timer >= 0x1F) {
        SELF(Actor)->timer       = 0;
        SELF(Actor)->counter     = 0;
        SELF(Actor)->header.step = 1;
    }
}

/* func_801F529C */
MATCH static void Area_PaletteCopyRow(s32 src_x, s32 src_y, s32 dest_x, s32 dest_y) {
    u32  base;
    s32* src;
    s32* dest;
    s32  i;
    s32  word;

    base = 0x80037800;
    i    = 0;
    dest = (s32*)((dest_x << 9) + ((dest_y << 5) + base));
    src  = (s32*)((src_x << 9) + ((src_y << 5) + base));
    do {
        word = *src;
        src += 1;
        i += 1;
        *dest = word;
        dest += 1;
    } while (i < 8);
    g_GfxPalettePending = 1;
}

/* func_801F52F8 */
MATCH static void Area_LighthouseSlideUpdate(void) {
    SYS_DISPATCH_BYTE(D_801F6250 + 0x58, SELF(Actor)->header.step);
}

/* func_801F533C */
MATCH static void Area_LighthouseSlideStart(void) {
    Actor* work;

    work                   = SELF(Actor);
    COORD_INT(work->pos.z) = 800;
    work->header.step += 1;
    Area_LighthouseSlideDraw();
}

/* func_801F5374 */
MATCH static void Area_LighthouseSlideWaitScene(void) {
    if (g_AreaSceneMode != 0) {
        SELF(Actor)->header.step++;
    }
    Area_LighthouseSlideDraw();
}

/* func_801F53BC */
MATCH static void Area_LighthouseSlideOut(void) {
    Actor* work = SELF(Actor);

    work->pos.y.fixed += 0x2000;
    COORD_INT(work->pos.z) += 16;
    if (work->pos.y.fixed == TO_COORD(53)) {
        work->header.step++;
    }
    Area_LighthouseSlideDraw();
}

/* func_801F541C */
MATCH static void Area_LighthouseSlideWaitSceneEnd(void) {
    if (g_AreaSceneMode == 0) {
        SELF(Actor)->header.step++;
    }
    Area_LighthouseSlideDraw();
}

/* func_801F5464 */
MATCH static void Area_LighthouseSlideBack(void) {
    Actor* work = SELF(Actor);

    work->pos.y.fixed -= 0x2000;
    COORD_INT(work->pos.z) -= 16;
    if (work->pos.y.fixed == TO_COORD(52)) {
        work->header.step = 1;
    }
    Area_LighthouseSlideDraw();
}

/* func_801F54B8 */
MATCH static void Area_LighthouseSlideDraw(void) {
    POLY_FT4* prim;
    long      depth;
    long      flag;
    s32       x;
    s32       y;

    prim = GFX_CURSOR(POLY_FT4);
    x    = SELF(Actor)->pos.x.fixed >> 9;
    y    = SELF(Actor)->pos.y.fixed >> 9;
    SetPolyFT4(prim);
    SetShadeTex(prim, 0);
    g_ScratchPadVectors[0].vx = g_ScratchPadVectors[2].vx = x - 0x4040;
    g_ScratchPadVectors[1].vx = g_ScratchPadVectors[3].vx = x - 0x3F40;
    g_ScratchPadVectors[0].vy = g_ScratchPadVectors[1].vy = y - 0x4030;
    g_ScratchPadVectors[2].vy = g_ScratchPadVectors[3].vy = y - 0x3FD0;
    g_ScratchPadVectors[0].vz = g_ScratchPadVectors[1].vz = COORD_INT(SELF(Actor)->pos.z) - 0x30;
    g_ScratchPadVectors[2].vz = g_ScratchPadVectors[3].vz = COORD_INT(SELF(Actor)->pos.z) + 0x30;
    RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], &g_ScratchPadVectors[3], (long*)&prim->x0, (long*)&prim->x1, (long*)&prim->x2, (long*)&prim->x3, &depth,
                  &flag);
    Area_ApplyTileToQuad(AREA_SPIN_QUAD_WORD, prim, 1);
    Area_CellAddPrim(0x5D0000, 0x340000, 0, 0x28);
}

/* func_801F5608 */
MATCH static void Area_LighthouseGlowUpdate(void) {
    SYS_DISPATCH_BYTE(D_801F6250 + 0x6C, SELF(Actor)->header.step);
}

/* func_801F564C */
MATCH static void Area_LighthouseGlowStart(void) {
    SELF(Actor)->timer = 0;
    if (SYS_TestFlag(g_SceneEventFlags, 7)) {
        SELF(Actor)->header.step = 3;
    } else {
        Area_PaletteCopyRow(3, 0, 3, 3);
        SELF(Actor)->header.step++;
    }
}

/* func_801F56C4 */
MATCH static void Area_LighthouseGlowWait(void) {
    if (SYS_TestFlag(g_SceneEventFlags, 7) != 0) {
        SELF(Actor)->header.step++;
    }
}

/* func_801F5710 */
MATCH static void Area_LighthouseGlowBrighten(void) {
    Area_PaletteCopyRow(3, (SELF(Actor)->timer >> 1) + 5, 3, 3);
    Area_PaletteCopyRow(6, (SELF(Actor)->timer >> 1) + 0xB, 6, 9);
    SELF(Actor)->timer += 1;
    if (SELF(Actor)->timer >= 6U) {
        SELF(Actor)->header.step += 1;
    }
}

/* func_801F57BC */
MATCH static void Area_LighthouseGlowCycle(void) {
    Area_PaletteCopyRow(0x3, D_801F62CC[SELF(Actor)->timer & 3], 3, 3);
    Area_PaletteCopyRow(7, D_801F62DC[SELF(Actor)->timer & 0x3], 6, 9);
    Area_PaletteCopyRow(7, D_801F62DC[SELF(Actor)->timer & 0x3] + 1, 6, 10);
    SELF(Actor)->timer++;
}

/* Matches the two cell coordinates and the scene mode against the payload's two trigger
 * records, sets the matched record's flag on the scene event bank and queues SE 0x201. */
MATCH s32 func_801F5880(s32 x, s32 y) {
    s32 i;
    s32 off;
    u32 id0;
    u32 id1;
    u8* mode;

    if (SYS_TestFlag(D_80144EB8, 0x2C) != 0) {
        return 0;
    }
    i    = 0;
    id0  = x & BYTE_MASK;
    id1  = y & BYTE_MASK;
    mode = &g_Game.members[0].facing;
    off  = 0;
    for (; i < 2; i++, off += 4) {
        if (id0 == D_801F6B14[off] && id1 == D_801F6B15[off] && D_801F6B16[off] == *mode) {
            break;
        }
    }
    if (i == 2) {
        return 0;
    }
    if (SYS_TestFlag(g_SceneEventFlags, 0x1C) != 0) {
        return 0;
    }
    SYS_ToggleFlag(g_SceneEventFlags, D_801F6B17[i * 4]);
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x01));
    Scene_StartToggleLock(0xF);
    return 1;
}

/* func_801F599C */
MATCH static void Area_StartGeneFoundEvent(void) {
    Scene_StartEvent(0x2C, 0);
    g_SceneEventState.selection = 7;
}

/* func_801F59DC */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/UI_MessageAnswerSetFromAnswerMessages.inc.c"

/* func_801F5A08 */
MATCH static void Area_AnswerPickScript(void) {
    MESSAGE_REQUEST_CLEAR();
    switch (g_UIMessageChoice) {
        case 0:
            g_ScriptVars[0] = 1;
            break;
        case 1:
            g_ScriptVars[0] = 0;
            break;
    }
}

/* func_801F5A58 */
MATCH static void Area_LighthouseEnableSceneMode(void) {
    g_AreaSceneMode = 1;
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 2));
}

/* func_801F5A84 */
MATCH static void Area_LighthouseDisableSceneMode(void) {
    g_AreaSceneMode = 0;
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 2));
}

/* func_801F5AAC */
MATCH static void Area_LighthouseSpawnType3AtMember0(void) {
    Area_ClaimPartyActor(0, D_801F6B28, 3);
}

/* func_801F5B2C */
MATCH static void Area_LighthouseSpawnType4AtMember0(void) {
    Area_ClaimPartyActor(0, D_801F6B30, 4);
}

/* func_801F5BAC */
MATCH static void Area_TakeFlameChrysm(void) {
    Item_Remove(ITEM_CATEGORY_WEAPON, WEAPON_FLAME_CHRYSM, 1, 0);
}

/* func_801F5BD8 */
MATCH static void Area_LighthouseSetSceneEventFlag4(void) {
    SYS_SetFlag(g_SceneEventFlags, 4U);
}

/* func_801F5C00 */
MATCH static void Area_LighthouseSpawnType2AtMember0(void) {
    Area_ClaimPartyActor(0, D_801F6B38, 2);
}

/* func_801F5C80 */
MATCH static void Area_LighthouseSpawnType3AtMember1(void) {
    Area_ClaimPartyActor(1, D_801F6B40, 3);
}

/* func_801F5D00 */
MATCH static void Area_LighthouseSpawnType3AtMember2(void) {
    Area_ClaimPartyActor(2, D_801F6B48, 3);
}

/* func_801F5D80 */
MATCH static void Area_LighthouseLowerCameraWithSound(void) {
    g_AreaCameraRefreshCount = 2;
    g_AreaCameraOffsetY      = g_AreaCameraOffsetY - 0x14;
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0));
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_AddCameraOffsetY20.inc.c"

#include "overlays/area/shared/Area_ResetCameraOffsetY.inc.c"

/* func_801F5E04 */
MATCH static void Area_LighthouseSpawnType4AtMember1(void) {
    Area_ClaimPartyActor(1, D_801F62EC, 4);
}

/* func_801F5E84 */
MATCH static void Area_LighthouseSpawnType4AtMember2(void) {
    Area_ClaimPartyActor(2, D_801F62EC, 4);
}

/* func_801F5F04 */
MATCH static void Area_LighthouseSpawnType4AtMember0_801F5F04(void) {
    Area_ClaimPartyActor(0, D_801F62EC, 4);
}

/* func_801F5F84 */
MATCH static void Area_LighthouseSpawnType1AtMember0(void) {
    Area_ClaimPartyActor(0, D_801F6B50, 1);
}

/* func_801F6004 */
MATCH static void Area_LighthouseSpawnType3AtMember0_801F6004(void) {
    Area_ClaimPartyActor(0, D_801F6B58, 3);
}

/* func_801F6084 */
MATCH static void Area_LighthouseInitActor4A(void) {
    Area_ActorInitSlot(0x4A);
}

/* func_801F60A4 */
MATCH static void Area_LighthouseInitActor4C(void) {
    Area_ActorInitSlot(0x4C);
}

/* func_801F60C4 */
MATCH static void func_801F60C4(void) {
    AreaLoad*    load;
    ScriptState* state;
    u8*          table;
    u8*          base;
    u8*          entry;
    u8           index;
    ScriptState* record;
    u16          value;
    s32          distance;

    state = g_ScriptState;
    load  = g_AreaLoads[g_GameAreaId];
    table = load->scripts;
    base  = *(u8**)(table + state->script_index * 4);
    entry = base + state->cursor;
    index = entry[2];
    if (func_801FD34C(state, D_801F6B60[index][0], D_801F6B60[index][1], 0x40, -0x400, 4, 0)) {
        record = g_ScriptState;
        value  = record->cursor - 2;
    } else {
        if (index == 4) {
            distance                      = Area_HeightSample(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed);
            COORD_INT(SELF(Actor)->pos.z) = distance;
            Script_Select(0);
        }
        record = g_ScriptState;
        value  = record->cursor + 1;
    }
    record->cursor = value;
}

/* func_801F61DC */
MATCH static void Area_SetSceneMode2(void) {
    g_AreaSceneMode = 2;
}

/* func_801F61F0 */
MATCH static void Area_ActorInitSlot(s32 type) {
    SpawnedActor* record;
    u8            slot;

    slot = Actor_FindFreeSpawned();
    if (slot != GAME_NONE) {
        record               = &g_SpawnedActors[slot];
        record->header.flags = ACTOR_FLAG_IN_USE;
        record->type         = type;
    }
}
