/* sce15ef3: one source file; the bytes show no boundary inside this image. */
#include "sce15ef3_00.h"

#include "overlays/scenario/shared/Scene_DispatchEntity.inc.c"

static void Scene_Scenario15SparksClear(void);
static void Scene_Scenario15SparksSeed(void);
static s32  Scene_Scenario15SparksStep(void);
static void Scene_Scenario15PillarDraw(WorldPos* pos, s32* step, u8 red, u8 green);
static void Scene_Scenario15BeamDrawRing(void);
static void Scene_DrawRedFade(u8 red);
static void Scene_ClearScanBars(void);
static void Scene_ClaimScanBar(void);
static u8   Scene_UpdateScanBars(s32 y);

/* func_801D0C48 */
MATCH static void Scene_Scenario15SparksStart(void) {
    Actor* work;

    work              = SELF(Actor);
    work->pos.x.fixed = g_Game.members[0].pos.x.fixed;
    work->pos.y.fixed = g_Game.members[0].pos.y.fixed;
    work->pos.z.fixed = g_Game.members[0].pos.z.fixed;
    Scene_Scenario15SparksClear();
    Scene_Scenario15SparksSeed();
    work        = SELF(Actor);
    work->timer = 0x78;
    work        = SELF(Actor);
    work->header.mode++;
}

/* func_801D0CC4 */
MATCH static void Scene_Scenario15SparksRun(void) {
    if (g_AreaDrawFlags == 0) {
        SELF(Actor)->header.mode = SELF(Actor)->header.mode + 1;
    } else {
        Area_StepSparkEmitters();
        Scene_Scenario15SparksStep();
    }
}

/* func_801D0D18 */
MATCH static void Scene_ClearActor(void) {
    Actor_Clear();
}

/* func_801D0D38 */
/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_Scenario15RedGradientUpdate.inc.c"

/* func_801D0D7C */
MATCH void Scene_Scenario15RedGradientStart(void) {
    Actor* work;

    work        = SELF(Actor);
    work->timer = 8;
    work        = SELF(Actor);
    work->header.mode++;
}

