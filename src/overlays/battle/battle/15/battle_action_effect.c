#include "battle_15.h"
#include "hooks/viewport.h"

/* The effect steps that follow the effect dispatch. */

#define BATTLE_DAMAGE_DELAY_TICKS 60

static void Battle_DamageDelayStart(void);
static void Battle_DamageDelayWait(void);

/* func_800ADE6C */
MATCH void Battle_CommandGridIconUpdate(void) {
    PartyMember* work;
    BattleSlot*  entries;
    BattleSlot*  entry;
    s32          slot;

    if ((g_UIPanelTasks[19].active & 0x1) == 0) {
        SELF(PartyMember)->header.mode = 2;
        SELF(PartyMember)->header.step = 0;
        return;
    }
    if ((s16)g_UIPanelTasks[19].u.addr.cells[7] != g_UIPanelTasks[19].u.battle.row_base) {
        SELF(PartyMember)->header.mode = 0;
        return;
    }
    work                 = SELF(PartyMember);
    work->screen_x.value = g_UIPanelTasks[19].pos.vx + (work->timer * 22 + 0x44);
    work->screen_y.value = g_UIPanelTasks[19].pos.vy + (work->arg.count * 32 + 0x22);
    entries              = g_GeneCombos;
    entry                = &entries[g_UIPanelTasks[19].u.battle.row_base + work->arg.count];
    slot                 = (&entry->slot_00)[work->timer];
    if (slot != GAME_NONE) {
        Script_Request(slot);
        /* FAKE: opaque slot so CSE cannot fold the second test. */
        FAKE_OPAQUE(slot);
    }
    if (slot != GAME_NONE) {
        Script_AnimStepLoop();
        Area_AddActor();
    }
}

/* func_800ADF9C */
MATCH void Battle_CommandGridIconEnd(void) {
    Effect_Reset();
}

/* func_800ADFBC */
MATCH void Battle_RunActionEffect(void) {
    if (g_Battle.flags & BATTLE_STATE_AP_PAID) {
        g_BattleSelections[SELF(PartyMember)->slot].callback();
    }
}

/* func_800AE014 */
MATCH void Battle_UpdateDamageDelay(void) {
    Callback handlers[BATTLE_DAMAGE_DELAY_MODE_COUNT] = {Battle_DamageDelayStart, Battle_DamageDelayWait};

    handlers[SELF(Actor)->header.mode]();
}

/* Start the countdown on the same actor that runs Battle_DamageDelayWait. */
/* func_800AE06C */
MATCH static void Battle_DamageDelayStart(void) {
    SELF(Actor)->timer = BATTLE_DAMAGE_DELAY_TICKS;
    SELF(Actor)->header.mode++;
}

/* Main-executable battle-selection cell consumed by the countdown arm. */

/* func_800AE09C */
MATCH static void Battle_DamageDelayWait(void) {
    u8 count;

    count = SELF(Actor)->timer;
    if (count == 0) {
        Battle_MarkDamaged(g_Battle.target_selector);
        g_Battle.flags |= BATTLE_STATE_EFFECT_PLAYING;
        Effect_Reset();
    } else {
        SELF(Actor)->timer = count - 1;
    }
}

/* func_800AE108 */
MATCH void Battle_StartActionEffect(s32 battler_index, PartyMember* work_ptr) {
    s32           linked_slot;
    PartyMember*  work_cell;
    s32           queued_slot;
    u8            action_id;
    volatile u16* active_index;

    work_cell     = work_ptr;
    action_id     = battler_index;
    active_index  = &g_Battle.action_id;
    *active_index = action_id & BYTE_MASK;
    queued_slot =
        Battle_AllocEffect(BATTLE_EFFECT_MODE_ACTION, g_BattleActionSelection[action_id & BYTE_MASK]) & BYTE_MASK;
    g_BattleEffects[queued_slot].target.party = work_cell;
    if (g_AbilityTraits[*active_index].mask & 0x1000) {
        linked_slot                                = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 67U) & BYTE_MASK;
        g_BattleEffects[linked_slot].target.effect = &g_BattleEffects[queued_slot];
        g_BattleEffects[linked_slot].param.vars    = action_id;
    }
}

/* D_800B6510 */
u8 g_BattleActionSelection[BATTLE_ACTION_SELECTION_COUNT] = {
    0x00, 0x01, 0x2A, 0x03, 0x58, 0x62, 0x6D, 0x2A, 0x2A, 0x33, 0x09, 0x44, 0x47, 0x32, 0x37, 0x04, 0x3A, 0x2B,
    0x05, 0x06, 0x08, 0x21, 0x35, 0x09, 0x09, 0x09, 0x51, 0x19, 0x2A, 0x64, 0x1D, 0x1D, 0x2C, 0x2D, 0x20, 0x20,
    0x1B, 0x1B, 0x79, 0x4E, 0x4F, 0x50, 0x51, 0x6E, 0x60, 0x3D, 0x3E, 0x3F, 0x29, 0x63, 0x1F, 0x1F, 0x6B, 0x86,
    0x38, 0x41, 0x70, 0x54, 0x52, 0x53, 0x27, 0x2A, 0x5F, 0x8F, 0x4D, 0x46, 0x11, 0x12, 0x28, 0x4B, 0x2C, 0x2D,
    0x71, 0x2F, 0x72, 0x2E, 0x1E, 0x1E, 0x0F, 0x34, 0x1B, 0x55, 0x20, 0x5E, 0x20, 0x20, 0x1C, 0x30, 0x1D, 0x1D,
    0x1D, 0x15, 0x31, 0x67, 0x14, 0x16, 0x66, 0x13, 0x25, 0x24, 0x0D, 0x1A, 0x45, 0x39, 0x0E, 0x40, 0x68, 0x18,
    0x19, 0x0C, 0x26, 0x1B, 0x1B, 0x0A, 0x0B, 0x73, 0x3B, 0x49, 0x3C, 0x36, 0x10, 0x7A, 0x4A, 0x4C, 0x7C, 0x7D,
    0x7F, 0x7E, 0x80, 0x91, 0x8D, 0x90, 0x8B, 0x81, 0x82, 0x83, 0x84, 0x65, 0x76, 0x7B, 0x1B, 0x44, 0x2A, 0x42,
    0x43, 0x95, 0x96, 0x1B, 0x1B, 0x6A, 0x48, 0x56, 0x49, 0x6E, 0x23, 0x62, 0x5C, 0x5D, 0x59, 0x78, 0x69, 0x6F,
    0x74, 0x4E, 0x2A, 0x2A, 0x5A, 0x5B, 0x75, 0x61, 0x2A, 0x2B, 0x17, 0x22, 0x2C, 0x2D, 0x71, 0x2F, 0x72, 0x2E,
    0x1E, 0x1E, 0x0F, 0x34, 0x20, 0x5E, 0x20, 0x20, 0x1C, 0x30, 0x1D, 0x1D, 0x1D, 0x15, 0x31, 0x67, 0x14, 0x16,
    0x66, 0x13, 0x25, 0x24, 0x0D, 0x1A, 0x45, 0x39, 0x0E, 0x40, 0x68, 0x18, 0x19, 0x0C, 0x26, 0x94, 0x1B, 0x73,
    0x57, 0x6C, 0x8E, 0x8A, 0x88, 0x92, 0x85, 0x89, 0x89, 0x8C, 0x87, 0x93, 0x00, 0x00, 0x00, 0x00,
};

