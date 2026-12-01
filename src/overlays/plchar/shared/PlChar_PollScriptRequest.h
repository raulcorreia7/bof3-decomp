/* Answers the character's script request once ready. */
MATCH static void PlChar_PollScriptRequest(void) {
    if (SELF(Actor)->option_flags != 0) {
        if (Script_AnimStepOnce() & BYTE_MASK) {
            Script_Request(SELF(Actor)->direction);
            SELF(Actor)->option_flags = 0;
        }
    } else if ((Script_AnimStepOnce() & BYTE_MASK) && (g_SpawnedActors[SELF(Actor)->param.actor_slot].header.flags == 0)) {
        SELF(Actor)->rotation              = 0;
        g_Game.current->u.field.mode.value = 0;
    }
}
