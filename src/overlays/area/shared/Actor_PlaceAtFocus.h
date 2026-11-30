/* Copy the field focus point into the work position. */
/* func_801F2EC4 (area149), func_801F39D4 (area148), func_801F4434 (area167) */
MATCH static void Actor_PlaceAtFocus(void) {
    Actor* work;

    work                   = SELF(Actor);
    work->pos.x.fixed = g_AreaFocus.x.fixed;
    work->pos.y.fixed = g_AreaFocus.y.fixed;
    work->pos.z.fixed = g_AreaFocus.z.fixed;
}
