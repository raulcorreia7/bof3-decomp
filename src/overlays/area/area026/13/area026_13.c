/* area026: one source file; the bytes show no boundary inside this image. */
#include "area026_13.h"

static void func_801F2D5C(s32* center, s32 radius);
static void func_801F2E04(s32* center, s32 radius, u16 angle, s32 offset_x, s32 offset_y);

/* Defined at their addresses after the functions. */
static const Callback s_SpinEffectModeHandlers[4];
static const s32      D_801F33FC[4];
static const s32      D_801F340C[4];
static u16            g_AreaAnswerScriptMessages[2];
static u8             D_801F4CE0[4];

/* func_801F2C04 */
MATCH static s32 Area_RunSpinEffect(void) {
    SYS_DISPATCH_BYTE(s_SpinEffectModeHandlers, SELF(Actor)->header.mode);
}

/* `work2` re-reads the slot so each site emits its own address load;
 * both pointers denote the same object. */
/* func_801F2C48 */
MATCH static void Area_StartSpinEffect(void) {
    Actor* work;
    Actor* work2;
    s32    v0;
    s32    v1;
    s32    v2;

    work         = SELF(Actor);
    v0           = work->pos.x.fixed;
    v1           = work->pos.y.fixed;
    v2           = work->pos.z.fixed;
    work->timer  = 10;
    work2        = SELF(Actor);
    work->unk_1C = 0;
    work->vel.x  = v0;
    work->vel.y  = v1;
    work->vel.z  = v2;
    work2->header.mode++;
}

/* `work2`/`work3` re-read the slot so each site emits its own address
 * load; all pointers denote the same object. */
/* func_801F2C94 */
MATCH static void Area_TurnSpinEffect(void) {
    Actor* work;
    Actor* work2;
    Actor* work3;
    u8     count;

    work = SELF(Actor);
    func_801F2D5C(&work->vel.x, work->unk_1C);
    work2 = SELF(Actor);
    work->unk_1C += 0x1199;
    count        = (work2->timer - 1);
    work2->timer = count;
    if (count == 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 13));
        work3 = SELF(Actor);
        work3->header.mode++;
    }
}

/* func_801F2D1C */
MATCH static void Area_ClearActor(void) {
    Actor_Clear();
}

/* func_801F2D3C */
MATCH static void Area_ClearActor_801F2D3C(void) {
    Actor_Clear();
}

/* The table pointers must stay non-const: the original build reads them
 * through writable pointers, which keeps the outgoing 5th argument store
 * ordered before the table loads. */
MATCH static void func_801F2D5C(s32* center, s32 radius) {
    u8   scratch[0x20];
    s32* tbl33fc;
    s32* tbl340c;
    s32  i;
    s32  table_index;

    Camera_SetMatrix(scratch);
    i       = 0;
    tbl33fc = (s32*)D_801F33FC;
    tbl340c = (s32*)D_801F340C;
    do {
        table_index = i & BYTE_MASK;
        func_801F2E04(center, radius, (table_index << 10), tbl33fc[table_index], tbl340c[table_index]);
        i += 1;
    } while (((i & BYTE_MASK)) < 4u);
}

MATCH static void func_801F2E04(s32* center, s32 radius, u16 angle, s32 offset_x, s32 offset_y) {
    s32      point[3];
    DVECTOR  screen0;
    DVECTOR  screen1;
    POLY_F3* packet;
    s32      i;
    u8       scratch[0x20]; /* FAKE: unreferenced local pads frame to 0x80. */

    Camera_ProjectPoint(center, &screen0);
    point[0] = center[0] + FIXED_MUL(radius, rcos(angle));
    point[1] = center[1] + FIXED_MUL(radius, rsin(angle));
    point[2] = center[2];
    Camera_ProjectPoint(point, &screen1);

    i = 0;
    do {
        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, 896, 256) & HALF_MASK, NULL);
        Area_CellAddPrim(center[0] + offset_x, center[1] + offset_y, 0, 0x18);
        packet = GFX_CURSOR(POLY_F3);
        SetPolyF3(packet);
        PSX_SET_SEMI_TRANSPARENT(packet);
        setXY2(packet, (u16)screen0.vx, (u16)screen0.vy, (u16)screen1.vx, (u16)screen1.vy);
        angle += 0x100;
        point[0] = center[0] + FIXED_MUL(radius, rcos(angle));
        point[1] = center[1] + FIXED_MUL(radius, rsin(angle));
        i += 1;
        Camera_ProjectPoint(point, &screen1);
        packet->x2 = (u16)screen1.vx;
        packet->y2 = (u16)screen1.vy;
        PSX_SET_NEUTRAL_RGB(packet);
        Area_CellAddPrim(center[0] + offset_x, center[1] + offset_y, 0, 0x18);
    } while (((i & BYTE_MASK)) < 4u);
}

