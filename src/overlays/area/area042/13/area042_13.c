/* area042: one source file; the bytes show no boundary inside this image. */
#include "area042_13.h"

static void Area_BeamBarrierDrawLine(s32* first, s32* second);
static void Area_BeamBarrierTurnParty(void);
static u8   D_801F52C4[];
static void Area_BeamBarrierDrawSides(s16 x1, s16 y1, s16 radius1, u16 angle1, s16 x2, s16 y2, s16 radius2, u16 angle2);
static void func_801F37A8(s32 depth, s32 color);
static s32  Scene_EventBegin(void);
static void UI_WindowDrawPanel(s16 x, s16 y, s16 width, s16 height, u8 mode);

/* func_801F2C40 */
MATCH static void Area_RunMode(void) {
    SYS_DISPATCH_BYTE(g_AreaModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F2C84 */
MATCH static void Area_BeamBarrierStart(void) {
    Coord x = {SELF(Actor)->vel.x};
    Coord y = {SELF(Actor)->vel.y};
    s16   height;
    s32   value;

    height                        = Area_HeightSample(x.fixed, y.fixed);
    value                         = (height << 0x10) + TO_COORD(0x100);
    SELF(Actor)->vel.z            = value;
    SELF(Actor)->gravity          = value;
    COORD_INT(SELF(Actor)->pos.z) = height;
    SELF(Actor)->voice_flags.raw  = 0;
    if (SYS_TestFlag(g_SceneEventFlags, 0xB) == 0) {
        SELF(Actor)->header.mode = 1;
    } else {
        SELF(Actor)->header.mode = 2;
    }
}

/* func_801F2D08 */
MATCH static void Area_BeamBarrierWaitFlag(void) {
    if (SYS_TestFlag(g_SceneEventFlags, 11) != 0) {
        SELF(Actor)->header.mode = 0;
    }
}

/* func_801F2D48 */
MATCH static void Area_BeamBarrierRun(void) {
    Area_BeamBarrierDrawLine(&SELF(Actor)->vel.x, &SELF(Actor)->unk_18);
    Area_BeamBarrierTurnParty();
    if (SYS_TestFlag(g_SceneEventFlags, 11) == 0) {
        SELF(Actor)->header.mode = 0;
    }
}

/* func_801F2DA4 */
MATCH static void Area_ClearActor(void) {
    Actor_Clear();
}

/* func_801F2DC4 */
MATCH static void Area_BeamBarrierTurnParty(void) {
    u8 code;
    u8 i;

    for (i = 0; i < 8; i++) {
        SELF(Actor)->pos.x.fixed = TO_COORD(D_801F52E0[i]);
        SELF(Actor)->pos.y.fixed = TO_COORD(16);
        code                     = Game_GetPartySize(SELF(Actor)->pos.x.fixed, TO_COORD(16), 0);
        if (code != 0xFF && (g_Game.walk_flags & (AREA_WALK_TRANSITION | AREA_WALK_LEADER_SWITCH_ACTIVE)) == 0 && g_GameStateIndex == GAME_REQUEST_IDLE) {
            func_8015C214(code, 2);
        }
    }
}

/* func_801F2E78 */
MATCH static void Area_BeamBarrierDrawLine(s32* first, s32* second) {
    LINE_F2* line;
    u16      size[2];
    u16      scale[2];
    MATRIX   camera;
    s32      angle;
    u16      angle1;
    u16      angle2;
    s16      radius1;
    s16      radius2;

    GFX_AddDitheredDrawMode(GFX_LAYER_EFFECT, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y));
    Camera_SetMatrix(&camera);
    line = GFX_CURSOR(LINE_F2);
    SetLineF2(line);
    SetSemiTrans(line, 0);
    Camera_ProjectPoint(first, (DVECTOR*)&line->x0);
    Camera_ProjectPoint(second, (DVECTOR*)&line->x1);
    setRGB0(line, D_801F52C4[SELF(Actor)->work[3] * 3], D_801F52C5[SELF(Actor)->work[3] * 3], D_801F52C6[SELF(Actor)->work[3] * 3]);
    GFX_AddPrim(GFX_LAYER_EFFECT, sizeof(LINE_F2));
    angle   = ratan2(line->y1 - line->y0, line->x1 - line->x0);
    size[0] = 64;
    size[1] = 0;
    Game_ProjectWorldPoint(first, size, scale);
    angle1  = angle + ANGLE_90;
    radius1 = scale[0] + (g_FrameCount & 1);
    Area_BeamBarrierDrawEnd(line->x0, line->y0, radius1, angle1);
    Game_ProjectWorldPoint(second, size, scale);
    angle2  = angle + ANGLE_270;
    radius2 = scale[0] + (g_FrameCount & 1);
    Area_BeamBarrierDrawEnd(line->x1, line->y1, radius2, angle2);
    Area_BeamBarrierDrawSides(line->x0, line->y0, radius1, angle1, line->x1, line->y1, radius2, angle2);
}

/* func_801F30C0 */
MATCH void Area_BeamBarrierDrawEnd(s32 x, s32 y, s16 radius, u16 angle) {
    POLY_G3* prim;
    u8       i;

    AREA_DRAW_TRIANGLE_FAN(x, y, radius, angle, D_801F52C4, D_801F52C5, D_801F52C6);
}

/* Draws the two-quad ring segment between two circles in the task colour row. */
/* func_801F3280 */
MATCH static void Area_BeamBarrierDrawSides(s16 x1, s16 y1, s16 radius1, u16 angle1, s16 x2, s16 y2, s16 radius2, u16 angle2) {
    POLY_G4* prim;

    prim = GFX_CURSOR(POLY_G4);
    SetPolyG4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    setXY4(prim, x1, y1, x2, y2, x1 + FIXED_MUL(radius1, rcos(angle1)), y1 + FIXED_MUL(radius1, rsin(angle1)), x2 + FIXED_MUL(radius2, rcos(angle2 + ANGLE_180)),
           y2 + FIXED_MUL(radius2, rsin(angle2 + ANGLE_180)));
    setRGB0(prim, D_801F52C4[3 * SELF(Actor)->work[3]], D_801F52C5[3 * SELF(Actor)->work[3]], D_801F52C6[3 * SELF(Actor)->work[3]]);
    setRGB1(prim, D_801F52C4[(s16)(3 * SELF(Actor)->work[3])], D_801F52C5[(s16)(3 * SELF(Actor)->work[3])], D_801F52C6[(s16)(3 * SELF(Actor)->work[3])]);
    setRGB2(prim, 0, 0, 0);
    setRGB3(prim, 0, 0, 0);
    GFX_AddPrim(GFX_LAYER_EFFECT, sizeof(POLY_G4));

    prim += 1;
    prim[0]  = prim[-1];
    prim->x2 = x1 + FIXED_MUL(radius1, rcos(angle1 + ANGLE_180));
    prim->y2 = y1 + FIXED_MUL(radius1, rsin(angle1 + ANGLE_180));
    prim->x3 = x2 + FIXED_MUL(radius2, rcos(angle2));
    prim->y3 = y2 + FIXED_MUL(radius2, rsin(angle2));
    GFX_AddPrim(GFX_LAYER_EFFECT, sizeof(POLY_G4));
}

/* func_801F35FC */
MATCH static void Area_RunStep(void) {
    SYS_DISPATCH_BYTE(g_AreaStepHandlers, SELF(Actor)->header.step);
}

MATCH static void func_801F3640(void) {
    Actor* actor;

    if (SYS_TestFlag(g_SceneEventFlags, 17)) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x02));
        actor               = SELF(Actor);
        actor->param.unk_0B = 0x80;
        actor->pos.z.fixed  = -0x180;
        SELF(Actor)->timer  = 0;
        SELF(Actor)->header.step += 1;
        func_801F37A8(-0x180, 0x800000);
    }
}

