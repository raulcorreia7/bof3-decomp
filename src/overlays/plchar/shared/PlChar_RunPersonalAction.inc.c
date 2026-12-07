/* Runs the personal action's target step. Check every including image after changes. */
/* Each image defines CHAR_CELL_PROBE as its map-cell probe and CHAR_PERSONAL_ACTION_HAS_CUE for its action's cue. */

/* func_801CE7B8 (plp349, plp678), func_801CE9D4 (plp467), func_801CEDB4 (plp567), func_801CEFB0 (plp267), func_801CF4E0 (plp034), func_801CF8B4 (plp016), func_801CFADC (plp056), func_801CFCD8 (plp026) */
MATCH void PlChar_RunPersonalAction(void) {
    s32 cell_x;
    s32 cell_y;
    s32 hit;
    s32 x;
    s32 y;
    /* FAKE: retail keeps the slot byte in $s0 and its sign-extended index in $s1; pure C swaps the pair (best 10 of 147 rows differ). */
    FAKE_REG(s8, slot, "s0");

    if (SELF(Actor)->counter != 0) {
        SELF(Actor)->counter--;
        if (SELF(Actor)->counter == 0) {
            if (CHAR_PERSONAL_ACTION_HAS_CUE) {
                /* FAKE: retail reads SND_SEPlay as void(s32). */
                ((void (*)(s32))SND_SEPlay)(SELF(Actor)->script_section + 0x100);
            }
            slot = ((s8 (*)(void))Game_FindRockAhead)();
            if (slot != -1) {
                u8 direction;

                if (CHAR_PERSONAL_ACTION_HAS_CUE) {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 11));
                }
                direction                    = SELF(Actor)->direction;
                g_SpawnedActors[slot].unk_0A = 1;
                g_SpawnedActors[slot].unk_08 = direction;
                if (!CHAR_PERSONAL_ACTION_HAS_CUE) {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 11));
                }
                SELF(Actor)->vars[3] = slot;
                SELF(Actor)->vars[0]++;
            } else {
                x   = SELF(Actor)->pos.x.fixed + g_FacingStepOffsets[SELF(Actor)->direction].x * 2;
                y   = SELF(Actor)->pos.y.fixed + g_FacingStepOffsets[SELF(Actor)->direction].y * 2;
                hit = Actor_FindInRange(x, y, 0);
                if (hit != slot) {
                    g_Actors[hit].interaction_flags |= ACTOR_INTERACTION_PENDING;
                    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 11));
                }
                cell_x = FIX_INT(x);
                cell_y = FIX_INT(y);
                hit    = CHAR_CELL_PROBE(cell_x, cell_y);
                if ((hit & BYTE_MASK) == 0) {
                    if ((x & HALF_MASK) != 0) {
                        hit = CHAR_CELL_PROBE((s16)(cell_x + 1), cell_y);
                    }
                }
                if ((hit & BYTE_MASK) == 0) {
                    if ((y & HALF_MASK) != 0) {
                        CHAR_CELL_PROBE(cell_x, (s16)(cell_y + 1));
                    }
                }
            }
            SELF(Actor)->vars[0]++;
        }
    }
    Script_AnimStepOnce();
}
