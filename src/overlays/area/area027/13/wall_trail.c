#include "area027_13.h"
#include "area/map.h"

/* Alignment bytes between the two state tables; no reader. */
const u8 D_801F2C18[4] = {0, 0, 0, 0};

static void      Area_WallTrailOpen(void);
static void      Area_WallTrailSpin(void);
static void      Area_WallTrailStart(void);
static void      Area_WallTrailArm(void);
static void      Area_WallTrailShut(void);
static void      Area_WallTrailSwing(void);
static void      func_801F304C(AreaTrail* trail);
static void      Area_WallTrailPush(AreaTrail* trail);
static void      Area_WallTrailDraw(const void* trail);
static POLY_FT4* func_801F3480(const Vec3S16* point, s32 angle, u32 texture);

/* Dispatch handlers, indexed by work byte +0x01. */
static Callback s_WallTrailModeHandlers[6] = {
    Area_WallTrailStart, Area_WallTrailSpin, Area_WallTrailArm, Area_WallTrailShut, Area_WallTrailSwing, Area_WallTrailOpen,
};
/* Variable-length script records; no reader names a field, so the block stays a byte array. */

/* func_801F2C30 */
MATCH static void Area_RunMode(void) {
    SYS_DISPATCH_BYTE(s_WallTrailModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F2C74 */
MATCH static void Area_WallTrailStart(void) {
    s32  i;
    s32* dest;
    s16  angle;

    dest = MEM_PTR(s32, AREA_WORK);
    i    = 0;
    do {
        dest[0]          = TO_COORD(2);
        dest[1]          = TO_COORD(12);
        dest[2]          = TO_COORD(11);
        dest[4]          = TO_COORD(2);
        angle            = (((i & BYTE_MASK) << 12) / 3);
        ((s16*)dest)[10] = angle;
        func_801F304C((AreaTrail*)dest);
        dest += 0x26;
        i++;
    } while ((i & BYTE_MASK) < 3u);
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 6));
    SELF(Actor)->timer = 64;
    SELF(Actor)->header.mode++;
}

/* func_801F2D5C */
MATCH static void Area_WallTrailSpin(void) {
    s32  inner;
    s32* arg;
    s32  outer;
    /* FAKE: s0 base pin plus non-volatile radius store fill delay slot.
     */
    FAKE_REG(volatile s32*, fld, "s0");
    s32 x;
    s32 z;
    u16 y;
    u8  v;

    arg   = MEM_PTR(s32, AREA_WORK);
    outer = 0;
    fld   = MEM_PTR(volatile s32, 0x800E4814u);
    do {
        inner = 0;
        do {
            x                       = fld[-3];
            /* FAKE: volatile halfword load keeps the original load and store order. */
            y                       = *(volatile u16*)fld;
            fld[-3]                 = x - 0x400;
            z                       = fld[-1];
            *(u16*)(fld)            = (y + 0x40);
            *(s32*)(void*)(fld - 1) = z - 0x200;
            Area_WallTrailPush((AreaTrail*)arg);
            inner++;
        } while ((inner & BYTE_MASK) < 4u);
        Area_WallTrailDraw(arg);
        fld += 0x26;
        outer++;
        arg += 0x26;
    } while ((outer & BYTE_MASK) < 3u);
    v                  = (SELF(Actor)->timer - 1);
    SELF(Actor)->timer = v;
    if ((v & BYTE_MASK) == 0) {
        Actor_Clear();
    }
}

/* func_801F2E3C */
MATCH static void Area_WallTrailPush(AreaTrail* trail) {
    s32 out[4];
    s32 scratch[8];
    s32 i;

    i = WORLD_TRAIL_MAX - 1;
    do {
        trail->points[i & BYTE_MASK] = trail->points[(i & BYTE_MASK) - 1];
        i--;
    } while ((i & BYTE_MASK) != 0);
    out[0] = trail->pos.x + FIXED_MUL(trail->radius, rcos(trail->angle));
    out[1] = trail->pos.y + FIXED_MUL(trail->radius, rsin(trail->angle));
    out[2] = trail->pos.z << 8;
    Camera_SetMatrix(scratch);
    Camera_ProjectPoint(out, trail->points);
}

/* func_801F2F0C */
MATCH static void Area_WallTrailDraw(const void* trail) {
    const u8* work;
    u8        i;
    LINE_G2*  prim;
    u16       red;
    u32       index;

    work = (const u8*)trail;
    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 896, 256));
    i = 0u;
    do {
        prim = GFX_CURSOR(LINE_G2);
        SetLineG2(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        index = i & BYTE_MASK;

        setXY2(prim, *(s16*)(((const u8*)work + (index << 2) + 24)), *(s16*)(((const u8*)work + (index << 2) + 26)), *(s16*)(((const u8*)work + ((index + 1) << 2) + 24)),
               *(s16*)(((const u8*)work + ((index + 1) << 2) + 26)));

        red = ((32u - index) * 8u);
        red = MIN(red, 0xFFu);
        setRGB0(prim, red, 0u, 0u);

        red = ((31u - index) * 8u);
        red = MIN(red, 0xFFu);
        setRGB1(prim, red, 0u, 0u);

        GFX_AddPrim(GFX_LAYER_UI, sizeof(LINE_G2));
        i += 1u;
    } while (i < 31u);
}

