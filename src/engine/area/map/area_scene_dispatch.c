#include "engine/slus/slus.h"

/* Installs the mode work area and dispatches through the g_AreaSceneModeHandlers table. */
/* func_80167344 */
MATCH void Area_SceneDispatch(void) {
    SELF_SET(&g_GameIndicator);
    g_GameState = g_Game.members;
    g_GameInput = g_PadStates[0].held;
    SYS_DISPATCH_CHECKED(g_AreaSceneModeHandlers, AREA_SCENE_MODE_COUNT, g_GameIndicatorMode);
}

/* Start free look at the party leader. */
/* func_801673AC */
MATCH void Area_SceneInit(void) {
    Actor* work;

    SELF(Actor)->vars[2]                   = 0;
    SELF(Actor)->param.value               = g_Game.members[0].status.field.flags.unsigned_value;
    LOBU(g_Game.current->u.turn.hp_change) = 3; /* FAKE: retail stores the byte. */
    work                                   = SELF(Actor);
    COORD3_COPY(work->pos, g_Game.members[0].pos);
    work->header.mode = work->header.mode + 1;
}

/* func_80167428 */
MATCH void Area_SceneCameraUpdate(void) {
    PartyMember* player;
    s32          dx;
    s32          dy;
    s32*         px;
    s32*         py;
    u16*         substate;
    u8           steps;
    s16          rise;
    u8           flag;

    if (g_PadStates[0].pressed & PADstart) {
        px                = &g_AreaScrollTargetX;
        g_AreaCameraSpeed = 0x20;
        player            = g_Game.current;
        dx                = abs(*px - player->pos.x.fixed);
        py                = &g_AreaScrollTargetY;
        dy                = abs(*py - player->pos.y.fixed);
        *px               = player->pos.x.fixed;
        *py               = player->pos.y.fixed;
        if (dx < dy) {
            dx = dy;
        }
        steps = (u32)dx >> 13;
        rise  = COORD_INT(player->pos.z);
        rise -= g_AreaCameraHeight;
        if (steps != 0) {
            g_AreaCameraHeightDelta = rise / steps;
        } else {
            g_AreaCameraHeightDelta = 0;
        }
        g_Game.current->u.field.counter.unsigned_value = 3;
        SELF(Actor)->header.flags |= ACTOR_FLAG_HIDDEN;
        SELF(Actor)->header.mode = 3;
        return;
    }
    if (g_GameInput & g_InputMasks[FIELD_INPUT_VIEW]) {
        g_Game.current->u.field.counter.unsigned_value = 3;
        substate                                       = &g_GameEntrySubstate;
        (*substate)++;
        SELF(Actor)->header.mode = 1;
        SELF(Actor)->header.step = 0;
        return;
    }
    if (!(Game_GetInput() & BYTE_MASK)) {
        g_Game.current->u.field.counter.unsigned_value = 3;
        {
            Actor* w = SELF(Actor);
            w->timer = 0;
            w->vel.x = 0;
            w->vel.y = 0;
            w->vel.z = 0;
        }
        g_AreaCameraSpeed        = 0;
        g_AreaCameraHeightDelta  = 0;
        SELF(Actor)->header.mode = 1;
        return;
    }
    if (!Actor_StepWalk()) {
        {
            Actor* a = SELF(Actor);
            dx       = abs(g_Game.members[0].pos.x.fixed - (a->pos.x.fixed + g_FacingStepOffsets[a->direction].x));
            dy       = abs(g_Game.members[0].pos.y.fixed - (a->pos.y.fixed + g_FacingStepOffsets[a->direction].y));
        }
        if (dx > TO_COORD(6) || dy > TO_COORD(6) || g_GameRequest == GAME_REQUEST_AREA_CHANGE) {
            {
                Actor* w = SELF(Actor);
                w->timer = 0;
                w->vel.x = 0;
                w->vel.y = 0;
                w->vel.z = 0;
            }
            g_AreaCameraSpeed        = 0;
            g_AreaCameraHeightDelta  = 0;
            SELF(Actor)->header.mode = 1;
        } else {
            flag = g_SaveData.auto_run;
            if (g_GameInput & g_InputMasks[FIELD_INPUT_RUN]) {
                if ((flag ^ 1) == 0) {
                    goto walk_speed;
                }
            } else {
                if (flag == 0) {
                    goto walk_speed;
                }
            }
            g_Game.current->u.field.counter.unsigned_value = 4;
            goto walk_done;
        walk_speed:
            g_Game.current->u.field.counter.unsigned_value = 3;
        walk_done:
            Area_RunWalk();
            Area_CheckWalkStepHeight();
            SELF(Actor)->timer--;
            Actor_MovementUpdate();
            SELF(Actor)->header.mode = 2;
        }
    } else {
        g_Game.current->u.field.counter.unsigned_value = 3;
        SELF(Actor)->timer                             = 0;
        SELF(Actor)->header.mode                       = 1;
    }
    g_GameRequest = GAME_REQUEST_SCENE_CAMERA;
    g_AreaWalkFlags &= 0x1F;
}

