/* area095: one source file; the bytes show no boundary inside this image. */
#include "area095_13.h"

static void Area_FloorTilesDraw(s32 depth, s32 height);

/* area095's code in link order: one translation unit for the whole .text run. */

/* func_801F2C04 */
MATCH static s32 Area_RunStep(void) {
    SYS_DISPATCH_BYTE(g_AreaStepHandlers, SELF(Actor)->header.step);
}

/* func_801F2C48 */
MATCH void Area_FloorTilesStart(void) {
    u8* width;

    if ((SYS_TestFlag(g_SceneEventFlags, 34) != 0) || ((SYS_TestFlag(g_SceneEventFlags, 33) != 0) && (g_ScenarioState.scenario_id < 8))) {
        g_AreaSceneMode = 1;
        func_80196070();
    } else {
        width                               = &AREA_MAP_BUNDLE->width;
        g_AreaCellCodes[*width * 60 + 0x45] = 0x10;
        g_AreaCellCodes[*width * 60 + 0x46] = 0x10;
        Area_FloorTilesDraw(-0x100, 0x80);
        SELF(Actor)->header.step += 1;
    }
}

/* func_801F2D3C */
MATCH static void Area_FloorTilesWait(void) {
    if ((SYS_TestFlag(g_SceneEventFlags, 34) != 0) || ((SYS_TestFlag(g_SceneEventFlags, 33) != 0) && (g_ScenarioState.scenario_id < 8))) {
        g_AreaSceneMode           = 1;
        SELF(Actor)->pos.z.fixed  = -0x100;
        SELF(Actor)->param.unk_0B = 0x80;
        SELF(Actor)->timer        = 10;
        SELF(Actor)->header.step += 1;
        Area_FloorTilesDraw(-0x100, 0x80);
    }
}

/* func_801F2DF4 */
MATCH static void Area_FloorTilesCountdown(void) {
    u8* width;

    Area_FloorTilesDraw(SELF(Actor)->pos.z.fixed, 0x80);
    SELF(Actor)->timer -= 1;
    if (SELF(Actor)->timer == 0) {
        width                               = &AREA_MAP_BUNDLE->width;
        g_AreaCellCodes[*width * 60 + 0x45] = 0;
        g_AreaCellCodes[*width * 60 + 0x46] = 0;
        SELF(Actor)->header.step += 1;
    }
}

#include "overlays/area/shared/Area_DepthSweepStep.h"

/* Area_SweepDepthStep */
/* Area_SweepDepthStep */
/* func_801F2EC0 */
MATCH static void Area_SweepDepthStep(void) {
    AREA_DEPTH_SWEEP_STEP(Area_FloorTilesDraw);
}

/* func_801F2F3C */
MATCH static void Area_FloorTilesDraw(s32 depth, s32 height) {
    SVECTOR* quad;
    u8*      prim;
    long     p;
    long     flag;
    s32      i;

    i    = 0;
    quad = g_ScratchPadVectors;
    do {
        prim = g_GfxPrimCursor;
        SetPolyFT4(prim);
        SetShadeTex(prim, 0);
        quad[0].vx = quad[2].vx = (D_801F3694[i].x << 7) - (AREA_CELL_ORIGIN + AREA_CELL_HALF);
        quad[0].vy = quad[1].vy = ((D_801F3694[i].y - 0x80) << 7) - (s16)(height + AREA_CELL_HALF);
        quad[1].vx = quad[3].vx = ((D_801F3694[i].x - 0x80) << 7) | AREA_CELL_HALF;
        quad[2].vy = quad[3].vy = ((D_801F3694[i].y - 0x80) << 7) + (s16)(height - AREA_CELL_HALF);
        quad[0].vz = quad[1].vz = quad[2].vz = quad[3].vz = depth;
        RotTransPers4(&quad[0], &quad[1], &quad[2], &quad[3], (long*)(prim + 8), (long*)(prim + 0x10), (long*)(prim + 0x18), (long*)(prim + 0x20), &p, &flag);
        Area_ApplyTileToQuad(AREA095_QUAD_PART_WORD | (height << 16), prim, 1);
        Area_CellAddPrim(TO_COORD(D_801F3694[i].x), TO_COORD(D_801F3694[i].y), D_801F3694[i].z, sizeof(POLY_FT4));
        i++;
    } while (i < AREA_PAYLOAD_QUAD_COUNT);
}

#include "overlays/area/shared/Area_RewindCursorForSpawnedActorBody.h"

MATCH static void func_801F30E8(void) {
    AREA_REWIND_CURSOR_FOR_SPAWNED_ACTOR_BODY();
}

/* Spawns the area's object on the first free spawned-actor row and sets the
 * event flag for the region it stands in. */
MATCH static void func_801F31F8(void) {
    /* kept: area096 func_801F3188 has the same body over the same engine globals; the spawn step is per area. */
    u8 index;

    index = Actor_FindFreeSpawned();
    if (index != GAME_NONE) {
        g_SpawnedActors[index].header.flags = 1;
        g_SpawnedActors[index].type         = 0x37;
        g_SpawnedActors[index].pos.x.fixed  = 0x410000;
        g_SpawnedActors[index].pos.y.fixed  = 0x3C8000;
        g_SpawnedActors[index].pos.z.fixed  = TO_COORD(512);
        g_SpawnedActors[index].unk_2C       = 0x58;
        g_SpawnedActors[index].unk_07       = 0x12;
        g_SpawnedActors[index].layer        = 1;
        g_SpawnedActors[index].unk_06       = 0;
        g_SpawnedActors[index].unk_29       = 6;
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 2));
        if (g_GameAreaId == AREA_ID_BEFORE_MOUNT_GLAUS_BEFORE_NUE) {
            SYS_SetFlag(g_SceneEventFlags, 0x20);
        } else if (g_ScenarioState.scenario_id < 7) {
            SYS_SetFlag(g_SceneEventFlags, 0x21);
        } else {
            SYS_SetFlag(g_SceneEventFlags, 0x22);
        }
    } else {
        g_CurrentActor->unk_7E -= 2;
    }
}

#include "overlays/area/shared/Area_StepToGround.h"

MATCH static void func_801F336C(void) {
    Actor* work;
    s32    steps;
    s32    x;
    s32    y;
    s16    ground;
    s32    floor_height;

    AREA_STEP_TO_GROUND();
}

#include "overlays/area/shared/Area_StartDirectionalScript.h"

/* func_801F351C */
MATCH static void Area_TurnAtCell(void) {
    Actor* actor = SELF(Actor);

    if (COORD_INT(actor->pos.y) == 58) {
        switch ((u16)(COORD_INT(actor->pos.x) - 0x40)) {
            case 0:
                actor->direction = FACING_RIGHT;
                Area_StartDirectionalScript(actor);
                return;
            case 2:
                actor->direction = FACING_LEFT;
                Area_StartDirectionalScript(actor);
                return;
        }
    }
    g_ScriptState->cursor += 2;
}

/* func_801F35A4 */
MATCH static void Area_ToggleCellCode(void) {
    if ((Area_CellGetCode(65, 57) & BYTE_MASK) == 0) {
        Area_CellSetCode(65, 57, 0x10);
    } else {
        Area_CellSetCode(65, 57, 0);
    }
}

#include "overlays/area/shared/Area_FlipStoredActorFacingX.h"
#include "overlays/area/shared/Area_UpdateCameraHeight.h"
