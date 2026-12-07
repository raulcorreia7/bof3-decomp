/* area085: one source file; the bytes show no boundary inside this image. */
#include "area085_13.h"

static void Area_AngelTowerGarrFightFadePalette(s32 delta);

/* D_801F2C00 */
const EMIModuleId g_AreaModuleId = AREA_MODULE_ID(85);

static void Area_GarrFightRedrawSprites(void);

/* func_801F2C04 */
MATCH static void Area_GarrFightFlashUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaGarrFightFlashModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F2C48 */
MATCH void Area_AngelTowerGarrFightFadeStart(void) {
    Actor* work;

    SELF(Actor)->timer       = 12;
    SELF(Actor)->header.mode = 1;
    SELF(Actor)->header.step = 0;
    work                     = SELF(Actor);
    work->tint.bytes.rgb.b   = 0;
    work->tint.bytes.rgb.g   = 0;
    work->tint.bytes.rgb.r   = 0;
    Area_DrawScreenTint();
    Area_GarrFightRedrawSprites();
}

/* func_801F2CB4 */
MATCH static void Area_GarrFightFlashFadeIn(void) {
    SELF(Actor)->timer -= 1;
    if (SELF(Actor)->timer != 0) {
        SELF(Actor)->tint.bytes.rgb.r += 4;
        SELF(Actor)->tint.bytes.rgb.g += 4;
        SELF(Actor)->tint.bytes.rgb.b += 4;
    } else {
        SELF(Actor)->timer       = 12;
        SELF(Actor)->header.mode = 3;
    }
    Area_DrawScreenTint();
    Area_GarrFightRedrawSprites();
}

/* func_801F2D70 */
MATCH static void Area_AngelTowerGarrFightFadeStep(void) {
    SELF(Actor)->timer -= 1;
    if (SELF(Actor)->timer != 0) {
        SELF(Actor)->tint.bytes.rgb.r -= 4;
        SELF(Actor)->tint.bytes.rgb.g -= 4;
        SELF(Actor)->tint.bytes.rgb.b -= 4;
    } else {
        SELF(Actor)->timer       = 12;
        SELF(Actor)->header.mode = 3;
    }
    Area_DrawScreenTint();
    Area_GarrFightRedrawSprites();
}

/* func_801F2E2C */
MATCH static void Area_GarrFightFlashCount(void) {
    u8 step;

    SELF(Actor)->header.step++;
    step = SELF(Actor)->header.step;
    if (step != 5) {
        SELF(Actor)->header.mode = (step & 0x1) + 1;
    } else {
        g_ScriptVars[0]++;
        SELF(Actor)->header.mode = 4;
    }
    Area_DrawScreenTint();
    Area_GarrFightRedrawSprites();
}

/* func_801F2EB0 */
MATCH static void Area_DrawGarrFight(void) {
    Area_DrawScreenTint();
    Area_GarrFightRedrawSprites();
}

/* Shared code, placed here for link order. */
#include "shared/Area_DrawScreenTint.inc.c"

MATCH void Area_DrawScreenTint(void) {
    Screen_DrawTintLayer(GFX_LAYER_SCENE_BACK, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, FONT_TPAGE_X, FONT_TPAGE_Y));
}

/* func_801F2FCC */
MATCH static void Area_GarrFightRedrawSprites(void) {
    Actor* actor;
    Actor* record;
    s32    i;

    actor = SELF(Actor);
    i     = 0;
    do {
        record = &g_Actors[i & BYTE_MASK];
        g_Self = record;
        if (record->header.flags & 0x1) {
            record->draw_layer = 5;
            Area_AddGridActor();
        }
        i += 1;
    } while ((i & BYTE_MASK) < 0x1EU);
    g_Self                   = (Actor*)&g_Game;
    g_Game.members[0].unk_29 = 5;
    Area_AddGridActor();
    g_Self = actor;
}

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F309C */
MATCH static void Area_GarrFightBlinkUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaGarrFightBlinkModeHandlers, SELF(Actor)->header.mode);
}

