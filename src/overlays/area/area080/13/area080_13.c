/* area080: one source file; the bytes show no boundary inside this image. */
#include "area080_13.h"

/* D_801F2C00 */
const EMIModuleId g_AreaModuleId = AREA_MODULE_ID(80);

static void  Area_ClearSparks(void);
static void  Area_ProjectRing(AreaRing* ring);
static void  Area_ContestRingDraw(AreaRing* ring);
static void  Area_ContestSparksStep(void);
static void  Area_ContestSparkEmit(void);
static void  Area_ContestRingDrawCone(AreaRing* ring);
static void* Area_FindFreeSpark(void);

/* area080's code in link order: one translation unit for the whole .text run. */

/* func_801F2C04 */
MATCH static void Area_RunMode(void) {
    SYS_DISPATCH_BYTE(D_801F3DAC, SELF(Actor)->header.mode);
}

/* func_801F2C48 */
MATCH void Area_ContestRingStart(void) {
    Actor*    work;
    AreaRing* ring;

    work = SELF(Actor);
    WorldPos_Copy(&work->pos, &D_80146954);

    ring       = AREA_WORK_AS(AreaRing);
    D_801F44A0 = ring;
    setVector(&ring->base, work->pos.x.fixed, work->pos.y.fixed, work->pos.z.fixed + TO_COORD(2048));
    setVector(&ring->center, work->pos.x.fixed, work->pos.y.fixed, work->pos.z.fixed);
    ring->unk_22 = 32;
    ring->unk_23 = 0;
    ring->radius = 0;

    Area_ClearSparks();

    SELF(Actor)->timer = AREA_RING_STEP_FRAMES;
    SELF(Actor)->header.mode += 1;
}

/* func_801F2D34 */
MATCH static void Area_ContestRingFadeIn(void) {
    u8 remaining;

    D_801F44A0->unk_23 += 3;
    Area_ProjectRing(D_801F44A0);
    Area_ContestRingDraw(D_801F44A0);
    ACTOR_COUNT_DOWN(SELF(Actor), remaining, timer);
    if (!(remaining & BYTE_MASK)) {
        Area_ClearSparks();
        SELF(Actor)->timer = 120;
        SELF(Actor)->header.mode++;
    }
}