/* func_801F300C */
MATCH static void Area_AnswerPickMessageScript(void) {
    s8 state;

    state              = g_UIMessageChoice;
    g_UIMessageRequest = g_AreaAnswerScriptMessages[state];
    switch (state) {
        case 0:
            g_ScriptVars[0] = 0xBE;
            break;
        case 1:
            g_ScriptVars[0] = 0xBF;
            break;
        default:
            return;
    }
}

/* func_801F305C */
MATCH static void UI_MessageAnswerSelectValue(void) {
    WorldMap_SelectAnswerValue(0xFFFFu, 0x08, 0x0F);
}

/* func_801F309C */
MATCH static void Area_SetFlag41ClearFlag40(void) {
    SYS_SetFlag(g_SceneFlags, 41u);
    SYS_ClearFlag(g_SceneFlags, 40u);
}

/* func_801F30D4 */
MATCH static void Area_ClearFlag41(void) {
    SYS_ClearFlag(g_SceneFlags, 41u);
}

/* func_801F30FC */
MATCH static void Area_SetFlag40(void) {
    SYS_SetFlag(g_SceneFlags, 40u);
}

/* func_801F3124 */
MATCH static void Area_ClearFlag40(void) {
    SYS_ClearFlag(g_SceneFlags, 40u);
}

/* func_801F314C */
MATCH static void Area_SetFlag43(void) {
    SYS_SetFlag(g_SceneFlags, 43u);
}

/* func_801F3174 */
MATCH static void Area_ClearFlag43(void) {
    SYS_ClearFlag(g_SceneFlags, 43u);
}

/* func_801F319C */
MATCH static void Area_SetFlag44(void) {
    SYS_SetFlag(g_SceneFlags, 44u);
}

/* func_801F31C4 */
MATCH static void Area_ClearFlag44(void) {
    SYS_ClearFlag(g_SceneFlags, 44u);
}

/* func_801F31EC */
MATCH static void Area_GiveEgg(void) {
    Item_Add(ITEM_CATEGORY_VITAL, VITAL_ITEM_EGG, 1, 0);
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
    SYS_SetFlag(g_SceneFlags, 51u);
}

#include "overlays/area/shared/Area_SubCameraOffsetY20.h"

#include "overlays/area/shared/Area_AddCameraOffsetY20.h"

MATCH static void func_801F3280(void) {
    g_AreaCameraOffsetY      = 0;
    g_AreaCameraRefreshCount = 2;
    SND_SeqStop(0u, 0);
}

/* Slot re-read per site so each emits its own address load. */
MATCH static void func_801F32B8(void) {
    Actor* work;
    u8     index;
    s16    y;
    s16    x;
    u8     selection;
    s32    result;

    SELF_SET((Actor*)g_Game.members);
    index     = g_PartyFieldOrder[0];
    y         = g_Game.members[0].screen_y.signed_value;
    x         = g_Game.members[0].screen_x.signed_value;
    selection = D_801F4CE0[index];
    result    = Actor_ClaimSlot(1, 0, selection, x, y);
    if ((u8)result != GAME_NONE) {
        work               = SELF(Actor);
        work->param.unk_0B = result;
    }
}

/* func_801F3338 */
MATCH static void Area_SetFlag46(void) {
    SYS_SetFlag(g_SceneFlags, 46u);
}

/* Original sets no mode argument (etc/game/00 revision ignores it); declared
 * arg-less to match. Table is the etc/game/00 SpawnedActor table. */

MATCH static void func_801F3360(void) {
    s32           actor_slot;
    SpawnedActor* slot;

    actor_slot = Actor_FindFreeSpawned() & BYTE_MASK;
    if (actor_slot == GAME_NONE) {
        return;
    }
    slot               = &g_SpawnedActors[actor_slot];
    slot->header.flags = 1;
    slot->type         = 0x33;
    slot->pos.x.fixed  = TO_COORD(7);
    slot->pos.y.fixed  = TO_COORD(6) + COORD_HALF;
    slot->pos.z.fixed  = (Area_HeightSample(slot->pos.x.fixed, TO_COORD(6) + COORD_HALF) << 0x10);
}

/* Dispatch handlers, indexed by work byte +0x01. */
static const Callback s_SpinEffectModeHandlers[4] = {
    Area_StartSpinEffect,
    Area_TurnSpinEffect,
    Area_ClearActor,
    Area_ClearActor_801F2D3C,
};

/* Per-effect signed deltas passed to func_801F2E04. */
static const s32 D_801F33FC[4] = {1, -1, -1, 1};
static const s32 D_801F340C[4] = {1, 1, -1, -1};

/* Variable-length script records; no reader names a field, so the block stays a byte array. */

/* Request codes for state 0/1, and the party-order byte table. */
static u16 g_AreaAnswerScriptMessages[2] = {0x0031, 0xFFFF};
static u8  D_801F4CE0[4]                 = {0x1C, 0x00, 0x00, 0x1C};
