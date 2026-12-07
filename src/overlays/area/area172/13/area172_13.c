/* area172: one source file; the bytes show no boundary inside this image. */
#include "area172_13.h"

/* D_801F2C00 */
const EMIModuleId g_AreaModuleId = AREA_MODULE_ID(172);

static void Area_TeepoRedrawSprites(void);

static void Area_TeepoDrawScreenTint(s32 blend_mode);
static void Area_TeepoDrawRing(void* position, s32 radius, s32 colors);
static void Area_TeepoDrawDebris(void);
static void Area_TeepoDrawFlash(s16 level);
static void Area_TeepoDrawBurst(s16 x, s16 y, s16 radius, s16 color0, s16 color1);
static void func_801F47F0(void);
static void Area_TeepoFightDrawPanel(s16 x, s16 y);
static void Area_TeepoDrawShade(s32 x, s32 y);

/* func_801F2C04 */
MATCH static s32 Area_TeepoFlashUpdate(void) {
    SYS_DISPATCH_BYTE(D_801F507C, SELF(Actor)->header.mode);
}

MATCH void func_801F2C48(void) {
    u8*    first;
    Actor* second;
    Actor* third;

    first       = SELF(u8);
    first[0x5F] = 0;
    first[0x5E] = 0;
    first[0x5D] = 0;

    second        = SELF(Actor);
    second->timer = 0x5A;

    third              = SELF(Actor);
    third->header.mode = 1;
}

MATCH static void func_801F2C84(void) {
    Actor* work;
    u8     shade;
    u8     step;

    SELF(Actor)->timer -= 1;
    work = SELF(Actor);
    step = work->timer;
    if (step != 0) {
        shade                  = ~(step * 255 / 90);
        work->tint.bytes.rgb.b = shade;
        work->tint.bytes.rgb.g = shade;
        work->tint.bytes.rgb.r = shade;
    } else {
        work->header.mode = 2;
    }
    Area_TeepoDrawScreenTint(2);
    Area_TeepoRedrawSprites();
}

/* func_801F2D20 */
MATCH static void Area_TeepoFlashHold(void) {
    Area_TeepoDrawScreenTint(2);
    Area_TeepoRedrawSprites();
}

MATCH static void func_801F2D48(void) {
    Actor* work              = SELF(Actor);
    work->tint.steps.delta.b = -1;
    work->tint.steps.delta.g = -1;
    work->tint.steps.delta.r = -1;
    Area_TeepoDrawScreenTint(1);
    SELF(Actor)->timer       = 4;
    SELF(Actor)->header.mode = 4;
}

/* func_801F2D98 */
MATCH static void Area_TeepoFlashOut(void) {
    PartyMember* work;

    work            = SELF(Actor);
    work->arg.count = work->arg.count - 1;
    if (SELF(Actor)->timer == 0) {
        Actor_Clear();
    }
    Area_TeepoDrawScreenTint(1);
}

/* Shared code, placed here for link order. */
#include "shared/Area_DrawScreenTint.inc.c"

/* func_801F2DF4 */
MATCH static void Area_TeepoDrawScreenTint(s32 blend_mode) {
    Screen_DrawTintLayer(GFX_LAYER_SCENE_BACK, GetTPage(TPAGE_DEPTH_4BIT, blend_mode & BYTE_MASK, FONT_TPAGE_X, FONT_TPAGE_Y));
}

/* func_801F2ED8 */
MATCH static void Area_TeepoRedrawSprites(void) {
    Actor* saved;
    u8     i;

    saved = SELF(Actor);
    for (i = 0; i < 6; i++) {
        g_Self                  = &g_Actors[i];
        SELF(Actor)->draw_layer = 2;
        Area_AddGridActor();
    }
    for (i = 0; i < g_PartySize; i++) {
        if (g_Game.members[i].chr.character_id == CHAR_ID_RYU_ADULT) {
            SELF_SET(&g_Game.members[i]);
            SELF(Actor)->draw_layer = 2;
            Area_AddGridActor();
        }
    }
    g_Self = saved;
}

/* func_801F2FF0 */
MATCH static void Area_TeepoRingUpdate(void) {
    SYS_DISPATCH_BYTE(D_801F507C + 0x14, SELF(Actor)->header.mode);
}

