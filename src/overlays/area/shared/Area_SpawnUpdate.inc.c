/* Runs one frame of the spawn work: advances the frame counter at g_Self +0x06 and claims a spawn slot every fourth frame, runs the per-image spawn step (AREA_SPAWN_TICK) and the slot pass, then decrements the timer at g_Self +0x09. When the timer reaches zero the pending spawn is installed: the work coordinates at +0x64/+0x68/+0x6C move to +0x18/+0x1C/gravity, the velocity cells +0x0C/+0x10 take -0x1000/-0x400, and the spawn index at +0x01 advances. The spawn step is a named setting in each member's image header. */
/* func_801F3AA8 (area098/13), func_801F3598 (area188/13) */
MATCH void Area_UpdateSpawn(void) {
    Actor* work;
    u8     timer;
    u8     frame;

    frame                = SELF(Actor)->vars[3];
    SELF(Actor)->vars[3] = frame + 1;
    if (!(frame & 3)) {
        Area_ClaimSpawnSlot();
    }
    AREA_SPAWN_TICK();
    Area_UpdateSpawnSlots();
    timer              = SELF(Actor)->timer - 1;
    SELF(Actor)->timer = timer;
    if (!(timer & BYTE_MASK)) {
        work          = SELF(Actor);
        work->vel.x   = -0x1000;
        work->vel.y   = -0x400;
        work->args[0] = work->angle.x;
        work->args[1] = work->angle.y;
        work->gravity = work->angle.z;
        work->header.mode++;
    }
}

/* Counts the spawn counter (0x06) up, claims a spawn slot on every fourth count, calls DRAW, updates the slots, sets the timer to 32 and advances the mode. */
/* AREA_SPAWN_SLOT_STEP (area098 0x801F3B5C, area188 0x801F364C) */
#define AREA_SPAWN_SLOT_STEP(DRAW)               \
    u8 count;                                    \
    count                = SELF(Actor)->vars[3]; \
    SELF(Actor)->vars[3] = count + 1;            \
    if ((count & 3) == 0) {                      \
        Area_ClaimSpawnSlot();                   \
    }                                            \
    DRAW();                                      \
    Area_UpdateSpawnSlots();                     \
    SELF(Actor)->timer = 32;                     \
    SELF(Actor)->header.mode += 1;
