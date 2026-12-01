/* area112: one source file; the bytes show no boundary inside this image. */
#include "area112_13.h"

static void func_801F2EA8(void);
static void Area_DrawLightPillar(s32* pos);

/* func_801F2C18 */
MATCH static void Area_RunStep(void) {
    SYS_DISPATCH_BYTE(g_AreaStepHandlers, SELF(Actor)->header.step);
}

/* func_801F2C5C */
MATCH void func_801F2C5C(void) {
    u8 flag_id;

    flag_id                        = D_801F420C[COORD_INT(SELF(Actor)->pos.x)];
    COORD_FRAC(SELF(Actor)->pos.x) = flag_id;
    if (SYS_TestFlag(g_SceneEventFlags, flag_id) != 0) {
        Actor* task = SELF(Actor);

        COORD_INT(task->pos.z) = D_801F4210[COORD_INT(task->pos.x)] - 0x80;
        task->header.step      = 2;
    } else {
        Actor* task = SELF(Actor);

        COORD_INT(task->pos.z) = D_801F4210[COORD_INT(task->pos.x)];
        task->header.step      = 4;
    }
    func_801F2EA8();
    func_801F3274();
}

MATCH void func_801F2D18(void) {
    if (SYS_TestFlag(g_SceneEventFlags, COORD_FRAC(SELF(Actor)->pos.x))) {
        SELF(Actor)->timer            = 0;
        SELF(Actor)->header.step      = 1;
        COORD_INT(SELF(Actor)->pos.y) = -8;
        func_801F2EA8();
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x02));
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x01));
    }
    func_801F3274();
}

MATCH void func_801F2DA0(void) {
    Actor* work  = SELF(Actor);
    u8     timer = work->timer + 1;
    u16    y     = COORD_INT(work->pos.y);

    work->timer = timer;
    COORD_INT(work->pos.z) += y;
    if (SELF(Actor)->timer >= 16) {
        SELF(Actor)->header.step++;
        func_801F2EA8();
    }
    func_801F3274();
}

MATCH void func_801F2E14(void) {
    if (!SYS_TestFlag(g_SceneEventFlags, COORD_FRAC(SELF(Actor)->pos.x))) {
        SELF(Actor)->timer = 0;
        SELF(Actor)->header.step++;
        COORD_INT(SELF(Actor)->pos.y) = 8;
        func_801F2EA8();
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x02));
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x01));
    }
    func_801F3274();
}

/* Marks the gate span's cells with byte code 0x11 (0 while the task step is 2), writes the
 * span's cell words from the gate's shade row when the cell column is not zero, then rewrites
 * each cell's height byte from the ground height and the gate's z. */
MATCH static void func_801F2EA8(void) {
    s32 n;
    s32 flag;
    s32 x;
    s32 y;
    s32 value;
    s32 shade;
    s16 height;

    n    = 0;
    flag = SYS_TestFlag(g_SceneEventFlags, COORD_FRAC(SELF(Actor)->pos.x));
    if (COORD_INT(SELF(Actor)->pos.x) == 0) {
        for (x = D_801F4218[COORD_INT(SELF(Actor)->pos.x)].x0; x < D_801F4218[COORD_INT(SELF(Actor)->pos.x)].x_end; x++) {
            for (y = D_801F4218[COORD_INT(SELF(Actor)->pos.x)].y0; y < D_801F4218[COORD_INT(SELF(Actor)->pos.x)].y_end; y++) {
                *(g_AreaCellCodes + y * AREA_MAP_BUNDLE->width + x) = SELF(Actor)->header.step != 2 ? 0x11 : 0;
            }
        }
    } else {
        for (x = D_801F4218[COORD_INT(SELF(Actor)->pos.x)].x0; x < D_801F4218[COORD_INT(SELF(Actor)->pos.x)].x_end; x++) {
            for (y = D_801F4218[COORD_INT(SELF(Actor)->pos.x)].y0; y < D_801F4218[COORD_INT(SELF(Actor)->pos.x)].y_end; y++) {
                shade                                                                                                               = D_801F4228[flag][n++];
                value                                                                                                               = (shade << 24) | (shade << 16) | (shade << 8) | shade;
                /* FAKE: integer cell address; cells[y * width + x] folds both terms into one shift. */
                ((AreaCellCorners*)((MAP_BUNDLE_BASE + AREA_MAP_BUNDLE_SIZE) + (y * AREA_MAP_BUNDLE->width << 2) + (x << 2)))->word = value;
            }
        }
    }
    for (x = D_801F4218[COORD_INT(SELF(Actor)->pos.x)].x0; x < D_801F4218[COORD_INT(SELF(Actor)->pos.x)].x_end; x++) {
        for (y = D_801F4218[COORD_INT(SELF(Actor)->pos.x)].y0; y < D_801F4218[COORD_INT(SELF(Actor)->pos.x)].y_end; y++) {
            height                                                                                                    = Area_HeightSample(TO_COORD(x), TO_COORD(y));
            value                                                                                                     = (-(COORD_INT(SELF(Actor)->pos.z) * 2) - height) / 32;
            ((AreaMapBundleBytes*)MAP_BUNDLE_BASE)->bytes[g_AreaMapHeightOffset * 4 + x + y * AREA_MAP_BUNDLE->width] = value;
        }
    }
}

