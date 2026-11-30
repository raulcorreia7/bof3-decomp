/* Gives each flock member a velocity from its facing, backs it off along it so the flock enters from out of view (members 1 and 2 two cells to either side) and selects the script for that facing; Actor_Fly follows. */
MATCH void Actor_StartFlying(void) {
    Actor* actor;
    u16    value;
    u16    y;

    Area_SceneSelectRecord(0x46);

    SELF(Actor)->unk_48       = 0;
    SELF(Actor)->active_flags = 0;
    SELF(Actor)->draw_layer   = 5;

    actor              = SELF(Actor);
    actor->vel.x       = (s16)g_FlockVelocity[actor->direction].x;
    actor->vel.y       = (s16)g_FlockVelocity[actor->direction].y;
    actor->pos.x.fixed = g_Game.members[0].pos.x.fixed;
    actor->pos.y.fixed = g_Game.members[0].pos.y.fixed;

    if (actor->work[3] != 0) {
        COORD_INT(actor->pos.x) -= (s32)(g_FlockVelocity[actor->direction].x << 16) >> 29;
        value                     = COORD_INT(actor->pos.y) - ((s32)(g_FlockVelocity[actor->direction].y << 16) >> 29);
        COORD_INT(actor->pos.y) = value;
        if (actor->work[3] == 1) {
            if (actor->vel.x == 0) {
                COORD_INT(actor->pos.x) += 2;
            } else {
                COORD_INT(actor->pos.y) = value + 2;
            }
        } else {
            if (actor->vel.x == 0) {
                COORD_INT(actor->pos.x) -= 2;
            } else {
                COORD_INT(actor->pos.y) = value - 2;
            }
        }
    }

    actor = SELF(Actor);
    COORD_INT(actor->pos.x) -= (s32)(g_FlockVelocity[actor->direction].x << 16) >> 25;
    y                         = COORD_INT(actor->pos.y) - ((s32)(g_FlockVelocity[actor->direction].y << 16) >> 25);
    actor->param.unk_0B     = 0;
    COORD_INT(actor->pos.y) = y;
    SELF(Actor)->header.mode++;

    Script_Select(g_FlockScript[SELF(Actor)->direction][0]);

    SELF(Actor)->mirror = g_FlockScript[SELF(Actor)->direction][1];
    Area_AddGridActor();
}