/* func_801F3034 */
MATCH static void Area_TeepoRingStart(void) {
    Actor* work;

    work           = SELF(Actor);
    work->timer    = 8;
    work->screen_x = 0;
    SELF(Actor)->header.mode++;
}

/* func_801F3064 */
MATCH static void Area_TeepoRingGrow(void) {
    u16 screen_x;
    u8  mode;

    screen_x              = SELF(Actor)->screen_x + 0x18;
    SELF(Actor)->screen_x = screen_x;
    Area_TeepoDrawRing(&SELF(Actor)->pos.x, (s16)screen_x, 7);
    ACTOR_COUNT_DOWN(SELF(Actor), mode, timer);
    if (!(mode & BYTE_MASK)) {
        SELF(Actor)->timer = 64;
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801F30F8 */
MATCH static void Area_TeepoRingWaitCue(void) {
    s32 i;
    s32 value;

    Area_TeepoDrawRing(&SELF(Actor)->pos.x, (s16)SELF(Actor)->screen_x, 7);
    if (*g_ScriptVars == 0xA) {
        Area_ClearWorkColumn();
        value = (s32)AREA_BURST_WORK->spins;
        PushMatrix();
        i = 0;
        do {
            Area_InitSpin(value);
            i += 1;
            value += 0x2C;
        } while ((i & BYTE_MASK) < 0x20U);
        PopMatrix();
        SELF(Actor)->vars[3]          = 0;
        SELF(Actor)->tint.bytes.rgb.r = 8;
        SELF(Actor)->timer            = 120;
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801F31D0 */
MATCH static void Area_TeepoRingBurst(void) {
    SpinEffect* spin;
    u8          i;

    if ((SELF(Actor)->vars[3]++ & 3) == 0) {
        Area_ClaimSpawnSlot();
    }
    Area_TeepoDrawRing(&SELF(Actor)->pos.x, (s16)SELF(Actor)->screen_x, 7);
    Area_TeepoDrawDebris();
    Area_UpdateSpawnSlots();
    if (SELF(Actor)->tint.steps.delta.r < 64) {
        SELF(Actor)->tint.steps.delta.r++;
    }
    spin = AREA_BURST_WORK->spins;
    for (i = 0; i < 32; i++) {
        spin->fade = (s8)SELF(Actor)->tint.bytes.rgb.r >> 1;
        spin++;
    }
    if (--SELF(Actor)->timer == 0) {
        UI_ModeSet(UI_MODE_WHITE_OUT);
        SELF(Actor)->header.mode++;
    }
}

/* func_801F32E8 */
MATCH static void Area_TeepoRingFade(void) {
    u8 phase = SELF(Actor)->vars[3];

    SELF(Actor)->vars[3] = phase + 1;
    if ((phase & 0x3) == 0) {
        Area_ClaimSpawnSlot();
    }
    Area_TeepoDrawDebris();
    Area_UpdateSpawnSlots();
    if (WINDOW_EFFECT_IDLE()) {
        UI_ModeSet(UI_MODE_WHITE_IN);
        g_AreaDrawFlags = 0;
        SELF(Actor)->header.mode++;
    }
}

/* func_801F3374 */
MATCH static void Area_TeepoRingEnd(void) {
    if (WINDOW_EFFECT_IDLE()) {
        g_ScenarioState.sub_step = 0x14;
        Actor_Clear();
    }
}

/* func_801F33AC */
MATCH static void Area_TeepoBurstUpdate(void) {
    SYS_DISPATCH_BYTE(D_801F507C + 0x2C, SELF(Actor)->header.mode);
}

/* func_801F33F0 */
MATCH static void Area_TeepoBurstStart(void) {
    Actor* work;
    Actor* actor;

    work        = SELF(Actor);
    work->timer = 32;
    actor       = SELF(Actor);
    work->vel.x = 0;
    actor->header.mode++;
    g_AreaDrawFlags = 0;
}

/* func_801F342C */
MATCH static void Area_TeepoBurstFlash(void) {
    u8*    cell_1;
    u8*    cell_2;
    Actor* scratch;
    Actor* check;

    scratch = SELF(Actor);
    scratch->vel.x += 8;
    Area_TeepoDrawFlash(scratch->vel.x);
    /* FAKE: retail splits each re-read across a cell copy so the row stays
     * in one register. */
    cell_1  = SELF(Actor);
    scratch = (Actor*)cell_1;
    scratch->timer--;
    if (scratch->timer != 0) {
        return;
    }
    cell_2            = SELF(Actor);
    scratch           = (Actor*)cell_2;
    scratch->sort_key = 0x140;
    scratch->timer    = 16;
    check             = SELF(Actor);
    scratch->vel.x    = 256;
    scratch->vel.y    = 256;
    check->header.mode++;
    g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
}

/* func_801F34D8 */
MATCH static void Area_TeepoBurstRise(void) {
    s32     pos[3];
    DVECTOR screen;
    MATRIX  camera;
    Actor*  work;
    u8      remaining;

    PushMatrix();
    Camera_SetMatrix(&camera);
    pos[0] = SELF(Actor)->pos.x.fixed;
    pos[1] = SELF(Actor)->pos.y.fixed;
    pos[2] = SELF(Actor)->pos.z.fixed;
    Camera_ProjectPoint(pos, &screen);
    PopMatrix();
    work           = SELF(Actor);
    work->screen_x = screen.vx;
    work->screen_y = screen.vy;
    work->vel.y -= 16;
    Area_TeepoDrawBurst((s16)work->screen_x, work->screen_y, (s16)work->sort_key, (s16)work->vel.x, (s16)work->vel.y);
    ACTOR_COUNT_DOWN(SELF(Actor), remaining, timer);
    if (!(remaining & BYTE_MASK)) {
        SELF(Actor)->timer = 16;
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801F35D8 */
MATCH static void Area_TeepoBurstFall(void) {
    s32     pos[3];
    DVECTOR screen;
    MATRIX  camera;
    Actor*  work;
    u8      remaining;

    PushMatrix();
    Camera_SetMatrix(&camera);
    pos[0] = SELF(Actor)->pos.x.fixed;
    pos[1] = SELF(Actor)->pos.y.fixed;
    pos[2] = SELF(Actor)->pos.z.fixed;
    Camera_ProjectPoint(pos, &screen);
    PopMatrix();
    work           = SELF(Actor);
    work->screen_x = screen.vx;
    work->screen_y = screen.vy;
    work->vel.x -= 16;
    work->sort_key -= 20;
    Area_TeepoDrawBurst((s16)work->screen_x, work->screen_y, (s16)work->sort_key, (s16)work->vel.x, (s16)work->vel.y);
    ACTOR_COUNT_DOWN(SELF(Actor), remaining, timer);
    if (!(remaining & BYTE_MASK)) {
        Actor_Clear();
    }
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_DrawRadialLight.inc.c"

/* func_801F36C0 */
MATCH static void Area_TeepoDrawRing(void* position, s32 radius, s32 colors) {
    Area_DrawRadialLight(position, radius, colors, 4);
}

/* Shared code, placed here for link order. */
#include "shared/Area_ClearWorkColumn.inc.c"

#include "overlays/area/shared/Area_SpawnSlots.inc.c"

/* The grey variant of the shared spawn slot fan: grey corner shades, and it joins order list 1. */
MATCH void Area_DrawSpawnSlot(AreaSpawnSlot* slot) {
    u16      size[2];
    u16      scale[2];
    DVECTOR  screen;
    POLY_G3* prim;
    s16      radius;
    u16      angle;
    u8       core;
    u8       rim;

    GFX_AddDitheredDrawMode(GFX_LAYER_UI, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y));
    size[0] = slot->radius;
    Game_ProjectWorldPoint(&slot->pos, size, scale);
    Camera_ProjectPoint(&slot->pos.x.fixed, &screen);
    radius = scale[0] + (g_FrameCount & 1);
    angle  = 0;
    do {
        prim = GFX_BeginPolyG3(1);
        setXY2(prim, screen.vx, screen.vy, screen.vx + FIXED_MUL(radius, rcos((u16)angle)), screen.vy + FIXED_MUL(radius, rsin((u16)angle)));
        angle += 128;
        prim->x2 = screen.vx + FIXED_MUL(radius, rcos((u16)angle));
        prim->y2 = screen.vy + FIXED_MUL(radius, rsin((u16)angle));
        core     = slot->core_shade;
        prim->b0 = core;
        prim->g0 = core;
        prim->r0 = core;
        rim      = slot->rim_shade;
        prim->b2 = rim;
        prim->g2 = rim;
        prim->r2 = rim;
        prim->b1 = rim;
        prim->g1 = rim;
        prim->r1 = rim;
        GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G3));
    } while ((u16)angle < ONE);
}

/* func_801F3BFC */
MATCH static void Area_TeepoDrawDebrisPiece(const SpinEffect* spin) {
    SpinEffect* work;
    POLY_G3*    prim;
    s32         point[3];
    s16         fade;
    s16         temp;
    s16         shade;

    work = (SpinEffect*)spin;
    prim = GFX_CURSOR(POLY_G3);

    SetPolyG3(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    Camera_ProjectPoint(&work->origin.x, POLY_XY(prim, 0));

    point[0] = ((rcos(work->spin_angle) * work->vertex_a.vx - rsin(work->spin_angle) * work->vertex_a.vy) >> 8) * work->scale;
    point[1] = ((rsin(work->spin_angle) * work->vertex_a.vx + rcos(work->spin_angle) * work->vertex_a.vy) >> 8) * work->scale;
    point[2] = (work->vertex_a.vz << 12) * work->scale;
    point[0] += work->origin.x;
    point[1] += work->origin.y;
    point[2] += work->origin.z;
    Camera_ProjectPoint(point, POLY_XY(prim, 1));

    point[0] = ((rcos(work->spin_angle) * work->vertex_b.vx - rsin(work->spin_angle) * work->vertex_b.vy) >> 8) * work->scale;
    point[1] = ((rsin(work->spin_angle) * work->vertex_b.vx + rcos(work->spin_angle) * work->vertex_b.vy) >> 8) * work->scale;
    point[2] = (work->vertex_b.vz << 12) * work->scale;
    point[0] += work->origin.x;
    point[1] += work->origin.y;
    point[2] += work->origin.z;
    Camera_ProjectPoint(point, POLY_XY(prim, 2));

    fade = work->fade;
    temp = fade;
    if (fade < 0) {
        shade = 0;
    } else {
        shade = temp;
        if (fade >= 256) {
            shade = 0xFF;
        }
    }

    setRGB0(prim, shade, shade, shade);
    setRGB1(prim, 0, 0, 0);
    setRGB2(prim, 0, 0, 0);

    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G3));
}

/* Shared code, placed here for link order. */
#include "shared/Area_InitSpin.inc.c"

/* func_801F3FAC */
MATCH static void Area_TeepoDrawDebris(void) {
    MATRIX matrix;
    s32    spin;
    s32    angle;
    s32    i;

    GFX_AddDitheredDrawMode(GFX_LAYER_UI, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 0x380, 0x100));
    Camera_SetMatrix(&matrix);
    spin  = (s32)AREA_BURST_WORK->spins;
    i     = 0;
    angle = (s32)&AREA_BURST_WORK->spins[0].spin_angle;
    do {
        Area_TeepoDrawDebrisPiece(spin);
        spin += 0x2C;
        FIELD(u16, angle, 0x0) += 0x10;
        i += 1;
        angle += 0x2C;
    } while ((i & BYTE_MASK) < 0x20U);
}

/* func_801F4060 */
MATCH static void Area_TeepoDrawFlash(s16 level) {
    TILE* tile;
    u8    shade;

    if (level < 0) {
        shade = 0;
    } else if (level >= 256) {
        shade = 0xFF;
    } else {
        shade = level;
    }
    GFX_AddDitheredDrawMode(GFX_LAYER_UI, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 0x380, 0x100));
    tile = GFX_CURSOR(TILE);
    SetTile(tile);
    PSX_SET_SEMI_TRANSPARENT(tile);
    tile->w = SCREEN_WIDTH;
    setXY0(tile, 0, 0);
    tile->h = SCREEN_HEIGHT;
    setRGB0(tile, shade, shade, shade);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(TILE));
}