/* Merged from battle_selection_effects.c */
/* The selection effects and the action effects. */

/* Selection record at 0x800B65F8: a u16 id followed by the handler word that
 * D_800B65FC exposes as BattleSelectionAction. */

/* func_800AE1F8 */
MATCH void Battle_LoadSelectionEffect(s32 selection_index) {
    volatile u16* flags;
    u16           value;

    value = g_BattleSelections[g_BattleActionSelection[selection_index & BYTE_MASK]].id;
    if (value != 0xFFFF) {
        EMI_ArchiveLoad(value);
        BATTLE_RAISE_STATE(BATTLE_STATE_EFFECT_LOADING);
    }
}

/* func_800AE260 */
MATCH void Battle_AllocActionEffect(u16 selection, PartyMember* payload) {
    u8* steps;
    u32 slot;

    g_Battle.action_id = selection;
    steps              = g_BattleItemSelectionRows[(selection >> 8) & BYTE_MASK];
    slot               = Battle_AllocEffect(BATTLE_EFFECT_MODE_ACTION, steps[selection & BYTE_MASK]) & BYTE_MASK;
    g_BattleEffects[slot].target.party = payload;
}

/* Selection record at 0x800B65F8: a u16 id followed by the handler word. */

/* func_800AE2D4 */
MATCH void Battle_LoadItemSelectionEffect(u32 selection) {
    volatile u16* flags;
    u8*           row;
    u16           value;

    row   = g_BattleItemSelectionRows[(selection >> 8) & BYTE_MASK];
    value = g_BattleSelections[row[selection & BYTE_MASK]].id;
    if (value != 0xFFFF) {
        EMI_ArchiveLoad(value);
        BATTLE_RAISE_STATE(BATTLE_STATE_EFFECT_LOADING);
    }
}

/* func_800AE34C */
MATCH void Battle_UpdateEffectMode(void) {
    g_BattleEffectActorModeHandlers[SELF(PartyMember)->header.mode]();
}

/* Starts the battle screen fade. */
/* func_800AE390 */
MATCH static void Battle_EffectActorStartFade(void) {
    PartyMember* work;

    SELF(PartyMember)->arg.count = 0;
    work                         = SELF(PartyMember);
    work->header.mode            = (work->header.mode + 1);
}

/* func_800AE3C0 */
MATCH static void Battle_ScreenFadeOut(void) {
    PartyMember* work;
    s8           counter;

    work            = SELF(PartyMember);
    counter         = work->arg.count - 1;
    work->arg.count = counter;
    if (counter == -6) {
        SELF(PartyMember)->header.mode++;
    }
    Area_PaletteUpdateTint((s8)SELF(PartyMember)->arg.count);
}

/* @increments byte at offset 1 of the scratchpad pointer if g_Battle.flags has bit
 * 2 set. Uses volatile casts for scratchpad access (0x1F80xxxx).
 */
/* func_800AE438 */
MATCH static void Battle_ScreenFadeWait(void) {
    volatile u8* sp_byte;

    if (g_Battle.flags & BATTLE_STATE_EFFECT_PLAYING) {
        sp_byte    = SELF(volatile u8);
        sp_byte[1] = sp_byte[1] + 1;
    }
}

/* func_800AE474 */
MATCH static void Battle_ScreenFadeIn(void) {
    EFFECT_DIM_UP();
}

/* func_800AE4D0 */
MATCH void Battle_UpdateStatPopup(void) {
    BattleRunHandlerQuad(&g_BattleSelectionEffectModeHandlers[0]);
}

/* func_800AE574 */
MATCH void Battle_StatPopupStart(void) {
    /* FAKE: retail keeps the projected-frame pointer in v0. */
    FAKE_REG(PartyMember*, third, "v0");
    PartyMember* first;
    PartyMember* second;
    PartyMember* flag;
    PartyMember* last;
    PartyMember* source;
    u8           next;
    u16          height;
    u16          base;

    first = SELF(PartyMember);
    first->arg.count--;
    if (first->arg.count != 0) {
        return;
    }

    source = g_BattleEffectBattler;
    second = SELF(PartyMember);
    WorldPos_Copy(&second->pos, &source->pos);
    Battle_ProjectRange();

    third          = SELF(PartyMember);
    third->vars[1] = -0xE;
    /* FAKE: holds the work store ahead of the field reloads. */
    FAKE_BARRIER();
    height = third->screen_x.value;
    next   = third->timer;
    /* FAKE: holds the drop-byte load ahead of the base-halfword load. */
    FAKE_BARRIER();
    base             = third->screen_y.value;
    third->arg.count = 0;
    height -= 24;
    LOHU(third->screen_x.value) = height;
    flag                        = SELF(PartyMember);
    base -= next;
    LOHU(third->screen_y.value) = base;
    flag->timer                 = 1;

    last              = SELF(PartyMember);
    last->header.mode = (last->header.mode + 1);
}

/* func_800AE640 */
MATCH void Battle_StatPopupRise(void) {
    /* FAKE: Pin the battle work pointer to $a0; clean C left
     * the long-lived pointer in $a1 while $a0 stayed free. */
    FAKE_REG(PartyMember*, work, "a0");
    u8           step;
    PartyMember* tail;
    u32          counter;
    u16          sum;
    u8           count;

    work = SELF(PartyMember);
    if (work->timer < 8) {
        work->timer++;
        work = SELF(PartyMember);
    }
    step                 = work->arg.count + 1;
    counter              = work->vars[1] + 2;
    sum                  = work->screen_y.value + counter;
    work->arg.count      = step;
    work->vars[1]        = counter;
    work->screen_y.value = sum;
    if (step == 12) {
        tail              = SELF(PartyMember);
        count             = tail->header.mode;
        tail->vars[1]     = -6;
        tail->header.mode = count + 1;
    }
}

/* func_800AE6C8 */
MATCH void Battle_StatPopupBounce(void) {
    s32          value;
    u8           counter;
    u16          total;
    BattleRange* work;

    work           = SELF(BattleRange);
    counter        = work->timer + 1;
    value          = work->vy + 2;
    total          = work->screen_y + value;
    work->timer    = counter;
    work->vy       = value;
    work->screen_y = total;
    if (counter == 16) {
        SELF(PartyMember)->header.mode++;
    }
}

/* EXE-side pointer to the shared battle state record. */

/* func_800AE728 */
MATCH void Battle_StatPopupHold(void) {
    PartyMember* work;
    u8           next;

    work            = SELF(PartyMember);
    next            = work->arg.count + 1;
    work->arg.count = next;
    if (next == 0x1C) {
        g_BattleEffectBattler->param.timer--;
        Effect_Reset();
    }
}

/* func_800AE788 */
MATCH void Battle_UpdateSlotStatPopup(void) {
    BattleRunHandlerQuad(&g_BattleSelectionEffectModeHandlers[1]);
}

