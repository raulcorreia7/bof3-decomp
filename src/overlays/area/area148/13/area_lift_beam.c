/* area148: code that recurs in other area overlays. */
#include "area148_13.h"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F35D8 */
MATCH static void Area_RunStep_801F35D8(void) {
    SYS_DISPATCH_BYTE(g_AreaStepHandlers, SELF(Actor)->header.step);
}

/* func_801F361C */
MATCH static void Area_LiftBeamArm(void) {
    s32 mode;
    s32 value;

    if (SYS_TestFlag(g_SceneEventFlags, 90) != 0) {
        mode                     = 0;
        value                    = -2;
        SELF(Actor)->screen_y    = 128;
        SELF(Actor)->header.step = 3;
    } else {
        SELF(Actor)->screen_y = 0;
        SELF(Actor)->header.step += 1;
        Area_LiftBeamDraw(0, 1);
        mode  = 1;
        value = 1;
    }
    Area_LiftBeamDraw(mode, value);
}

/* Area_LiftBeamWaitFlag */
/* func_801F36A0 */
MATCH static void Area_LiftBeamWaitFlag(void) {
    if (SYS_TestFlag(g_SceneEventFlags, 90) != 0) {
        if (g_GameStateIndex == GAME_REQUEST_IDLE) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x08));
        }
        SELF(Actor)->header.step += 1;
    }
    Area_LiftBeamDraw(0, 1);
    Area_LiftBeamDraw(1, 1);
}

/* Area_LiftBeamOpen */
/* func_801F3720 */
MATCH static void Area_LiftBeamOpen(void) {
    SELF(Actor)->screen_y = (SELF(Actor)->screen_y + 8);
    if (SELF(Actor)->screen_y >= 0x80) {
        SELF(Actor)->header.step++;
    }
    Area_LiftBeamDraw(0, -1);
    Area_LiftBeamDraw(1, 1);
}

/* Area_LiftBeamHold */
/* func_801F3788 */
MATCH static void Area_LiftBeamHold(void) {
    g_AreaSceneMode = 1;
    Area_LiftBeamDraw(2, 0);
}

/* Area_LiftBeamDraw */
/* func_801F37B8 */
#ifdef NON_MATCHING
NON_MATCHING void Area_LiftBeamDraw(s32 mode, s32 value) {
    POLY_FT4* prim;
    s32       i;
    s32       j;
    s16       half;
    s16       lift;
    long      depth;
    long      flag;

    half = mode & 1;
    i    = 0;
    lift = half << 7;
    do {
        prim = (POLY_FT4*)g_GfxPrimCursor;
        SetPolyFT4(prim);
        SetShadeTex(prim, 0);
        j = 0;
        do {
            g_ScratchPadVectors[j].vx = D_801F5038[i][j][0] + lift - SELF(Actor)->screen_y * (s8)D_801F5034[half];
            g_ScratchPadVectors[j].vy = D_801F5038[i][j][1];
            g_ScratchPadVectors[j].vz = D_801F5038[i][j][2];
            j++;
        } while (j < 4);
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], &g_ScratchPadVectors[3], (long*)&prim->x0, (long*)&prim->x1, (long*)&prim->x2, (long*)&prim->x3,
                      &depth, &flag);
        Area_ApplyTileToQuad(D_801F5080[mode][i], prim, 1);
        i++;
        Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, (s8)value, sizeof(POLY_FT4));
    } while (i < 3);
}
#else
INCLUDE_ASM(Area_LiftBeamDraw);
#endif

/* func_801F3990 */
MATCH static void Area_SetSceneMode1(void) {
    g_AreaSceneMode = 1;
}

#include "overlays/area/shared/Area_EndCutscene.h"

#include "overlays/area/shared/Actor_PlaceAtFocus.h"

static void Area_HeightSampleForward(void);
static void func_801F45C8(void);
static void Area_LiftDrawBeam(void* first, void* second);
static void Area_LiftBeamTurnMembers(void);
static void Area_LiftBeamDrawFan(s32 x, s32 y, s16 radius, u16 angle);
static void Area_LiftDrawBeamBand(s16 x0, s16 y0, s16 radius0, u16 angle0, s16 x1, s16 y1, s16 radius1, u16 angle1);

