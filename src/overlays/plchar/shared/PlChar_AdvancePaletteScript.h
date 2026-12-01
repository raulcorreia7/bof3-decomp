/* Advances the script after staging the palette. Check every including image after changes. */
MATCH static void PlChar_AdvancePaletteScript(void) {
    u8 done;
    u8 state;

    done = 0;
    if (SELF(Actor)->param.value == 1) {
        GFX_PaletteLoad((SELF(Actor)->work[2] << 6) + GAME_PALETTE_STAGE, 0);
        SELF(Actor)->param.value = 2;
    }
    state = SELF(Actor)->param.value;
    if (state != 0) {
        if (state == 2) {
            if (Script_AnimStepOnce() & BYTE_MASK) {
                Script_Select(SELF(Actor)->direction);
                SELF(Actor)->param.value = 3;
            }
        } else {
            Script_AnimStepLoop();
        }
        if (g_GameStateIndex == GAME_REQUEST_IDLE) {
            done = 1;
        }
    } else if (Script_AnimStepOnce() & BYTE_MASK) {
        done = 1;
    }
    if (done & BYTE_MASK) {
        SELF(Actor)->rotation              = 0;
        g_Game.current->u.field.mode.value = 0;
    }
}