/* func_800AE82C */
MATCH void Battle_SlotStatPopupStart(void) {
    PartyMember* work;
    PartyMember* member;
    PartyMember* task;
    u32          slot;
    u8           count;
    s32          value;

    work            = SELF(PartyMember);
    count           = work->arg.count - 1;
    work->arg.count = count;
    if (count == 0) {
        member = SELF(PartyMember);
        slot   = member->param.timer;
        if (slot < BATTLE_PARTY_CHARACTERS_COUNT) {
            member->pos.x.fixed = g_Game.members[slot].pos.x.fixed;
            member->pos.y.fixed = g_Game.members[member->param.timer].pos.y.fixed;
            value               = g_Game.members[member->param.timer].pos.z.fixed;
        } else {
            member->pos.x.fixed = ENEMY_COMBATANT(member->param.timer).pos.x.fixed;
            member->pos.y.fixed = ENEMY_COMBATANT(member->param.timer).pos.y.fixed;
            value               = ENEMY_COMBATANT(member->param.timer).pos.z.fixed;
        }
        member->pos.z.fixed = value;
        Battle_ProjectRange();
        task            = SELF(PartyMember);
        task->vars[1]   = -0xE;
        task->arg.count = 0;
        task->screen_x.value -= 0x18;
        task->screen_y.value -= task->timer;
        SELF(PartyMember)->timer = 1;
        SELF(PartyMember)->header.mode += 1;
    }
}

/* The panel geometry the draw code reads: the origin x and y place the quad
 * on screen and the height is the quad's row count. */
typedef struct BattlePanelGeometry {
    u8      pad_00[BATTLE_PANEL_GEOMETRY_PAD_00_BYTES];
    u8      height;
    u8      pad_0B[BATTLE_PANEL_GEOMETRY_PAD_0B_BYTES];
    Vec2U16 origin;
} BattlePanelGeometry;

ASSERT_SIZE(BattlePanelGeometry, 0x32);
ASSERT_OFFSET(BattlePanelGeometry, height, 0x0A);
ASSERT_OFFSET(BattlePanelGeometry, origin, 0x2E);

/* Each panel texture entry is four bytes: the u pair then the v pair. */
#define BATTLE_PANEL_TEX_STRIDE 4

/* The panel quad is 0x30 pixels wide. */
#define BATTLE_PANEL_WIDTH      0x30
/* The texture page and the clut the panel quads share. */
#define BATTLE_PANEL_TPAGE_X    0x380
#define BATTLE_PANEL_TPAGE_Y    0x100
#define BATTLE_PANEL_CLUT_X     0x10
#define BATTLE_PANEL_CLUT_Y     (STAGE_PALETTE_Y + 26)

/* Draws the two panel quads at the active battle-work origin, one normal and one dark. */
/* func_800AE9C4 */
MATCH void Battle_DrawStatPopup(u8 texture_index) {
    POLY_FT4*            prim;
    u32                  tex_offset;
    s32                  mode;
    BattlePanelGeometry* panel;
    /* The second quad reads the work record again, the way the retail code does. */
    BattlePanelGeometry* panel2;

    mode = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, AREA_TPAGE_X, AREA_TPAGE_Y);
    GFX_AddDitheredDrawMode(GFX_LAYER_EFFECT_FRONT, mode);
    prim = (POLY_FT4*)g_GfxPrimCursor;
    SetPolyFT4(prim);
    panel = SELF(BattlePanelGeometry);
    setXY4(prim, panel->origin.x + 1, panel->origin.y + 1, panel->origin.x + 49, panel->origin.y + 1,
           panel->origin.x + 1, panel->origin.y + (panel->height + 1), panel->origin.x + 0x31,
           panel->origin.y + (panel->height + 1));
    prim->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, BATTLE_PANEL_TPAGE_X, BATTLE_PANEL_TPAGE_Y);
    setClut(prim, BATTLE_PANEL_CLUT_X, BATTLE_PANEL_CLUT_Y);
    /* The texture entry is read through the table symbol at every use: the retail
     * code materializes the table address again for each access. */
    tex_offset = texture_index * BATTLE_PANEL_TEX_STRIDE;
    setUV4(prim, ((Vec2U16*)&g_BattlePanelUV[tex_offset])->x, ((Vec2U16*)&g_BattlePanelUV[tex_offset])->y,
           ((Vec2U16*)&g_BattlePanelUV[tex_offset])->x + BATTLE_PANEL_WIDTH,
           ((Vec2U16*)&g_BattlePanelUV[tex_offset])->y, ((Vec2U16*)&g_BattlePanelUV[tex_offset])->x,
           SELF(BattlePanelGeometry)->height + ((Vec2U16*)&g_BattlePanelUV[tex_offset])->y,
           ((Vec2U16*)&g_BattlePanelUV[tex_offset])->x + BATTLE_PANEL_WIDTH,
           SELF(BattlePanelGeometry)->height + ((Vec2U16*)&g_BattlePanelUV[tex_offset])->y);
    setRGB0(prim, 1, 1, 1);
    GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(POLY_FT4));
    prim = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    panel2 = SELF(BattlePanelGeometry);
    setXY4(prim, panel2->origin.x, panel2->origin.y, panel2->origin.x + BATTLE_PANEL_WIDTH, panel2->origin.y,
           panel2->origin.x, panel2->origin.y + panel2->height, panel2->origin.x + BATTLE_PANEL_WIDTH,
           panel2->origin.y + panel2->height);
    prim->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, BATTLE_PANEL_TPAGE_X, BATTLE_PANEL_TPAGE_Y);
    setClut(prim, BATTLE_PANEL_CLUT_X, BATTLE_PANEL_CLUT_Y);
    /* The second texture block reads the work record again for its last row, the
     * way the retail code reloads the scratchpad work pointer there. */
    setUV4(prim, ((Vec2U16*)&g_BattlePanelUV[tex_offset])->x, ((Vec2U16*)&g_BattlePanelUV[tex_offset])->y,
           ((Vec2U16*)&g_BattlePanelUV[tex_offset])->x + BATTLE_PANEL_WIDTH,
           ((Vec2U16*)&g_BattlePanelUV[tex_offset])->y, ((Vec2U16*)&g_BattlePanelUV[tex_offset])->x,
           SELF(BattlePanelGeometry)->height + ((Vec2U16*)&g_BattlePanelUV[tex_offset])->y,
           ((Vec2U16*)&g_BattlePanelUV[tex_offset])->x + BATTLE_PANEL_WIDTH,
           SELF(BattlePanelGeometry)->height + ((Vec2U16*)&g_BattlePanelUV[tex_offset])->y);
    PSX_SET_NEUTRAL_RGB(prim);
    GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(POLY_FT4));
}

