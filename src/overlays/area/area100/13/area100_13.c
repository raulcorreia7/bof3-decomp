/* area100: the overlay's own code, ahead of the first recurring or proven edge. */
#include "area100_13.h"

static void Area_DrawMatrixLightPillar(s32* pos);

/* func_801F2C30 */
MATCH static void Area_DispatchMode(void) {
    SYS_DISPATCH_BYTE(D_801F407C, SELF(Actor)->header.mode);
}

/* func_801F2C74 */
MATCH static void Area_DoNothing(void) {
}

/* func_801F2C7C */
MATCH static void Area_DispatchMode_801F2C7C(void) {
    SYS_DISPATCH_BYTE(D_801F407C, SELF(Actor)->header.mode);
}

/* func_801F2CC0 */
MATCH s32 Area_WyndiaBasementBeamStart(void) {
    s32 ground_z;

    SELF(Actor)->pos.x.fixed = TO_COORD(10);
    SELF(Actor)->pos.y.fixed = TO_COORD(99);
    ground_z                 = TO_COORD(Area_HeightSample(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed));
    SELF(Actor)->pos.z.fixed = ground_z;
    SELF(Actor)->header.mode++;
}

/* func_801F2D18 */
MATCH static void Area_DrawActorLightPillar_801F2D18(void) {
    s32    pos[3];
    Actor* work = SELF(Actor);

    pos[0] = work->pos.x.fixed;
    pos[1] = work->pos.y.fixed;
    pos[2] = work->pos.z.fixed;
    Area_DrawMatrixLightPillar(pos);
}

#include "overlays/area/shared/Area_DrawMatrixLightPillar.h"

/* func_801F3070 */
MATCH static void Area_RunMode(void) {
    SYS_DISPATCH_BYTE(g_AreaModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F30B4 */
MATCH static void Area_WyndiaBasementBeamPlace(void) {
    Actor* work;
    s32    ground_z;

    ground_z          = TO_COORD(Area_HeightSample(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed));
    work              = SELF(Actor);
    work->pos.z.fixed = ground_z;
    work->vel.z       = 0;
    work->gravity     = 0;
    work->header.mode++;
}

/* func_801F3108 */
MATCH static void Area_WyndiaBasementBeamRise(void) {
    Actor*  actor = SELF(Actor);
    Vec3S32 pos;

    actor->gravity += 0x100000;
    actor->vel.z += actor->gravity;
    pos.x = actor->pos.x.fixed;
    pos.y = actor->pos.y.fixed;
    pos.z = actor->pos.z.fixed;
    Area_WyndiaBasementBeamDraw(&pos, actor->vel.z);
    if (SELF(Actor)->vel.z > 0x07FFFFFF) {
        SELF(Actor)->header.mode++;
    }
}

/* func_801F31A0 */
MATCH static void Area_WyndiaBasementBeamHold(void) {
    Vec3S32 pos;
    Actor*  work = SELF(Actor);

    pos.x = work->pos.x.fixed;
    pos.y = work->pos.y.fixed;
    pos.z = work->pos.z.fixed;
    Area_WyndiaBasementBeamDraw(&pos, 0x8000000);
}

/* func_801F31E8 */
MATCH void Area_WyndiaBasementBeamDraw(Vec3S32* pos, s32 height) {
    DVECTOR  last_inner;
    DVECTOR  last_outer;
    DVECTOR  inner;
    DVECTOR  outer;
    s32      point[3];
    u8       camera[80];
    POLY_G4* prim;
    s32      angle;
    s32      shade;
    u8       i;

    Camera_SetMatrix(camera);
    angle    = 0;
    point[0] = pos->x + ((rcos(0) * 0x200) >> 4);
    point[1] = pos->y + ((rsin(0) * 0x200) >> 4);
    point[2] = pos->z;
    Camera_ProjectPoint(point, &inner);
    point[2] = pos->z + height;
    Camera_ProjectPoint(point, &outer);
    shade = ((g_FrameCount & 0x1) << 2) | 0x20;
    for (i = 0; i < AREA_RING_POINTS; i++) {
        last_inner = inner;
        last_outer = outer;
        angle += AREA_RING_ANGLE_STEP;
        point[0] = pos->x + ((rcos((u16)angle) * 0x200) >> 4);
        point[1] = pos->y + ((rsin((u16)angle) * 0x200) >> 4);
        point[2] = pos->z;
        Camera_ProjectPoint(point, &inner);
        point[2] = pos->z + height;
        Camera_ProjectPoint(point, &outer);

        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y), NULL);
        Area_CellAddPrim(point[0], point[1], 0, sizeof(DR_MODE));
        prim = GFX_BeginPolyG4(1);
        setXY4(prim, last_inner.vx, last_inner.vy, last_outer.vx, last_outer.vy, inner.vx, inner.vy, outer.vx, outer.vy);
        setRGB0(prim, shade, shade, shade);
        setRGB1(prim, shade, shade, shade);
        if ((u8)(i - 4) >= 8) {
            shade += 4;
        } else {
            shade -= 4;
        }
        setRGB2(prim, shade, shade, shade);
        setRGB3(prim, shade, shade, shade);
        Area_CellAddPrim(point[0], point[1], 0, sizeof(POLY_G4));
        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y), NULL);
        Area_CellAddPrim(point[0], point[1], 0, sizeof(DR_MODE));
    }
}

