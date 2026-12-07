/* Starts the first free spawn slot as a glow disc at the actor position. */
/* func_801F526C (area098), func_801F3DE0 (area188), func_801F38E8 (area172) */
MATCH void Area_ClaimSpawnSlot(void) {
    AreaSpawnSlot* slot;
    u8             i;

    slot = AREA_BURST_WORK->spawn_slots;
    for (i = 0; i < AREA_SPAWN_SLOT_COUNT; i++) {
        if (slot->active == 0) {
            slot->active     = 1;
            slot->unk_01     = 0;
            slot->life       = AREA_SPAWN_SLOT_LIFE;
            slot->pos.x      = SELF(Actor)->pos.x;
            slot->pos.y      = SELF(Actor)->pos.y;
            slot->pos.z      = SELF(Actor)->pos.z;
            slot->radius     = AREA_SPAWN_SLOT_RADIUS;
            slot->core_shade = AREA_SPAWN_SLOT_CORE_SHADE;
            slot->rim_shade  = 0;
            return;
        }
        slot++;
    }
}

/* Ages and draws the spawn discs and frees the spent ones; returns whether any was active. */
/* func_801F5308 (area098), func_801F3E7C (area188), func_801F3984 (area172) */
MATCH s32 Area_UpdateSpawnSlots(void) {
    MATRIX         camera;
    AreaSpawnSlot* slot;
    s32            active;
    u8             i;
    u8             life;

    active = 0;
    Camera_SetMatrix(&camera);
    slot = AREA_BURST_WORK->spawn_slots;
    for (i = 0; i < AREA_SPAWN_SLOT_COUNT; i++) {
        if (slot->active != 0) {
            active = 1;
            life   = slot->life - 1;
            slot->radius -= AREA_SPAWN_SLOT_RADIUS_STEP;
            slot->life = life;
            if (life == 0) {
                slot->active = 0;
            }
            Area_DrawSpawnSlot(slot);
        }
        slot++;
    }
    return active;
}
