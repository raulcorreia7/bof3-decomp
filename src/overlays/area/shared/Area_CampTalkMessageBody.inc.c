/* Selects the desert-camp talk message index for a party member from fatigue and camp day. */
#define AREA_CAMP_TALK_MESSAGE_BODY(char_ids, day_offsets, alt_msgs, main_msgs)         \
    u8  area;                                                                           \
    u8  slot;                                                                           \
    u8  fatigue;                                                                        \
    u8  row;                                                                            \
    s32 base;                                                                           \
    for (row = 0; row < CAMP_MESSAGE_CHARACTER_COUNT; row++) {                          \
        if ((char_ids)[row] == character_id) {                                          \
            break;                                                                      \
        }                                                                               \
    }                                                                                   \
    area = g_SaveData.desert.days;                                                      \
    base = row * CAMP_MESSAGE_ROW_SIZE;                                                 \
    row  = base;                                                                        \
    if (area >= CAMP_MESSAGE_ROW_SIZE) {                                                \
        area = CAMP_MESSAGE_AREA_LAST;                                                  \
    }                                                                                   \
    slot    = g_CharSlot[character_id];                                                 \
    fatigue = g_SaveData.characters[slot].fatigue;                                      \
    if (SYS_TestFlag(g_SaveData.scene_flag_rows[SCENARIO_DESERT_OF_DEATH], 0xA) != 0) { \
        return Area_SelectIndexedEntry(row, character_id, area, fatigue);               \
    }                                                                                   \
    if (fatigue < 8) {                                                                  \
        if (fatigue >= 5 && area < 7) {                                                 \
            row = base + 7;                                                             \
        } else {                                                                        \
            row = row + (day_offsets)[area];                                            \
        }                                                                               \
    } else {                                                                            \
        row = base + CAMP_MESSAGE_AREA_LAST;                                            \
    }                                                                                   \
    if (SYS_TestFlag(g_SceneFlags, 2) != 0) {                                           \
        return (alt_msgs)[row];                                                         \
    }                                                                                   \
    return (main_msgs)[row]