MATCH static void func_801F36BC(void) {
    Actor* work;

    func_801F37A8(SELF(Actor)->pos.z.fixed, 0x800000);
    work = SELF(Actor);
    work->pos.z.fixed += 4;
    if (work->pos.z.fixed >= -0xFF) {
        work->header.step++;
    }
}

MATCH static void func_801F3720(void) {
    Actor* work;

    func_801F37A8(SELF(Actor)->pos.z.fixed, (SELF(Actor)->param.unk_0B & 0xF8) << 0x10);
    work = SELF(Actor);
    work->param.unk_0B -= 4;
    work->pos.z.fixed += 4;
    if (SELF(Actor)->pos.z.fixed >= -0x7F) {
        g_SceneEventState.step = 4;
        Actor_Clear();
    }
}

MATCH static void func_801F37A8(s32 depth, s32 color) {
    SVECTOR* vectors;
    u8*      prim;
    s32      p;
    s32      flag;
    s32      i;

    i       = 0;
    vectors = g_ScratchPadVectors;
    do {
        prim = g_GfxPrimCursor;
        SetPolyFT4(prim);
        SetShadeTex(prim, 0);
        /* Cell coordinates into area view space: 128 units per cell (<<7), the grid origin at
         * AREA_CELL_ORIGIN and each quad edge AREA_CELL_HALF out; 0x40C0 is that origin plus the
         * three-half-cell inset, which has no name in the tree. */
        vectors[0].vx = vectors[2].vx = (D_801F52F4[i].x << 7) - 0x40C0;
        vectors[0].vy = vectors[1].vy = (D_801F52F4[i].y << 7) - 0x40C0;
        vectors[1].vx = vectors[3].vx = ((D_801F52F4[i].x - 0x80) << 7) | AREA_CELL_HALF;
        vectors[2].vy = vectors[3].vy = ((D_801F52F4[i].y - 0x80) << 7) | AREA_CELL_HALF;
        vectors[0].vz = vectors[1].vz = vectors[2].vz = vectors[3].vz = depth;
        RotTransPers4(&vectors[0], &vectors[1], &vectors[2], &vectors[3], (s32*)(prim + 8), (s32*)(prim + 0x10), (s32*)(prim + 0x18), (s32*)(prim + 0x20), &p, &flag);
        Area_ApplyTileToQuad(AREA_QUAD_PART_WORD | color, prim, 1);
        Area_CellAddPrim(TO_COORD(D_801F52F4[i].x), TO_COORD(D_801F52F4[i].y), D_801F52F4[i].z, sizeof(POLY_FT4));
        i++;
    } while (i < AREA_PAYLOAD_QUAD_COUNT);
}