/* func_801D0DAC */
MATCH void Scene_Scenario15RedGradientFadeIn(void) {
    Scene_DrawRedGradient(-(SELF(Actor)->timer << 5) & BYTE_MASK);
    if (--SELF(Actor)->timer == 0) {
        SELF(Actor)->timer = 8;
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801D0E38 */
MATCH void Scene_Scenario15RedGradientFadeOut(void) {
    u8 timer;

    SCENE_RED_GRADIENT_FADE(timer, 0x8, 5);
}

/* func_801D0EAC */
MATCH static void Scene_Scenario15PillarUpdate(void) {
    SYS_DISPATCH_TASK(g_SceneScenario15PillarModeHandlers, mode, g_Self);
}

/* func_801D0EF0 */
MATCH static void Scene_Scenario15PillarStart(void) {
    SELF(Actor)->pos.x.fixed        = g_Game.members[2].pos.x.fixed;
    SELF(Actor)->pos.y.fixed        = g_Game.members[2].pos.y.fixed;
    SELF(Actor)->pos.z.fixed        = TO_COORD(Area_HeightSample(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed));
    SELF(Actor)->vel.x              = SELF(Actor)->pos.x.fixed;
    SELF(Actor)->vel.y              = SELF(Actor)->pos.y.fixed;
    SELF(Actor)->vel.z              = SELF(Actor)->pos.z.fixed;
    SELF(Actor)->tint.steps.delta.r = 0;
    SELF(Actor)->tint.steps.delta.g = -0x80;
    SELF(Actor)->timer              = 0x20;
    SELF(Actor)->header.mode++;
}

/* func_801D0F94 */
MATCH static void Scene_Scenario15PillarRise(void) {
    Actor* work;

    work = SELF(Actor);
    work->pos.z.fixed += 0x800000;
    Scene_Scenario15PillarDraw(&work->pos, &work->vel.x, work->tint.bytes.rgb.r, work->tint.bytes.rgb.g);
    if (g_ScriptVars[0] == 0xB) {
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801D1008 */
MATCH void Scene_StepAdvanceActorMode(void) {
    Scene_AdvanceActorMode();
}

MATCH static void func_801D1028(void) {
    Scene_AdvanceActorMode();
}

/* func_801D1048 */
MATCH static void Scene_ClearActor_801D1048(void) {
    Actor_Clear();
}

/* func_801D1068 */
MATCH static void Scene_Scenario15BeamUpdate(void) {
    SYS_DISPATCH_TASK(g_SceneScenario15BeamModeHandlers, mode, g_Self);
}

/* func_801D10AC */
MATCH static void Scene_Scenario15BeamStart(void) {
    DVECTOR start;
    DVECTOR end;
    s32     point[3];
    MATRIX  camera;

    SELF(Actor)->pos.x.fixed = TO_COORD(24) + COORD_HALF;
    SELF(Actor)->pos.y.fixed = TO_COORD(18);
    SELF(Actor)->pos.z.fixed = TO_COORD(Area_HeightSample(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed)) + TO_COORD(0x800);
    SELF(Actor)->screen_x    = 0x80;
    SELF(Actor)->screen_y    = 0x180;
    SELF(Actor)->sort_key    = 0;
    SELF(Actor)->timer       = 8;
    SELF(Actor)->header.mode++;
    Camera_SetMatrix(&camera);
    point[0] = SELF(Actor)->pos.x.fixed;
    point[1] = SELF(Actor)->pos.y.fixed;
    point[2] = SELF(Actor)->pos.z.fixed;
    Camera_ProjectPoint(point, &start);
    point[2] -= TO_COORD(256);
    Camera_ProjectPoint(point, &end);
    SELF(Actor)->sort_key = ratan2(end.vy - start.vy, end.vx - start.vx) + ANGLE_90;
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 2));
}

/* func_801D11C8 */
MATCH static void Scene_Scenario15BeamDrop(void) {
    SELF(Actor)->pos.z.fixed += 0xFF000000;
    Scene_Scenario15BeamDrawRing();
    if (--SELF(Actor)->timer == 0) {
        SELF(Actor)->timer = 4;
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801D1250 */
MATCH static void Scene_Scenario15BeamOpen(void) {
    u8 timer;

    SELF(Actor)->screen_x += 64;
    SELF(Actor)->screen_y -= 64;
    Scene_Scenario15BeamDrawRing();
    timer              = SELF(Actor)->timer - 1;
    SELF(Actor)->timer = timer;
    if (timer == 0) {
        SELF(Actor)->timer = 2;
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801D12E0 */
MATCH static void Scene_Scenario15BeamClose(void) {
    u8 timer;

    SELF(Actor)->screen_x -= 64;
    SELF(Actor)->screen_y += 64;
    Scene_Scenario15BeamDrawRing();
    timer              = SELF(Actor)->timer - 1;
    SELF(Actor)->timer = timer;
    if (timer == 0) {
        SELF(Actor)->timer = 16;
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801D1370 */
MATCH static void Scene_Scenario15BeamShrink(void) {
    Actor* work;
    u8     timer;

    work           = SELF(Actor);
    work->screen_x = work->screen_x - 0x10;
    work->screen_y = work->screen_y - 0x10;
    Scene_Scenario15BeamDrawRing();
    timer              = SELF(Actor)->timer - 1;
    SELF(Actor)->timer = timer;
    if (timer == 0) {
        Actor_Clear();
    }
}

/* func_801D13DC */
MATCH static void Scene_Scenario15RedFadeUpdate(void) {
    SYS_DISPATCH_TASK(g_SceneScenario15RedFadeModeHandlers, mode, g_Self);
}

/* func_801D1420 */
MATCH static void Scene_Scenario15RedFadeStart(void) {
    SELF(Actor)->timer       = 0;
    SELF(Actor)->vars[3]     = 0x10;
    SELF(Actor)->header.mode = SELF(Actor)->header.mode + 1;
}

/* func_801D1460 */
MATCH static void Scene_Scenario15RedFadeIn(void) {
    SELF(Actor)->timer += 16;
    if (SELF(Actor)->timer == 0) {
        Scene_DrawRedFade(255);
        SELF(Actor)->header.mode += 1;
    } else {
        Scene_DrawRedFade(SELF(Actor)->timer);
    }
}

/* func_801D14DC */
MATCH static void Scene_Scenario15RedFadeOut(void) {
    SELF(Actor)->timer -= 16;
    if (g_AreaDrawFlags != 0) {
        Scene_DrawRedFade(SELF(Actor)->timer);
    }
    if (SELF(Actor)->timer == 0) {
        if (g_AreaDrawFlags == 0) {
            Actor_Clear();
        } else {
            SELF(Actor)->header.mode--;
        }
    }
}

/* func_801D1588 */
/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_Scenario15Scan.inc.c"

/* func_801D1614 */
MATCH void Scene_Scenario15ScanSpawn(void) {
    if (SELF(Actor)->timer == 0) {
        Scene_ClaimScanBar();
        SELF(Actor)->timer = RANDOM_MASK(0xF) + 0x18;
    } else {
        SELF(Actor)->timer--;
    }
    if (g_AreaDrawFlags != 0) {
        Scene_UpdateScanBars(0xF0);
    }
    if (g_AreaDrawFlags == 0) {
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801D16BC */
MATCH static void Scene_ClearActor_801D16BC(void) {
    Actor_Clear();
}

/* kept: retail steps the row and tail pointers apart; a SpriteSpark walk changes the bytes. */
/* func_801D16DC */
MATCH static void Scene_Scenario15SparksClear(void) {
    s32 index;
    u8* row;
    u8* tail;

    row   = &AREA_SPRITE_SPARKS->active;
    index = 0;
    tail  = &AREA_SPRITE_SPARKS->life;
    do {
        *row     = 0;
        tail[-1] = 0;
        *tail    = 0;
        tail += 0x18;
        index += 1;
        row += 24;
    } while ((index & HALF_MASK) < 0x100U);
}

/* Shared code, placed here for link order. */
#include "shared/Area_FindFreeSpriteRow.inc.c"

/* Draw a spark as a lit dot with a dim box behind it; the flag picks grey or red. */
/* func_801D1758 */
MATCH static void Scene_Scenario15SparkDraw(SpriteSpark* spark) {
    TILE_1* dot;
    TILE*   box;
    DVECTOR xy;

    GFX_SET_DRAW_MODE(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y));
    {
        Coord cell_x = {spark->pos.vx};
        Coord cell_y = {spark->pos.vy};

        Area_CellAddPrim(cell_x.fixed, cell_y.fixed, 0, sizeof(DR_MODE));
    }
    Camera_ProjectPoint(&spark->pos.vx, &xy);
    dot = GFX_CURSOR(TILE_1);
    SetTile1(dot);
    PSX_SET_SEMI_TRANSPARENT(dot);
    setXY0(dot, xy.vx, xy.vy);
    if (spark->blink != 0) {
        setRGB0(dot, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL);
    } else {
        setRGB0(dot, 128, 0, 0);
    }
    {
        Coord cell_x = {spark->pos.vx};
        Coord cell_y = {spark->pos.vy};

        Area_CellAddPrim(cell_x.fixed, cell_y.fixed, 0, sizeof(TILE_1));
    }
    box = GFX_CURSOR(TILE);
    SetTile(box);
    PSX_SET_SEMI_TRANSPARENT(box);
    setXY0(box, xy.vx - 1, xy.vy - 1);
    setWH(box, 3, 3);
    if (spark->blink != 0) {
        setRGB0(box, 32, 32, 32);
    } else {
        setRGB0(box, 32, 0, 0);
    }
    {
        Coord cell_x = {spark->pos.vx};
        Coord cell_y = {spark->pos.vy};

        Area_CellAddPrim(cell_x.fixed, cell_y.fixed, 0, sizeof(TILE));
    }
}

/* func_801D18CC */
MATCH static s32 Scene_Scenario15SparksStep(void) {
    SpriteSpark* spark;
    MATRIX       camera;
    s32          active;
    s32          step;
    u16          i;
    u8           life;

    active = 0;
    Camera_SetMatrix(&camera);
    spark = AREA_SPRITE_SPARKS;
    i     = 0;
    do {
        if (spark->active != 0) {
            step           = spark->z_delta + 0x20000;
            spark->z_delta = step;
            spark->pos.vz += step;
            spark->blink ^= 1;
            Scene_Scenario15SparkDraw(spark);
            life        = spark->life - 1;
            spark->life = life;
            active      = 1;
            if (life == 0) {
                spark->active = 0;
                spark->unk_01 = 0;
            }
        }
        spark++;
        i++;
    } while (i < SPRITE_SPARK_COUNT);
    return active;
}

/* Shared code, placed here for link order. */
#include "shared/Area_SeedSparkEmitters.inc.c"

/* func_801D19A0 */
MATCH static void Scene_Scenario15SparksSeed(void){AREA_SEED_SPARK_EMITTERS(g_SceneSparkEmitterOffsets)}
/* func_801D1A60 */
/* Shared code, placed here for link order. */
#include "shared/Area_StepSparkEmitters.inc.c"

#include "overlays/scenario/shared/Scene_DrawRedGradient.inc.c"

/* func_801D1D20 */
MATCH static void Scene_Scenario15PillarDraw(WorldPos* pos, s32* step, u8 red, u8 green) {
    FAKE_STACK_PADS(u8, 0x10); /* FAKE: retain the retail frame and projected-point spacing. */

    s32      point[3];
    s32      point2[3];
    SVECTOR  screen[2];
    POLY_G4* prim;
    s32      angle;
    u16      angle16;
    u8       i;

    GFX_AddDitheredDrawMode(GFX_LAYER_UI, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 896, 256) & HALF_MASK);

    angle    = 65024;
    point[0] = pos->x.fixed + ((((rcos((u16)angle) * 5) << 6) >> 4));
    point[1] = pos->y.fixed + ((((rsin((u16)angle) * 5) << 6) >> 4));
    point[2] = pos->z.fixed;
    Camera_ProjectPoint(point, (DVECTOR*)&screen[0]);
    point2[0] = step[0] + ((((rcos((u16)angle) * 5) << 6) >> 4));
    point2[1] = step[1] + ((((rsin((u16)angle) * 5) << 6) >> 4));
    point2[2] = step[2];
    Camera_ProjectPoint(point2, (DVECTOR*)&screen[1]);

    i = 0;
    do {
        prim = GFX_CURSOR(POLY_G4);
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setXY2(prim, screen[0].vx, screen[0].vy, screen[1].vx, screen[1].vy);

        angle += 128;
        angle16  = (u16)angle;
        point[0] = pos->x.fixed + ((((rcos(angle16) * 5) << 6) >> 4));
        point[1] = pos->y.fixed + ((((rsin(angle16) * 5) << 6) >> 4));
        point[2] = pos->z.fixed;
        Camera_ProjectPoint(point, (DVECTOR*)&screen[0]);
        point2[0] = step[0] + ((((rcos(angle16) * 5) << 6) >> 4));
        point2[1] = step[1] + ((((rsin(angle16) * 5) << 6) >> 4));
        point2[2] = step[2];
        Camera_ProjectPoint(point2, (DVECTOR*)&screen[1]);

        prim->x2 = screen[0].vx;
        prim->y2 = screen[0].vy;
        prim->x3 = screen[1].vx;
        prim->y3 = screen[1].vy;
        setRGB0(prim, red, red, red);
        setRGB1(prim, green, green, green);
        setRGB2(prim, red, red, red);
        setRGB3(prim, green, green, green);
        GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G4));
        i++;
    } while (i < 16);
}

/* Draws one shaded ring of 16 triangles around pos, rotated by angle_b. */
/* func_801D1FF8 */
MATCH static void Scene_Scenario15BeamDrawRingFan(Vec3S32* pos, s16 radius_a, s16 radius_b, u16 angle_b, u8 shade_a, u8 shade_b) {
    DVECTOR  screen;
    DVECTOR  size;
    DVECTOR  scale;
    DVECTOR  rot;
    MATRIX   camera;
    POLY_G3* prim;
    u16      angle;
    u8       phase;
    u8       i;

    Camera_SetMatrix(&camera);
    Camera_ProjectPoint((s32*)pos, &screen);
    size.vx = radius_a;
    size.vy = radius_b;
    Game_ProjectWorldPoint(pos, &size, &scale);
    phase = g_FrameCount & 1;
    scale.vx += phase;
    scale.vy += phase;
    angle = 0;
    i     = 0;
    do {
        prim = GFX_CURSOR(POLY_G3);
        SetPolyG3(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setXY0(prim, screen.vx, screen.vy);
        rot.vx   = FIXED_MUL(scale.vx, rcos(angle));
        rot.vy   = FIXED_MUL(scale.vy, rsin(angle));
        prim->x1 = screen.vx + ((rot.vx * rcos(angle_b) - rot.vy * rsin(angle_b)) >> 12);
        prim->y1 = screen.vy + ((rot.vx * rsin(angle_b) + rot.vy * rcos(angle_b)) >> 12);
        angle += ONE / 16;
        rot.vx   = FIXED_MUL(scale.vx, rcos(angle));
        rot.vy   = FIXED_MUL(scale.vy, rsin(angle));
        prim->x2 = screen.vx + ((rot.vx * rcos(angle_b) - rot.vy * rsin(angle_b)) >> 12);
        prim->y2 = screen.vy + ((rot.vx * rsin(angle_b) + rot.vy * rcos(angle_b)) >> 12);
        setRGB0(prim, shade_a, shade_a, phase ? shade_a : 0);
        setRGB1(prim, shade_b, shade_b, phase ? shade_b : 0);
        setRGB2(prim, shade_b, shade_b, phase ? shade_b : 0);
        GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G3));
        i++;
    } while (i < 16);
}

/* func_801D230C */
MATCH static void Scene_Scenario15BeamDrawRing(void) {
    Vec3S32 pos;
    s16     x;
    s16     y;
    u16     angle;

    GFX_AddDitheredDrawMode(GFX_LAYER_UI, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 896, 256));
    pos.x = SELF(Actor)->pos.x.fixed;
    pos.y = SELF(Actor)->pos.y.fixed;
    pos.z = SELF(Actor)->pos.z.fixed;
    x     = SELF(Actor)->screen_x;
    y     = SELF(Actor)->screen_y;
    angle = SELF(Actor)->sort_key;
    Scene_Scenario15BeamDrawRingFan(&pos, x, y, angle, 192, 0);
}

/* func_801D23AC */
MATCH static void Scene_DrawRedFade(u8 red) {
    TILE* prim;

    prim = GFX_CURSOR(TILE);
    SetTile(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    prim->w = SCREEN_WIDTH;
    setXY0(prim, 0, 0);
    prim->h = SCREEN_HEIGHT;
    setRGB0(prim, red, 0, 0);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(TILE));
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_ScanBars.inc.c"

/* D_801D27CC */
Callback g_SceneScenario15RedGradientModeHandlers[3] = {Scene_Scenario15RedGradientStart, Scene_Scenario15RedGradientFadeIn, Scene_Scenario15RedGradientFadeOut};
/* D_801D27D8 */
Callback g_SceneScenario15PillarModeHandlers[5]      = {Scene_Scenario15PillarStart, Scene_Scenario15PillarRise, Scene_StepAdvanceActorMode, func_801D1028, Scene_ClearActor_801D1048};
/* D_801D27EC */
Callback g_SceneScenario15BeamModeHandlers[5]        = {Scene_Scenario15BeamStart, Scene_Scenario15BeamDrop, Scene_Scenario15BeamOpen, Scene_Scenario15BeamClose, Scene_Scenario15BeamShrink};
/* D_801D2800 */
Callback g_SceneScenario15RedFadeModeHandlers[3]     = {Scene_Scenario15RedFadeStart, Scene_Scenario15RedFadeIn, Scene_Scenario15RedFadeOut};
/* D_801D280C */
Callback g_SceneScenario15ScanModeHandlers[3]        = {Scene_EndScan, Scene_Scenario15ScanSpawn, Scene_ClearActor_801D16BC};
