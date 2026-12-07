/* magic044: code that recurs in other battle magic overlays. */
#include "magic044_03.h"

static void BMagic_EvilEyeSparkDraw(void);

/* func_801F0478 */
MATCH static void BMagic_EvilEyeSparkUpdate(void) {
    SYS_DISPATCH_BYTE(g_BMagicEvilEyeSparkStepHandlers, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.step != 0) {
        BMagic_EvilEyeSparkDraw();
    }
}

/* func_801F04F0 */
MATCH void BMagic_EvilEyeSparkStart(void) {
    Battle_ProjectRange();
    SELF(PartyMember)->screen_y.value += 8;
    SELF(PartyMember)->tint.bytes.rgb.r = (RANDOM_MASK(3)) + 1;
    SELF(PartyMember)->tint.bytes.rgb.g = (RANDOM_MASK(3)) + 1;
    SELF(PartyMember)->tint.bytes.rgb.b = (RANDOM_MASK(3)) + 1;
    SELF(PartyMember)->arg.count        = 0;
    SELF(PartyMember)->timer            = 16;
    SELF(PartyMember)->header.step += 1;
}

/* func_801F05AC */
MATCH void BMagic_EvilEyeSparkGrow(void) {
    PartyMember* work;
    PartyMember* next;
    PartyMember* state;

    rand();
    work = SELF(PartyMember);
    work->screen_x.value -= 1;
    FAKE_BARRIER(); /* FAKE: reloads the g_Self cell after the store, as retail does; plain C caches it (0x78 vs 0x8C), FAKE_DECL_SELF_VOLATILE re-reads each use (0x84) and moves seven other functions. */
    next = SELF(PartyMember);
    next->arg.count += 4;
    next->screen_y.value -= 1;
    state = SELF(PartyMember);
    if (state->arg.count == 0x10) {
        state->header.step++;
    }
}

/* func_801F0638 */
MATCH void BMagic_EvilEyeSparkFade(void) {
    PartyMember* work;
    PartyMember* next;
    PartyMember* state;
    u8           timer;

    work = SELF(PartyMember);
    work->screen_y.value -= 2;
    work->arg.count += 1;
    rand();
    next = SELF(PartyMember);
    next->screen_x.value -= 1;
    FAKE_BARRIER(); /* FAKE: reloads the g_Self cell before the timer, as retail does; plain C caches it (0x88 vs 0xA0), FAKE_DECL_SELF_VOLATILE re-reads each use (0x98) and moves seven other functions. */
    state        = SELF(PartyMember);
    timer        = state->timer - 1;
    state->timer = timer;
    if (timer == 0) {
        g_BattleEffectBattler->param.timer -= 1;
        Effect_Reset();
    }
}

/* The textured quad scratch: the corner radius and the colour channels, ahead of the quad corners. */
#define QUAD_RADIUS g_ScratchPad.cells.halves[0]
#define QUAD_RED    g_ScratchPad.cells.halves[5]
#define QUAD_GREEN  g_ScratchPad.cells.halves[6]
#define QUAD_BLUE   g_ScratchPad.cells.halves[7]

/* A 32x32 textured quad around the effect position, its corners twice the effect counter (byte 0x09) away, coloured by the timer scaled per channel (bytes 0x5D-0x5F). */
/* func_801F06D8 */
MATCH static void BMagic_EvilEyeSparkDraw(void) {
    POLY_FT4* prim;

    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, 320, 256), NULL);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));
    prim        = GFX_CURSOR(POLY_FT4);
    QUAD_RADIUS = SELF(PartyMember)->arg.count * 2;
    SetPolyFT4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    setXY4(prim, SELF(PartyMember)->screen_x.value + FIXED_MUL(rcos(ANGLE_45), QUAD_RADIUS), SELF(PartyMember)->screen_y.value + FIXED_MUL(rsin(ANGLE_45), QUAD_RADIUS),
           SELF(PartyMember)->screen_x.value + FIXED_MUL(rcos(1536), QUAD_RADIUS), SELF(PartyMember)->screen_y.value + FIXED_MUL(rsin(1536), QUAD_RADIUS),
           SELF(PartyMember)->screen_x.value + FIXED_MUL(rcos(3584), QUAD_RADIUS), SELF(PartyMember)->screen_y.value + FIXED_MUL(rsin(3584), QUAD_RADIUS),
           SELF(PartyMember)->screen_x.value + FIXED_MUL(rcos(2560), QUAD_RADIUS), SELF(PartyMember)->screen_y.value + FIXED_MUL(rsin(2560), QUAD_RADIUS));
    setTPage(prim, TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, 832, 256);
    setClut(prim, 32, 506);
    setUVWH(prim, 128, 32, 32, 32);
    QUAD_RED   = SELF(PartyMember)->timer * (s8)SELF(PartyMember)->tint.bytes.rgb.r;
    QUAD_GREEN = SELF(PartyMember)->timer * (s8)SELF(PartyMember)->tint.bytes.rgb.g;
    QUAD_BLUE  = SELF(PartyMember)->timer * (s8)SELF(PartyMember)->tint.bytes.rgb.b;
    setRGB0(prim, QUAD_RED, QUAD_GREEN, QUAD_BLUE);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_FT4));
}
