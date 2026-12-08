/* Advances the script after staging the palette. Check every including image after changes. */
/* func_801CE9F4 (plp349), func_801CEA04 (plp678), func_801CEC20 (plp467), func_801CF000 (plp567), func_801CF1FC (plp267), func_801CF71C (plp034), func_801CFB00 (plp016), func_801CFD28 (plp056), func_801CFF24 (plp026) */
MATCH void PlChar_AdvancePaletteScript(void) {
    u8 done;
    u8 state;

    done = 0;
    if (SELF(Actor)->param.value == 1) {
        GFX_PaletteLoad((SELF(Actor)->vars[2] << 6) + GAME_PALETTE_STAGE, 0);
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

/* Starts the character script named by the work record's cue byte once Script_AnimStepOnce reports ready, then advances the work byte at +0x03. */
/* func_801CEB24 (plp349), func_801CEB34 (plp678), func_801CED50 (plp467), func_801CF130 (plp567), func_801CF32C (plp267), func_801CF84C (plp034), func_801CFC30 (plp016), func_801CFE58 (plp056), func_801D0054 (plp026) */
MATCH void PlChar_StartFacingScript(void) {
    if (Script_AnimStepOnce() & BYTE_MASK) {
        Script_Select(SELF(Actor)->direction);
        SELF(Actor)->vars[0]++;
    }
}

/* When the actor slot at the work byte +0x06 is unused (its use flag is clear or its byte +0x01 is set) and the area camera is not moving, clears the slot reference and lowers the work byte +0x03 by 2. */
/* func_801CFC90 (plp016), func_801D00B4 (plp026), func_801CF8AC (plp034), func_801CFEB8 (plp056), func_801CF38C
   (plp267), func_801CEB84 (plp349), func_801CEDB0 (plp467), func_801CF190 (plp567), func_801CEB94 (plp678) */
MATCH void PlChar_ClearSlotRefIfUnused(void) {
    Actor* actor = SELF(Actor);

    if ((g_SpawnedActors[actor->vars[3]].header.flags == 0 || g_SpawnedActors[actor->vars[3]].header.mode == 1) &&
        g_AreaCameraMoving == 0) {
        actor->vars[3] = 0;
        SELF(Actor)->vars[0] -= 2;
    }
}
