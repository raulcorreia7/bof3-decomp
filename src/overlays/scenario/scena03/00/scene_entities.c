/* scena03: entity setup. */
#include "scena03_00.h"
#include "area/map.h"

#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

#include "overlays/scenario/shared/Scene_DispatchEntity.h"

MATCH void func_801F6EB4(void) {
    u8*    work;
    u8*    data;
    Actor* cell;
    u8     cell4;
    u32    cell3;
    s16*   scratch;

    SELF(Actor)->unk_03 = Actor_FindFreeField();
    if (SELF(Actor)->unk_03 == GAME_NONE) {
        return;
    }

    g_Actors[SELF(Actor)->unk_03].header.flags = 1;
    SELF(Actor)->unk_04                        = Actor_FindFreeField();
    if (SELF(Actor)->unk_04 == GAME_NONE) {
        g_Actors[SELF(Actor)->unk_03].header.flags = 0;
        return;
    }

    scratch                                    = (s16*)g_ScratchPad.cells.bytes;
    data                                       = (u8*)D_801FCF30;
    g_Actors[SELF(Actor)->unk_04].header.flags = 1;
    work                                       = SELF(u8);
    *scratch                                   = work[3];
    Actor_SpawnPartyFromRecord(data);
    Script_Begin(0x61, 0xC);
    *scratch = work[4];
    Actor_SpawnPartyFromRecord(data);
    Script_Begin(0x61, 0xC);
    SELF_SET(work);

    g_Actors[work[3]].pos.x.fixed += ONE;
    g_Actors[work[3]].pos.y.fixed -= ONE;
    g_Actors[work[4]].pos.x.fixed -= ONE;
    g_Actors[work[4]].pos.y.fixed += ONE;
    g_Actors[work[3]].header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
    g_Actors[SELF(Actor)->unk_04].header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
    cell                           = SELF(Actor);
    cell4                          = cell->unk_04;
    cell3                          = cell->unk_03;
    D_801468E4[cell4 * ACTOR_SIZE] = 0;
    D_801468E4[cell3 * ACTOR_SIZE] = 0;
    GFX_PaletteAllocFade(&g_Actors[work[3]], 15, 0, 0, 1);
    GFX_PaletteAllocFade(&g_Actors[work[4]], 0, 0, 15, 1);
    SELF(Actor)->timer       = 4;
    SELF(Actor)->header.mode = 1;
}

MATCH void func_801F7260(void) {
    if (SELF(Actor)->timer != 0) {
        g_Game.members->header.flags |= 0x40;
        SELF(Actor)->timer -= 1;
        return;
    }
    g_Game.members->header.flags &= ~PARTY_MEMBER_FLAG_HANDLER_BUSY;
    g_Actors[SELF(Actor)->unk_03].header.flags = 0;
    g_Actors[SELF(Actor)->unk_04].header.flags = 0;
    SELF(Actor)->header.mode                   = 2;
}

#include "shared/Actor_FreePaletteFades.h"

MATCH void func_801F73BC(void) {
    RECT     rect;
    DR_MOVE* prim;

    if (SELF(Actor)->timer == 0) {
        prim = (DR_MOVE*)g_GfxPrimCursor;
        setRECT(&rect, *(&D_801FCF40 + SELF(Actor)->header.mode * 2) / 4 + 0x2C0, *(&D_801FCF42 + SELF(Actor)->header.mode * 2) + 0x100, 0x10, 0x28);
        SetDrawMove(prim, &rect, D_801FCF40 / 4 + 0x2C0, D_801FCF42 + 0x100);
        SELF(Actor)->header.mode++;
        SELF(Actor)->draw_layer = 0;
        SELF(Actor)->timer      = SELF(Actor)->header.mode;
        GFX_AddPrim(SELF(Actor)->draw_layer, sizeof(DR_MOVE));
        if (SELF(Actor)->header.mode == 4) {
            Actor_Clear();
        }
    } else {
        SELF(Actor)->timer--;
    }
}

/* func_801F7508 */
MATCH void Scene_RunActorMode(void) {
    SYS_DISPATCH_TASK(g_SceneActorModeRoutines, 1, g_Self);
}

#include "overlays/Actor_StartFadePair.h"

MATCH void func_801F754C(void) {
    ACTOR_START_FADE_PAIR(D_801FCF5C);
}

#include "shared/Actor_Reveal.h"