MATCH void func_801F3274(void) {
    POLY_FT4*     prim;
    Coord         x;
    Coord         y;
    long          depth;
    long          flag;
    s32           part;
    s32           corner;
    AreaQuadPart* quad;

    part = D_801F4250[SELF(Actor)->pos.x.part.integer][0];
    if (part < D_801F4250[SELF(Actor)->pos.x.part.integer][1]) {
        quad = &D_801F4294[part];
        do {
            prim = (POLY_FT4*)g_GfxPrimCursor;
            SetPolyFT4(prim);
            SetShadeTex(prim, 0);
            x.part.integer = (((quad->cell.packed >> 24) - 0x80) << 7) + 0x40;
            y.part.integer = ((((quad->cell.packed >> 16) & 0xFF) - 0x80) << 7) + 0x40;
            for (corner = 0; corner < 4; corner++) {
                g_ScratchPadVectors[corner].vx = x.part.integer - (D_801F4258[(&D_801F4294[part])->cell.bytes[1]][corner][0] * 128);
                g_ScratchPadVectors[corner].vy = y.part.integer - (D_801F4258[(&D_801F4294[part])->cell.bytes[1]][corner][1] * 128);
                g_ScratchPadVectors[corner].vz = SELF(Actor)->pos.z.part.integer + (D_801F4258[(&D_801F4294[part])->cell.bytes[1]][corner][2] * 128);
            }
            RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], &g_ScratchPadVectors[3], (long*)&prim->x0, (long*)&prim->x1, (long*)&prim->x2, (long*)&prim->x3,
                          &depth, &flag);
            Area_ApplyTileToQuad(D_801F4294[part].tile, prim, 1);
            x.fixed = (quad->cell.packed >> 8) & 0xFF0000;
            y.fixed = quad->cell.packed & 0xFF0000;
            if (D_801F4240[quad->cell.packed & 0xFF][SELF(Actor)->header.step == 2] < 0) {
                GFX_AddPrim(GFX_LAYER_EFFECT, sizeof(POLY_FT4));
            } else {
                Area_CellAddPrim(x.fixed, y.fixed, D_801F4240[quad->cell.packed & 0xFF][SELF(Actor)->header.step == 2], sizeof(POLY_FT4));
            }
            part++;
            quad = &D_801F4294[part];
        } while (part < D_801F4250[SELF(Actor)->pos.x.part.integer][1]);
    }
}

/* func_801F3558 */
MATCH static void Area_RelayChangeArea(void) {
    s32 base;
    u8  state;

    base  = (SYS_TestFlag(g_SceneEventFlags, 52) != 0) << 1;
    state = SYS_TestFlag(g_SceneEventFlags, 53) ? (base | 0x1) : base;
    switch (state) {
        case 0:
        default:
            func_8019FA28(AREA_ID_COLONY_OUTSIDE, 0xA8000, 0x630000, AREA_ENTRY_MAP_LOADING | FACING_DOWN_RIGHT);
            break;
        case 1:
            func_8019FA28(AREA_ID_DRAGNIER_SURFACE, 0x388000, 0x650000, AREA_ENTRY_MAP_LOADING | FACING_UP);
            break;
        case 2:
            func_8019FA28(AREA_ID_CONTAINER_YARD, 0x458000, 0x2B0000, AREA_ENTRY_MAP_LOADING | FACING_UP);
            break;
        case 3:
            func_8019FA28(AREA_ID_WYNDIA_BASEMENT_TELEPORTER, 0x468000, 0x340000, AREA_ENTRY_MAP_LOADING | FACING_UP);
            break;
    }
}

#include "overlays/area/shared/Actor_RunAreaStep.h"

/* func_801F366C */
MATCH static void UI_MessageShowParty(void) {
    u8 i;
    u8 j;

    WORLD_SHOW_PARTY_MESSAGE(0, i, j);
}

/* func_801F3730 */
MATCH static void Area_RelayChoiceDestination(void) {
    g_UIMessageRequest = g_UIMessageChoice + 3;
    SYS_SetFlag(g_SceneEventFlags, 0x33);
    switch (g_UIMessageChoice) {
        case 0:
        default:
            SYS_ClearFlag(g_SceneEventFlags, 0x34);
            SYS_ClearFlag(g_SceneEventFlags, 0x35);
            break;
        case 1:
            SYS_ClearFlag(g_SceneEventFlags, 0x34);
            SYS_SetFlag(g_SceneEventFlags, 0x35);
            break;
        case 2:
            SYS_SetFlag(g_SceneEventFlags, 0x34);
            SYS_ClearFlag(g_SceneEventFlags, 0x35);
            break;
        case 3:
            SYS_SetFlag(g_SceneEventFlags, 0x34);
            SYS_SetFlag(g_SceneEventFlags, 0x35);
            break;
        case 4:
            g_UIMessageRequest = MESSAGE_NONE;
            break;
    }
    if (SYS_TestFlag(D_80144EF0, 0x10) == 0) {
        g_UIMessageRequest = MSG_AREA112_WARP_LOCK_FAILED;
        /* FAKE: retail reaches g_SceneEventFlags as D_80144EF0 + 0x38, so the offset stays. */
        SYS_ClearFlag(D_80144EF0 + 0x38, 0x33);
    }
}