/* D_800B65F8 */
PORT(const)
BattleSelection g_BattleSelections[BATTLE_SELECTION_COUNT] = {
    {0xFFFF, 0, Battle_UpdateDamageDelay          },
    {0x0125, 0, BMagic_NueStompTask               },
    {0x0126, 0, func_801EEC18                     },
    {0x0127, 0, func_801EEC28                     },
    {0x0130, 0, BMagic_ChargeUpdate               },
    {0x0133, 0, BMagic_SkillStrikeGrowUpdate      },
    {0x0134, 0, func_801EF058                     },
    {0x0130, 0, func_801EF248                     },
    {0x0135, 0, BMagic_DisembowelTask             },
    {0x012D, 0, func_801EEC14                     },
    {0x017D, 0, func_801EEC24                     },
    {0x017E, 0, BMagic_FireWhipTask               },
    {0x0179, 0, func_801EEC14                     },
    {0x0170, 0, func_801EEC10                     },
    {0x0174, 0, func_801EEC14                     },
    {0x015E, 0, func_801EEC04                     },
    {0x0183, 0, func_801EEC10                     },
    {0x0152, 0, func_801EEC10                     },
    {0x0153, 0, func_801EEC24                     },
    {0x016D, 0, func_801EEC04                     },
    {0x016A, 0, func_801EEC04                     },
    {0x0167, 0, func_801EEC10                     },
    {0x016B, 0, func_801EEC18                     },
    {0x01A5, 0, func_801EEC04                     },
    {0x0177, 0, func_801EEC04                     },
    {0x0178, 0, func_801EEC04                     },
    {0x0171, 0, func_801EEC18                     },
    {0x0160, 0, func_801EEC04                     },
    {0x0164, 0, func_801EEC1C                     },
    {0x0166, 0, func_801EEC20                     },
    {0x015D, 0, func_801EEC28                     },
    {0x0144, 0, func_801EEC10                     },
    {0x0162, 0, func_801EEC1C                     },
    {0x0136, 0, func_801EEC28                     },
    {0x01A6, 0, func_801EEC04                     },
    {0x019A, 0, func_801EEC24                     },
    {0x016F, 0, func_801EEC18                     },
    {0x016E, 0, func_801EEC04                     },
    {0x017A, 0, func_801EEC1C                     },
    {0x014D, 0, func_801EEC34                     },
    {0x0154, 0, func_801EEC18                     },
    {0x0142, 0, func_801EEC10                     },
    {0x012B, 0, func_801EFD30                     },
    {0x0132, 0, func_801EEC38                     },
    {0x0156, 0, func_801EEC28                     },
    {0x0157, 0, func_801EEC28                     },
    {0x015B, 0, func_801EEC10                     },
    {0x0159, 0, func_801EEC28                     },
    {0x0165, 0, func_801EEC04                     },
    {0x0168, 0, func_801EEC04                     },
    {0x012F, 0, func_801EEC14                     },
    {0x012C, 0, func_801EEC28                     },
    {0x015F, 0, func_801EEC04                     },
    {0x0133, 0, func_801EF384                     },
    {0x0133, 0, func_801EF75C                     },
    {0x0130, 0, func_801EF644                     },
    {0x0147, 0, BMagic_HowlingTask                },
    {0x0173, 0, func_801EEC10                     },
    {0x0131, 0, func_801EF248                     },
    {0x0180, 0, func_801EEC14                     },
    {0x0182, 0, func_801EEC18                     },
    {0x013F, 0, func_801EEC04                     },
    {0x0140, 0, func_801EEC28                     },
    {0x0141, 0, func_801EEC28                     },
    {0x0175, 0, func_801EEC14                     },
    {0x0148, 0, func_801EEC10                     },
    {0x0194, 0, func_801EEC04                     },
    {0x0195, 0, func_801EEC04                     },
    {0x0133, 0, BMagic_SkillStrikeThreeBlowsUpdate},
    {0x0172, 0, func_801EEC14                     },
    {0x0151, 0, func_801EEC24                     },
    {0x012E, 0, func_801EEC04                     },
    {0x0198, 0, func_801EEC20                     },
    {0x0181, 0, func_801EEC24                     },
    {0x0185, 0, func_801EEC04                     },
    {0x0155, 0, func_801EEC04                     },
    {0x0186, 0, func_801EEC04                     },
    {0x0150, 0, func_801EEC7C                     },
    {0x0139, 0, func_801EEC34                     },
    {0x013A, 0, func_801EEC20                     },
    {0x013B, 0, func_801EEC38                     },
    {0x013C, 0, func_801EEC18                     },
    {0x014B, 0, func_801EEC28                     },
    {0x014C, 0, func_801EEC04                     },
    {0x014A, 0, func_801EEC50                     },
    {0x0161, 0, BMagic_UpdateRottenBreath         },
    {0x0199, 0, func_801EEC50                     },
    {0x01A8, 0, func_801EEC10                     },
    {0x0128, 0, func_801EEC28                     },
    {0x019D, 0, func_801EEC04                     },
    {0x01A1, 0, func_801EEC04                     },
    {0x01A2, 0, func_801EEC1C                     },
    {0x019B, 0, func_801EEC28                     },
    {0x019C, 0, func_801EEC28                     },
    {0x0163, 0, func_801EEC04                     },
    {0x014E, 0, func_801EEC1C                     },
    {0x013E, 0, func_801EEC04                     },
    {0x01A4, 0, func_801EEC38                     },
    {0x0129, 0, func_801EEC28                     },
    {0x0143, 0, func_801EEC28                     },
    {0x0137, 0, func_801EEC28                     },
    {0x0192, 0, func_801EEC1C                     },
    {0x016C, 0, func_801EEC24                     },
    {0x0169, 0, func_801EEC04                     },
    {0x0176, 0, func_801EEC04                     },
    {0x0125, 0, func_801EF72C                     },
    {0x0181, 0, func_801EF000                     },
    {0x0145, 0, func_801EEC1C                     },
    {0xFFFF, 0, Battle_UpdateMemberActEffect      },
    {0x012A, 0, func_801EEC38                     },
    {0x013D, 0, func_801EEC18                     },
    {0x019F, 0, func_801EEC24                     },
    {0x0149, 0, func_801EEC34                     },
    {0x0158, 0, func_801EEC28                     },
    {0x015A, 0, func_801EEC28                     },
    {0x017F, 0, func_801EEC14                     },
    {0x01A0, 0, func_801EEC28                     },
    {0x01A3, 0, func_801EEC28                     },
    {0x0193, 0, func_801EEC28                     },
    {0x017B, 0, func_801EEC1C                     },
    {0x019E, 0, func_801EEC04                     },
    {0x0138, 0, func_801EEC10                     },
    {0x0184, 0, func_801EEC04                     },
    {0xFFFF, 0, Boss_RunAttackEffect              },
    {0x0187, 0, func_801EEC14                     },
    {0x0188, 0, func_801EEC04                     },
    {0xFFFF, 0, Battle_UpdateDamageDelay          },
    {0x0189, 0, func_801EEC04                     },
    {0xFFFF, 0, func_800C19C4                     },
    {0x018E, 0, func_801EEC28                     },
    {0x018F, 0, func_801EEC28                     },
    {0x0190, 0, func_801EEC28                     },
    {0x0191, 0, func_801EEC28                     },
    {0x01AD, 0, func_801EEC10                     },
    {0x0146, 0, func_801EEC10                     },
    {0x01B0, 0, func_801EEC10                     },
    {0x01AB, 0, func_801EEC10                     },
    {0x01AE, 0, func_801EEC10                     },
    {0x01AA, 0, func_801EEC14                     },
    {0x018D, 0, func_801EEC18                     },
    {0x01AF, 0, func_801EEC14                     },
    {0x018B, 0, func_801EEC10                     },
    {0x01A9, 0, func_801EEC04                     },
    {0x014F, 0, func_801EEC18                     },
    {0x018C, 0, func_801EEC24                     },
    {0x018A, 0, func_801EEC10                     },
    {0x01AC, 0, func_801EEC10                     },
    {0x01B1, 0, func_801EEC10                     },
    {0x01A7, 0, func_801EEC04                     },
    {0x0196, 0, func_801EEC10                     },
    {0x0197, 0, func_801EEC10                     },
};
#define BATTLE_ITEM_SEL_ROW0_COUNT 100
#define BATTLE_ITEM_SEL_ROW1_COUNT 92
#define BATTLE_ITEM_SEL_ROW2_COUNT 72
#define BATTLE_ITEM_SEL_ROW3_COUNT 40