/* func_801F2DE0 */
MATCH static void Area_ContestRingSparks(void) {
    u8 remaining;

    Area_ProjectRing(D_801F44A0);
    Area_ContestRingDraw(D_801F44A0);
    Area_ContestSparksStep();
    Area_ContestSparkEmit();
    remaining          = SELF(Actor)->timer - 1;
    SELF(Actor)->timer = remaining;
    if (!(remaining & BYTE_MASK)) {
        SELF(Actor)->timer = 30;
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801F2E7C */
MATCH static void Area_ContestRingWiden(void) {
    s16 radius;
    u8  timer;

    radius             = D_801F44A0->radius + 0x30;
    D_801F44A0->radius = radius;
    if (radius > 384) {
        D_801F44A0->radius = 384;
    }
    Area_ProjectRing(D_801F44A0);
    Area_ContestRingDraw((s32)D_801F44A0);
    Area_ContestRingDrawCone(D_801F44A0);
    Area_ContestSparksStep();
    ACTOR_COUNT_DOWN(SELF(Actor), timer, timer);
    if ((timer & BYTE_MASK) == 0) {
        SELF(Actor)->timer = 120;
        SELF(Actor)->header.mode++;
    }
}

/* func_801F2F50 */
MATCH static void Area_ContestRingFollow(void) {
    u8 remaining;

    setVector(&D_801F44A0->center, D_80146954.x.fixed, D_80146954.y.fixed, D_80146954.z.fixed);
    Area_ProjectRing(D_801F44A0);
    Area_ContestRingDraw(D_801F44A0);
    Area_ContestRingDrawCone(D_801F44A0);
    Area_ContestSparksStep();
    ACTOR_COUNT_DOWN(SELF(Actor), remaining, timer);
    if (!(remaining & BYTE_MASK)) {
        SELF(Actor)->timer = AREA_RING_STEP_FRAMES;
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801F3018 */
MATCH static void Area_ContestRingFadeOut(void) {
    u8 remaining;

    D_801F44A0->unk_23 -= 3;
    Area_ProjectRing(D_801F44A0);
    Area_ContestRingDraw(D_801F44A0);
    Area_ContestRingDrawCone(D_801F44A0);
    Area_ContestSparksStep();
    ACTOR_COUNT_DOWN(SELF(Actor), remaining, timer);
    if (!(remaining & BYTE_MASK)) {
        Actor_Clear();
    }
}

#include "Area_ProjectRing.h"

/* Fill the screen above and below the ring with its band shade and draw the
 * band between each pair of ring points. */
/* func_801F31A0 */
MATCH static void Area_ContestRingDraw(AreaRing* ring) {
    POLY_F4* poly;
    TILE*    tile;
    u8       shade;
    s16      top;
    s16      bottom;
    u8       i;
    u8       j;

    GFX_AddDitheredDrawMode(GFX_LAYER_UI, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, FONT_TPAGE_X, FONT_TPAGE_Y));

    top    = 0;
    bottom = 0xF0;
    i      = 0;
    do {
        j = (i + 1) & (AREA_RING_POINTS - 1);
        if (top < ring->screen[i].vy) {
            top = ring->screen[i].vy;
        }
        if (ring->screen[i].vy < bottom) {
            bottom = ring->screen[i].vy;
        }

        poly = GFX_CURSOR(POLY_F4);
        SetPolyF4(poly);
        PSX_SET_SEMI_TRANSPARENT(poly);
        poly->x0 = ring->screen[i].vx;
        poly->y0 = poly->y1 = ring->screen[i].vy;
        poly->x2            = ring->screen[j].vx;
        poly->y2 = poly->y3 = ring->screen[j].vy;
        if (ring->screen_center.vx < (ring->screen[i].vx + ring->screen[j].vx) >> 1) {
            poly->x3 = 0x140;
            poly->x1 = 0x140;
        } else {
            poly->x3 = 0;
            poly->x1 = 0;
        }
        shade    = ring->unk_23;
        poly->b0 = shade;
        poly->g0 = shade;
        poly->r0 = shade;
        GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_F4));
        i++;
    } while (i < AREA_RING_POINTS);

    tile = GFX_CURSOR(TILE);
    SetTile(tile);
    PSX_SET_SEMI_TRANSPARENT(tile);
    setXY0(tile, 0, 0);
    setWH(tile, 0x140, bottom);
    shade    = ring->unk_23;
    tile->b0 = shade;
    tile->g0 = shade;
    tile->r0 = shade;
    GFX_AddPrim(GFX_LAYER_UI, sizeof(TILE));

    tile = GFX_CURSOR(TILE);
    SetTile(tile);
    PSX_SET_SEMI_TRANSPARENT(tile);
    setXY0(tile, 0, top);
    setWH(tile, 0x140, 0xF0 - top);
    shade    = ring->unk_23;
    tile->b0 = shade;
    tile->g0 = shade;
    tile->r0 = shade;
    GFX_AddPrim(GFX_LAYER_UI, sizeof(TILE));
}

/* func_801F33DC */
MATCH static void Area_ContestRingDrawCone(AreaRing* ring) {
    POLY_F3* poly;
    u8       shade;
    u8       i;
    u8       j;

    GFX_AddDitheredDrawMode(GFX_LAYER_UI, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y));
    for (i = 0; i < AREA_RING_POINTS; i++) {
        j = (i + 1) & (AREA_RING_POINTS - 1);
        if (MATH_TriangleWinding((Pos2*)&ring->screen_base, (Pos2*)&ring->screen[i], (Pos2*)&ring->screen[j]) > 0) {
            poly = GFX_CURSOR(POLY_F3);
            SetPolyF3(poly);
            PSX_SET_SEMI_TRANSPARENT(poly);
            setXY3(poly, ring->screen_base.vx, ring->screen_base.vy, ring->screen[i].vx, ring->screen[i].vy, ring->screen[j].vx, ring->screen[j].vy);
            shade    = ring->unk_22;
            poly->b0 = shade;
            poly->g0 = shade;
            poly->r0 = shade;
            GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_F3));
        }
    }
}

