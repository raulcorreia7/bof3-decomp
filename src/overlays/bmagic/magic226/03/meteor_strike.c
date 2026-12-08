/* magic226: the overlay's own code, ahead of the first recurring or proven edge. */
#include "magic226_03.h"

#include "overlays/bmagic/shared/Effect_RunSlots.inc.c"

static void Effect_SetActiveActorMatrix(void);

/* func_801EED18 */
MATCH static void BMagic_MeteorStrikeInit(void) {
    u16* dest;
    u16* src;
    u32  slot;
    s32  i;

    BMAGIC_CLEAR_EFFECTS(i);
    Battle_CenterCamera();
    Battle_ProjectRange();
    if (g_Battle.target_selector & BATTLE_TARGET_ENEMY_SIDE) {
        if (g_Battle.active_battler >= BATTLE_PARTY_CHARACTERS_COUNT) {
            SELF(PartyMember)->facing = g_BattleActiveActor->facing;
        } else {
            SELF(PartyMember)->facing = g_BattleActiveActor->facing ^ 2;
        }
    } else if (g_Battle.active_battler < BATTLE_PARTY_CHARACTERS_COUNT) {
        SELF(PartyMember)->facing = g_BattleActiveActor->facing;
    } else {
        SELF(PartyMember)->facing = g_BattleActiveActor->facing ^ 2;
    }
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 0x10;
    SELF(PartyMember)->header.mode += 1;
    slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_METEOR_STRIKE) & BYTE_MASK;
    g_BattleEffects[slot].target.party = SELF(PartyMember);
    g_BattleEffects[slot].header.mode  = 0;
    SELF(PartyMember)->param.timer += 1;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
    BMAGIC_POINT_AT_PALETTE_ROW(dest, src, i);
    for (; i < AREA_PALETTE_COLORS; i++) {
        *dest++ = *src++ | PSX_COLOR_STP_BIT;
    }
    i    = 0;
    dest = g_AreaPaletteCopy[AREA_PALETTE_BMAGIC_ROW];
    src  = g_AreaPaletteArena[AREA_PALETTE_BMAGIC_ROW];
    for (; i < 16; i++) {
        *dest++ = *src++ | PSX_COLOR_STP_BIT;
    }
    g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW][0] = g_AreaPaletteArena[AREA_PALETTE_BATL_OVR_ROW][0];
    g_AreaPaletteCopy[AREA_PALETTE_BMAGIC_ROW][0]   = g_AreaPaletteArena[AREA_PALETTE_BMAGIC_ROW][0];
    g_GfxPalettePending                             = 1;
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_RequestTargetOnTimerZero.inc.c"

#include "overlays/bmagic/shared/Effect_MarkDamagedOnZeroTick.inc.c"

/* func_801EF004 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EF048 */
MATCH void BMagic_MeteorStrikeUpdate(void) {
    g_Scripts = BMAGIC_SCRIPT_TABLE;
    SYS_DISPATCH_BYTE(g_BMagicMeteorStrikeStepHandlers, SELF(PartyMember)->header.step);
    if ((SELF(PartyMember)->header.flags & BMAGIC_EFFECT_IN_USE) != 0 && SELF(PartyMember)->header.step != 0) {
        Battle_ProjectRange();
        Area_AddGridActor();
        Effect_SetActiveActorMatrix();
        Effect_DrawShadedDisc();
        BMagic_DrawDarkRing();
        PopMatrix();
    }
    g_Scripts = AREA_SCRIPT_TABLE;
}