static u8 s_BattleItemSelectionRow0[BATTLE_ITEM_SEL_ROW0_COUNT];
static u8 s_BattleItemSelectionRow1[BATTLE_ITEM_SEL_ROW1_COUNT];
static u8 s_BattleItemSelectionRow2[BATTLE_ITEM_SEL_ROW2_COUNT];
static u8 s_BattleItemSelectionRow3[BATTLE_ITEM_SEL_ROW3_COUNT];
/* D_800B6AB0 */
u8*       g_BattleItemSelectionRows[BATTLE_ITEM_SELECTION_CATEGORY_COUNT] = {
    s_BattleItemSelectionRow0, s_BattleItemSelectionRow1, s_BattleItemSelectionRow2, s_BattleItemSelectionRow3};
static u8 s_BattleItemSelectionRow0[BATTLE_ITEM_SEL_ROW0_COUNT] = {
    0x00, 0x2C, 0x2C, 0x2C, 0x2D, 0x71, 0x2F, 0x2C, 0x2D, 0x2E, 0x2E, 0x2E, 0x2E, 0x2E, 0x1E, 0x2F, 0x45,
    0x1A, 0x25, 0x68, 0x20, 0x67, 0x66, 0x0E, 0x15, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x77, 0x59,
    0x00, 0x2C, 0x2E, 0x00, 0x00, 0x2D, 0x2C, 0x2C, 0x2D, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x2C, 0x2C, 0x15, 0x2C, 0x2C, 0x45, 0x2D, 0x95, 0x2F, 0x72, 0x2C, 0x2C,
    0x94, 0x2D, 0x2C, 0x2D, 0x96, 0x45, 0x24, 0x72, 0x2F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x2C, 0x00, 0x00, 0x00, 0x2D, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static u8 s_BattleItemSelectionRow1[BATTLE_ITEM_SEL_ROW1_COUNT] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1D,
    0x00, 0x00, 0x00, 0x31, 0x20, 0x25, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0D, 0x15, 0x30, 0x00,
    0x13, 0x2C, 0x1E, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x5E, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x39, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static u8 s_BattleItemSelectionRow2[BATTLE_ITEM_SEL_ROW2_COUNT] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static u8 s_BattleItemSelectionRow3[BATTLE_ITEM_SEL_ROW3_COUNT] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
/* D_800B6BF0 */
u8 g_BattleStatChangeStats[BATTLE_STAT_CHANGE_COUNT] = {0x01, 0x02, 0x00, 0x03};
/* D_800B6BF4 */
PORT(const)
Callback g_BattleEffectActorModeHandlers[BATTLE_EFFECT_ACTOR_MODE_COUNT] = {
    Battle_EffectActorStartFade, Battle_ScreenFadeOut, Battle_ScreenFadeWait, Battle_ScreenFadeIn};
/* D_800B6C04 */
u8 g_BattlePanelUV[BATTLE_PANEL_UV_BYTES] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x18, 0x00, 0x40, 0x00,
    0x00, 0x00, 0x40, 0x00, 0x08, 0x00, 0x40, 0x00, 0x10, 0x00, 0x40, 0x00, 0x18, 0x00, 0x80, 0x00, 0x00, 0x00,
};

/* Merged from battle_range.c */
/* The target range: who can be targeted, the range steps, the palette copies and the camera. */

/* Makes the battler the current target, snapshots its stats and changes its stat multiplier
 * stat_index by the ability power unless the roll fails; restores the target and tells whether
 * the change landed. */
/* func_800AED5C */
MATCH u8 Battle_TryStatChange(s32 stat_index, u32 battler_index) {
    u8*         target;
    BattleTurn* saved_record;
    u8          saved_target;
    u32         index;
    s32         is_player;

    target    = &g_Battle.target;
    index     = battler_index & BYTE_MASK;
    is_player = BATTLER_IS_PLAYER(index);
    /* FAKE: block boundary keeps the target record relative to the target base; pure C best 83 rows. */
    FAKE_ORDER_FENCE();
    saved_target = *target;
    saved_record = g_Battle.target_record;
    if (is_player) {
        g_Battle.target        = battler_index;
        g_Battle.target_record = &g_Game.members[index].u.turn;
        g_BattleCalcStats[0]   = g_Game.members[index].chr.stats;
    } else {
        s32    enemy;
        Stats* stats;

        g_Battle.target_record = &ENEMY_COMBATANT(index).turn;
        enemy                  = index - BATTLE_PARTY_CHARACTERS_COUNT;
        stats                  = &g_BattleEnemyBattlers[enemy].stats;
        g_Battle.target        = battler_index;
        g_BattleCalcStats[0]   = *stats;
    }
    if (Battle_AddAbilityStat(stat_index & BYTE_MASK) != 0) {
        g_Battle.target        = saved_target;
        g_Battle.target_record = saved_record;
        return 0;
    }
    g_Battle.target        = saved_target;
    g_Battle.target_record = saved_record;
    return 1;
}

/* Tries the stat change of variant effect_mode on the target and queues a 0x48 effect for the
 * current task with that variant, or variant 8 when the change misses. */
/* func_800AEEC8 */
MATCH void Battle_QueueModeEffect(s32 effect_mode, u8 target_slot) {
    u8 mode;
    u8 stat_index;
    u8 slot;
    mode = effect_mode;
    slot = target_slot;
    if (g_Battle.target_selector & BATTLE_TARGET_ENEMY_SIDE) {
        stat_index = g_BattleStatChangeStats[effect_mode & 3];
        slot       = target_slot + 3;
    } else {
        stat_index = g_BattleStatChangeStats[effect_mode & 3];
    }
    if ((u8)Battle_TryStatChange(stat_index, slot) == 0) {
        mode = 8;
    }
    slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 0x48);
    g_BattleEffects[slot].target.party = SELF(PartyMember);
    g_BattleEffects[slot].pick.vars    = mode;
    g_BattleEffects[slot].arg.count    = 1;
    g_BattleEffects[slot].timer        = 0;
}

/* Party scripts depend on facing. Only enemy scripts receive the payload. */
/* func_800AEF98 */
MATCH void Battle_SelectActiveBattlerScript(s32 step, s32 payload) {
    PartyMember* work;
    void*        saved;
    u32          type;

    work  = g_BattleEffectBattler;
    saved = SELF(void);
    type  = g_Battle.active_battler;
    SELF_SET(work);
    if (type < 3u) {
        u32 facing = work->facing;

        Script_Select(step + facing);
    } else {
        Battle_RequestScriptAsEnemyActor(type, payload & BYTE_MASK);
    }
    SELF_SET(saved);
}