/* func_801F4138 */
MATCH static void Area_TeepoDrawBurst(s16 centre_x, s16 centre_y, s16 radius, s16 centre_shade, s16 arc_shade) {
    POLY_G3* prim;
    s32      phase;
    u8       centre_color;
    u8       arc_color;
    u8       i;

    if (centre_shade < 0) {
        centre_color = 0;
    } else {
        centre_color = centre_shade;
        if (centre_shade >= 0x100) {
            centre_color = 0xFF;
        }
    }
    if (arc_shade < 0) {
        arc_color = 0;
    } else {
        arc_color = arc_shade;
        if (arc_shade >= 0x100) {
            arc_color = 0xFF;
        }
    }
    GFX_AddDitheredDrawMode(GFX_LAYER_UI, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 0x380, 0x100));
    phase = 0;
    i     = 0;
    do {
        prim = GFX_CURSOR(POLY_G3);
        SetPolyG3(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setXY2(prim, centre_x, centre_y, centre_x + FIXED_MUL(radius, rcos((u16)phase)), centre_y + FIXED_MUL(radius, rsin((u16)phase)));
        phase += 0x80;
        prim->x2 = centre_x + FIXED_MUL(radius, rcos((u16)phase));
        prim->y2 = centre_y + FIXED_MUL(radius, rsin((u16)phase));
        setRGB0(prim, centre_color, centre_color, centre_color);
        setRGB1(prim, arc_color, arc_color, arc_color);
        setRGB2(prim, arc_color, arc_color, arc_color);
        GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G3));
        i += 1;
    } while (i < 0x20);
}