/* func_801EF10C */
MATCH void BMagic_MeteorStrikeStart(void) {
    SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed;
    SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed;
    SELF(PartyMember)->facing      = g_BattleEffectBattler->facing;
    SELF(PartyMember)->vars[0]     = 0x20000;
    SELF(PartyMember)->vars[1]     = 0;
    SELF(PartyMember)->vars[2]     = TO_COORD(2304);
    Effect_RotatePosition(SELF(PartyMember));
    SELF(PartyMember)->pos.x.fixed += SELF(PartyMember)->vars[0];
    SELF(PartyMember)->pos.y.fixed += SELF(PartyMember)->vars[1];
    SELF(PartyMember)->pos.z.fixed = g_BattleEffectBattler->pos.z.fixed + SELF(PartyMember)->vars[2];
    SELF(PartyMember)->vars[0]     = -0x1000;
    SELF(PartyMember)->vars[1]     = 0;
    SELF(PartyMember)->vars[5]     = 0x300000;
    Effect_RotatePosition(SELF(PartyMember));
    SELF(PartyMember)->sheet_page           = 0x1D;
    SELF(PartyMember)->sheet_row            = 0;
    SELF(PartyMember)->clut_select          = 0x1A;
    SELF(PartyMember)->palette_8bit         = 1;
    SELF(PartyMember)->scale.x              = 0x10000;
    SELF(PartyMember)->scale.y              = 0x10000;
    SELF(PartyMember)->scale_flag           = 0;
    SELF(PartyMember)->tint.rgb.r           = 0;
    SELF(PartyMember)->tint.rgb.g           = 0;
    SELF(PartyMember)->tint.rgb.b           = 0;
    SELF(PartyMember)->tint.rgb.flags       = 0;
    SELF(PartyMember)->mirror               = 0;
    SELF(PartyMember)->draw_layer           = 4;
    SELF(PartyMember)->script_section.value = 0;
    SELF(PartyMember)->rotation             = 0;
    SELF(PartyMember)->active_flags         = 0;
    Script_Select(0);
    SELF(PartyMember)->pick.vars   = 0;
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 32;
    SELF(PartyMember)->timer       = 16;
    SELF(PartyMember)->header.step += 1;
}

/* func_801EF310 */
MATCH void BMagic_MeteorStrikeFall(void) {
    PartyMember* member;
    PartyMember* owner;
    PartyMember* battler;
    u8           count;
    u8           i;
    u32          index;
    u8           shade;
    u8           slot;

    member = SELF(PartyMember);
    member->pos.x.fixed += member->vars[0];
    member->pos.y.fixed += member->vars[1];
    member->vars[2] -= member->vars[5];
    member->pos.z.fixed = g_BattleEffectBattler->pos.z.fixed + member->vars[2];
    member->param.timer += 6;
    if ((g_FrameCount & 3) == 0) {
        slot = BMagic_AllocEffect();
        if (slot != GAME_NONE) {
            owner                                  = SELF(PartyMember);
            BMAGIC_EFFECT_SLOTS[slot].header.mode  = BMAGIC_METEOR_STRIKE_SLOT_RING;
            BMAGIC_EFFECT_SLOTS[slot].arg.count    = 1;
            BMAGIC_EFFECT_SLOTS[slot].target.party = owner;
            SELF(PartyMember)->pick.vars += 1;
        }
    }
    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if ((count & BYTE_MASK) != 0) {
        return;
    }
    i = 0;
    do {
        slot = BMagic_AllocEffect();
        if (slot != GAME_NONE) {
            battler                                = g_BattleEffectBattler;
            BMAGIC_EFFECT_SLOTS[slot].header.mode  = BMAGIC_METEOR_STRIKE_SLOT_FRAGMENT;
            BMAGIC_EFFECT_SLOTS[slot].target.party = battler;
            index                                  = i;
            shade                                  = g_BMagicMeteorStrikeFragmentTints[index >> 3];
            BMAGIC_EFFECT_SLOTS[slot].param.timer  = index & 7;
            BMAGIC_EFFECT_SLOTS[slot].arg.count    = (index >> 3) * 3 + 1;
            BMAGIC_EFFECT_SLOTS[slot].tint.rgb.r   = shade;
            BMAGIC_EFFECT_SLOTS[slot].timer        = g_BMagicMeteorWaveTimers[index >> 3];
            g_BattleEffectBattler->param.timer += 1;
        }
        i++;
    } while (i < 0x20);
    g_AreaCameraAngle.vx += 0x14;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 1));
    SELF(PartyMember)->arg.count = 8;
    SELF(PartyMember)->header.step += 1;
}

/* func_801EF540 */
MATCH void Effect_SwingCameraAngle(void) {
    BMAGIC_SWING_CAMERA(60);
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_StartTint.inc.c"

/* func_801EF698 */
MATCH void BMagic_MeteorStrikeEnd(void) {
    u8 timer_next;

    timer_next = SELF(PartyMember)->timer;
    if (timer_next != 0) {
        SELF(PartyMember)->timer = timer_next - 2;
    }
    SELF(PartyMember)->tint.rgb.r -= 8;
    SELF(PartyMember)->tint.rgb.g -= 8;
    SELF(PartyMember)->tint.rgb.b -= 8;
    if ((s8)SELF(PartyMember)->tint.rgb.r == -0x80) {
        g_BattleEffectBattler->param.timer -= 1;
        Effect_Reset();
    }
}

#include "overlays/bmagic/shared/Effect_SetActiveActorMatrix.inc.c"