/* func_801F3944 */
MATCH static s32 Area_RunStep2(void) {
    SYS_DISPATCH_BYTE(D_801F5334, SELF(Actor)->header.step);
}

/* func_801F3988 */
MATCH static void Area_LightColumnStart(void) {
    SELF(Actor)->timer = 0;
    if (SYS_TestFlag(g_SceneEventFlags, D_801F532C[COORD_INT(SELF(Actor)->pos.x)])) {
        Area_LightColumnCopyFrame(3);
        SELF(Actor)->header.step = 3;
    } else {
        Area_LightColumnCopyFrame(0);
        SELF(Actor)->header.step = 1;
    }
}

/* func_801F3A0C */
MATCH static void Area_LightColumnWaitLit(void) {
    if (SYS_TestFlag(g_SceneEventFlags, D_801F532C[COORD_INT(SELF(Actor)->pos.x)]) != 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x01));
        SELF(Actor)->timer = 0;
        SELF(Actor)->header.step += 1;
    }
}

/* func_801F3A88 */
MATCH static void Area_LightColumnLightUp(void) {
    Area_LightColumnCopyFrame(D_801F534C[SELF(Actor)->timer >> 1]);
    SELF(Actor)->timer += 1;
    if (SELF(Actor)->timer >= 5U) {
        SELF(Actor)->timer = 0;
        SELF(Actor)->header.step += 1;
    }
}

/* func_801F3B24 */
MATCH static void Area_LightColumnLit(void) {
    if (SYS_TestFlag(g_SceneEventFlags, D_801F532C[COORD_INT(SELF(Actor)->pos.x)]) == 0) {
        SELF(Actor)->timer = 0;
        SELF(Actor)->header.step += 1;
    }
    SELF(Actor)->timer += 1;
    if (SELF(Actor)->timer >= 65U) {
        SELF(Actor)->timer = 0;
        if ((RANDOM_MASK(1)) != 0) {
            SELF(Actor)->header.step = 5;
        }
    }
}

/* func_801F3BF8 */
MATCH static void Area_LightColumnDimOut(void) {
    Area_LightColumnCopyFrame(D_801F5350[(u8)(SELF(Actor)->timer / 3)]);
    SELF(Actor)->timer++;
    if (SELF(Actor)->timer >= 4) {
        SELF(Actor)->header.step = 1;
    }
}

/* func_801F3C88 */
MATCH static void Area_LightColumnFlicker(void) {
    Area_LightColumnCopyFrame(D_801F5354[SELF(Actor)->timer >> 1]);
    SELF(Actor)->timer++;
    if (SELF(Actor)->timer >= 7) {
        SELF(Actor)->timer       = 0;
        SELF(Actor)->header.step = 3;
    }
}

/* func_801F3D18 */
MATCH void Area_LightColumnCopyFrame(s32 column) {
    RECT rect;

    setRECT(&rect, (column * 8) + 0x1C8, 352, 8, 0x78);
    SetDrawMove(GFX_CURSOR(DR_MOVE), &rect, D_801F5358[COORD_INT(SELF(Actor)->pos.x)] + 0x1C0, 0x160);
    GFX_AddPrim(GFX_LAYER_FIELD_SCENE, 0x18);
}

/* func_801F3D90 */
MATCH static void UI_MessageAnswerSet(void) {
    g_UIMessageRequest = g_AreaAnswerMessages[g_UIMessageChoice];
}

MATCH static void func_801F3DBC(void) {
    g_CurrentActor->interaction_flags &= ~ACTOR_INTERACTION_PENDING;
    if ((g_CharSlot[g_Game.members[0].chr.character_id] == 1) && (SYS_TestFlag(g_SceneEventFlags, 11) == 0) && (SYS_TestFlag(g_SceneEventFlags, 17) == 0)) {
        SYS_SetFlag(g_SceneEventFlags, 11U);
        g_SceneEventState.mode = 7;
        g_SceneEventState.step = 0xA;
        D_801448EE             = 0x384;
        g_Game.flags |= 0x20;
    }
}

MATCH static void func_801F3E80(void) {
    SYS_ClearFlag(g_SceneEventFlags, (g_CurrentActor->unk_94 + 0x10) & BYTE_MASK);
}

/* func_801F3EB8 */
MATCH static void Area_PressSwitch18(void) {
    g_CurrentActor->interaction_flags &= ~ACTOR_INTERACTION_PENDING;
    if ((g_CharSlot[g_Game.members[0].chr.character_id] == 1) && (SYS_TestFlag(g_SceneEventFlags, 18) == 0)) {
        SYS_SetFlag(g_SceneEventFlags, 18U);
        Scene_EventBegin();
        if (SYS_TestFlag(g_SceneEventFlags, 11) == 0) {
            g_CurrentActor->unk_7E += 1;
        }
    }
}