/* func_801F4324 */
MATCH static void Area_TeepoFightClearEventFlag78(void) {
    SYS_ClearFlag(g_SceneEventFlags, 78);
}

/* func_801F434C */
MATCH static void Area_TeepoFightSkipScriptIfReiPresent(void) {
    u8 size;
    u8 i;

    size = g_Game.party_size;
    i    = 0;
    if (size != 0) {
        do {
            if (g_Game.members[i].chr.character_id == CHAR_ID_REI) {
                g_ScriptState->cursor += 3;
                return;
            }
            i += 1;
        } while (i < size);
    }
}

/* func_801F43C8 */
MATCH static void Area_TeepoFightUpdateFall(void) {
    SYS_DISPATCH_BYTE(D_801F507C + 0x16F4, SELF(Actor)->vars[1]);
}

MATCH static void func_801F440C(void) {
    Actor* actor;

    SELF(Actor)->header.flags &= ~ACTOR_FLAG_HIDDEN;
    SELF(Actor)->header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
    SELF(Actor)->tint.bytes.flags   = 1;
    SELF(Actor)->tint.steps.delta.r = -0x80;
    SELF(Actor)->tint.steps.delta.g = -0x80;
    SELF(Actor)->tint.steps.delta.b = -0x80;
    actor                           = SELF(Actor);
    actor->vars[1]                  = 1;
    actor->vel.x                    = 0;
    actor->vel.y                    = 0;
    actor->vel.z                    = 0;
    actor->gravity                  = -8;
    g_ScriptState->cursor -= 2;
}