/* Spawns two actors from D_801F3D4C and starts the script D_801F3D70 picks for the party's selector. */
/* func_801F30E0 */
MATCH static void Area_GarrFightBlinkStart(void) {
    Actor* work;
    u8     selector;
    u8     index;
    s16*   scratch;

    SELF(Actor)->vars[0] = Actor_FindFreeField();
    if (SELF(Actor)->vars[0] == GAME_NONE) {
        return;
    }

    g_Actors[SELF(Actor)->vars[0]].header.flags = ACTOR_FLAG_IN_USE;
    SELF(Actor)->vars[1]                        = Actor_FindFreeField();
    if (SELF(Actor)->vars[1] == GAME_NONE) {
        g_Actors[SELF(Actor)->vars[0]].header.flags = 0;
        return;
    }

    g_Actors[SELF(Actor)->vars[1]].header.flags = ACTOR_FLAG_IN_USE;
    work                                        = g_Self;
    if (work->param.value != 0) {
        selector = g_Game.members[0].unk_4B;
    } else {
        selector = g_Actors[2].script_record;
    }
    for (index = 0; index < 5; index++) {
        if (selector == D_801F3D70[index].selector) {
            break;
        }
    }

    scratch  = (s16*)&g_ScratchPad;
    *scratch = work->vars[0];
    Actor_SpawnFromRecord(D_801F3D4C + work->param.value * 17);
    Script_Begin(D_801F3D70[index].script_index, D_801F3D70[index].position);
    *scratch = work->vars[1];
    Actor_SpawnFromRecord(D_801F3D4C + work->param.value * 17);
    Script_Begin(D_801F3D70[index].script_index, D_801F3D70[index].position);
    SELF_SET(work);

    g_Actors[work->vars[0]].pos.x.fixed -= ONE;
    g_Actors[work->vars[0]].pos.y.fixed += ONE;
    g_Actors[work->vars[1]].pos.x.fixed += ONE;
    g_Actors[work->vars[1]].pos.y.fixed -= ONE;
    g_Actors[work->vars[0]].pos.z.fixed = g_Actors[work->vars[1]].pos.z.fixed = g_Game.members[0].pos.z.fixed;
    g_Actors[work->vars[0]].header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
    g_Actors[SELF(Actor)->vars[1]].header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
    g_Actors[SELF(Actor)->vars[0]].tint.bytes.flags = g_Actors[SELF(Actor)->vars[1]].tint.bytes.flags = 0;
    GFX_PaletteAllocFade(&g_Actors[work->vars[0]], 15, 0, 0, 1);
    GFX_PaletteAllocFade(&g_Actors[work->vars[1]], 0, 0, 15, 1);
    SELF(Actor)->timer       = 4;
    SELF(Actor)->header.mode = 1;
}

/* func_801F35A0 */
MATCH static void Area_GarrFightBlinkStep(void) {
    PartyMember* battler;
    PartyMember* battler2;

    if (SELF(Actor)->timer != 0) {
        battler = &D_801469B8;
        if (SELF(Actor)->param.value != 0) {
            battler = g_Game.members;
        }
        battler->header.flags |= PARTY_MEMBER_FLAG_HANDLER_BUSY;
        SELF(Actor)->timer -= 1;
        return;
    }
    battler2 = &D_801469B8;
    if (SELF(Actor)->param.value != 0) {
        battler2 = g_Game.members;
    }
    battler2->header.flags &= ~PARTY_MEMBER_FLAG_HANDLER_BUSY;
    g_Actors[SELF(Actor)->vars[0]].header.flags = 0;
    g_Actors[SELF(Actor)->vars[1]].header.flags = 0;
    SELF(Actor)->header.mode                    = 2;
}

/* Shared code, placed here for link order. */
#include "shared/Actor_FreePaletteFades.inc.c"

MATCH static void func_801F373C(void) {
    g_ScriptState->steps = ((s32)(SELF(Actor)->pos.x.fixed + TO_COORD(-22)) >> 0xF);
    Area_SetFacingOffsetX(7);
    g_AreaCameraHeightDelta = 0;
    SELF(Actor)->vel.z      = 0;
    g_ScriptState->flags |= 0x40;
    g_AreaScrollTargetY      = TO_COORD(62);
    SELF(Actor)->pos.y.fixed = TO_COORD(62);
}