/* func_80167800 */
MATCH void Area_SceneStepTimer(void) {
    Area_StepActorTimer(SELF(Actor), Area_SceneReset);
}

/* Follow the actor's height when the camera is stationary. */
/* func_80167848 */
MATCH void Area_HeightSyncScroll(void) {
    if (g_AreaCameraMoving == 0) {
        Area_ScrollAdvance(COORD_INT(g_Game.current->pos.z));
        g_SysThreads[0].tail.game_entry.request = GAME_REQUEST_IDLE;
    }
}

/* Resume free look if the player is still holding a direction. */
/* func_8016788C */
MATCH void Area_SceneReset(void) {
    Actor*       work;
    PartyMember* mode_work;

    work                              = SELF(Actor);
    mode_work                         = g_Game.current;
    g_AreaCameraSpeed                 = 0;
    g_AreaCameraHeightDelta           = 0;
    work->vel.x                       = 0;
    work->vel.y                       = 0;
    work->vel.z                       = 0;
    LOBU(mode_work->u.turn.hp_change) = 3; /* FAKE: retail stores the byte. */
    if (g_Game.input & INPUT_DIRECTIONAL) {
        Area_SceneCameraUpdate();
    } else {
        SELF(Actor)->header.mode = 1;
    }
}

/* Draws the outlined, rotating fairy portrait. */
/* func_80167910 */
MATCH void Area_DrawIndicator(void) {
    SVECTOR   rot;
    SVECTOR   axis;
    MATRIX    mtx;
    SVECTOR   pos;
    DVECTOR   sxy;
    s32       p;
    s32       flag;
    s32       sxy2;
    POLY_FT4* poly;
    POLY_G3*  prim;
    s16       sy;
    s16       radius;
    s32       angle;
    s32       i;
    s32       mode;

    SELF_SET(&g_Game.indicator);
    if (g_Game.indicator.header.flags & ACTOR_FLAG_HIDDEN) {
        return;
    }
    setVector(&pos, (s16)((g_Game.indicator.pos.x.fixed >> 9) - AREA_CELL_ORIGIN),
              (s16)((g_Game.indicator.pos.y.fixed >> 9) - AREA_CELL_ORIGIN),
              (s16)(-(COORD_INT(g_Game.indicator.pos.z) + 0x80) / 2));
    SELF(ActorBase)->screen_depth = RotTransPers(&pos, (s32*)&sxy, &p, &flag);
    SELF(ActorBase)->screen_x     = sxy.vx;
    SELF(ActorBase)->screen_y     = sxy.vy;
    poly                          = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(poly);
    sy       = SELF(ActorBase)->screen_x;
    poly->x0 = sy - 6;
    poly->x1 = sy + 7;
    poly->x2 = poly->x0;
    poly->x3 = poly->x1;
    if (g_FrameCount & 0x8) {
        poly->y0 = SELF(ActorBase)->screen_y - 27 + (((u32)g_FrameCount >> 1) & 0x3);
    } else {
        poly->y0 = SELF(ActorBase)->screen_y - 24 - (((u32)g_FrameCount >> 1) & 0x3);
    }
    poly->u0 = 204;
    poly->u1 = 204;
    poly->v1 = 155;
    poly->v0 = poly->v1 + 12;
    poly->v2 = poly->v0;
    PSX_SET_NEUTRAL_RGB(poly);
    poly->y1    = poly->y0;
    poly->y2    = poly->y0 + 24;
    poly->y3    = poly->y2;
    poly->u2    = poly->u0 + 24;
    poly->u3    = poly->u2;
    poly->v3    = poly->v1;
    poly->tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y);
    poly->clut  = getClut(32, 480);
    if (!(SELF(Actor)->param.value & 0x1)) {
        Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 1, sizeof(POLY_FT4));
    } else {
        GFX_AddPrim(GFX_LAYER_EFFECT, sizeof(POLY_FT4));
    }
    PushMatrix();
    setVector(&axis, 0, 0, 0);
    setVector(&rot, (s16)((SELF(Actor)->pos.x.fixed >> 9) - AREA_CELL_ORIGIN),
              (s16)((SELF(Actor)->pos.y.fixed >> 9) - AREA_CELL_ORIGIN), (s16)(-COORD_INT(SELF(Actor)->pos.z) / 2));
    RotTransMatrix(&rot, mtx, &flag);
    Camera_SetModelMatrix(&axis, &mtx);
    mode = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, 896, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, mode, NULL);
    if (!(SELF(Actor)->param.value & 0x1)) {
        Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 1, sizeof(DR_MODE));
    } else {
        GFX_AddPrim(GFX_LAYER_EFFECT, sizeof(DR_MODE));
    }
    if (g_FrameCount & 0x8) {
        radius = (s16)(0x38 - ((~((u32)g_FrameCount >> 1) & 0x3) * 2));
    } else {
        radius = (s16)(0x38 - (g_FrameCount & 0x6));
    }
    for (i = 0; i < 32; i++) {
        angle                     = i << 7;
        g_ScratchPadVectors[0].vx = 0;
        g_ScratchPadVectors[0].vy = 0;
        g_ScratchPadVectors[0].vz = 0;
        g_ScratchPadVectors[1].vx = (s16)FIXED_MUL(radius, rcos(angle));
        g_ScratchPadVectors[1].vy = (s16)FIXED_MUL(radius, rsin(angle));
        g_ScratchPadVectors[1].vz = 0;
        g_ScratchPadVectors[2].vx = (s16)FIXED_MUL(radius, rcos(angle + 128));
        g_ScratchPadVectors[2].vy = (s16)FIXED_MUL(radius, rsin(angle + 128));
        g_ScratchPadVectors[2].vz = 0;
        prim                      = GFX_CURSOR(POLY_G3);
        setPolyG3(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        RotTransPers3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&prim->x0,
                      (s32*)&prim->x1, (s32*)&prim->x2, &p, &sxy2);
        PSX_SET_NEUTRAL_RGB(prim);
        setRGB1(prim, 0, 0, 0);
        setRGB2(prim, 0, 0, 0);
        if (!(SELF(Actor)->param.value & 0x1)) {
            Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 1, sizeof(POLY_G3));
        } else {
            GFX_AddPrim(GFX_LAYER_EFFECT, sizeof(POLY_G3));
        }
    }
    PopMatrix();
}