/* func_800AF014 */
MATCH static void Battle_DrawScreenGradient(void) {
    POLY_G4* prim;

    prim = GFX_CURSOR(POLY_G4);
    SetPolyG4(prim);
    if (g_BattleEffectBattler->facing & 0x1) {
        setXY4(prim, HOOK_VIEWPORT_LEFT(), 0, HOOK_VIEWPORT_RIGHT() - 1, 0, HOOK_VIEWPORT_LEFT(), 239,
               HOOK_VIEWPORT_RIGHT() - 1, 239);
    } else {
        prim->x2 = HOOK_VIEWPORT_RIGHT() - 1;
        prim->y1 = 0;
        setXY0(prim, HOOK_VIEWPORT_RIGHT() - 1, 0);
        prim->x3 = HOOK_VIEWPORT_LEFT();
        prim->x1 = HOOK_VIEWPORT_LEFT();
        prim->y3 = 239;
        prim->y2 = 239;
    }
    prim->r3 = 32;
    prim->r0 = 32;
    prim->g3 = 32;
    prim->g0 = 32;
    prim->b3 = 32;
    prim->b0 = 32;
    prim->r2 = GFX_COLOR_NEUTRAL;
    prim->r1 = GFX_COLOR_NEUTRAL;
    prim->g2 = GFX_COLOR_NEUTRAL;
    prim->g1 = GFX_COLOR_NEUTRAL;
    prim->b2 = GFX_COLOR_NEUTRAL;
    prim->b1 = GFX_COLOR_NEUTRAL;
    GFX_AddPrim(GFX_LAYER_BACKDROP, sizeof(POLY_G4));
}

/* Depth-sorts and links `count` primitives of `size` bytes into the battle cell at `(pos_x, pos_y)` with layer bias `seed`, or rolls back `g_GfxPrimCursor` when out of cell or arena bounds. */
/* func_800AF0F8 */
MATCH void Battle_CellAddPrims(s32 pos_x, s32 pos_y, s32* values, u8* base, u8 count, u8 size, u8 seed) {
    u8*    cursor;
    u8*    next;
    P_TAG* packet;
    u8*    address;
    u8*    limit;
    u32    addend;
    u32    adjust;
    u32    stride;
    u32    claim;
    u32    entry;
    u32    best;
    u32    cell;
    u32    total;
    u32    buffer;
    s32    tile_x;
    s32    tile_y;
    u32    frac_x;

    tile_x = FIX_INT(pos_x) - g_AreaTileOriginX;
    frac_x = pos_x & HALF_MASK;
    /* FAKE: keeps tile_x ahead of tile_y without raising its ref count above seed; pure C best 4 rows. */
    FAKE_BARRIER();
    tile_y = FIX_INT(pos_y) - g_AreaTileOriginY;
    if (frac_x) {
        tile_y += 1;
    }
    cell = tile_x;
    cell += tile_y;
    addend = seed & BYTE_MASK;
    if (pos_y & HALF_MASK) {
        adjust = addend + 1;
        total  = cell + adjust;
    } else {
        total = cell + addend;
    }
    if ((u32)total >= 0x38) {
        g_GfxPrimCursor -= size * count;
    } else {
        stride = size & BYTE_MASK;
        cursor = g_GfxPrimCursor;
        buffer = g_GfxBufferIndex;
        limit  = MEM_PTR(u8, buffer * 0x9000 + PRIM_ARENA_BASE);
        next   = cursor + stride;
        if (next < limit) {
            for (claim = 0; claim < (count & BYTE_MASK); claim++) {
                best = 0;
                for (entry = 0; entry < (count & BYTE_MASK); entry++) {
                    if (values[best] < values[entry]) {
                        best = entry;
                    }
                }
                if (values[best] != 0) {
                    values[best] = 0;
                    address      = base + best * (size & BYTE_MASK);
                    packet       = g_AreaCellPacketLists[total][buffer + 4].tail;
                    setaddr(packet, address);
                    g_AreaCellPacketLists[total][buffer + 4].tail = (P_TAG*)address;
                }
            }
        } else {
            g_GfxPrimCursor -= count * stride;
        }
    }
}

/* func_800AF2B4 */
MATCH void Battle_MoveRangeToward(BattleRange* target, s32 step) {
    BattleRange* work;
    BattleRange* store;
    s16          out[BATTLE_SVECTOR_HALFWORD_COUNT];
    s32          vec[BATTLE_RANGE_VECTOR_WORDS];
    s32          amount;

    work   = SELF(BattleRange);
    vec[0] = (target->range_x - work->range_x) >> 9;
    vec[1] = (target->range_y - work->range_y) >> 9;
    vec[2] = ((s16)target->z_span - (s16)work->z_span) >> 1;
    VectorNormalS((VECTOR*)vec, (SVECTOR*)out);
    amount = (s16)step;
    store  = SELF(BattleRange);
    store->range_x += (out[0] * amount) >> 3;
    store->range_y += (out[1] * amount) >> 3;
    store->z_span += (out[2] * amount) >> 11;
}

/* func_800AF3A0 */
MATCH void Battle_StepRangeToward(VECTOR pos, s16 step) {
    BattleRange* work;
    BattleRange* store;
    SVECTOR      normal;
    s32          vec[BATTLE_AXIS_COUNT];

    work   = SELF(BattleRange);
    vec[0] = (work->range_x >> 9) - AREA_CELL_ORIGIN;
    vec[1] = (work->range_y >> 9) - AREA_CELL_ORIGIN;
    vec[2] = ((s16)work->z_span) >> 1;
    pos.vx -= vec[0];
    pos.vy -= vec[1];
    pos.vz -= vec[2];
    VectorNormalS(&pos, &normal);

    store = SELF(BattleRange);
    store->range_x += ((normal.vx * step) >> 3);
    store->range_y += ((normal.vy * step) >> 3);
    store->z_span += ((normal.vz * step) >> 11);
}

/* func_800AF4A0 */
MATCH s32 Battle_StepRangeTowardOffset(BattleRange* target, s32 step, s32 angle_offset) {
    BattleRange* work;
    s32          angle;

    work  = SELF(BattleRange);
    angle = (ratan2(target->range_y - work->range_y, target->range_x - work->range_x) + angle_offset) & ANGLE_MASK;
    SELF(BattleRange)->range_x += FIXED_MUL(rcos(angle), step);
    SELF(BattleRange)->range_y += FIXED_MUL(rsin(angle), step);
    return angle;
}

/* func_800AF550 */
MATCH static s32 Battle_RangeStepToward(s32 target_x, s32 target_y, s32 step, s32 angle_offset) {
    BattleRange* work;
    s32          angle;

    work  = SELF(BattleRange);
    angle = ratan2(target_y - work->range_y, target_x - work->range_x) + angle_offset;
    angle &= ANGLE_MASK;
    /* The scratchpad cell is re-read for each step: the GTE calls can replace
     * the work pointer, so retail reloads it per access. */
    SELF(BattleRange)->range_x += FIXED_MUL(rcos(angle), step);
    SELF(BattleRange)->range_y += FIXED_MUL(rsin(angle), step);
    return angle;
}