/* func_801F3870 */
MATCH static void UI_MessageAnswerSelect(void) {
    WORLD_SELECT_ANSWER_MESSAGE(0x14, 0x13);
}

/* func_801F3898 */
MATCH static void Area_RelayChoiceClearFlags(void) {
    MESSAGE_REQUEST_CLEAR();
    if (g_UIMessageChoice == 0) {
        SYS_ClearFlag(g_SceneEventFlags, 60U);
        SYS_ClearFlag(g_SceneEventFlags, 61U);
        SYS_ClearFlag(g_SceneEventFlags, 62U);
        SYS_ClearFlag(g_SceneEventFlags, 63U);
        SYS_ClearFlag(g_SceneEventFlags, 56U);
        SYS_ClearFlag(g_SceneEventFlags, 57U);
        SYS_ClearFlag(g_SceneEventFlags, 58U);
        SYS_ClearFlag(g_SceneEventFlags, 59U);
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x00));
    }
}

/* func_801F3944 */
MATCH s32 Area_RelayStepTrigger(s32 entry_x, s32 entry_y) {
    if ((g_GameCellType == 3) && (SYS_TestFlag(g_SceneEventFlags, 51) != 0) && (SYS_TestFlag(g_SceneEventFlags - 0x38, 16) != 0) && (((entry_x >> 0x10) - 11) < 3U)) {
        if ((((entry_y >> 0x10) - 87) < 3U) && ((g_Game.members[0].facing == FACING_UP_LEFT) || ((g_Game.members[0].facing - 6) < 2U))) {
            *g_ScriptVars = 0;
            Scene_SetupParty(0U);
            return 1;
        }
        return 0;
    }
    return 0;
}

/* Runs the answer cell the party stands on: the first cell whose leader is not
 * facing right sets its scene flag and the direction flags its mask names. */
/* func_801F3A14 */
MATCH u8 Area_RelayCellHook(u8 x, u8 y) {
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        if (x == D_801F4908[i].x && y == D_801F4908[i].y && g_Game.members[0].facing != FACING_RIGHT) {
            break;
        }
    }
    if (i == 4) {
        return 0;
    }
    if (SYS_TestFlag(g_SceneEventFlags, 0x1C) != 0) {
        return 0;
    }
    if (SYS_TestFlag(g_SceneEventFlags, D_801F4908[i].flag_id) != 0) {
        return 0;
    }
    if ((Area_IsMemberNearBoxes() & BYTE_MASK) != 0) {
        Scene_StartEvent(SCENE_EVENT_INN, 10);
        g_SceneEventState.selection = 0x15;
        return 0;
    }
    for (j = 0; j < 8; j++) {
        if ((D_801F4908[i].flag_mask >> j) & 1) {
            if (j < 4) {
                SYS_ClearFlag(g_SceneEventFlags, D_801F4928[j & 0x3]);
            } else {
                SYS_SetFlag(g_SceneEventFlags, D_801F4928[j & 0x3]);
            }
        }
    }
    SYS_SetFlag(g_SceneEventFlags, D_801F4908[i].flag_id);
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0));
    Scene_StartToggleLock(0xF);
    return 1;
}

#include "overlays/area/shared/Area_FindMemberAt.h"

/* Returns whether a party member's offset position lies inside one of the four zones. */
/* func_801F3CF0 */
MATCH bool Area_IsMemberNearBoxes(void) {
    s32 i;
    s32 j;
    s32 x;
    s32 y;
    s32 delta_x;
    s32 delta_y;

    for (i = 0; i < g_Game.party_size; i++) {
        x = FIX_INT(g_Game.members[i].pos.x.fixed + g_Game.members[i].work[0] * g_Game.members[i].arg.count);
        y = FIX_INT(g_Game.members[i].pos.y.fixed + g_Game.members[i].work[1] * g_Game.members[i].arg.count);
        for (j = 0; j < 4; j++) {
            delta_x = abs(x - D_801F492C[j].x);
            delta_y = abs(y - D_801F492C[j].y);
            if (delta_x < D_801F492C[j].reach_x && delta_y < D_801F492C[j].reach_y) {
                return true;
            }
        }
    }
    return false;
}

/* func_801F3E14 */
MATCH static void Area_RunMode(void) {
    SYS_DISPATCH_BYTE(g_AreaModeHandlers, SELF(Actor)->header.mode);
}

#include "overlays/area/shared/Actor_SnapToGround.h"

#include "overlays/area/shared/Area_DrawActorLightPillar.h"

#include "overlays/area/shared/Area_DrawLightPillar.h"