/* Caller-side view: retail narrows the result into the height local through
 * the full word, so the call keeps its local s32 return view. */
/* func_801F44C4 */
MATCH static void Area_TeepoFightFallStep(void) {
    s16 height;

    SELF(Actor)->vel.z += SELF(Actor)->gravity;
    Actor_MovementUpdate();
    height = ((s32 (*)(s32, s32))Area_HeightRead)(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed);
    if (COORD_INT(SELF(Actor)->pos.z) < height) {
        SELF(Actor)->header.flags &= ~ACTOR_FLAG_SEMI_TRANSPARENT;
        SELF(Actor)->tint.bytes.flags = 0;
        SELF(Actor)->tint.bytes.rgb.r = 0;
        SELF(Actor)->tint.bytes.rgb.g = 0;
        SELF(Actor)->tint.bytes.rgb.b = 0;
        COORD_INT(SELF(Actor)->pos.z) = height;
        SELF(Actor)->vel.z            = 0;
        SELF(Actor)->gravity          = 0;
        SELF(Actor)->vars[1]          = 2;
        Script_Select(0x39);
        g_ScriptState->wait_timer = 4;
    } else {
        g_ScriptState->cursor -= 2;
    }
    g_PaletteFades[g_GameState->palette_fade].offset.r -= 2;
    g_PaletteFades[g_GameState->palette_fade].offset.g -= 2;
    g_PaletteFades[g_GameState->palette_fade].offset.b -= 2;
    if (SELF(Actor)->tint.steps.delta.r != 0x40) {
        SELF(Actor)->tint.steps.delta.r += 4;
        SELF(Actor)->tint.bytes.rgb.g += 4;
        SELF(Actor)->tint.bytes.rgb.b += 4;
    }
    g_PartyPos.z.fixed = SELF(Actor)->pos.z.fixed;
    Area_ScrollAdvance(COORD_INT(SELF(Actor)->pos.z));
}