/* func_801F3F6C */
MATCH static void Area_PressSwitch19(void) {
    g_CurrentActor->interaction_flags &= ~ACTOR_INTERACTION_PENDING;
    if ((g_CharSlot[g_Game.members[0].chr.character_id] == 1) && (SYS_TestFlag(g_SceneEventFlags, 19) == 0)) {
        SYS_SetFlag(g_SceneEventFlags, 19U);
        Scene_EventBegin();
        if (SYS_TestFlag(g_SceneEventFlags, 11) == 0) {
            g_CurrentActor->unk_7E += 1;
        }
    }
}

/* func_801F4020 */
MATCH static void Area_PressSwitch20(void) {
    g_CurrentActor->interaction_flags &= ~ACTOR_INTERACTION_PENDING;
    if ((g_CharSlot[g_Game.members[0].chr.character_id] == 1) && (SYS_TestFlag(g_SceneEventFlags, 20) == 0)) {
        SYS_SetFlag(g_SceneEventFlags, 20U);
        Scene_EventBegin();
        if (SYS_TestFlag(g_SceneEventFlags, 11) == 0) {
            g_CurrentActor->unk_7E += 1;
        }
    }
}

/* func_801F40D4 */
MATCH static void Area_PressSwitch21(void) {
    g_CurrentActor->interaction_flags &= ~ACTOR_INTERACTION_PENDING;
    if ((g_CharSlot[g_Game.members[0].chr.character_id] == 1) && (SYS_TestFlag(g_SceneEventFlags, 21) == 0)) {
        SYS_SetFlag(g_SceneEventFlags, 21U);
        Scene_EventBegin();
        if (SYS_TestFlag(g_SceneEventFlags, 11) == 0) {
            g_CurrentActor->unk_7E += 1;
        }
    }
}

#include "menu/save_data.h"

/* func_801F4188 */
MATCH static s32 Scene_EventBegin(void) {
    u8 i;
    u8 phase;

    if (SYS_TestFlag(g_SceneEventFlags, 0x12) && SYS_TestFlag(g_SceneEventFlags, 0x13) && SYS_TestFlag(g_SceneEventFlags, 0x14) && SYS_TestFlag(g_SceneEventFlags, 0x15) &&
        !SYS_TestFlag(g_SceneEventFlags, 0x11)) {
        Game_SetScriptActive();
        g_SceneEventState.step      = 0;
        g_SceneEventState.mode      = 7;
        g_SceneEventState.selection = 0x3C;
        phase                       = g_SaveData.scene_event_timer / 30;
        if (phase >= 6) {
            D_801F56F8 = 2;
        } else if (phase == 5) {
            D_801F56F8 = 1;
        } else {
            D_801F56F8 = 0;
        }
        for (i = 0; i < ACTOR_COUNT; i++) {
            if ((g_Actors[i].header.flags & ACTOR_FLAG_IN_USE) && g_Actors[i].work[3] == 9 && (u8)(g_Actors[i].work[2] - 0x5C) < 3 && SYS_TestFlag(D_80144FC4, D_801F56F8 + 0x5C)) {
                g_Self = &g_Actors[i];
                Script_Select(1);
                g_Self = g_CurrentActor;
                break;
            }
        }
        return 1;
    }
    return 0;
}

#include "menu/save_data.h"