/* func_800AF5FC */
MATCH s32 Battle_IsInRangeDepth(BattleRange* target, u32 extent) {
    BattleRange* work;
    u32          half_value;
    u32          span;
    u32          first;
    u32          second;

    work       = SELF(BattleRange);
    span       = (work->z_span + (extent >> 9)) - target->z_span;
    half_value = extent >> 1;
    first      = work->range_x + half_value - target->range_x;
    second     = work->range_y + half_value - target->range_y;
    if (extent >= first && extent >= second && (extent >> 8) >= (span & HALF_MASK)) {
        return 1;
    }
    return 0;
}

/* func_800AF66C */
MATCH u32 Battle_IsInRange(BattleRange* range, u32 extent) {
    u32          half_value;
    BattleRange* work;
    u32          first;
    u32          second;

    half_value = extent >> 1;
    work       = SELF(BattleRange);
    first      = work->range_x + half_value - range->range_x;
    second     = work->range_y + half_value - range->range_y;
    if (extent >= first && extent >= second)
        return 1;
    return 0;
}

/* func_800AF6B8 */
MATCH u32 Battle_IsPointInRangeDepth(u32 axis_34_bound, u32 axis_38_bound, s32 packed_span, u32 extent) {
    BattleRange* work;
    u32          half_value;
    u32          span;
    u32          first;
    u32          second;

    work       = SELF(BattleRange);
    span       = (work->z_span + (extent >> 9)) - (packed_span >> 16);
    half_value = extent >> 1;
    first      = work->range_x + half_value - axis_34_bound;
    second     = work->range_y + half_value - axis_38_bound;
    if (extent >= first && extent >= second && (extent >> 8) >= (span & HALF_MASK)) {
        return 1;
    }
    return 0;
}

/* func_800AF720 */
MATCH u32 Battle_IsPointInRange(u32 start, u32 end, u32 value) {
    BattleRange* work;
    u32          half_value;
    u32          first;
    u32          second;

    half_value = value >> 1;
    work       = SELF(BattleRange);
    first      = work->range_x + half_value - start;
    second     = work->range_y + half_value - end;
    if (value >= first && value >= second) {
        return 1;
    }
    return 0;
}

/* func_800AF764 */
MATCH void Battle_ProjectRange(void) {
    SVECTOR      vec;
    s32          flags[BATTLE_GTE_FLAG_COUNT];
    TILE_1*      prim;
    BattleRange* work;
    BattleRange* store;

    work   = SELF(BattleRange);
    vec.vx = (work->range_x >> 9) - AREA_CELL_ORIGIN;
    prim   = GFX_CURSOR(TILE_1);
    vec.vy = (work->range_y >> 9) - AREA_CELL_ORIGIN;
    vec.vz = -((s16)work->z_span / 2);
    SetTile1(prim);
    RotTransPers(&vec, (s32*)&prim->x0, &flags[0], &flags[1]);
    store           = SELF(BattleRange);
    store->screen_x = prim->x0;
    store->screen_y = prim->y0;
}

/* func_800AF814 */
MATCH void Battle_FadePoisonedBattler(u32 battler_index) {
    u8  index;
    u32 record_offset;

    index = battler_index & BYTE_MASK;
    if (Battle_SlotIsBlocked(index) & BYTE_MASK) {
        return;
    }
    if (index < 3) {
        record_offset = index * sizeof(PartyMember);
        if (!HAS_STATUS(g_Game.members[index], STATUS_POISONED)) {
            return;
        }
        GFX_PaletteAllocFade(&g_Game.members[index], -6, -0xA, 0, 0);
    } else {
        record_offset = (index - 3) * sizeof(EnemyBattler);
        if ((ENEMY_COMBATANT(index).status & STATUS_POISONED) == 0) {
            return;
        }
        GFX_PaletteAllocFade(&ENEMY_COMBATANT(index), -6, -0xA, 0, 0);
    }
}

/* func_800AF8F0 */
MATCH void Battle_SetCellPaletteStp(PartyMember* member) {
    PaletteOwner* record = PALETTE_OWNER(member);
    u8            index;
    u32           quotient;
    u32           remainder;
    u8            base;
    u32           product;
    u32           dividend;
    u32           divisor;
    u32           i;
    u8*           clut;

    index     = record->palette_type;
    dividend  = record->saved_byte;
    Seam_OnZeroEntry(s_BattleCellRowDivisor, index, BATTLE_CELL_PALETTE_TYPE_COUNT, return);
    divisor   = s_BattleCellRowDivisor[index];
    quotient  = dividend / divisor;
    remainder = dividend % divisor;
    base      = quotient;
    product   = s_BattleCellRowScale[index] * remainder;
    if (record->flags & 0x4) {
        base = quotient + 0x10;
    }
    for (i = 1; i < (s_BattleCellRowCount[record->palette_type] << 4); i++) {
        clut = (u8*)g_GraphicsPaletteDest + ((base & BYTE_MASK) << 9);
        *(u16*)(clut + ((product & BYTE_MASK) + i) * 2) |= PSX_COLOR_STP_BIT;
    }
    g_GfxPalettePending = 1;
}

/* func_800AF9D4 */
MATCH static void Battle_ClearCellPaletteStp(PaletteOwner* record) {
    u8  index;
    u32 quotient;
    u32 remainder;
    u8  base;
    u32 product;
    u32 dividend;
    u32 divisor;
    u32 i;
    u8* clut;

    index     = record->palette_type;
    dividend  = record->saved_byte;
    Seam_OnZeroEntry(s_BattleCellRowDivisor, index, BATTLE_CELL_PALETTE_TYPE_COUNT, return);
    divisor   = s_BattleCellRowDivisor[index];
    quotient  = dividend / divisor;
    remainder = dividend % divisor;
    base      = quotient;
    product   = s_BattleCellRowScale[index] * remainder;
    if (record->flags & 0x4) {
        base = quotient + 0x10;
    }
    for (i = 1; i < (s_BattleCellRowCount[record->palette_type] << 4); i++) {
        clut = (u8*)g_GraphicsPaletteDest + ((base & BYTE_MASK) << 9);
        *(u16*)(clut + ((product & BYTE_MASK) + i) * 2) &= ~PSX_COLOR_STP_BIT;
    }
    g_GfxPalettePending = 1;
}

/* func_800AFAB8 */
MATCH void Battle_ClearCellPaletteEntry(void* owner) {
    PaletteOwner* record = PALETTE_OWNER(owner);
    u8            slot;
    /* FAKE: retail keeps the frame index in v1. */
    FAKE_REG(u32, index, "v1");
    /* FAKE: retail keeps the divisor in v0. */
    FAKE_REG(u32, divisor, "v0");
    /* FAKE: retail keeps the quotient in a3. */
    FAKE_REG(u32, quotient, "a3");
    u8            flags;
    u8            scale;
    u32           remainder;
    u32           row;
    s32           product;
    volatile u16* clut;

    slot      = record->palette_type;
    index     = record->saved_byte;
    Seam_OnZeroEntry(s_BattleCellRowDivisor, slot, BATTLE_CELL_PALETTE_TYPE_COUNT, return);
    divisor   = s_BattleCellRowDivisor[slot];
    quotient  = index / divisor;
    remainder = index % divisor;
    flags     = record->flags;
    scale     = s_BattleCellRowScale[slot];
    product   = scale * remainder;
    row       = quotient;
    if (flags & 0x4) {
        row = quotient + 0x10;
    }
    clut                               = g_GraphicsPaletteDest + ((row & BYTE_MASK) << 8);
    clut[(product & BYTE_MASK) + 0x1F] = 0;
    g_GfxPalettePending                = 1;
}