/* func_801F471C */
MATCH static void Area_TeepoFightUpdateSlide(void) {
    SYS_DISPATCH_BYTE(D_801F507C + 0x16FC, SELF(Actor)->vars[1]);
}

/* func_801F4760 */
MATCH static void Area_TeepoSlideStart(void) {
    Actor* work;

    SELF(Actor)->header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
    SELF(Actor)->header.flags &= ~ACTOR_FLAG_HIDDEN;
    SELF(Actor)->tint.steps.flags = 1;
    work                          = SELF(Actor);
    work->tint.steps.delta.b      = -0x80;
    work->tint.steps.delta.g      = -0x80;
    work->tint.steps.delta.r      = -0x80;
    func_801F47F0();
    SELF(Actor)->vars[1] = 1;
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_FadeActorTint.inc.c"

MATCH static void func_801F47F0(void) {
    AREA_FADE_ACTOR_TINT_BODY(2);
}

/* func_801F491C */
MATCH static void Area_TeepoDrift(void) {
    Actor* work;
    Actor* other;

    if (g_ScriptVars[0] < 7) {
        work = SELF(Actor);
        work->pos.x.fixed += D_801F6780[work->counter & 0xF] << 11;
        work->pos.y.fixed -= D_801F6780[work->counter & 0xF] << 11;
        work->counter--;
        FIELD(u16, g_GameState, 0x122) -= 2;
    } else {
        other = SELF(Actor);
        other->pos.x.fixed &= ~0x7FFF;
        other->pos.y.fixed &= ~0x7FFF;
    }
}

/* func_801F49DC */
MATCH static void Area_TeepoFightSpawnEffect92(void) {
    s32 actor_index;

    actor_index = Actor_FindFreeSpawned() & BYTE_MASK;
    if (actor_index != GAME_NONE) {
        g_SpawnedActors[actor_index].header.flags = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[actor_index].type         = 0x92;
        g_SpawnedActors[actor_index].unk_29       = 4;
        g_SpawnedActors[actor_index].screen_x     = 0;
        g_SpawnedActors[actor_index].screen_y     = 0;
        g_SpawnedActors[actor_index].link         = g_CurrentActor - g_Actors;
    }
}

/* func_801F4AAC */
MATCH static void Area_TeepoFightTintOn(void) {
    Actor* work;
    SELF(Actor)->header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
    SELF(Actor)->tint.bytes.flags = 1;
    work                          = SELF(Actor);
    work->tint.steps.delta.b      = -0x40;
    work->tint.steps.delta.g      = -0x40;
    work->tint.steps.delta.r      = -0x40;
}

/* func_801F4AF4 */
MATCH static void Area_TeepoFightTintOff(void) {
    Actor* work;
    SELF(Actor)->header.flags &= ~ACTOR_FLAG_SEMI_TRANSPARENT;
    SELF(Actor)->tint.bytes.flags = 0;
    work                          = SELF(Actor);
    work->tint.bytes.rgb.b        = 0;
    work->tint.bytes.rgb.g        = 0;
    work->tint.bytes.rgb.r        = 0;
}

MATCH static void func_801F4B3C(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_IDLE()) {
        Game_SetScriptActive();
        if (SYS_TestFlag(g_SceneFlagRows[SCENARIO_DESERT_OF_DEATH], 18)) {
            g_SceneEventState.mode = 0x23;
            g_SceneEventState.step = 5;
        } else {
            g_ScenarioState.step     = 6;
            g_ScenarioState.sub_step = 0;
        }
    }
}

