/* area037: one source file; the bytes show no boundary inside this image. */
#include "area037_13.h"

static void func_801F2D44(void);

MATCH void func_801F2C04(void) {
    Actor* work;
    s32    dx;
    s32    dy;
    u8     cell_index;

    if (SELF(Actor)->header.step == 0) {
        SELF(Actor)->param.value = COORD_INT(SELF(Actor)->pos.x);
        work                     = SELF(Actor);
        work->pos.x.fixed        = ((D_801F3B34[work->param.value] - 0x80) << 7) + 0x38;
        work->pos.y.fixed        = (D_801F3B38[work->param.value] - 0x80) << 7;
        work->pos.z.fixed        = D_801F3B3C[work->param.value];
        work->header.step += 1;
    }
    if (g_AreaDrawFlags & 0x4) {
        cell_index = SELF(Actor)->param.value;
        dx         = COORD_INT(g_AreaCamera.scroll_x) + 6;
        dx -= D_801F3B34[cell_index];
        if (ABS(dx) < 0xB) {
            dy = COORD_INT(g_AreaCamera.scroll_y) + 6;
            dy -= D_801F3B38[cell_index];
            if (ABS(dy) < 0xB) {
                func_801F2D44();
            }
        }
    }
}

/* Draws the rotating petal fan around the actor: sixteen Gouraud quads whose radius and shade
 * follow the frame count. */
MATCH static void func_801F2D44(void) {
    SVECTOR   position;
    SVECTOR   rotation;
    MATRIX    matrix;
    POLY_GT4* quad;
    long      depth;
    long      flag;
    s32       i;
    s32       angle;
    s32       shade;
    s32       j;
    s32       k;

    PushMatrix();
    GFX_ADD_DITHERED_DRAW_MODE(GFX_LAYER_BATTLE_SCENE, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256));
    rotation.vx = rotation.vy = 0;
    rotation.vz               = 0x40 - abs(0x80 - (s32)((g_FrameCount * 2) & BYTE_MASK));
    position.vx               = SELF(Actor)->pos.x.fixed;
    position.vy               = SELF(Actor)->pos.y.fixed;
    position.vz               = SELF(Actor)->pos.z.fixed;
    RotTrans(&position, (VECTOR*)matrix.t, &flag);
    RotMatrix(&rotation, &matrix);
    MulMatrix2(&g_CameraMatrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);

    for (i = 0; i < 16; i++) {
        quad = GFX_CURSOR(POLY_GT4);
        SetPolyGT4(quad);
        SetShadeTex(quad, 0);
        quad->tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 704, 256);
        setUV4(quad, 0x20 - i * 2, 0xC0, 0x1E - i * 2, 0xC0, 0x20 - i * 2, 0xD8, 0x1E - i * 2, 0xD8);
        quad->clut = getClut(240, 483);
        shade      = g_FrameCount * 512;
        shade      = rcos(i == 0 ? shade & ANGLE_MASK : (shade + (i - 1) * 512) & ANGLE_MASK);
        if (i == 0) {
            quad->b0 = GFX_COLOR_NEUTRAL;
        } else {
            s32 tint = (shade * (i - 1) >> 11) + 128;
            quad->b0 = tint;
        }
        quad->r0 = quad->g0 = quad->b0 = quad->b0;
        quad->r1 = quad->g1 = quad->b1 = quad->r2 = quad->g2 = quad->b2 = (rcos(((i + g_FrameCount) * 512) & 0xE00) * i >> 11) - 128;
        j                                                               = i + 1;
        quad->r3 = quad->g3 = quad->b3 = (rcos(((j + g_FrameCount) * 512) & 0xE00) * j >> 11) - 128;

        g_ScratchPadVectors[0].vx = g_ScratchPadVectors[2].vx = -i * 12;
        g_ScratchPadVectors[1].vx = g_ScratchPadVectors[3].vx = -j * 12;
        angle                                                 = g_FrameCount * 512;
        if (i == 0) {
            angle &= ANGLE_MASK;
        } else {
            angle = (angle - (i - 1) * 512) & ANGLE_MASK;
        }
        shade                     = rsin(angle);
        g_ScratchPadVectors[0].vy = i == 0 ? (s16)i : shade * (i - 1) >> 13;
        g_ScratchPadVectors[1].vy = g_ScratchPadVectors[2].vy = (u32)(rsin(((g_FrameCount - i) * 512) & 0xE00) * i) >> 13;
        k                                                     = i + 1;
        g_ScratchPadVectors[3].vy                             = rsin(((g_FrameCount - k) * 512) & 0xE00) * k >> 13;
        g_ScratchPadVectors[0].vz = g_ScratchPadVectors[1].vz = -144;
        g_ScratchPadVectors[2].vz = g_ScratchPadVectors[3].vz = 0;
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], &g_ScratchPadVectors[3], (long*)&quad->x0, (long*)&quad->x1, (long*)&quad->x2, (long*)&quad->x3,
                      &depth, &flag);
        GFX_AddPrim(GFX_LAYER_BATTLE_SCENE, sizeof(POLY_GT4));
    }
    GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_BATTLE_SCENE, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256));
    PopMatrix();
}