MATCH static void Area_DrawSpark(AreaSparkSlot* spark) {
    CVECTOR  color;
    CVECTOR  delta;
    MATRIX   camera;
    LINE_F2* line;
    POLY_G4* poly;
    s8       i;

    GFX_AddDitheredDrawMode(GFX_LAYER_UI, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y));
    Camera_SetMatrix(&camera);
    i = 2;
    do {
        spark->origin_trail[i + 1] = spark->origin_trail[i];
        spark->pos_trail[i + 1]    = spark->pos_trail[i];
        i--;
    } while (i >= 0);
    Camera_ProjectPoint(&spark->origin.x.fixed, &spark->origin_trail[0]);
    Camera_ProjectPoint(&spark->pos.x.fixed, &spark->pos_trail[0]);

    delta = spark->color;
    color = delta;
    delta.r >>= 2;
    delta.g >>= 2;
    delta.b >>= 2;

    line = GFX_CURSOR(LINE_F2);
    SetLineF2(line);
    PSX_SET_SEMI_TRANSPARENT(line);
    setXY2(line, spark->origin_trail[0].vx, spark->origin_trail[0].vy, spark->pos_trail[0].vx, spark->pos_trail[0].vy);
    setRGB0(line, color.r, color.g, color.b);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(LINE_F2));

    for (i = 0; i < 3; i++) {
        poly = GFX_CURSOR(POLY_G4);
        SetPolyG4(poly);
        PSX_SET_SEMI_TRANSPARENT(poly);
        setXY2(poly, spark->origin_trail[i].vx, spark->origin_trail[i].vy, spark->pos_trail[i].vx, spark->pos_trail[i].vy);
        setRGB0(poly, color.r, color.g, color.b);
        setRGB1(poly, color.r, color.g, color.b);
        color.r -= delta.r;
        color.g -= delta.g;
        color.b -= delta.b;
        poly->x2 = spark->origin_trail[i + 1].vx;
        poly->y2 = spark->origin_trail[i + 1].vy;
        poly->x3 = spark->pos_trail[i + 1].vx;
        poly->y3 = spark->pos_trail[i + 1].vy;
        setRGB2(poly, color.r, color.g, color.b);
        setRGB3(poly, color.r, color.g, color.b);
        GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G4));
    }
}

/* func_801F3834 */
MATCH static void Area_ClearSparks(void) {
    s32 index;

    D_801F44A4 = g_AreaSparks;
    index      = 0;
    do {
        index += 1;
        D_801F44A4->active = 0;
    } while ((index & BYTE_MASK) < AREA_SPARK_SLOT_COUNT);
}

/* func_801F3870 */
MATCH static void Area_ContestSparksStep(void) {
    u8  index;
    s16 height;

    D_801F44A4 = g_AreaSparks;
    index      = 0u;
    do {
        if (D_801F44A4->active) {
            D_801F44A4->pos.x.fixed += D_801F44A4->velocity_x;
            D_801F44A4->pos.y.fixed += D_801F44A4->velocity_y;
            {
                Coord sample_x = {D_801F44A4->pos.x.fixed};
                Coord sample_y = {D_801F44A4->pos.y.fixed};

                height = Area_HeightSample(sample_x.fixed, sample_y.fixed);
            }
            D_801F44A4->pos.z.fixed = TO_COORD(height);
            Area_DrawSpark(D_801F44A4);
            if (--D_801F44A4->life == 0) {
                D_801F44A4->active = 0;
            }
        }
        index += 1;
        D_801F44A4++;
    } while ((index & BYTE_MASK) < AREA_SPARK_SLOT_COUNT);
}