/* func_801F3A0C */
MATCH static void Area_SetSceneMode2(void) {
    g_AreaSceneMode = 2;
}

MATCH static void UI_MessageShowParty(void) {
    u8 i;
    u8 j;

    WORLD_SHOW_PARTY_MESSAGE(0, i, j);
}

/* func_801F3AE4 */
MATCH static void Area_ShowPartyMessage1(void) {
    u8 i;
    u8 j;

    WORLD_SHOW_PARTY_MESSAGE(1, i, j);
}

/* func_801F3BA8 */
MATCH static void UI_MessageAnswerSelect(void) {
    WORLD_SELECT_ANSWER_MESSAGE(6, 4);
}

/* func_801F3BD0 */
MATCH static void Area_AnswerLiftNormalMode(void) {
    if (MENU_SELECTION_IDLE()) {
        g_UIMessageRequest = MSG_AREA148_NORMAL_MODE_ENGAGED;
        SYS_SetFlag(g_SceneEventFlags, 89);
    } else {
        MESSAGE_REQUEST_CLEAR();
    }
}

/* FAKE: the scene event reads stay on the symbol cells; as record members they moved the schedule. */
MATCH void func_801F3C24(void) {
    s8*  event_mode;
    u8*  selection;
    u16* timer_ptr;
    u16  timer;
    u8   slot;

    switch (g_SceneEventStep) {
        case 0:
            Scene_SetupParty(0);
            g_SceneEventStep = 1;
            break;
        case 1:
            if (g_ScriptVars[3] == 24) {
                event_mode       = &g_SceneEventMode;
                *event_mode      = SCENE_EVENT_NONE;
                g_SceneEventStep = 0;
                SYS_SetFlag(event_mode + 0x63D, 70);
                func_8019FA28(149, TO_COORD(28), TO_COORD(12), 128);
            }
            break;
        case 10:
            slot       = func_8019601C();
            selection  = &g_SceneEventSelection;
            *selection = slot;
            if (slot != GAME_NONE) {
                g_SpawnedActors[*selection].header.flags   = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[*selection].type           = 19;
                g_SpawnedActors[*selection].camera_angle.x = -922;
                FAKE_BARRIER();
                g_SpawnedActors[*selection].camera_angle.y = g_AreaCameraAngle.vy;
                FAKE_BARRIER();
                g_SpawnedActors[*selection].camera_angle.z = 400;
                FAKE_BARRIER();
                g_SpawnedActors[*selection].layer = 48;
                g_SceneEventStep                  = 11;
            }
            break;
        case 11:
            if ((g_SpawnedActors[g_SceneEventSelection].header.flags & ACTOR_FLAG_IN_USE) == 0) {
                func_801C601C(2);
                g_SceneEventStep = 12;
            }
            break;
        case 12:
            if (g_ScriptVars[3] == 32) {
                SYS_SetFlag(g_SceneEventFlags, 90);
                D_801448EE       = 32;
                g_SceneEventStep = 13;
            }
            break;
        case 13:
            timer_ptr = &D_801448EE;
            timer     = *timer_ptr;
            timer--;
            *timer_ptr = timer;
            if (timer == 0) {
                slot                  = func_8019601C();
                g_SceneEventSelection = slot;
                if (slot != GAME_NONE) {
                    g_SpawnedActors[slot].header.flags                    = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_SceneEventSelection].type           = 19;
                    g_SpawnedActors[g_SceneEventSelection].camera_angle.x = -682;
                    FAKE_BARRIER();
                    g_SpawnedActors[g_SceneEventSelection].camera_angle.y = g_AreaCameraAngle.vy;
                    FAKE_BARRIER();
                    g_SpawnedActors[g_SceneEventSelection].camera_angle.z = 512;
                    FAKE_BARRIER();
                    g_SpawnedActors[g_SceneEventSelection].layer = 32;
                    g_SceneEventStep                             = 14;
                }
            }
            break;
        case 14:
            if (g_ScriptVars[3] == 0) {
                goto cleanup;
            }
            break;
        case 20:
            SYS_ToggleFlag(g_SceneEventFlags, 106);
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 4));
            if (SYS_TestFlag(g_SceneEventFlags, 106)) {
                Area_PaletteApplyTint(0, 0x380, -6, -4, -4);
            } else {
                Area_PaletteApplyTint(0, 0x180, 0, 0, 0);
            }
            D_801448EE       = 15;
            g_AreaDrawFlags  = 0;
            g_SceneEventStep = 21;
            break;
        case 21:
            timer_ptr = &D_801448EE;
            timer     = *timer_ptr;
            timer--;
            *timer_ptr = timer;
            if (timer == 0) {
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                goto cleanup;
            }
            break;
    }
    return;

