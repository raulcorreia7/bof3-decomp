/* Copies the leader position to the actor, projects it for drawing and updates the torch gauge. */
/* func_801F5738 (area104), func_801F5C7C (area121) */
MATCH static void Area_FollowLeaderDraw(void) {
    SELF(Actor)->pos.x.fixed      = g_Game.members[0].pos.x.fixed;
    SELF(Actor)->pos.y.fixed      = g_Game.members[0].pos.y.fixed;
    COORD_INT(SELF(Actor)->pos.z) = COORD_INT(g_Game.members[0].pos.z);
    Actor_ProjectForDraw();
    Area_TorchGaugeUpdate();
}
