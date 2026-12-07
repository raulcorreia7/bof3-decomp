/* Selects the actor script for the current direction; verify both area images. */
/* func_801F33E0 (area096), func_801F3450 (area095) */
MATCH static void Area_StartDirectionalScript(Actor* actor) {
    u8 direction;

    g_ScriptState->move_mode = 1;
    direction                = SELF(Actor)->direction & 7;
    g_ScriptState->flags |= 0x40;
    SELF(Actor)->option_flags |= ACTOR_OPT_ROUTE_LOCKED;
    Script_Select(direction | 8);
    g_ScriptState->steps = 2;
    if (direction == 7) {
        direction = 3;
        Area_MoveActorRoute(g_ScriptState, 3);
    } else {
        direction = 7;
        Area_MoveActorRoute(g_ScriptState, 7);
    }
    SELF(Actor)->direction = direction;
}

/* Turns the actor at the marked cell. */
/* func_801F351C (area095), func_801F34AC (area096) */
MATCH static void Area_TurnAtCell(void) {
    Actor* actor = SELF(Actor);

    if (COORD_INT(actor->pos.y) == 58) {
        switch ((u16)(COORD_INT(actor->pos.x) - 0x40)) {
            case 0:
                actor->direction = FACING_RIGHT;
                Area_StartDirectionalScript(actor);
                return;
            case 2:
                actor->direction = FACING_LEFT;
                Area_StartDirectionalScript(actor);
                return;
        }
    }
    g_ScriptState->cursor += 2;
}

/* Flips one cell code between 0 and 0x10. */
/* func_801F35A4 (area095), func_801F3534 (area096) */
MATCH static void Area_ToggleCellCode(void) {
    if ((Area_CellGetCode(65, 57) & BYTE_MASK) == 0) {
        Area_CellSetCode(65, 57, 0x10);
    } else {
        Area_CellSetCode(65, 57, 0);
    }
}

/* Turns the actor stored in scratch cell 0x44 to face the other horizontal way: a row facing left (facing 7) faces right (facing 3), any other row faces left. The facing values and their directions come from g_FacingOffsets. */
/* func_801F35F0 (area095), func_801F3580 (area096) */
MATCH static void Area_FlipStoredActorFacingX(void) {
    Actor* actor;

    actor = SELF(Actor);
    if (actor->direction == FACING_LEFT) {
        actor->direction = FACING_RIGHT;
    } else {
        actor->direction = FACING_LEFT;
    }
}

/* Updates the area camera height to the ground under the party position g_Game.members[0].pos.x.fixed/g_Game.members[0].pos.y.fixed: the sampled height is stored, or 0x20 below it when the camera already sits at that exact height, and the camera refresh counter advances by 2. */
/* func_801F3618 (area095/13), func_801F35A8 (area096/13) */
MATCH static void Area_UpdateCameraHeight(void) {
    s32 height;

    height = Area_HeightSample(g_Game.members[0].pos.x.fixed, g_Game.members[0].pos.y.fixed);
    if (g_AreaCameraHeight == height) {
        g_AreaCameraHeight = height - 0x20;
    } else {
        g_AreaCameraHeight = height;
    }
    g_AreaCameraRefreshCount += 2;
}