MATCH void func_801F4378(void) {
    u32 timer;
    u16 thirtieths;
    u16 seconds;
    u16 hundredths;

    switch (g_SceneEventState.step) {
        case 0: {
            u8* selection = &g_SceneEventState.selection;

            if (*selection != 0) {
                timer      = g_SaveData.scene_event_timer;
                seconds    = timer / GAME_CLOCK_THIRTIETHS_PER_SECOND;
                thirtieths = timer % GAME_CLOCK_THIRTIETHS_PER_SECOND;
                hundredths = thirtieths * 10 / 3;
                UI_WindowDrawPanel(124, 46, 72, 17, 0);
                TEXT_Format(g_UITextFormatBuffer, D_801F2C04, seconds, hundredths);
                g_UITextFormatBuffer[2] = 0x8F;
                UI_TextDraw(140, 48, (seconds < 10) * 2, 5, g_UITextFormatBuffer);
                (*selection)--;
                break;
            }
        }
        /* fallthrough */
        case 1:
            g_AreaScrollTargetX    = TO_COORD(21);
            g_AreaScrollTargetY    = TO_COORD(25);
            g_AreaCameraSpeed      = 0x40;
            g_SceneEventState.step = 2;
            break;

        case 2:
            if (g_AreaCameraMoving == 0) {
                g_AreaCameraSpeed                = 0;
                g_SaveData.scene_event.selection = Actor_FindFreeSpawned();
                if (g_SaveData.scene_event.selection != 0xFF) {
                    g_SpawnedActors[g_SaveData.scene_event.selection].header.flags   = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_SaveData.scene_event.selection].type           = 0x13;
                    g_SpawnedActors[g_SaveData.scene_event.selection].camera_angle.x = -0x302;
                    g_SpawnedActors[g_SaveData.scene_event.selection].camera_angle.y = g_AreaCameraAngle.vy;
                    g_SpawnedActors[g_SaveData.scene_event.selection].camera_angle.z = g_AreaCameraAngle.vz;
                    g_SpawnedActors[g_SaveData.scene_event.selection].layer          = 0x10;
                }
                g_SceneEventState.step = 3;
            }
            break;

        case 3:
            if ((g_SpawnedActors[g_SaveData.scene_event.selection].header.flags & ACTOR_FLAG_IN_USE) == 0) {
                SYS_SetFlag(g_SaveData.scene_event_flags, 0x11);
                g_SceneEventState.step = 9;
            }
            break;

        case 4:
            g_SaveData.scene_event.selection = Actor_FindFreeSpawned();
            if (g_SaveData.scene_event.selection != 0xFF) {
                g_SpawnedActors[g_SaveData.scene_event.selection].header.flags   = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_SaveData.scene_event.selection].type           = 0x13;
                g_SpawnedActors[g_SaveData.scene_event.selection].camera_angle.x = -0x2AA;
                g_SpawnedActors[g_SaveData.scene_event.selection].camera_angle.y = g_AreaCameraAngle.vy;
                g_SpawnedActors[g_SaveData.scene_event.selection].camera_angle.z = g_AreaCameraAngle.vz;
                g_SpawnedActors[g_SaveData.scene_event.selection].layer          = 0x10;
            }
            g_SceneEventState.step = 5;
            break;

        case 5:
            if ((g_SpawnedActors[g_SaveData.scene_event.selection].header.flags & ACTOR_FLAG_IN_USE) == 0) {
                g_AreaCameraSpeed      = 0x40;
                g_SceneEventState.step = 6;
                g_AreaScrollTargetX    = g_Game.members[0].pos.x.fixed;
                g_AreaScrollTargetY    = g_Game.members[0].pos.y.fixed;
            }
            break;

        case 6:
            if (g_AreaCameraMoving == 0) {
                SYS_ClearFlag(g_SaveData.scene_event_flags, 0x0B);
                Game_ClearScriptActive();
                g_AreaCameraSpeed            = 0;
                g_SceneEventState.mode       = SCENE_EVENT_NONE;
                g_SceneEventState.step       = 0;
                g_SaveData.scene_event_timer = 0;
                g_GameFlags &= 0xFFDF;
            }
            break;

        case 10:
            timer      = g_SaveData.scene_event_timer;
            seconds    = timer / GAME_CLOCK_THIRTIETHS_PER_SECOND;
            thirtieths = timer % GAME_CLOCK_THIRTIETHS_PER_SECOND;
            hundredths = thirtieths * 10 / 3;
            UI_WindowDrawPanel(124, 46, 72, 17, 0);
            TEXT_Format(g_UITextFormatBuffer, D_801F2C04, seconds, hundredths + RANDOM_MASK(3));
            g_UITextFormatBuffer[2] = 0x8F;
            UI_TextDraw(140, 48, (seconds < 10) ? ((g_SaveData.scene_event_timer >> 1) & 2) : 0, 5, g_UITextFormatBuffer);
            if (g_SaveData.scene_event_timer != 0) {
                g_SaveData.scene_event_timer--;
                break;
            }
            SYS_ClearFlag(g_SaveData.scene_event_flags, 0x0B);
            SYS_ClearFlag(g_SaveData.scene_event_flags, 0x12);
            SYS_ClearFlag(g_SaveData.scene_event_flags, 0x13);
            SYS_ClearFlag(g_SaveData.scene_event_flags, 0x14);
            SYS_ClearFlag(g_SaveData.scene_event_flags, 0x15);
            g_SceneEventState.mode       = SCENE_EVENT_NONE;
            g_SceneEventState.step       = 0;
            g_SaveData.scene_event_timer = 0;
            g_GameFlags &= 0xFFDF;
            break;
    }
}

/* FAKE: retail reads the mode cell through its symbol base; the record member materializes the address. */
/* func_801F4A18 */
MATCH static s32 Area_TestArriveResetFlags(s32 entry_x, s32 entry_y) {
    if (((entry_y == TO_COORD(48) + COORD_HALF) && (((entry_x >> 0x10) - 123) < 2U)) || ((entry_y == TO_COORD(54) + COORD_HALF) && (((entry_x >> 0x10) - 29) < 3U))) {
        SYS_ClearFlag(g_SceneEventFlags, 17U);
        SYS_ClearFlag(g_SceneEventFlags, 11U);
        SYS_ClearFlag(g_SceneEventFlags, 18U);
        SYS_ClearFlag(g_SceneEventFlags, 19U);
        SYS_ClearFlag(g_SceneEventFlags, 20U);
        SYS_ClearFlag(g_SceneEventFlags, 21U);
        g_GameFlags &= 0xFFDF;
        if (g_SceneEventMode == 7) {
            g_SceneEventMode = SCENE_EVENT_NONE;
            g_SceneEventStep = 0;
            D_801448EE       = 0;
        }
    }
    return 0;
}