/* Only scenes listed in the grid actor table join the grid draw pass. */
/* func_80167E00 */
MATCH void Area_AssignDrawLayers(void) {
    u8 i;
    u8 slot;
    u8 j;

    for (i = 0; i < ACTOR_COUNT; i++) {
        SELF_SET(&g_Actors[i]);
        if (!(SELF(Actor)->header.flags & ACTOR_FLAG_IN_USE)) {
            continue;
        }
        if (SELF(Actor)->vars[3] != 9) {
            if (SELF(Actor)->active_flags & 0x10) {
                SELF(Actor)->draw_layer = 4;
            } else {
                SELF(Actor)->draw_layer = g_AreaDrawMode;
            }
        } else if (g_AreaDrawMode == GFX_LAYER_BATTLE_SCENE) {
            continue;
        }
        if (SELF(Actor)->vars[3] == 10) {
            Actor_ProjectForDraw();
            continue;
        }
        for (slot = 0; slot < MEM(u8, SCENE_TABLE_BASE); slot++) {
            if (g_SceneActorDefs[slot].script_section == SELF(Actor)->script_section) {
                break;
            }
        }
        for (j = 0; g_AreaGridActorIds[j] != 0xFFFF; j++) {
            if (g_SceneActorDefs[slot].id == g_AreaGridActorIds[j]) {
                Area_AddGridActor();
                break;
            }
        }
    }
}