#include <inline_c.h>

/* Draws the eight glowing spokes of the ring at its fixed cell, 32 dots each, while the camera is within ten cells of it. */
MATCH void func_801F31B0(void) {
    TILE_1* tile;
    s32     i;
    s32     j;
    s32     value;

    if ((g_AreaDrawFlags & AREA_DRAW_CELL_LAYERS) && abs(COORD_INT(g_AreaCamera.scroll_x) - 0x2D) < 0xB && abs(COORD_INT(g_AreaCamera.scroll_y) - 0x23) < 0xB) {
        g_ScratchPad.unk_34[0] = -0x2980;
        g_ScratchPad.unk_34[1] = -0x2E80;
        for (j = 0; j < 8; j++) {
            if ((j & 3) == 0) {
                SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 320, 256), NULL);
                Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, (j >> 3) == 0, sizeof(DR_MODE));
            }
            for (i = 0; i < 32; i++) {
                tile = GFX_CURSOR(TILE_1);
                SetTile1(tile);
                PSX_SET_SEMI_TRANSPARENT(tile);
                value = (0x17F - ((i << 3) + (g_FrameCount & 0x7))) >> 1;
                setRGB0(tile, value / 4, value / 4, value);
                g_ScratchPadVectors[0].vx = g_ScratchPad.unk_34[0] + ((u32)(rsin(j * 0x200 - 0x100) * ((i << 4) + (g_FrameCount & 0xF)) * 5) >> 16);
                g_ScratchPadVectors[0].vy = g_ScratchPad.unk_34[1] + ((u32)(rcos(j * 0x200 - 0x100) * ((i << 4) + (g_FrameCount & 0xF)) * 5) >> 16);
                g_ScratchPadVectors[0].vz = -0x140 - (rsin(((i << 4) + (g_FrameCount & 0xF)) * 5) >> 5);
                gte_ldv0(g_ScratchPadVectors);
                gte_rtps();
                gte_stsxy2(&tile->x0);
                Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, (j >> 3) == 0, sizeof(TILE_1));
            }
        }
    }
}

/* func_801F3464 */
MATCH static void Area_AnswerFollowMe(void) {
    WORLD_ARM_ANSWER_MESSAGE_IDLE(MSG_AREA037_FOLLOW_ME, MSG_AREA037_DECLINED_COME_BACK);
}

/* Area_RingSlotsStart */
MATCH static void Area_AnswerMasterSubStep3(void) {
    WORLD_END_ANSWER_MESSAGE(3);
}

/* Area_StepSceneModes */
MATCH static void Area_AnswerMasterSubStep5(void) {
    WORLD_END_ANSWER_MESSAGE(5);
}

/* func_801F3508 */
MATCH static void Area_AnswerDeclinedComeBack(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA037_DECLINED_COME_BACK);
}

/* func_801F354C */
MATCH static void Area_AnswerDeclinedComeBack_801F354C(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA037_DECLINED_COME_BACK);
}

/* func_801F3590 */
MATCH static void Area_AnswerAskSure(void) {
    WORLD_ARM_ANSWER_MESSAGE_IDLE(MSG_AREA037_ASK_SURE, MSG_AREA037_DECLINED_LET_ME_KNOW);
}

/* func_801F35D4 */
MATCH static void Area_AnswerDeclinedLetMeKnow(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA037_DECLINED_LET_ME_KNOW);
}

/* func_801F3618 */
MATCH static void Area_AnswerDeclinedLetMeKnow_801F3618(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA037_DECLINED_LET_ME_KNOW);
}

/* func_801F365C */
MATCH static void Area_AnswerThanksGoodLuck(void) {
    WORLD_ARM_ANSWER_MESSAGE_IDLE(MSG_AREA037_THANKS_GOOD_LUCK, MSG_AREA037_DECLINED_SEE_YOU);
}