#include "overlays/area/shared/UI_WindowDrawPanel.h"

#include "game/spawn.h"

MATCH static void func_801F5088(void) {
    u8  i;
    u8  slot;
    s16 field;

    if (g_GameCellType == 0) {
        if (!SYS_TestFlag(g_SceneEventFlags, 0x11)) {
            for (i = 0; i < 3; i++) {
                if (!SYS_TestFlag(D_80144FC4, i + 0x5C)) {
                    D_801F56F8 = i;
                    break;
                }
            }
            if (i == 3) {
                D_801F56F8 = 2;
            }
        }
        field                        = Actor_FindFreeField();
        g_ScratchPad.cells.halves[0] = field;
        if (field != GAME_NONE) {
            Actor_SpawnSearchSpot(&D_801F56D0[D_801F56F8 * 13]);
        }
    }
    if (g_GameCellType == 1) {
        slot                        = Actor_FindFreeSpawned();
        g_ScratchPad.cells.bytes[0] = slot;
        if (slot != GAME_NONE) {
            g_SpawnedActors[slot].header.flags                      = ACTOR_FLAG_IN_USE;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type       = 0x28;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].unk_06     = 2;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].vx         = 0x418000;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].selection  = 0x108000;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].counter_18 = 0x4D8000;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].counter_1C = 0x108000;
        }
    }
}

