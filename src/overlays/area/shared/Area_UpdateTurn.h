MATCH static void Area_UpdateTurn(void) {
    Actor* actor;
    s32    heading;

    actor   = SELF(Actor);
    heading = actor->angle.z;
    actor->timer--;
    actor->angle.z = (heading + actor->vel.z) & 0xFFF;
    if (SELF(Actor)->timer == 0) {
        SELF(Actor)->header.mode = 1;
        Area_EndTurn();
    } else {
        AREA_TURN_SYNC();
    }
}
