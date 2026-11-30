/* func_801F3348 */
MATCH static void Area_PinActorToScrollX(void) {
    if (g_AreaScrollTargetX <= TO_COORD(46)) {
        SELF(Actor)->pos.x.fixed = g_AreaScrollTargetX;
    }
}