/* Payload data after the last function. */
static u8 D_801F52C4[1080] = {
    0x00, 0x00, 0x80, 0x80, 0x00, 0x80, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x84, 0x2C, 0x1F, 0x80, 0x08, 0x2D, 0x1F, 0x80, 0x48, 0x2D, 0x1F, 0x80, 0xA4, 0x2D, 0x1F, 0x80, 0x42, 0x43, 0x44, 0x45,
    0x4A, 0x4B, 0x4C, 0x4D, 0x40, 0x36, 0x1F, 0x80, 0xBC, 0x36, 0x1F, 0x80, 0x20, 0x37, 0x1F, 0x80, 0x15, 0x12, 0x00, 0x17, 0x12, 0x00, 0x15, 0x14, 0x00, 0x17, 0x14, 0x00, 0x15, 0x16, 0x00, 0x17,
    0x16, 0x00, 0x13, 0x18, 0x03, 0x15, 0x18, 0x03, 0x17, 0x18, 0x03, 0x19, 0x18, 0x00, 0x13, 0x1A, 0x02, 0x15, 0x1A, 0x02, 0x17, 0x1A, 0x02, 0x19, 0x1A, 0x00, 0x13, 0x1C, 0x00, 0x15, 0x1C, 0x00,
    0x17, 0x1C, 0x00, 0x19, 0x1C, 0x00, 0x00, 0x00, 0x12, 0x13, 0x14, 0x15, 0x0B, 0x00, 0x00, 0x00, 0x88, 0x39, 0x1F, 0x80, 0x0C, 0x3A, 0x1F, 0x80, 0x88, 0x3A, 0x1F, 0x80, 0x24, 0x3B, 0x1F, 0x80,
    0xF8, 0x3B, 0x1F, 0x80, 0x88, 0x3C, 0x1F, 0x80, 0x01, 0x02, 0x03, 0x00, 0x01, 0x00, 0x00, 0x00, 0x04, 0x05, 0x06, 0x03, 0x00, 0x40, 0x48, 0x50, 0x58, 0x60, 0x0B, 0x43, 0x1D, 0x37, 0x41, 0x00,
    0x00, 0x2F, 0x00, 0x26, 0x00, 0x03, 0x04, 0x00, 0x10, 0x10, 0x2A, 0x00, 0x80, 0x43, 0x00, 0x20, 0x00, 0x02, 0x01, 0x00, 0x43, 0x21, 0x2A, 0x00, 0x80, 0x10, 0x00, 0x11, 0x00, 0x02, 0x05, 0x00,
    0x15, 0x10, 0x2A, 0x00, 0x80, 0x47, 0x00, 0x20, 0x00, 0x02, 0x01, 0x00, 0x47, 0x21, 0x2A, 0x00, 0x80, 0x15, 0x00, 0x11, 0x00, 0x02, 0x05, 0x00, 0x1A, 0x10, 0x2A, 0x00, 0x80, 0x4B, 0x00, 0x20,
    0x00, 0x02, 0x01, 0x00, 0x4B, 0x21, 0x2A, 0x00, 0x80, 0x1A, 0x00, 0x11, 0x00, 0x02, 0x05, 0x00, 0x14, 0x04, 0x2A, 0x00, 0x80, 0x6D, 0x00, 0x39, 0x00, 0x02, 0x01, 0x00, 0x6C, 0x3A, 0x2A, 0x00,
    0x80, 0x14, 0x00, 0x05, 0x00, 0x04, 0x05, 0x00, 0x61, 0x31, 0x2A, 0x00, 0x00, 0x40, 0x80, 0x02, 0x01, 0x02, 0x03, 0x00, 0x3F, 0x02, 0x2A, 0x00, 0x00, 0x60, 0x80, 0x31, 0x01, 0x02, 0x07, 0x00,
    0x4E, 0x04, 0x2A, 0x00, 0x00, 0x41, 0x80, 0x36, 0x01, 0x02, 0x03, 0x00, 0x40, 0x36, 0x2A, 0x00, 0x00, 0x4D, 0x80, 0x04, 0x01, 0x02, 0x07, 0x00, 0x7B, 0x30, 0x28, 0x00, 0x00, 0x20, 0x00, 0x24,
    0x00, 0x02, 0x01, 0x00, 0x15, 0x1E, 0x01, 0x02, 0x08, 0x80, 0x01, 0x00, 0x6D, 0x32, 0x01, 0x01, 0x09, 0x80, 0x01, 0x00, 0xF0, 0x00, 0x04, 0xF0, 0x02, 0x03, 0xF1, 0x02, 0x04, 0x10, 0x00, 0x21,
    0x00, 0x03, 0x03, 0x00, 0x1E, 0x00, 0x24, 0x06, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00, 0x01, 0x28, 0x00, 0x03, 0x03, 0x00, 0x1F, 0x00, 0x28, 0x04, 0x02, 0x00, 0x48, 0x00, 0x00, 0x01, 0x11, 0x01,
    0x27, 0x00, 0x03, 0x03, 0x00, 0x1E, 0x00, 0x26, 0x06, 0x00, 0x00, 0x48, 0x00, 0x00, 0xFD, 0x50, 0x00, 0x21, 0x03, 0x03, 0x00, 0x1E, 0x00, 0x24, 0x06, 0x00, 0x00, 0x18, 0x80, 0x00, 0x00, 0x00,
    0x08, 0x13, 0x01, 0x9B, 0x00, 0x03, 0x03, 0x00, 0x0E, 0x00, 0x14, 0x03, 0x00, 0x00, 0x00, 0x00, 0x07, 0xFE, 0xFD, 0x50, 0x00, 0x21, 0x03, 0x03, 0x00, 0x1E, 0x00, 0x24, 0x06, 0x00, 0x00, 0x18,
    0x80, 0x00, 0x00, 0x00, 0x08, 0x13, 0x01, 0x9B, 0x00, 0x03, 0x03, 0x00, 0x0E, 0x00, 0x14, 0x03, 0x00, 0x00, 0x00, 0x00, 0x07, 0xFE, 0xFD, 0x50, 0x00, 0x21, 0x03, 0x03, 0x00, 0x1E, 0x00, 0x24,
    0x06, 0x00, 0x00, 0x18, 0x00, 0x04, 0x00, 0x00, 0x08, 0xFE, 0xF4, 0x08, 0xF6, 0x00, 0xF1, 0x0C, 0x11, 0xE0, 0x18, 0x00, 0x00, 0x00, 0x00, 0x0B, 0xFE, 0x07, 0x00, 0x02, 0x00, 0x03, 0x03, 0x00,
    0x1A, 0x00, 0x1D, 0x04, 0x02, 0x00, 0x01, 0xFF, 0xFF, 0x02, 0x07, 0x00, 0x02, 0x00, 0x03, 0x03, 0x00, 0x11, 0x00, 0x1D, 0x04, 0x02, 0x00, 0x01, 0xFF, 0xFF, 0x03, 0x07, 0x00, 0x02, 0x00, 0x03,
    0x03, 0x00, 0x1A, 0x00, 0x16, 0x04, 0x02, 0x00, 0x01, 0xFF, 0xFF, 0x04, 0x07, 0x00, 0x02, 0x00, 0x03, 0x03, 0x00, 0x11, 0x00, 0x16, 0x04, 0x02, 0x00, 0x01, 0xFF, 0xFF, 0x05, 0x10, 0x00, 0xD0,
    0x00, 0x03, 0x03, 0x05, 0x08, 0x00, 0x04, 0x06, 0x00, 0x00, 0x18, 0x00, 0x0A, 0xE0, 0x18, 0x00, 0x00, 0x00, 0x00, 0x0C, 0xE0, 0x18, 0x00, 0x01, 0x00, 0x00, 0x0C, 0xE0, 0x18, 0x00, 0x02, 0x00,
    0x00, 0x0C, 0xE0, 0x18, 0x00, 0x03, 0x00, 0x00, 0x0C, 0xE0, 0x17, 0x00, 0x10, 0x00, 0x17, 0x4A, 0xE0, 0x17, 0x00, 0x0F, 0x00, 0x1C, 0x4A, 0xE0, 0x17, 0x00, 0x1D, 0x00, 0x20, 0x4A, 0xF8, 0xF6,
    0x01, 0x80, 0x00, 0xFA, 0x00, 0x00, 0x41, 0x01, 0x10, 0x06, 0x00, 0x00, 0x18, 0x47, 0x00, 0x02, 0x00, 0x03, 0x03, 0x00, 0x48, 0x00, 0x07, 0x06, 0x00, 0x00, 0x01, 0xFF, 0xFF, 0x00, 0x47, 0x00,
    0x02, 0x00, 0x03, 0x03, 0x00, 0x47, 0x00, 0x07, 0x06, 0x00, 0x00, 0x01, 0xFF, 0xFF, 0x00, 0xE0, 0x18, 0x00, 0x04, 0x00, 0x00, 0x0C, 0xF8, 0xF5, 0x90, 0x00, 0x4F, 0x00, 0x00, 0x22, 0x00, 0x0C,
    0xA8, 0x05, 0x01, 0x00, 0x01, 0xFF, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00, 0x0C, 0x00, 0xDA, 0xE3, 0x05, 0x5F, 0x5F, 0x5F, 0x5F, 0xE3, 0x06, 0x5F, 0x0E, 0x01, 0x00, 0x00, 0xFD, 0xA2, 0xFF, 0x00,
    0xCA, 0x02, 0x0A, 0x00, 0xFF, 0x5F, 0x57, 0x03, 0x01, 0x01, 0x40, 0x00, 0xCA, 0x03, 0x0A, 0x00, 0xFF, 0x5F, 0x57, 0x03, 0x01, 0x01, 0x40, 0x00, 0xCA, 0x04, 0x0A, 0x00, 0xFF, 0x5F, 0x57, 0x03,
    0x01, 0x01, 0x40, 0x00, 0xCA, 0x05, 0x0A, 0x00, 0xFF, 0x5F, 0x57, 0x03, 0x01, 0x01, 0x40, 0x00, 0x8C, 0x55, 0x1F, 0x80, 0x90, 0x55, 0x1F, 0x80, 0xA4, 0x55, 0x1F, 0x80, 0xB0, 0x55, 0x1F, 0x80,
    0xBC, 0x55, 0x1F, 0x80, 0xC8, 0x55, 0x1F, 0x80, 0x32, 0x01, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x0D, 0x00, 0x00, 0x00, 0x00, 0x18, 0x82, 0x0D, 0x1E, 0x00, 0x37, 0x80, 0x83, 0xA2, 0x1C, 0xA2,
    0x1C, 0x1F, 0x0E, 0x15, 0x00, 0x00, 0xE3, 0x01, 0xC8, 0x05, 0x82, 0x5F, 0xE3, 0x02, 0xA2, 0xA1, 0x04, 0xA0, 0x00, 0xD8, 0x0D, 0x00, 0x00, 0x00, 0x00, 0x18, 0x82, 0xA1, 0x02, 0x0D, 0x1E, 0x00,
    0x37, 0x80, 0x83, 0x1D, 0xA1, 0x03, 0x93, 0x00, 0x1E, 0x9F, 0xA2, 0xEF, 0xEC, 0x55, 0x1F, 0x80, 0xF4, 0x55, 0x1F, 0x80, 0x18, 0x56, 0x1F, 0x80, 0x0D, 0x1E, 0x00, 0x37, 0x80, 0xA1, 0x01, 0xF2,
    0x01, 0x0F, 0xEF, 0x00, 0x3C, 0x56, 0x1F, 0x80, 0xF1, 0x02, 0x00, 0xD0, 0x00, 0x00, 0x03, 0xD0, 0x08, 0x80, 0x00, 0xFD, 0xD0, 0x00, 0x00, 0x04, 0xFE, 0xFF, 0x00, 0x00, 0x4C, 0x56, 0x1F, 0x80,
    0xBC, 0x3D, 0x1F, 0x80, 0x80, 0x3E, 0x1F, 0x80, 0xB8, 0x3E, 0x1F, 0x80, 0x6C, 0x3F, 0x1F, 0x80, 0x20, 0x40, 0x1F, 0x80, 0xD4, 0x40, 0x1F, 0x80, 0x90, 0x3D, 0x1F, 0x80, 0x18, 0x54, 0x1F, 0x80,
    0x60, 0x56, 0x1F, 0x80, 0x64, 0x56, 0x1F, 0x80, 0x00, 0x00, 0x00, 0x00, 0xD4, 0x55, 0x1F, 0x80, 0x30, 0x56, 0x1F, 0x80, 0x34, 0x56, 0x1F, 0x80, 0x48, 0x56, 0x1F, 0x80, 0x60, 0x53, 0x1F, 0x80,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x54, 0x1F, 0x80, 0x0D, 0x01, 0x00, 0x00, 0x7C, 0x56, 0x1F, 0x80, 0x00, 0x00, 0x00, 0x00, 0x64, 0x56, 0x1F, 0x80, 0x88, 0x50, 0x1F, 0x80,
    0x0B, 0x00, 0x0C, 0x00, 0x0D, 0x00, 0x0E, 0x00, 0x0F, 0x00, 0x10, 0x00, 0x90, 0x00, 0x4B, 0x00, 0x01, 0x15, 0x00, 0x19, 0x5C, 0x05, 0x00, 0x00, 0x00, 0x90, 0x00, 0x4B, 0x00, 0x01, 0x15, 0x00,
    0x19, 0x5D, 0x08, 0x00, 0x00, 0x00, 0x90, 0x00, 0x4B, 0x00, 0x01, 0x15, 0x00, 0x19, 0x5E, 0x0A, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