MATCH static void func_801F304C(AreaTrail* trail) {
    s32 out[4];
    s32 scratch[8];
    s32 i;

    out[0] = trail->pos.x + FIXED_MUL(trail->radius, rcos(trail->angle));
    out[1] = trail->pos.y + FIXED_MUL(trail->radius, rsin(trail->angle));
    out[2] = trail->pos.z << 8;
    Camera_SetMatrix(scratch);
    Camera_ProjectPoint(out, trail->points);
    i = 1;
    do {
        trail->points[i & BYTE_MASK] = trail->points[0];
        i++;
    } while ((i & BYTE_MASK) < 32u);
}

/* func_801F3120 */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RunStep.inc.c"

/* func_801F3164 */
MATCH static void Area_WallTrailArm(void) {
    if (SYS_TestFlag(g_Scenario2Flags, 23) != 0) {
        SELF(Actor)->header.step = 3u;
        Area_WallTrailOpen();
    } else {
        SELF(Actor)->header.step += 1u;
        Area_WallTrailShut();
    }
}

/* func_801F31CC */
MATCH static void Area_WallTrailShut(void) {
    s16 point[3];

    if (SYS_TestFlag(g_Scenario2Flags, 23) != 0) {
        SELF(Actor)->header.step += 1u;
        SELF(Actor)->vel.x = 0u;
    }

    point[0] = 0xE340u;
    point[1] = 0xE3C0u;
    point[2] = 0;
    func_801F3480((const Vec3S16*)point, 0, 0x13500126u);
    Area_CellAddPrim(TO_COORD(70) + COORD_HALF, TO_COORD(71) + COORD_HALF, 0, 0x28);

    point[0] = 0xE340u;
    point[1] = 0xE4C0u;
    point[2] = 0;
    func_801F3480((const Vec3S16*)point, ONE / 2, 0x13510125u);
    Area_CellAddPrim(TO_COORD(70) + COORD_HALF, TO_COORD(73) + COORD_HALF, -1, 0x28);
}

/* FAKE: retail passes the low halfword of the angle word (lh). */
/* func_801F32B0 */
MATCH static void Area_WallTrailSwing(void) {
    s16 point[3];

    if (SELF(Actor)->vel.x >= ONE / 4) {
        SELF(Actor)->header.step += 1u;
    }
    SELF(Actor)->vel.x += 32;

    point[0] = 0xE340u;
    point[1] = 0xE3C0u;
    point[2] = 0;
    func_801F3480((const Vec3S16*)point, *(s16*)&SELF(Actor)->vel.x, 0x13500126u);
    Area_CellAddPrim(TO_COORD(70) + COORD_HALF, TO_COORD(71) + COORD_HALF, -1, 0x28);

    point[0] = 0xE340u;
    point[1] = 0xE4C0u;
    point[2] = 0;
    func_801F3480((const Vec3S16*)point, (s16)(ONE / 2 - SELF(Actor)->vel.x), 0x13510125u);
    Area_CellAddPrim(TO_COORD(70) + COORD_HALF, TO_COORD(73) + COORD_HALF, -1, 0x28);
}

/* func_801F33A8 */
MATCH static void Area_WallTrailOpen(void) {
    s16 point[3];
    s32 u;
    s32 v;

    u = TO_COORD(70) + COORD_HALF;
    v = TO_COORD(71) + COORD_HALF;
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256), NULL);
    Area_CellAddPrim(u, v, -1, sizeof(DR_MODE));
    point[0] = ((u >> 9) - AREA_CELL_ORIGIN);
    point[1] = ((v >> 9) - AREA_CELL_ORIGIN);
    point[2] = 0;
    func_801F3480((const Vec3S16*)point, ONE / 4, 0x13500126u);
    Area_CellAddPrim(u, v, -1, 0x28);
}