cleanup:
    Game_ClearScriptActive();
    g_SceneEventMode = SCENE_EVENT_NONE;
    g_SceneEventStep = 0;
}

/* func_801F4108 */
MATCH static u8 Area_TestEventTrigger(s32 x, s32 y) {
    if (FIX_INT(y) == 28 && (u32)(FIX_INT(x) - 18) < 3) {
        Scene_StartEvent(0x1F, 0);
        return 1;
    }
    return 0;
}

MATCH static void func_801F4168(void) {
    Scene_StartEvent(0x1F, 0xA);
}

/* Area_StartSceneTrigger */
/* Area_StartSceneTrigger */
/* func_801F41A0 */
MATCH static u8 Area_StartSceneTrigger(u8 x, u8 y) {
    AREA_START_SCENE_TRIGGER(D_801F615C, 1, 0x1F);
}

/* func_801F4274 */
MATCH static void Area_DoNothing(void) {
}

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F427C */
MATCH static void Area_LiftBeamRun(void) {
    SYS_DISPATCH_BYTE(g_AreaLiftBeamHandlers, SELF(Actor)->header.mode);
}

/* func_801F42C0 */
MATCH static void Area_LiftBeamStart(void) {
    SELF(Actor)->direction        = SELF(Actor)->param.facing;
    COORD_INT(SELF(Actor)->pos.z) = (u16)COORD_INT(SELF(Actor)->pos.z) + 0xC0;
    Area_HeightSampleForward();
    SELF(Actor)->direction = (SELF(Actor)->direction + 3) & 0x7;
    func_801F45C8();
    SELF(Actor)->work[3]     = 2;
    SELF(Actor)->timer       = 80;
    SELF(Actor)->header.mode = 1;
}

/* func_801F435C */
MATCH static void Area_LiftBeamSweep(void) {
    Actor* actor;

    if (g_GameStateIndex != GAME_REQUEST_IDLE) {
        Area_LiftDrawBeam(&SELF(Actor)->pos, &SELF(Actor)->long_work[0]);
        return;
    }
    actor = SELF(Actor);
    actor->long_work[0] += actor->vel.x;
    actor->timer -= 1;
    actor->long_work[1] += actor->vel.y;
    Area_LiftDrawBeam(&SELF(Actor)->pos, &SELF(Actor)->long_work[0]);
    Area_LiftBeamTurnMembers();
    if (SELF(Actor)->timer == 0) {
        SELF(Actor)->direction = (SELF(Actor)->direction + 2) & 0x7;
        func_801F45C8();
        SELF(Actor)->timer   = 80;
        SELF(Actor)->counter = RANDOM_MOD(45);
        if (SELF(Actor)->counter != 0) {
            SELF(Actor)->timer -= 1;
            SELF(Actor)->header.mode = 2;
        }
    }
}

/* func_801F44B8 */
MATCH static void Area_LiftBeamPause(void) {
    Area_LiftDrawBeam(&SELF(Actor)->pos.x, &SELF(Actor)->long_work[0]);
    Area_LiftBeamTurnMembers();
    SELF(Actor)->counter -= 1;
    if (SELF(Actor)->counter == 0) {
        SELF(Actor)->timer += 1;
        SELF(Actor)->header.mode = 1;
    }
}