/* func_800AFB48 */
MATCH u32 Battle_CopyCellPalette(PartyMember* battler) {
    u8  index;
    u32 quotient;
    u32 remainder;
    u8  base;
    u32 product;
    u32 dividend;
    u32 divisor;
    u32 i;
    u8* clut;

    index     = battler->palette_8bit;
    dividend  = battler->clut_select;
    Seam_OnZeroEntry(s_BattleCellRowDivisor, index, BATTLE_CELL_PALETTE_TYPE_COUNT, return 0);
    divisor   = s_BattleCellRowDivisor[index];
    quotient  = dividend / divisor;
    remainder = dividend % divisor;
    base      = quotient;
    product   = s_BattleCellRowScale[index] * remainder;
    if (battler->active_flags & 0x4) {
        base = quotient + 0x10;
    }
    for (i = 0; i < (s_BattleCellRowCount[battler->palette_8bit] << 4); i++) {
        clut                                          = (u8*)g_GraphicsPaletteDest + ((base & BYTE_MASK) << 9);
        g_AreaPaletteCopy[AREA_PALETTE_BMAGIC_ROW][i] = *(u16*)(clut + ((product & BYTE_MASK) + i) * 2);
    }
    g_GfxPalettePending = 1;
    return (s_BattleCellRowDivisor[battler->palette_8bit] * 2) & 0xFE;
}

/* func_800AFC54 */
MATCH void Battle_CopyPalette(void) {
    u32        i;
    u16*       dest;
    const u16* src;

    i    = 0u;
    dest = g_AreaPaletteCopy[2];
    src  = g_AreaPaletteArena[2];
    do {
        *dest++ = *src++;
        i++;
    } while (i < 256u);
    g_GfxPalettePending = 1u;
}

/* publishes the active battler's work record for the pending-action update: local battlers (type under 3)
 * take their 0x140-byte record and queue the two effect bytes; enemy battlers queue the base halfword, or hand the
 * record's byte (doubled, tagged 0x600) to the selection-voice step.
 */
/* func_800AFC98 */
MATCH void Battle_PlayActiveBattlerSE(s32 effect_0, s32 effect_1) {
    u32 type;

    u8  sel;
    s32 test;
    u16 other;

    type  = g_Battle.active_battler;
    sel   = effect_0;
    other = effect_1;
    if (type < 3u) {
        g_GameState = &g_Game.members[type];
        test        = sel & BYTE_MASK;
        if (test != 0) {
            Battle_PlayEffectSE((effect_0 + 1) & BYTE_MASK);
        }
        if ((u8)other != 0u) {
            Battle_PlayEffectSE((u8)other);
        }
    } else if (BATTLE_IS_SCRIPTED()) {
        Battle_PlayEnemySE(*ENEMY_COMBATANT(type).sound_ids);
    } else {
        SND_SEQueueSelection((ENEMY_COMBATANT(type).type * 2u) | 0x600u);
    }
}

/* Averages the x, y and vertical span of the living battlers (the enemies in
 * the enemy-side mask, otherwise the three party slots) into the camera work
 * record. */
/* func_800AFD9C */
MATCH void Battle_CenterCamera(void) {
    s32          i;
    s32          count;
    s32          sum_x;
    s32          sum_y;
    s32          sum_span;
    u8           flags;
    PartyMember* work;

    count    = 0;
    sum_span = 0;
    sum_y    = 0;
    sum_x    = 0;
    flags    = g_Battle.target_selector;
    if ((flags & BATTLE_TARGET_BOTH_SIDES) != BATTLE_TARGET_BOTH_SIDES) {
        if (flags & BATTLE_TARGET_ENEMY_SIDE) {
            for (i = 0; i < ENCOUNTER_ENEMY_COUNT; i++) {
                if (Battle_SlotIsBlocked((i + BATTLE_PARTY_CHARACTERS_COUNT) & BYTE_MASK) == 0) {
                    count++;
                    sum_x += g_BattleEnemyBattlers[i].pos.x.fixed >> 9;
                    sum_y += g_BattleEnemyBattlers[i].pos.y.fixed >> 9;
                    sum_span += COORD_INT(g_BattleEnemyBattlers[i].pos.z);
                }
            }
        } else {
            for (i = 0; i < BATTLE_PARTY_CHARACTERS_COUNT; i++) {
                if (Battle_SlotIsBlocked(i & BYTE_MASK) == 0) {
                    count++;
                    sum_x += g_Game.members[i].pos.x.fixed >> 9;
                    sum_y += g_Game.members[i].pos.y.fixed >> 9;
                    sum_span += COORD_INT(g_Game.members[i].pos.z);
                }
            }
        }
        work                   = SELF(PartyMember);
        work->pos.x.fixed      = Seam_SafeDiv(sum_x, count) << 9;
        work->pos.y.fixed      = Seam_SafeDiv(sum_y, count) << 9;
        COORD_INT(work->pos.z) = Seam_SafeDiv(sum_span, count);
    }
}

/* func_800AFF98 */
MATCH u8 Battle_SelectStepRule(void) {
    BATTLE_BATTLER_STEP_RULE(g_BattleDragonStepRules, g_BattlePlayerStepRules, (&ENCOUNTER_ENEMIES[0].script_args[2]));
}

/* D_800B6C28 */
u8 s_BattleCellRowCount[BATTLE_CELL_PALETTE_TYPE_COUNT]   = {0x01, 0x10, 0x02, 0x04, 0x08, 0x00, 0x00, 0x00};
/* D_800B6C30 */
u8 s_BattleCellRowDivisor[BATTLE_CELL_PALETTE_TYPE_COUNT] = {0x10, 0x01, 0x08, 0x04, 0x02, 0x00, 0x00, 0x00};
/* D_800B6C38 */
u8 s_BattleCellRowScale[BATTLE_CELL_PALETTE_TYPE_COUNT]   = {0x10, 0x00, 0x20, 0x40, 0x80, 0x00, 0x00, 0x00};
/* D_800B6C40 */
u8 g_BattlePlayerStepRules[BATTLE_PLAYER_STEP_RULE_COUNT] = {0x0D, 0x26, 0x19, 0x0A, 0x0A, 0x04,
                                                             0x23, 0x12, 0x0B, 0x0A, 0x20, 0x00};
/* D_800B6C4C */
u8 g_BattleDragonStepRules[BATTLE_DRAGON_STEP_RULE_COUNT] = {0x21, 0x16, 0x10, 0x2A, 0x12, 0x16, 0x21, 0x12, 0x12, 0x21,
                                                             0x00, 0x08, 0x10, 0x2A, 0x11, 0x0D, 0x0D, 0x11, 0x11, 0x00,
                                                             0x00, 0x0F, 0x0F, 0x0C, 0x0C, 0x00, 0x00, 0x00};