/* func_801F34FC */
MATCH void Area_WyndiaBasementChangeArea(void) {
    s32 base;
    u8  state;

    base  = (SYS_TestFlag(g_SceneEventFlags, 147) != 0) << 1;
    state = SYS_TestFlag(g_SceneEventFlags, 148) ? (base | 0x1) : base;
    switch (state) {
        case 0:
        default:
            Game_RequestAreaChange(AREA_ID_DURANDAL, 0x478000, 0x2A0000, AREA_ENTRY_MAP_LOADING | FACING_UP);
            break;
        case 1:
            Game_RequestAreaChange(AREA_ID_NO_SCRIPT_36, 0x478000, 0x240000, AREA_ENTRY_MAP_LOADING | FACING_UP);
            break;
        case 2:
            Game_RequestAreaChange(AREA_ID_EMITAI_HOUSE, 0x478000, 0x340000, AREA_ENTRY_MAP_LOADING | FACING_UP);
            break;
        case 3:
            Game_RequestAreaChange(AREA_ID_RELAY_POINT_A_PORTAL, 0xC8000, 0x580000, AREA_ENTRY_MAP_LOADING | FACING_UP);
            break;
    }
}

#include "overlays/area/shared/Actor_RunAreaStep.h"

/* func_801F3608 */
MATCH static void Area_WyndiaBasementSetEventFlag69(void) {
    SYS_SetFlag(g_SceneEventFlags, 69);
}

#include "overlays/area/shared/Area_AddCameraOffsetY4.h"

#include "overlays/area/shared/Area_SubCameraOffsetY4.h"

#include "overlays/area/shared/Area_ResetCameraOffsetY.h"

/* func_801F369C */
MATCH static void Area_WyndiaBasementPillarSpawn(void) {
    SpawnedActor* actor;
    s32           slot;

    g_AreaSceneMode = 1;
    Area_CellSetPalette(74, 47);
    slot = Actor_FindFreeSpawned() & BYTE_MASK;
    if (slot != GAME_NONE) {
        actor               = &g_SpawnedActors[slot];
        actor->type         = 0x9B;
        actor->pos.x.fixed  = TO_COORD(70);
        actor->header.flags = ACTOR_FLAG_IN_USE;
        actor->pos.y.fixed  = TO_COORD(52);
    }
}

/* func_801F3724 */
MATCH static void Area_SpawnActorB7(void) {
    SpawnedActor* actor;
    s32           slot;

    g_AreaSceneMode = 1;
    Area_CellSetPalette(74, 47);
    slot = Actor_FindFreeSpawned() & BYTE_MASK;
    if (slot != GAME_NONE) {
        actor               = &g_SpawnedActors[slot];
        actor->type         = 0xB7;
        actor->pos.x.fixed  = TO_COORD(70);
        actor->header.flags = ACTOR_FLAG_IN_USE;
        actor->pos.y.fixed  = TO_COORD(52);
    }
}

/* func_801F37AC */
MATCH void Area_WyndiaBasementChoiceDestination(void) {
    s8 choice;

    choice             = g_UIMessageChoice;
    g_UIMessageRequest = D_801F4F5C[choice];
    switch (choice) {
        case 0:
        default:
            SYS_SetFlag(g_SceneEventFlags, 0x93);
            SYS_ClearFlag(g_SceneEventFlags, 0x94);
            SYS_SetFlag(g_SceneEventFlags, 0x33);
            break;
        case 1:
            SYS_ClearFlag(g_SceneEventFlags, 0x93);
            SYS_SetFlag(g_SceneEventFlags, 0x94);
            SYS_SetFlag(g_SceneEventFlags, 0x33);
            break;
        case 2:
            SYS_ClearFlag(g_SceneEventFlags, 0x93);
            SYS_ClearFlag(g_SceneEventFlags, 0x94);
            SYS_SetFlag(g_SceneEventFlags, 0x33);
            break;
        case 3:
            if (Item_VitalHas(VITAL_ITEM_ID_CARD)) {
                SYS_SetFlag(g_SceneEventFlags, 0x93);
                SYS_SetFlag(g_SceneEventFlags, 0x94);
                SYS_SetFlag(g_SceneEventFlags, 0x33);
            } else {
                g_UIMessageRequest = MSG_AREA100_PORTAL_CODE_FAILED;
                SYS_ClearFlag(g_SceneEventFlags, 0x33);
            }
            break;
        case 4:
            break;
    }
}