/* func_801F4544 */
MATCH static void Area_HeightSampleForward(void) {
    s32 y;

    SELF(Actor)->long_work[0] = SELF(Actor)->pos.x.fixed + (g_FacingStepOffsets[SELF(Actor)->direction].x * 5);
    y                         = SELF(Actor)->pos.y.fixed + (g_FacingStepY[SELF(Actor)->direction * 2] * 5);
    SELF(Actor)->long_work[1] = y;
    SELF(Actor)->gravity      = Area_HeightSample(SELF(Actor)->long_work[0], y) << 0x10;
}

MATCH static void func_801F45C8(void) {
    SELF(Actor)->vel.x = g_FacingOffsets[SELF(Actor)->direction].x << 1;
    SELF(Actor)->vel.y = g_FacingOffsets[SELF(Actor)->direction].y << 1;
}

/* func_801F4614 */
MATCH static void Area_LiftBeamTurnMembers(void) {
    s8* trail;
    s32 saved_z;
    s32 group;
    u8  i;
    u8  code;
    u8  facing;
    u8  next;

    saved_z                  = SELF(Actor)->pos.z.fixed;
    group                    = (SELF(Actor)->direction & 6) << 2;
    trail                    = g_PartyTrailStep[SELF(Actor)->timer >> 3];
    SELF(Actor)->pos.z.fixed = SELF(Actor)->gravity;
    i                        = 0;
    do {
        code = Game_GetPartySize(SELF(Actor)->pos.x.fixed + TO_COORD(g_PartyTrailOffset[group + trail[i]][0]), SELF(Actor)->pos.y.fixed + TO_COORD(g_PartyTrailOffset[group + trail[i]][1]), 0);
        if (code != GAME_NONE && !(g_Game.walk_flags & (AREA_WALK_LEADER_SWITCH_ACTIVE | AREA_WALK_TRANSITION)) && g_GameStateIndex == GAME_REQUEST_IDLE) {
            facing = g_Game.members[code].facing;
            next   = facing & 7;
            if ((facing & 1) == 0) {
                next = (next + 1) & 7;
            }
            if (g_Game.members[code].header.mode == 1) {
                g_Game.members[code].facing = next;
                Actor_StartMemberFloorDamage(code, 2);
            }
        }
        i++;
    } while (i < 2);
    SELF(Actor)->pos.z.fixed = saved_z;
}

/* func_801F4798 */
MATCH static void Area_LiftDrawBeam(void* first, void* second) {
    LINE_F2* line;
    u16      size[2];
    u16      scale[2];
    s32      angle;
    u16      radius1;
    u16      radius2;

    if (g_AreaDrawFlags != 0 && SYS_TestFlag(g_SceneEventFlags, 0x6A) != 0) {
        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y), NULL);
        {
            Coord cell_x = {SELF(Actor)->long_work[0]};
            Coord cell_y = {SELF(Actor)->long_work[1]};

            Area_CellAddPrim(cell_x.fixed, cell_y.fixed, 0, sizeof(DR_MODE));
        }
        ((void (*)(void))Camera_SetMatrix)();
        line = GFX_CURSOR(LINE_F2);
        SetLineF2(line);
        SetSemiTrans(line, 0);
        Camera_ProjectPoint(first, (DVECTOR*)&line->x0);
        Camera_ProjectPoint(second, (DVECTOR*)&line->x1);
        setRGB0(line, D_801F6138[SELF(Actor)->work[3]][0], D_801F6138[SELF(Actor)->work[3]][1], D_801F6138[SELF(Actor)->work[3]][2]);
        {
            Coord cell_x = {SELF(Actor)->long_work[0]};
            Coord cell_y = {SELF(Actor)->long_work[1]};

            Area_CellAddPrim(cell_x.fixed, cell_y.fixed, 0, sizeof(LINE_F2));
        }
        angle   = ratan2(line->y1 - line->y0, line->x1 - line->x0);
        size[0] = 64;
        size[1] = 0;
        Game_ProjectWorldPoint(first, size, scale);
        radius1 = scale[0] + (g_FrameCount & 1);
        Game_ProjectWorldPoint(second, size, scale);
        radius2 = scale[0] + (g_FrameCount & 1);
        Area_LiftBeamDrawFan(line->x1, line->y1, radius2, angle + ANGLE_270);
        Area_LiftDrawBeamBand(line->x0, line->y0, radius1, angle + ANGLE_90, line->x1, line->y1, radius2, angle + ANGLE_270);
        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y), NULL);
        {
            Coord cell_x = {SELF(Actor)->long_work[0]};
            Coord cell_y = {SELF(Actor)->long_work[1]};

            Area_CellAddPrim(cell_x.fixed, cell_y.fixed, 0, sizeof(DR_MODE));
        }
    }
}