MATCH static POLY_FT4* func_801F3480(const Vec3S16* point, s32 angle, u32 texture) {
    SVECTOR   rotation;
    MATRIX    matrix;
    long      depth;
    long      flag;
    POLY_FT4* prim;
    SVECTOR*  quad;
    SVECTOR*  q1;
    SVECTOR*  q2;
    SVECTOR*  q3;
    rotation.vy = 0;
    rotation.vx = 0;
    rotation.vz = angle;

    PushMatrix();
    RotTransMatrix((SVECTOR*)point, matrix, &flag);
    Camera_SetModelMatrix(&rotation, &matrix);

    prim = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    SetShadeTex(prim, 0);

    quad       = g_ScratchPadVectors;
    q1         = quad + 1;
    q2         = quad + 2;
    q3         = quad + 3;
    q3->vx     = 0;
    q2->vx     = 0;
    q1->vx     = 0;
    quad[0].vx = 0;
    quad[2].vy = 128;
    quad[0].vy = 128;
    quad[1].vz = -382;
    quad[0].vz = -382;

    quad[3].vy = 0;
    quad[1].vy = 0;
    quad[3].vz = 0;
    quad[2].vz = 0;
    RotTransPers4(quad, quad + 1, quad + 2, quad + 3, (long*)&prim->x0, (long*)&prim->x1, (long*)&prim->x2, (long*)&prim->x3, &depth, &flag);

    PopMatrix();

    Area_ApplyTileToQuad(texture, prim, 1);
    return prim;
}

/* func_801F35E0 */
MATCH static void Area_AnswerSetMode1(void) {
    g_UIMessageRequest = RESET_SENTINEL;
    if ((g_UIMessageChoice & 0x1) == 0) {
        g_SceneEventState.mode = 1;
        g_SceneEventState.step = 0;
    }
}

/* func_801F3618 */
MATCH static void Area_AnswerSetMode2(void) {
    g_UIMessageRequest = RESET_SENTINEL;
    if ((g_UIMessageChoice & 0x1) == 0) {
        g_SceneEventState.mode = 2;
        g_SceneEventState.step = 0;
    }
}

/* func_801F3650 */
MATCH static void Area_AnswerPickScript(void) {
    u8 script_id;

    g_UIMessageRequest = RESET_SENTINEL;
    switch (g_UIMessageChoice) {
        case 0:
            script_id = 5;
            break;
        case 1:
            script_id = 6;
            break;
        default:
            return;
    }
    g_ScriptVars[0] = script_id;
}

/* func_801F3690 */
MATCH static void Area_AnswerPickScript_801F3690(void) {
    u8 script_id;

    g_UIMessageRequest = RESET_SENTINEL;
    switch (g_UIMessageChoice) {
        case 0:
            script_id = 0x5B;
            break;
        case 1:
            script_id = 0x5A;
            break;
        default:
            return;
    }
    g_ScriptVars[0] = script_id;
}

/* func_801F36D0 */
MATCH static void Area_AnswerPickScript_801F36D0(void) {
    u8 script_id;

    g_UIMessageRequest = RESET_SENTINEL;
    switch (g_UIMessageChoice) {
        case 0:
            script_id = 92;
            break;
        case 1:
            script_id = 93;
            break;
        default:
            return;
    }
    g_ScriptVars[0] = script_id;
}

/* Original sets no mode argument (etc/game/00 revision ignores it); declared
 * arg-less to match. Table is the etc/game/00 SpawnedActor table. */

MATCH static void func_801F3710(void) {
    s32           actor_slot;
    SpawnedActor* slot;

    actor_slot = Actor_FindFreeSpawned() & BYTE_MASK;
    if (actor_slot == GAME_NONE) {
        return;
    }
    slot               = &g_SpawnedActors[actor_slot];
    slot->header.flags = ACTOR_FLAG_IN_USE;
    slot->type         = 0x2F;
}

/* func_801F376C */
MATCH static void Area_ClearCellCodes(void) {
    Area_CellSetCode(39, 37, 0);
    Area_CellSetCode(39, 38, 0);
    Area_CellSetCode(39, 39, 0);
    Area_CellSetCode(40, 37, 0);
    Area_CellSetCode(40, 38, 0);
    Area_CellSetCode(40, 39, 0);
}

/* func_801F37E4 */
MATCH void Area_DropInEvent1(void) {
    switch (g_SceneEventState.step) {
        case 0:
            if (g_GameStateIndex != GAME_REQUEST_MESSAGE) {
                Game_SetScriptActive();
                SYS_SetFlag(g_SceneEventFlags, 1);
                g_SceneEventState.step = 1;
            }
            break;
        case 1:
            Scene_SetupParty(1);
            g_SceneEventState.step = 2;
            break;
        case 2:
            if (g_ScriptVars[3] == 0x20) {
                D_801448EE             = 16;
                g_SceneEventState.step = 3;
            }
            break;
        case 3: {
            u16* timer = &D_801448EE;
            u8*  flag;

            if (TIMER_EXPIRED(*timer)) {
                Game_RequestAreaChange(AREA_ID_MCNEIL_MANOR, TO_COORD(75), TO_COORD(56), 143);
                g_SceneEventState.step = 4;
                flag                   = &g_ScriptVars[3];
                (*flag)++;
            }
        } break;
        case 4: {
            u8* flag = &g_ScriptVars[3];

            if (*flag == 0x31) {
                *flag = 0;
                Game_ClearScriptActive();
                SYS_ClearFlag(g_SceneEventFlags, 1);
                g_SceneEventState.mode = SCENE_EVENT_NONE;
                g_SceneEventState.step = 0;
            }
        } break;
    }
}
