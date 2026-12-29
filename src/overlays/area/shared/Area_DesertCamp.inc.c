/* Spawns the six desert-camp field actors for the current fatigue and day tier. */
#define AREA_DESERT_CAMP_SPAWN_BODY(record_sets)                                        \
    u8* flags;                                                                          \
    u8  fatigue;                                                                        \
    u8  mode;                                                                           \
    u8  i;                                                                              \
    s16 slot;                                                                           \
    flags   = &g_SaveData.characters[0].fatigue;                                        \
    fatigue = flags[0];                                                                 \
    if (SYS_TestFlag(SAVE_EVENT_FLAGS_AT(flags + 0x5A6), 0x77) != 0) {                  \
        return;                                                                         \
    }                                                                                   \
    if (!SYS_TestFlag(PORT_EXPR(flags + 0x576, g_SaveData.scene_flag_rows[14]), 0xA)) { \
        if (fatigue < CHARACTER_FATIGUE_MAX) {                                          \
            if (fatigue < 5) {                                                          \
                mode = g_SaveData.desert.days >= 5;                                     \
            } else {                                                                    \
                mode = 1;                                                               \
            }                                                                           \
        } else {                                                                        \
            mode = 2;                                                                   \
        }                                                                               \
    } else if (fatigue < 5) {                                                           \
        mode = g_SaveData.desert.days >= 5;                                             \
    } else {                                                                            \
        mode = 2;                                                                       \
    }                                                                                   \
    for (i = 0; i < 6; i++) {                                                           \
        slot                         = Actor_FindFreeField();                           \
        g_ScratchPad.cells.halves[0] = slot;                                            \
        if (slot != GAME_NONE) {                                                        \
            Actor_SpawnFromRecord((record_sets)[mode] + i * 17);                        \
        }                                                                               \
    }