/* func_801F4A50 */
MATCH static void Area_LiftDrawBeamBand(s16 x1, s16 y1, s16 radius1, u16 angle1, s16 x2, s16 y2, s16 radius2, u16 angle2) {
    POLY_G4* poly;

    poly = GFX_CURSOR(POLY_G4);
    SetPolyG4(poly);
    PSX_SET_SEMI_TRANSPARENT(poly);
    setXY4(poly, x1, y1, x2, y2, x1 + FIXED_MUL(radius1, rcos(angle1)), y1 + FIXED_MUL(radius1, rsin(angle1)), x2 + FIXED_MUL(radius2, rcos(angle2 + ANGLE_180)),
           y2 + FIXED_MUL(radius2, rsin(angle2 + ANGLE_180)));
    setRGB0(poly, D_801F6138[SELF(Actor)->work[3]][0], D_801F6138[SELF(Actor)->work[3]][1], D_801F6138[SELF(Actor)->work[3]][2]);
    setRGB1(poly, D_801F6138[SELF(Actor)->work[3]][0], D_801F6138[SELF(Actor)->work[3]][1], D_801F6138[SELF(Actor)->work[3]][2]);
    setRGB2(poly, 0, 0, 0);
    setRGB3(poly, 0, 0, 0);
    {
        Coord cell_x = {SELF(Actor)->long_work[0]};
        Coord cell_y = {SELF(Actor)->long_work[1]};

        Area_CellAddPrim(cell_x.fixed, cell_y.fixed, 0, sizeof(POLY_G4));
    }

    poly++;
    memcpy(poly, poly - 1, sizeof(POLY_G4));
    poly->x2 = x1 + FIXED_MUL(radius1, rcos(angle1 + ANGLE_180));
    poly->y2 = y1 + FIXED_MUL(radius1, rsin(angle1 + ANGLE_180));
    poly->x3 = x2 + FIXED_MUL(radius2, rcos(angle2));
    poly->y3 = y2 + FIXED_MUL(radius2, rsin(angle2));
    {
        Coord cell_x = {SELF(Actor)->long_work[0]};
        Coord cell_y = {SELF(Actor)->long_work[1]};

        Area_CellAddPrim(cell_x.fixed, cell_y.fixed, 0, sizeof(POLY_G4));
    }
}

/* Area_LiftBeamDrawFan */
/* func_801F4DF0 */
MATCH static void Area_LiftBeamDrawFan(s32 x, s32 y, s16 radius, u16 angle) {
    POLY_G3* prim;
    u8       i;

    i = 0;
    do {
        prim = GFX_BeginPolyG3(1);
        setXY2(prim, x, y, x + FIXED_MUL(radius, rcos(angle)), y + FIXED_MUL(radius, rsin(angle)));
        angle += ANGLE_45 / 2;
        prim->x2 = x + FIXED_MUL(radius, rcos(angle));
        prim->y2 = y + FIXED_MUL(radius, rsin(angle));
        setRGB0(prim, D_801F6138[SELF(Actor)->work[3]][0], D_801F6138[SELF(Actor)->work[3]][1], D_801F6138[SELF(Actor)->work[3]][2]);
        setRGB1(prim, 0, 0, 0);
        setRGB2(prim, 0, 0, 0);
        {
            Coord cell_x = {SELF(Actor)->long_work[0]};
            Coord cell_y = {SELF(Actor)->long_work[1]};

            Area_CellAddPrim(cell_x.fixed, cell_y.fixed, 0, sizeof(POLY_G3));
        }
        i += 1;
    } while (i < 8);
}