/* func_801F36A0 */
MATCH static void Area_AnswerDeclinedSeeYou(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA037_DECLINED_SEE_YOU);
}

/* func_801F36E4 */
MATCH static void Area_AnswerDeclinedSeeYou_801F36E4(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA037_DECLINED_SEE_YOU);
}

/* func_801F3728 */
MATCH static void Area_AnswerAcceptedGoodLuck(void) {
    WORLD_ARM_ANSWER_MESSAGE_IDLE(MSG_AREA037_ACCEPTED_GOOD_LUCK, MSG_AREA037_DECLINED_SEE_AROUND);
}

/* func_801F376C */
MATCH static void Area_AnswerDeclinedSeeAround(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA037_DECLINED_SEE_AROUND);
}

/* func_801F37B0 */
MATCH static void Area_AnswerDeclinedSeeAround_801F37B0(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA037_DECLINED_SEE_AROUND);
}

/* func_801F37F4 */
MATCH static void Area_AnswerGameInvitation(void) {
    s8 sel;

    sel = g_UIMessageChoice;
    if (sel == 0) {
        MESSAGE_REQUEST_CLEAR();
        g_ScriptVars[3] = 0x64;
        Scene_SetupParty(3);
    } else {
        g_UIMessageRequest = MSG_AREA037_GAME_DECLINED_COME_BACK;
        g_ScriptVars[3]    = 0;
    }
}

MATCH static void func_801F3854(void) {
    s8 choice = g_UIMessageChoice;

    if (choice == 0) {
        Game_SetScriptActive();
        g_SceneEventState.mode = AREA_ORIGIN_OFFSET;
        MESSAGE_REQUEST_CLEAR();
    } else if (choice == 1) {
        MESSAGE_REQUEST_CLEAR();
        g_ScriptVars[3] = 0x64;
    } else if (choice == 2) {
        MESSAGE_REQUEST_CLEAR();
        g_ScriptVars[3] = 0x5F;
    }
}

MATCH void func_801F38DC(void) {
    s8* state;
    u8* request;

    state = &g_SceneEventState.step;
    switch (*state) {
        case 0:
            if (g_GameStateIndex != GAME_REQUEST_MESSAGE) {
                SYS_SetFlag(state + 0x63C, 114);
                Game_RequestAreaChange(AREA_ID_WYNDIA_LOWER, TO_COORD_HALF(44), TO_COORD(39), FACING_UP);
                g_GameRequestType = 0xFE;
                *state            = *state + 1;
            }
            break;
        case 1:
            request = &g_GameStateIndex;
            if (*request == GAME_REQUEST_IDLE) {
                UI_MessageStartArea(MSG_AREA037_GAME_READY);
                *request = GAME_REQUEST_MESSAGE;
                *state   = *state + 1;
            }
            break;
        case 2:
            if (g_GameStateIndex != GAME_REQUEST_MESSAGE) {
                UI_ModeSet(UI_MODE_FADE_IN);
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                *state          = *state + 1;
            }
            break;
        case 3:
            if (WINDOW_EFFECT_IDLE()) {
                Game_ClearScriptActive();
                g_SceneEventState.mode = SCENE_EVENT_NONE;
                *state                 = 0;
                g_ScriptVars[3]        = 0;
            }
            break;
    }
}

/* func_801F3A34 */
MATCH static s32 Area_StartMasterEvent(void) {
    Game_SetScriptActive();
    g_SceneEventState.mode      = 4;
    g_SceneEventState.selection = 11;
    return 0;
}

/* func_801F3A6C */
MATCH static s32 Area_StartMasterEvent_801F3A6C(void) {
    Game_SetScriptActive();
    g_SceneEventState.mode      = 4;
    g_SceneEventState.selection = 12;
    return 0;
}

/* func_801F3AA4 */
MATCH static s32 Area_StartMasterEvent_801F3AA4(void) {
    Game_SetScriptActive();
    g_SceneEventState.mode      = 4;
    g_SceneEventState.selection = 14;
    return 0;
}

/* func_801F3ADC */
MATCH static s32 Area_StartMasterEvent_801F3ADC(void) {
    Game_SetScriptActive();
    g_SceneEventState.mode      = 4;
    g_SceneEventState.selection = 13;
    return 0;
}

/* func_801F3B14 */
MATCH static void Area_ToggleScrollLock(void) {
    g_GameFlags ^= GAME_FLAG_SCROLL_LOCK;
}
