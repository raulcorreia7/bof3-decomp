u8  area;
u8  slot;
u8  fatigue;
u8  row;
s32 base;

for (row = 0; row < CAMP_MESSAGE_CHARACTER_COUNT; row++) {
    if (AREA_CAMP_CHAR_TABLE[row] == character_id) {
        break;
    }
}
area = g_SaveData.desert.days;
base = row * CAMP_MESSAGE_ROW_SIZE;
row  = base;
if (area >= CAMP_MESSAGE_ROW_SIZE) {
    area = CAMP_MESSAGE_AREA_LAST;
}
slot    = g_CharSlot[character_id];
fatigue = g_SaveData.characters[slot].fatigue;
if (SYS_TestFlag(g_SaveData.scene_flag_rows[SCENARIO_DESERT_OF_DEATH], 0xA) != 0) {
    return Area_SelectIndexedEntry(row, character_id, area, fatigue);
}
if (fatigue < 8) {
    if (fatigue >= 5 && area < 7) {
        row = base + 7;
    } else {
        row = row + AREA_CAMP_DAY_TABLE[area];
    }
} else {
    row = base + CAMP_MESSAGE_AREA_LAST;
}
if (SYS_TestFlag(g_SceneFlags, 2) != 0) {
    return AREA_CAMP_ALT_MSGS[row];
}
return AREA_CAMP_MAIN_MSGS[row];

#undef AREA_CAMP_CHAR_TABLE
#undef AREA_CAMP_DAY_TABLE
#undef AREA_CAMP_ALT_MSGS
#undef AREA_CAMP_MAIN_MSGS