/* func_801F4BC0 */
MATCH void Area_TeepoFightEvent(void) {
    s8* state;

    state = &g_SceneEventState.step;
    switch (*state) {
        case 0:
            Scene_SetupParty(1);
            *state = 1;
            break;
        case 1:
            if (g_ScriptVars[3] == 0x14) {
                SYS_SetFlag(state + 0x63C, 0x4E);
                Game_RequestAreaChange(AREA_ID_EDEN_TEEPO_FIGHT, TO_COORD(10), TO_COORD(5), AREA_ENTRY_MAP_LOADING | FACING_RIGHT);
                g_SceneEventState.mode = SCENE_EVENT_NONE;
                *state                 = 0;
            }
            break;
        case 5:
            Scene_SetupParty(0);
            *state = 6;
            break;
        case 6:
            if (g_ScriptVars[3] == 0x14) {
                SYS_SetFlag(state + 0x63C, 0x4E);
                Game_RequestAreaChange(AREA_ID_EDEN_TEEPO_FIGHT, TO_COORD(38), TO_COORD(54), AREA_ENTRY_MAP_LOADING | FACING_UP_RIGHT);
                g_SceneEventState.mode = SCENE_EVENT_NONE;
                *state                 = 0;
            }
            break;
    }
}

/* Script condition: with g_GameCellType clear, x is exactly 0x248000, y falls in the
 * 0x35..0x37 block and g_Game.members[0].facing is 0, 6 or 7; the match starts the script and
 * queues g_SceneEventState.mode = 0x23. */
/* func_801F4CC4 */
MATCH s32 Area_TeepoStepHook(s32 x, s32 y) {
    if (g_GameCellType == 0) {
        if (x == TO_COORD(36) + COORD_HALF && (FIX_INT(y) - 53) < 3U && ((g_Game.members[0].facing - 6) < 2U || g_Game.members[0].facing == FACING_UP_LEFT)) {
            Scene_StartEvent(0x23, 0);
            return 1;
        }
    }
    return 0;
}

/* func_801F4D58 */
MATCH static void Area_TeepoInitCell(void) {
    Area_CellSetCode(9, 3, 0x50);
}

/* func_801F4D80 */
MATCH static void Area_TeepoPanelUpdate(void) {
    SYS_DISPATCH_BYTE(D_801F507C + 0x1714, SELF(Actor)->header.mode);
}

MATCH static void func_801F4DC4(void) {
    Actor* work;

    work              = SELF(Actor);
    work->screen_x    = 0;
    work->vel.x       = 0;
    work->header.mode = 1;
}

/* func_801F4DE0 */
MATCH static void Area_TeepoPanelGrow(void) {
    Actor* work;
    u16    screen_x;
    u8*    counter;

    work           = SELF(Actor);
    screen_x       = work->screen_x + 0xA;
    work->screen_x = screen_x;
    if ((s16)screen_x >= 0x191) {
        counter = &g_ScenarioState.sub_step;
        *counter += 1;
        work->header.mode = 2;
    }
    Area_TeepoFightDrawPanel(220, 200);
    Area_TeepoDrawShade((s16)SELF(Actor)->screen_x, 0xC8);
}

/* func_801F4E68 */
MATCH static void Area_TeepoPanelHold(void) {
    Area_TeepoFightDrawPanel(220, 200);
}

/* Draws the 64x32 textured panel with its top left corner at (x, y). */
/* func_801F4E8C */
MATCH static void Area_TeepoFightDrawPanel(s16 x, s16 y) {
    POLY_FT4* prim;

    prim = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    setXYWH(prim, x, y, 0x40, 0x20);
    setUVWH(prim, 0, 0, 0x40, 0x20);
    prim->clut  = GetClut(0, 0x1EB);
    prim->tpage = GetTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 0x300, 0x100);
    setRGB0(prim, 0x80, 0x80, 0x80);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_FT4));
}

/* func_801F4F70 */
MATCH static void Area_TeepoDrawShade(s32 x, s32 y) {
    POLY_G4* poly;

    GFX_AddDitheredDrawMode(GFX_LAYER_UI, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, FONT_TPAGE_X, FONT_TPAGE_Y));
    poly = GFX_CURSOR(POLY_G4);
    SetPolyG4(poly);
    poly->x0 = x - 64;
    poly->y2 = poly->y3 = y + 48;
    poly->x1 = poly->x3 = SCREEN_WIDTH;
    poly->x2            = x;
    poly->y0 = poly->y1 = y;
    setRGB0(poly, 0, 0, 0);
    setRGB1(poly, 0xFF, 0xFF, 0xFF);
    setRGB2(poly, 0x40, 0x40, 0x40);
    setRGB3(poly, 0xFF, 0xFF, 0xFF);
    PSX_SET_SEMI_TRANSPARENT(poly);
    SetShadeTex(poly, 0);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G4));
}
