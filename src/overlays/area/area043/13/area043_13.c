/* area043: one source file; the bytes show no boundary inside this image. */
#include "area043_13.h"

/* func_801F2C04 */
MATCH static s32 Area_UpdateActorStep(void) {
    SYS_DISPATCH_BYTE(g_AreaActorStepHandlers, SELF(Actor)->vars[1]);
}

MATCH void func_801F2C48(void) {
    Actor* tint;

    g_CurrentActor->fade_slot = GFX_PaletteAllocFade(g_Self, 0, 0, 0, 1);
    SELF(Actor)->header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
    /* The ActorTint word: its flags byte and three signed fade steps; unk_04 and
     * unk_7E have no names. */
    tint                          = SELF(Actor);
    tint->tint.steps.delta.b      = -0x40;
    tint->tint.steps.delta.g      = -0x40;
    tint->tint.steps.delta.r      = -0x40;
    SELF(Actor)->tint.bytes.flags = 1;
    SELF(Actor)->scale_flag       = 2;
    SELF(Actor)->vars[1]          = 1;
    g_CurrentActor->unk_7E        = g_CurrentActor->unk_7E - 2;
}

MATCH void func_801F2D0C(void) {
    s8     tune_a;
    s8     tune_b;
    s8     tune_c;
    Actor* spad;
    Actor* spad2;

    spad   = SELF(Actor);
    tune_a = spad->tint.steps.delta.r;
    if (tune_a != -0x80) {
        spad->tint.steps.delta.r = (tune_a - 2);
    }
    spad2  = SELF(Actor);
    tune_b = spad2->tint.steps.delta.g;
    if (tune_b != -0x80) {
        spad2->tint.steps.delta.g = (tune_b - 2);
        spad2                     = SELF(Actor);
    }
    tune_c = spad2->tint.steps.delta.b;
    if (tune_c != -0x80) {
        spad2->tint.steps.delta.b = (tune_c - 2);
    }
    SELF(Actor)->scale.x += 2048;
    SELF(Actor)->scale.y += 2048;
    if ((SELF(Actor)->tint.raw & ~0xFF) == 0x80808000) {
        GFX_PaletteFreeFade(g_CurrentActor->fade_slot);
        SELF(Actor)->header.flags |= ACTOR_FLAG_HIDDEN;
        SELF(Actor)->vars[1] = 0;
    } else {
        g_CurrentActor->unk_7E -= 2;
    }
}

MATCH static void func_801F2E28(void) {
    u8 slot;

    slot                        = Actor_FindFreeSpawned();
    g_ScratchPad.cells.bytes[0] = slot;
    if (slot != GAME_NONE) {
        g_SpawnedActors[slot].header.flags                       = ACTOR_FLAG_IN_USE;
        /* Kept: retail re-reads the staged slot byte for every row store, so this index must come
         * back from the scratchpad instead of from the local. */
        g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type        = 0x37;
        g_SpawnedActors[g_ScratchPad.cells.bytes[0]].unk_2C      = 0x64;
        g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer       = 1;
        g_SpawnedActors[g_ScratchPad.cells.bytes[0]].unk_06      = 0;
        g_SpawnedActors[g_ScratchPad.cells.bytes[0]].pos.x.fixed = SELF(Actor)->pos.x.fixed;
        g_SpawnedActors[g_ScratchPad.cells.bytes[0]].pos.y.fixed = SELF(Actor)->pos.y.fixed;
        g_SpawnedActors[g_ScratchPad.cells.bytes[0]].pos.z.fixed = SELF(Actor)->pos.z.fixed + TO_COORD(128);
    }
}

MATCH static void func_801F2FBC(void) {
    Actor* work;

    GFX_PaletteFreeFadeTarget(g_Self);
    Area_SceneSelectRecord(0x1BD);
    Script_Select(0);
    SELF(Actor)->mirror           = 0;
    SELF(Actor)->scale.x          = 57344;
    SELF(Actor)->scale.y          = 57344;
    g_CurrentActor->fade_slot     = GFX_PaletteAllocFade(SELF(u8), 0, 0, 0, 1);
    SELF(Actor)->tint.bytes.flags = 1;
    work                          = SELF(Actor);
    work->tint.steps.delta.b      = 0x14;
    work->tint.steps.delta.g      = 0x14;
    work->tint.steps.delta.r      = 0x14;
    SELF(Actor)->rotation         = 3;
}

MATCH void func_801F3070(void) {
    SYS_SetFlag(g_SceneEventFlags, 127U);
    Area_CellSetPalette(68, 11);
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
}
