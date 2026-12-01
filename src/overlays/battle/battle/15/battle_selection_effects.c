/* The selection effects and the action effects. */
#include "battle_15.h"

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
MATCH void Battle_AllocActionEffect(u16 selection, u32 payload) {
    u8* steps;
    u32 slot;

    g_Battle.action_id                   = selection;
    steps                                = g_BattleItemSelectionRows[(selection >> 8) & BYTE_MASK];
    slot                                 = Battle_AllocEffect(2, steps[selection & BYTE_MASK]) & BYTE_MASK;
    g_BattleEffects[slot].target.address = payload;
}

/* Selection record at 0x800B65F8: a u16 id followed by the handler word. */

MATCH void func_800AE2D4(u32 selection) {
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
MATCH void Battle_RunEffectMode(void) {
    g_BattleEffectActorModeHandlers[SELF(PartyMember)->header.mode]();
}

/* Starts the battle screen fade. */
/* func_800AE390 */
MATCH static void Battle_StartScreenFade_800AE390(void) {
    PartyMember* work;

    SELF(PartyMember)->arg.count = 0;
    work                         = SELF(PartyMember);
    work->header.mode            = (work->header.mode + 1);
}

MATCH static void func_800AE3C0(void) {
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
MATCH static void func_800AE438(void) {
    volatile u8* sp_byte;

    if (g_Battle.flags & BATTLE_STATE_EFFECT_PLAYING) {
        sp_byte    = *(u8**)(SP(0x44u));
        sp_byte[1] = sp_byte[1] + 1;
    }
}

MATCH static void func_800AE474(void) {
    PartyMember* work;

    work = SELF(PartyMember);
    work->arg.count++;
    if (work->arg.count == 0) {
        Effect_Reset();
    }
    /* Reload: work does not survive the cue call. */
    Area_PaletteUpdateTint((s8)SELF(PartyMember)->arg.count);
}

MATCH void func_800AE4D0(void) {
    BattleRunHandlerQuad(3);
}

MATCH static void func_800AE574(void) {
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
    third->work[1] = -0xE;
    /* FAKE: holds the work store ahead of the field reloads. */
    FAKE_BARRIER();
    height = third->screen_x.value;
    next   = third->timer;
    /* FAKE: holds the drop-byte load ahead of the base-halfword load. */
    FAKE_BARRIER();
    base             = third->screen_y.value;
    third->arg.count = 0;
    height -= 24;
    FIELD(u16, third, 0x2E) = height;
    flag                    = SELF(PartyMember);
    base -= next;
    FIELD(u16, third, 0x30) = base;
    flag->timer             = 1;

    last              = SELF(PartyMember);
    last->header.mode = (last->header.mode + 1);
}

MATCH static void func_800AE640(void) {
    /* FAKE: Pin the battle work pointer to $a0; clean C left
     * the long-lived pointer in $a1 while $a0 stayed free. */
    FAKE_REG(u8*, work, "a0");
    u8  step;
    u8* tail;
    u32 counter;
    u16 sum;
    u8  count;

    work = SELF_BYTES;
    if (((PartyMember*)work)->timer < 8) {
        ((PartyMember*)work)->timer++;
        work = SELF_BYTES;
    }
    step                                 = ((PartyMember*)work)->arg.count + 1;
    counter                              = ((PartyMember*)work)->work[1] + 2;
    sum                                  = ((PartyMember*)work)->screen_y.value + counter;
    ((PartyMember*)work)->arg.count      = step;
    ((PartyMember*)work)->work[1]        = counter;
    ((PartyMember*)work)->screen_y.value = sum;
    if (step == 12) {
        tail                              = SELF_BYTES;
        count                             = ((PartyMember*)tail)->header.mode;
        ((PartyMember*)tail)->work[1]     = -6;
        ((PartyMember*)tail)->header.mode = count + 1;
    }
}

MATCH static void func_800AE6C8(void) {
    s32          value;
    u8           counter;
    u16          total;
    BattleRange* work;

    work            = SELF(BattleRange);
    counter         = work->unk_09[0] + 1;
    value           = work->unk_10 + 2;
    total           = work->unk_30 + value;
    work->unk_09[0] = counter;
    work->unk_10    = value;
    work->unk_30    = total;
    if (counter == 16) {
        SELF(PartyMember)->header.mode++;
    }
}

/* EXE-side pointer to the shared battle state record. */

MATCH static void func_800AE728(void) {
    PartyMember* work;
    u8           next;

    work            = SELF(PartyMember);
    next            = work->arg.count + 1;
    work->arg.count = next;
    if (next == 0x1C) {
        g_BattleEffectBattler->param.tick--;
        Effect_Reset();
    }
}

MATCH void func_800AE788(void) {
    BattleRunHandlerQuad(7);
}

MATCH static void func_800AE82C(void) {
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
        slot   = member->param.tick;
        if (slot < BATTLE_PARTY_CHARACTERS_COUNT) {
            member->pos.x.fixed = g_Game.members[slot].pos.x.fixed;
            member->pos.y.fixed = g_Game.members[member->param.tick].pos.y.fixed;
            value               = g_Game.members[member->param.tick].pos.z.fixed;
        } else {
            member->pos.x.fixed = ENEMY_COMBATANT(member->param.tick).pos.x.fixed;
            member->pos.y.fixed = ENEMY_COMBATANT(member->param.tick).pos.y.fixed;
            value               = ENEMY_COMBATANT(member->param.tick).pos.z.fixed;
        }
        member->pos.z.fixed = value;
        Battle_ProjectRange();
        task            = SELF(PartyMember);
        task->work[1]   = -0xE;
        task->arg.count = 0;
        task->screen_x.value -= 0x18;
        task->screen_y.value -= task->timer;
        SELF(PartyMember)->timer = 1;
        SELF(PartyMember)->header.mode += 1;
    }
}

#include "common/geometry.h"

/* The panel geometry the draw code reads: the origin x and y place the quad
 * on screen and the height is the quad's row count. */
typedef struct BattlePanelGeometry {
    u8      pad_00[0x0A];
    u8      height;
    u8      pad_0B[0x23];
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
MATCH void func_800AE9C4(u8 texture_index) {
    POLY_FT4*            prim;
    u32                  tex_offset;
    s32                  mode;
    BattlePanelGeometry* panel;
    /* The second quad reads the work record again, the way the retail code does. */
    BattlePanelGeometry* panel2;

    mode = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_AddDitheredDrawMode(GFX_LAYER_EFFECT_FRONT, mode);
    prim = (POLY_FT4*)g_GfxPrimCursor;
    SetPolyFT4(prim);
    panel = SELF(BattlePanelGeometry);
    setXY4(prim, panel->origin.x + 1, panel->origin.y + 1, panel->origin.x + 49, panel->origin.y + 1, panel->origin.x + 1, panel->origin.y + (panel->height + 1), panel->origin.x + 0x31,
           panel->origin.y + (panel->height + 1));
    prim->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, BATTLE_PANEL_TPAGE_X, BATTLE_PANEL_TPAGE_Y);
    setClut(prim, BATTLE_PANEL_CLUT_X, BATTLE_PANEL_CLUT_Y);
    /* The texture entry is read through the table symbol at every use: the retail
     * code materializes the table address again for each access. */
    tex_offset = texture_index * BATTLE_PANEL_TEX_STRIDE;
    setUV4(prim, ((Vec2U16*)&g_BattlePanelUV[tex_offset])->x, ((Vec2U16*)&g_BattlePanelUV[tex_offset])->y, ((Vec2U16*)&g_BattlePanelUV[tex_offset])->x + BATTLE_PANEL_WIDTH,
           ((Vec2U16*)&g_BattlePanelUV[tex_offset])->y, ((Vec2U16*)&g_BattlePanelUV[tex_offset])->x, SELF(BattlePanelGeometry)->height + ((Vec2U16*)&g_BattlePanelUV[tex_offset])->y,
           ((Vec2U16*)&g_BattlePanelUV[tex_offset])->x + BATTLE_PANEL_WIDTH, SELF(BattlePanelGeometry)->height + ((Vec2U16*)&g_BattlePanelUV[tex_offset])->y);
    setRGB0(prim, 1, 1, 1);
    GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(POLY_FT4));
    prim = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    panel2 = SELF(BattlePanelGeometry);
    setXY4(prim, panel2->origin.x, panel2->origin.y, panel2->origin.x + BATTLE_PANEL_WIDTH, panel2->origin.y, panel2->origin.x, panel2->origin.y + panel2->height,
           panel2->origin.x + BATTLE_PANEL_WIDTH, panel2->origin.y + panel2->height);
    prim->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, BATTLE_PANEL_TPAGE_X, BATTLE_PANEL_TPAGE_Y);
    setClut(prim, BATTLE_PANEL_CLUT_X, BATTLE_PANEL_CLUT_Y);
    /* The second texture block reads the work record again for its last row, the
     * way the retail code reloads the scratchpad work pointer there. */
    setUV4(prim, ((Vec2U16*)&g_BattlePanelUV[tex_offset])->x, ((Vec2U16*)&g_BattlePanelUV[tex_offset])->y, ((Vec2U16*)&g_BattlePanelUV[tex_offset])->x + BATTLE_PANEL_WIDTH,
           ((Vec2U16*)&g_BattlePanelUV[tex_offset])->y, ((Vec2U16*)&g_BattlePanelUV[tex_offset])->x, SELF(BattlePanelGeometry)->height + ((Vec2U16*)&g_BattlePanelUV[tex_offset])->y,
           ((Vec2U16*)&g_BattlePanelUV[tex_offset])->x + BATTLE_PANEL_WIDTH, SELF(BattlePanelGeometry)->height + ((Vec2U16*)&g_BattlePanelUV[tex_offset])->y);
    setRGB0(prim, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL);
    GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(POLY_FT4));
}
