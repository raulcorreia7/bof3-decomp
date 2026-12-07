/* Zeroes the spad actor's velocity members vx, vy and vz. */
/* func_801C5798 (game), func_801F5F20 (area189) */
MATCH void Actor_ClearVelocity(void) {
    SELF(Actor)->vel.x = 0;
    SELF(Actor)->vel.y = 0;
    SELF(Actor)->vel.z = 0;
}