MATCH static void func_801F37C0(void) {
    Actor* work;
    u8     i;

    if (SCENARIO_PROGRESS == 0xC06) {
        SELF(Actor)->header.flags &= ~ACTOR_FLAG_HIDDEN;
        Party_MemberLoadSprite(CHAR_ID_GARR, 2);
        Script_Select(1);
        return;
    }
    for (i = 0; i < g_PartySize; i++) {
        if (g_Game.members[i].chr.character_id == CHAR_ID_GARR) {
            work              = SELF(Actor);
            work->pos.x.fixed = g_Game.members[i].pos.x.fixed;
            work->pos.y.fixed = g_Game.members[i].pos.y.fixed;
            work->pos.z.fixed = g_Game.members[i].pos.z.fixed;
        }
    }
    g_ScriptState->cursor -= 2;
}

MATCH static void func_801F38D0(void) {
    SELF(Actor)->vars[3]               = 7;
    ((Actor*)g_CurrentActor)->fish_row = 0;
}

MATCH static void func_801F38F0(void) {
    u8 slot;

    SELF(Actor)->param.actor_slot = Actor_FindFreeSpawned();
    slot                          = SELF(Actor)->param.actor_slot;
    if (slot != GAME_NONE) {
        g_SpawnedActors[slot].header.flags                  = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[SELF(Actor)->param.actor_slot].type = 0x47;
        g_SpawnedActors[SELF(Actor)->param.actor_slot].link = 1;
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x00));
        return;
    }
    g_ScriptState->cursor -= 2;
}

MATCH static void func_801F39F4(void) {
    u8 slot;

    SELF(Actor)->param.actor_slot = Actor_FindFreeSpawned();
    slot                          = SELF(Actor)->param.actor_slot;
    if (slot != GAME_NONE) {
        g_SpawnedActors[slot].header.flags                  = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[SELF(Actor)->param.actor_slot].type = 0x47;
        g_SpawnedActors[SELF(Actor)->param.actor_slot].link = 0;
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x00));
        return;
    }
    g_ScriptState->cursor -= 2;
}

/* func_801F3AF8 */
MATCH static void Area_AngelTowerGarrFightSelectScript(void) {
    SELF(Actor)->active_flags &= 0xFE;
    Area_SceneSelectRecord(0x184);
    Script_Select(0);
    SELF(Actor)->mirror = 1;
    SELF(Actor)->header.flags |= ACTOR_FLAG_STEP_MOVE;
}

/* func_801F3B5C */
MATCH void Area_AngelTowerGarrFightStartPaletteAnimation(void) {
    GFX_PaletteFreeSlotOwner(SP_REF(s32, 0x44));
    GFX_PaletteStartAnimation(SELF(Actor), D_801F4330);
    Script_Select(0);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_ActorFreePalette.inc.c"

MATCH static void func_801F3BCC(void) {
    Actor* actor;

    actor = SELF(Actor);
    COORD_INT(actor->pos.z) += 24;
}

/* func_801F3BEC */
MATCH static void Area_AngelTowerGarrFightPlaySound(void) {
    if (g_GameStateIndex != GAME_REQUEST_AREA_CHANGE) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 1));
    }
}

/* func_801F3C1C */
MATCH static void Area_AngelTowerGarrFightFadePaletteDown(void) {
    Area_AngelTowerGarrFightFadePalette(-8);
}

/* func_801F3C3C */
MATCH static void Area_AngelTowerGarrFightFadePalette(s32 delta) {
    u16* src;
    u16* dest;
    u16  color;
    s32  r;
    s32  g;
    s32  b;

    dest = MEM_PTR(u16, 0x80038400);
    src  = MEM_PTR(u16, 0x80034400);
    do {
        color = *src;
        r     = color & 0x1F;
        g     = (color >> 5) & 0x1F;
        b     = (color >> 10) & 0x1F;
        if (r != 0) {
            r += delta;
            if (r <= 0) {
                r = 0;
            }
            if (!(r < 0x20)) {
                r = 0x1F;
            }
        }
        if (g != 0) {
            g += delta;
            if (g <= 0) {
                g = 0;
            }
            if (!(g < 0x20)) {
                g = 0x1F;
            }
        }
        if (b != 0) {
            b += delta;
            if (b <= 0) {
                b = 0;
            }
            if (!(b < 0x20)) {
                b = 0x1F;
            }
        }
        *dest = (*src & PSX_COLOR_STP_BIT) | (b << 0xA) | (g << 5) | r;
        dest += 1;
        src += 1;
    } while ((s32)dest < (s32)0x80038600);
    g_GfxPalettePending = 1;
}
