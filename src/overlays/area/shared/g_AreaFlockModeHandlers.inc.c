/* The mode table of the world-map flock: spawn, start flying, fly. */
/* D_801F4FF4 (area115), D_801F51AC (area016), D_801F5320 (area065) */
GuestCallback g_AreaFlockModeHandlers[3] = {GUEST_CELL(Area_ActorSpawnFlock), GUEST_CELL(Area_ActorStartFlying),
                                            GUEST_CELL(Area_ActorFly)};
