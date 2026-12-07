/* Clears the actor velocity words and sets the game overlay byte to 3. */
/* func_801F5108 (area104), func_801F564C (area121) */
MATCH static void Area_ActorStopMoving(void) {
    Actor* work;

    g_Game.current->u.field.counter.unsigned_value = 3;
    work                                           = SELF(Actor);
    g_AreaCameraSpeed                              = 0;
    g_AreaCameraHeightDelta                        = 0;
    work->vel.x                                    = 0;
    work->vel.y                                    = 0;
    work->vel.z                                    = 0;
}

/* Turns the task facing by the held pad direction: down reverses it, right steps it forward and left steps it back, then it is kept to the eight facings. Returns 0 when no direction is held. */
/* func_801F5140 (area104/14), func_801F5684 (area121/14) */
MATCH static bool Area_ActorTurnByPad(void) {
    if (g_PadStates[0].held & PADLdown) {
        SELF(Actor)->direction ^= 4;
    } else if (g_PadStates[0].held & PADLright) {
        SELF(Actor)->direction++;
    } else if (g_PadStates[0].held & PADLleft) {
        SELF(Actor)->direction--;
    } else if (!(g_PadStates[0].held & PADLup)) {
        return 0;
    }
    SELF(Actor)->direction &= 7;
    return 1;
}

/* Sets the panel step counter to 4 while the run button (WORLD_INPUT_RUN) is held within 0x40 of the actor, and back to 3 otherwise. */
/* func_801F51F0 (area104), func_801F5734 (area121) */
MATCH static void Area_UpdatePanelRun(void) {
    if ((g_PadStates[0].held & g_InputMasks[WORLD_INPUT_RUN]) && SELF(Actor)->param.value < 0x40) {
        g_Game.current->u.field.counter.unsigned_value = 4;
    } else {
        g_Game.current->u.field.counter.unsigned_value = 3;
    }
}

/* Steps the press-and-hold gauge at g_Self +0x0B, 0 to 0x40, while the re-arm timer at +0x0A is spent: the masked input WORLD_INPUT_RUN held against g_PadStates[0].held raises the gauge by 1 per frame (a full 0x40 re-arms the timer to 0x1E), releasing lowers it by a level step of 1, 2 or 3, halved per parity when the state byte at +0x02 is set; the stored value is clamped to the 0..0x40 range. */
/* func_801F5254 (area104/14), func_801F5798 (area121/14) */
MATCH static void Area_UpdateRunGauge(void) {
    Actor* w;
    s8     clamped;
    s8     stored;
    u32    step;
    u8     timer;
    u8     held;
    u8     level;

    timer = SELF(Actor)->counter;

    if (timer != 0) {
        SELF(Actor)->counter = timer - 1;
    }

    if (SELF(Actor)->counter == 0) {
        if (g_PadStates[0].held & g_InputMasks[WORLD_INPUT_RUN]) {
            held = SELF(Actor)->param.value;
            if (held < 0x40U) {
                SELF(Actor)->param.value = held + 1;
            }

            if (SELF(Actor)->param.value == 0x40) {
                SELF(Actor)->counter = 0x1E;
            }
        } else {
            level = SELF(Actor)->param.value;
            if (level != 0) {
                if (level >= 0x31U) {
                    step = 3;
                } else {
                    step = 1;
                    if (level >= 0x21U) {
                        step = 2;
                    }
                }

                if (SELF(Actor)->header.step != 0) {
                    SELF(Actor)->param.value -= step >> 1;
                    if (g_FrameCount & 1) {
                        SELF(Actor)->param.value -= step & 1;
                    }
                } else {
                    SELF(Actor)->param.value -= step;
                }
            }
        }

        w       = SELF(Actor);
        clamped = (s8)w->param.value;
        if (clamped >= 0) {
            stored = 0x40;
            if (clamped < 0x41) {
                stored = clamped;
            }
        } else {
            stored = 0;
        }
        w->param.value = (u8)stored;
    }
}
