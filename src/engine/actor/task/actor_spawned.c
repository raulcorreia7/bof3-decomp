/* The spawned actor slots: find, create, clear and free. */
#include "engine/game/00/game_00.h"
#include "hooks/mods.h"

/* func_8019601C */
MATCH u8 Actor_FindFreeSpawned(void) {
    u8 i;

    for (i = 0; i < ACTOR_SLOT_COUNT; i++) {
        if (g_SpawnedActors[i].header.flags == 0) {
            return i;
        }
    }
    return 0xFF;
}

/* func_80196070 */
MATCH void Actor_Clear(void) {
    SELF(Actor)->header.flags = 0;
    SELF(Actor)->header.mode  = 0;
    ACTOR_CLEAR_STEP();
    SELF(Actor)->vars[0] = 0;
    SELF(Actor)->vars[1] = 0;
}

/* func_801960C0 */
MATCH void Actor_Free(u8 record_index) {
    ReturnIfOob(record_index, ACTOR_SLOT_COUNT);
    (void)HOOK_EVENT(HOOK_ACTOR_DESPAWN, record_index, g_SpawnedActors[record_index].area_slot);
    Port_ZeroBytes(&g_SpawnedActors[record_index], sizeof(g_SpawnedActors[record_index]));
    g_SpawnedActors[record_index].header.flags = 0;
    g_SpawnedActors[record_index].header.mode  = 0;
    g_SpawnedActors[record_index].header.step  = 0;
    g_SpawnedActors[record_index].sub_step     = 0;
    g_SpawnedActors[record_index].slot_index   = 0;
}

/* func_8019611C */
MATCH void Actor_ClearAll(void) {
    u8 record_index;

    record_index = 0u;
    while (record_index < ACTOR_SLOT_COUNT) {
        Actor_Free(record_index);
        record_index += 1u;
    }
}

/* K&R call keeps a0 undisturbed; the callee ignores its mode argument. */

/* func_8019615C */
MATCH void Actor_Create(u8* request) {
    u8 slot;

    slot = Actor_FindFreeSpawned() & BYTE_MASK;
    if (slot != GAME_NONE) {
        g_SpawnedActors[slot].header.flags      = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[slot].type              = request[1];
        COORD_INT(g_SpawnedActors[slot].pos.x)  = request[3];
        COORD_FRAC(g_SpawnedActors[slot].pos.x) = (request[2] != 0) << 0xF;
        COORD_INT(g_SpawnedActors[slot].pos.y)  = request[5];
        COORD_FRAC(g_SpawnedActors[slot].pos.y) = (request[4] != 0) << 0xF;
        COORD_INT(g_SpawnedActors[slot].pos.z) =
            Area_HeightSample(g_SpawnedActors[slot].pos.x.fixed, g_SpawnedActors[slot].pos.y.fixed);
        g_SpawnedActors[slot].link = request[6];
    }
}

/* func_8019625C */
MATCH void Actor_PaletteFadesApply(void) {
    PaletteFade* fade;
    s32          i;
    s32          j;
    u16          count;
    u8           divisor;
    u8           scale;
    u8           src_bank;
    u8           src_cell;
    u8           dest_bank;
    u8           dest_cell;
    u16*         src;
    u16*         dest;
    u16          color;
    u8           high;
    s8           r;
    s8           g;
    s8           b;

    for (i = 0; i < PALETTE_FADE_COUNT; i++) {
        fade = &g_PaletteFades[i];
        if (fade->flags & PALETTE_FADE_ACTIVE) {
            divisor = ReadU8(s_PaletteFadeDivisors, PALETTE_FADE_TYPE_COUNT, fade->table_index, 0);
            PORT(if (!divisor || !fade->target) continue;)
            src_bank  = fade->saved_byte / divisor;
            src_cell  = fade->saved_byte % divisor;
            dest_bank = fade->cell_index / divisor;
            dest_cell = fade->cell_index % divisor;
            PORT(if (src_bank >= AREA_PALETTE_ROWS || dest_bank >= AREA_PALETTE_ROWS) continue;)
            scale     = s_PaletteFadeScales[fade->table_index];
            src_cell  = scale * src_cell;
            dest_cell = scale * dest_cell;
            count     = s_PaletteFadeCounts[fade->table_index] << 4;
            for (j = 0; j < count; j++) {
                src  = (u16*)g_GraphicsPaletteDest + src_bank * 256;
                dest = g_AreaPaletteCopy[0] + dest_bank * 256;
                high = 1;
                if (!(fade->flags & 2)) {
                    high = src[src_cell + j] >> 15;
                }
                color = src[src_cell + j];
                b     = (color >> 10) & 0x1F;
                g     = (color >> 5) & 0x1F;
                r     = color & 0x1F;
                r += fade->offset.r;
                r = (r >= 0) ? ((r < 0x20) ? r : 0x1F) : 0;
                g += fade->offset.g;
                g = (g >= 0) ? ((g < 0x20) ? g : 0x1F) : 0;
                b += fade->offset.b;
                b = (b >= 0) ? ((b < 0x20) ? b : 0x1F) : 0;
                if (j == 0) {
                    dest[dest_cell + j] = 0;
                } else {
                    dest[dest_cell + j] = r | ((high << 15) | (b << 10) | (g << 5));
                }
            }
            g_GfxPalettePending = 1;
            if (fade->flags & 0x40) {
                fade->flags &= ~0x40;
                fade->target->saved_byte = fade->cell_index;
                if (fade->flags & 0x80) {
                    fade->target->flags |= 4;
                }
            }
        }
    }
}
