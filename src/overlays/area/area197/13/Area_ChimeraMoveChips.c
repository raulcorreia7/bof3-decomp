#include "area197_13.h"

/* func_801F2FC4 */
MATCH s32 Area_ChimeraMoveChips(void) {
    SparkParticle* spark;
    s32            alive;
    u16            i;
    u8             life;

    alive = 0;
    spark = MEM_PTR(SparkParticle, AREA_WORK);
    i     = 0;
    do {
        if (spark->header.active != 0) {
            spark->pos.vx += spark->velocity.vx;
            spark->pos.vy += spark->velocity.vy;
            spark->pos.vz += spark->velocity.vz;
            spark->velocity.vz -= TO_COORD(4);
            if (spark->pos.vz < -TO_COORD(512)) {
                spark->pos.vz      = -TO_COORD(512);
                spark->velocity.vz = -spark->velocity.vz;
            }
            spark->header.shade -= 2;
            spark->frame       = RANDOM_MASK(7);
            life               = spark->header.life - 1;
            spark->header.life = life;
            if (life == 0) {
                spark->header.active = 0;
            }
            Area_ChimeraDrawChip(spark);
            alive = 1;
        }
        spark++;
        i++;
    } while (i < 128);
    return alive;
}