/* func_801F395C */
MATCH static void Area_ContestSparkEmit(void) {
    u8       scratch[0x30];
    CVECTOR* colors;
    u16      angle;
    s16      spread;
    s32      turn;
    u8       i;

    D_801F44A4 = Area_FindFreeSpark();
    if ((g_FrameCount & 3) != 0) {
        return;
    }
    if (D_801F44A4 == NULL) {
        return;
    }
    D_801F44A4->origin.x.fixed = SELF(Actor)->pos.x.fixed;
    D_801F44A4->origin.y.fixed = SELF(Actor)->pos.y.fixed;
    D_801F44A4->origin.z.fixed = SELF(Actor)->pos.z.fixed + TO_COORD(1536);

    angle  = RANDOM_MASK(ANGLE_MASK);
    spread = RANDOM_MASK(0x1FF) - 0x100;

    D_801F44A4->pos.x.fixed = SELF(Actor)->pos.x.fixed + (rcos(angle) << 8);
    D_801F44A4->pos.y.fixed = SELF(Actor)->pos.y.fixed + (rsin(angle) << 8);
    D_801F44A4->pos.z.fixed = TO_COORD(Area_HeightSample(D_801F44A4->pos.x.fixed, D_801F44A4->pos.y.fixed));

    turn                   = angle + spread + ANGLE_180;
    D_801F44A4->velocity_x = rcos(turn) << 4;
    D_801F44A4->velocity_y = rsin(turn) << 4;
    D_801F44A4->velocity_z = 0;

    /* The eight spark colours follow the handler table in the image's data blob. */
    colors             = (CVECTOR*)(D_801F3DAC + 0x18);
    D_801F44A4->color  = colors[RANDOM_MASK(7)];
    D_801F44A4->active = 1;
    D_801F44A4->life   = 0x20;

    Camera_SetMatrix(scratch);
    Camera_ProjectPoint(&D_801F44A4->origin.x.fixed, &D_801F44A4->origin_trail[0]);
    Camera_ProjectPoint(&D_801F44A4->pos.x.fixed, &D_801F44A4->pos_trail[0]);
    for (i = 1; i < AREA_SPARK_TRAIL_POINTS; i++) {
        D_801F44A4->origin_trail[i] = D_801F44A4->origin_trail[0];
        D_801F44A4->pos_trail[i]    = D_801F44A4->pos_trail[0];
    }
}

/* func_801F3B98 */
MATCH static void* Area_FindFreeSpark(void) {
    u8 i;

    D_801F44A4 = g_AreaSparks;
    i          = 0u;
    do {
        if (D_801F44A4->active != 0u) {
            D_801F44A4++;
            i += 1u;
        } else {
            return D_801F44A4;
        }
    } while (i < AREA_SPARK_SLOT_COUNT);

    return 0;
}

/* func_801F3BF4 */
MATCH static void Area_AnswerPickMessageScript(void) {
    g_UIMessageRequest = g_AreaAnswerScriptMessages[g_UIMessageChoice];
    switch (g_UIMessageChoice) {
        case 0:
            g_ScriptVars[0] = 1;
            break;
        case 1:
            g_ScriptVars[0] = 0xA;
            break;
    }
}

/* func_801F3C44 */
MATCH static void Area_AnswerPickMessageScript_801F3C44(void) {
    g_UIMessageRequest = D_801F4498[g_UIMessageChoice];
    switch (g_UIMessageChoice) {
        case 0:
            g_ScriptVars[0] = 1;
            break;
        case 1:
            g_ScriptVars[0] = 0xA;
            break;
    }
}

/* func_801F3C94 */
MATCH static void Area_AnswerPickMessageScript_801F3C94(void) {
    g_UIMessageRequest = D_801F449C[g_UIMessageChoice];
    switch (g_UIMessageChoice) {
        case 0:
            g_ScriptVars[0] = 1;
            break;
        case 1:
            g_ScriptVars[0] = 0xA;
            break;
    }
}

#include "overlays/area/shared/Area_SubCameraOffsetY20.inc.c"

#include "overlays/area/shared/Area_AddCameraOffsetY20.inc.c"

#include "overlays/area/shared/Area_ResetCameraOffsetY.inc.c"

#include "overlays/area/shared/Area_ActorSpawn.inc.c"
