#include "start_08.h"

/* clang-format off */
/* D_801EB514 */
Character g_NewGameCharacters[CHAR_INDEX_COUNT] = {
    {"Ryu", CHAR_ID_RYU_YOUNG, 0x01, 0x03, 0x0000, 0x0000, {WEAPON_DAGGER, ARMOR_NOTHING, ARMOR_NOTHING, ARMOR_CLOTHING, {ACCESSORY_NOTHING, ACCESSORY_NOTHING}}, 0x0014, 0x000B, 0x00, 0x00, 0x00, MASTER_ID_NONE, {0x0014, 0x000B, 0x000C, 0x000A, 0x0008, 0x000A, 0x0000, 0x00, {0x02, 0x02, 0x02, 0x02, 0x02, 0x05, 0x02, 0x02, 0x02}, 0x32, 0x0C, 0x05, 0x06, 0x5F, {0x00, 0x00, 0x00}}, {0x0014, 0x000B, 0x000C, 0x000A, 0x0008, 0x000A, 0x0000, 0x00, {0x02, 0x02, 0x02, 0x02, 0x02, 0x05, 0x02, 0x02, 0x02}, 0x32, 0x0C, 0x05, 0x06, 0x5F, {0x00, 0x00, 0x00}}, {{ABILITY_HEAL, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE}, {ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE}, {ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE}, {ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE}}, 0x00, {0x00, 0x00, 0x00, 0x00, 0x00, 0x00}, {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}},
    {"Nina", CHAR_ID_NINA_YOUNG, 0x05, 0x00, 0x005A, 0x0000, {WEAPON_OAKEN_STAFF, ARMOR_NOTHING, ARMOR_NOTHING, ARMOR_LEATHER_APRON, {ACCESSORY_SOUL_GEM, ACCESSORY_NOTHING}}, 0x001B, 0x0021, 0x00, 0x00, 0x00, MASTER_ID_NONE, {0x001B, 0x0021, 0x000D, 0x000D, 0x000E, 0x0018, 0x0000, 0x00, {0x02, 0x02, 0x02, 0x02, 0x03, 0x05, 0x02, 0x02, 0x02}, 0x32, 0x00, 0x03, 0x0A, 0x64, {0x00, 0x00, 0x00}}, {0x001B, 0x0021, 0x000D, 0x000D, 0x000E, 0x0018, 0x0000, 0x00, {0x02, 0x02, 0x02, 0x02, 0x03, 0x05, 0x02, 0x02, 0x02}, 0x32, 0x00, 0x03, 0x0A, 0x64, {0x00, 0x00, 0x00}}, {{ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE}, {ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE}, {ABILITY_CYCLONE, ABILITY_FROST, ABILITY_JOLT, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE}, {ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE}}, 0x00, {0x00, 0x00, 0x00, 0x00, 0x00, 0x00}, {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}},
    {"Garr", CHAR_ID_GARR, 0x0D, 0x00, 0x0BB8, 0x0000, {WEAPON_SPEAR, ARMOR_NOTHING, ARMOR_NOTHING, ARMOR_SCALE_MAIL, {ACCESSORY_TITAN_BELT, ACCESSORY_NOTHING}}, 0x0063, 0x0007, 0x0A, 0x00, 0x00, MASTER_ID_NONE, {0x0063, 0x0007, 0x003A, 0x002C, 0x0011, 0x0015, 0x0000, 0x0A, {0x04, 0x02, 0x02, 0x02, 0x02, 0x05, 0x02, 0x02, 0x02}, 0x37, 0x10, 0x08, 0x04, 0x5A, {0x00, 0x00, 0x00}}, {0x0063, 0x0007, 0x003A, 0x002C, 0x0011, 0x0015, 0x0000, 0x00, {0x04, 0x02, 0x02, 0x02, 0x02, 0x05, 0x02, 0x02, 0x02}, 0x37, 0x10, 0x08, 0x04, 0x5A, {0x00, 0x00, 0x00}}, {{ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE}, {ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE}, {ABILITY_PYROKINESIS, ABILITY_FLARE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE}, {ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE}}, 0x00, {0x00, 0x00, 0x00, 0x00, 0x00, 0x00}, {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}},
    {"Teepo", CHAR_ID_TEEPO, 0x01, 0x00, 0x0000, 0x0000, {WEAPON_DAGGER, ARMOR_NOTHING, ARMOR_NOTHING, ARMOR_CLOTHING, {ACCESSORY_NOTHING, ACCESSORY_NOTHING}}, 0x0016, 0x000D, 0x00, 0x00, 0x00, MASTER_ID_NONE, {0x0016, 0x000D, 0x000D, 0x000A, 0x000A, 0x000C, 0x0000, 0x00, {0x02, 0x02, 0x02, 0x02, 0x02, 0x05, 0x02, 0x02, 0x02}, 0x32, 0x0C, 0x05, 0x06, 0x5F, {0x00, 0x00, 0x00}}, {0x0016, 0x000D, 0x000D, 0x000A, 0x000A, 0x000C, 0x0000, 0x00, {0x02, 0x02, 0x02, 0x02, 0x02, 0x05, 0x02, 0x02, 0x02}, 0x32, 0x0C, 0x05, 0x06, 0x5F, {0x00, 0x00, 0x00}}, {{ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE}, {ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE}, {ABILITY_FLARE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE}, {ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE}}, 0x00, {0x00, 0x00, 0x00, 0x00, 0x00, 0x00}, {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}},
    {"Rei", CHAR_ID_REI, 0x05, 0x00, 0x005A, 0x0000, {WEAPON_BALLOCK_KNIFE, ARMOR_BRACERS, ARMOR_NOTHING, ARMOR_LEATHER_ARMOR, {ACCESSORY_NOTHING, ACCESSORY_NOTHING}}, 0x002A, 0x000C, 0x00, 0x00, 0x00, MASTER_ID_NONE, {0x002A, 0x000C, 0x0017, 0x000F, 0x0013, 0x0016, 0x0000, 0x00, {0x02, 0x02, 0x02, 0x02, 0x02, 0x05, 0x02, 0x02, 0x02}, 0x4B, 0x06, 0x05, 0x19, 0x64, {0x00, 0x00, 0x00}}, {0x002A, 0x000C, 0x0017, 0x000F, 0x0013, 0x0016, 0x0000, 0x00, {0x02, 0x02, 0x02, 0x02, 0x02, 0x05, 0x02, 0x02, 0x02}, 0x4B, 0x06, 0x05, 0x19, 0x64, {0x00, 0x00, 0x00}}, {{ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE}, {ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE}, {ABILITY_PILFER, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE}, {ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE}}, 0x00, {0x00, 0x00, 0x00, 0x00, 0x00, 0x00}, {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}},
    {"Momo", CHAR_ID_MOMO, 0x0A, 0x00, 0x03E8, 0x0000, {WEAPON_AMMO, ARMOR_NOTHING, ARMOR_GLASS_DOMINO, ARMOR_MAGES_ROBES, {ACCESSORY_NOTHING, ACCESSORY_NOTHING}}, 0x0034, 0x0028, 0x00, 0x00, 0x00, MASTER_ID_NONE, {0x0034, 0x0028, 0x001E, 0x0019, 0x000F, 0x0032, 0x0000, 0x00, {0x02, 0x02, 0x02, 0x02, 0x02, 0x05, 0x02, 0x02, 0x02}, 0x1E, 0x00, 0x00, 0x04, 0x46, {0x00, 0x00, 0x00}}, {0x0034, 0x0028, 0x001E, 0x0019, 0x000F, 0x0032, 0x0000, 0x00, {0x02, 0x02, 0x02, 0x02, 0x02, 0x05, 0x02, 0x02, 0x02}, 0x1E, 0x00, 0x00, 0x04, 0x46, {0x00, 0x00, 0x00}}, {{ABILITY_HEAL, ABILITY_PURIFY, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE}, {ABILITY_IDENTIFY, ABILITY_FORETELL, ABILITY_PROTECT, ABILITY_SILENCE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE}, {ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE}, {ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE}}, 0x00, {0x00, 0x00, 0x00, 0x00, 0x00, 0x00}, {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}},
    {"Peco", CHAR_ID_PECO, 0x01, 0x00, 0x0000, 0x0000, {WEAPON_NOTHING, ARMOR_NOTHING, ARMOR_NOTHING, ARMOR_NOTHING, {ACCESSORY_NOTHING, ACCESSORY_NOTHING}}, 0x0028, 0x0008, 0x00, 0x00, 0x00, MASTER_ID_NONE, {0x0028, 0x0008, 0x0012, 0x000E, 0x0003, 0x0004, 0x0000, 0x00, {0x02, 0x02, 0x02, 0x02, 0x02, 0x05, 0x02, 0x02, 0x04}, 0x23, 0x32, 0x03, 0x00, 0x5A, {0x00, 0x00, 0x00}}, {0x0028, 0x0008, 0x0012, 0x000E, 0x0003, 0x0004, 0x0000, 0x00, {0x02, 0x02, 0x02, 0x02, 0x02, 0x05, 0x02, 0x02, 0x04}, 0x23, 0x32, 0x03, 0x00, 0x5A, {0x00, 0x00, 0x00}}, {{ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE}, {ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE}, {ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE}, {ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE}}, 0x00, {0x00, 0x00, 0x00, 0x00, 0x00, 0x00}, {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}},
    {"Whelp", CHAR_ID_WHELP, 0x00, 0x00, 0x0000, 0x0000, {WEAPON_NOTHING, ARMOR_NOTHING, ARMOR_NOTHING, ARMOR_NOTHING, {ACCESSORY_NOTHING, ACCESSORY_NOTHING}}, 0x000F, 0x000F, 0x00, 0x00, 0x00, MASTER_ID_NONE, {0x000F, 0x000F, 0x000A, 0x0008, 0x0004, 0x0008, 0x0063, 0x00, {0x06, 0x02, 0x03, 0x03, 0x04, 0x04, 0x03, 0x02, 0x03}, 0x32, 0x64, 0x0F, 0x0A, 0x5F, {0x00, 0x00, 0x00}}, {0x000F, 0x000F, 0x000A, 0x0008, 0x0004, 0x0008, 0x0063, 0x00, {0x06, 0x02, 0x03, 0x03, 0x04, 0x04, 0x03, 0x02, 0x03}, 0x0A, 0x64, 0x0F, 0x0A, 0x5F, {0x00, 0x00, 0x00}}, {{ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE}, {ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE}, {ABILITY_WHELP_BREATH, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE}, {ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE, ABILITY_NONE}}, 0x00, {0x00, 0x00, 0x00, 0x00, 0x00, 0x00}, {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}},
};
/* The willpower each starting character gets from its level, by CharacterIndex: level * 16 / divisor + base. */
/* D_801EBA34 */
WillpowerCurve g_NewGameWillpowerCurves[CHAR_INDEX_COUNT] = {
    {32, 1},
    {40, 0},
    {24, 3},
    {32, 1},
    {32, 1},
    {32, 1},
    {32, 1},
};

static u8 s_gap_801EBA44[2320] = {
    0x00, 0x00, 0x63, 0x00, 0x00, 0x00, 0x0C, 0x00, 0x18, 0x00, 0x05, 0x0A, 0xFF, 0xFF, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00,
    0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x57, 0x00,
    0x00, 0x00, 0x04, 0x00, 0x09, 0x00, 0x07, 0x09, 0x83, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00,
    0xFF, 0x00, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x35, 0x00, 0x00, 0x00, 0x4F, 0x00,
    0x0F, 0x00, 0x07, 0x03, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x6E, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x6E, 0x00, 0x00, 0x00,
    0x6E, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x2C, 0x01, 0x00, 0x00,
    0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x33, 0x00, 0x00, 0x00, 0x14, 0x00, 0x03, 0x00, 0x07, 0x00,
    0x81, 0x82, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x2C, 0x01, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x58, 0x02, 0x00, 0x00, 0xFF, 0x00, 0xFF, 0x00,
    0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x2E, 0x00, 0x00, 0x00, 0x4B, 0x00, 0x47, 0x00, 0x03, 0x00, 0x01, 0x85, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xE8, 0x03, 0x00, 0x00, 0xE8, 0x03, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0xDC, 0x05, 0x00, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00,
    0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x41, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00,
    0x00, 0x00, 0x10, 0x00, 0x36, 0x00, 0x05, 0x00, 0x05, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0xD0, 0x07, 0x00, 0x00, 0xD0, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xD0, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0xB8, 0x0B, 0x00, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00,
    0xFF, 0x00, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0x41, 0x00, 0x00, 0x00, 0x00, 0x00, 0x37, 0x00, 0x00, 0x00, 0x2F, 0x00,
    0x2D, 0x00, 0x07, 0x00, 0x01, 0x05, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00,
    0xB8, 0x0B, 0x00, 0x00, 0xB8, 0x0B, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0xB8, 0x0B, 0x00, 0x00, 0xB8, 0x0B, 0x00, 0x00, 0xA0, 0x0F, 0x00, 0x00,
    0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0x41, 0x00, 0x00, 0x00, 0x00, 0x00, 0x27, 0x00, 0x00, 0x00, 0x56, 0x00, 0x4C, 0x00, 0x07, 0x00,
    0x01, 0x05, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0xA0, 0x0F, 0x00, 0x00,
    0xA0, 0x0F, 0x00, 0x00, 0xA0, 0x0F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0xA0, 0x0F, 0x00, 0x00, 0xA0, 0x0F, 0x00, 0x00, 0x88, 0x13, 0x00, 0x00, 0x57, 0x00, 0xFF, 0x00,
    0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0x04, 0x07, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x41, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x90, 0x00, 0x00, 0x00, 0x55, 0x00, 0x20, 0x00, 0x03, 0x00, 0xFF, 0xFF, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0x1F, 0x00, 0x00, 0x40, 0x1F, 0x00, 0x00,
    0x40, 0x1F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0x1F, 0x00, 0x00, 0x40, 0x1F, 0x00, 0x00,
    0x40, 0x1F, 0x00, 0x00, 0x10, 0x27, 0x00, 0x00, 0x57, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00,
    0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0x05, 0x07, 0x0E, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x41, 0x00, 0x00, 0x00, 0x00, 0x00, 0x28, 0x00,
    0x00, 0x00, 0x2C, 0x00, 0x2D, 0x00, 0x04, 0x07, 0x08, 0x02, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x98, 0x3A, 0x00, 0x00, 0x98, 0x3A, 0x00, 0x00, 0x98, 0x3A, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x98, 0x3A, 0x00, 0x00, 0x98, 0x3A, 0x00, 0x00, 0x98, 0x3A, 0x00, 0x00,
    0x20, 0x4E, 0x00, 0x00, 0x57, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00,
    0xFF, 0x00, 0xFF, 0x00, 0x05, 0x07, 0x0E, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0x49, 0x00, 0x01, 0x00, 0x00, 0x00, 0x52, 0x00, 0x00, 0x00, 0x33, 0x00,
    0x5E, 0x00, 0x07, 0x07, 0x04, 0x02, 0x00, 0x01, 0x00, 0x00, 0x00, 0x01, 0x01, 0x00, 0x00, 0x00,
    0x30, 0x75, 0x00, 0x00, 0x30, 0x75, 0x00, 0x00, 0x30, 0x75, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x30, 0x75, 0x00, 0x00, 0x30, 0x75, 0x00, 0x00, 0x30, 0x75, 0x00, 0x00, 0x40, 0x9C, 0x00, 0x00,
    0x57, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00,
    0x04, 0x05, 0x07, 0x08, 0x0E, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0x49, 0x00, 0x01, 0x00, 0x00, 0x00, 0x32, 0x00, 0x00, 0x00, 0x1F, 0x00, 0x5E, 0x00, 0x07, 0x07,
    0x04, 0x05, 0x00, 0x01, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0xC8, 0xAF, 0x00, 0x00,
    0xC8, 0xAF, 0x00, 0x00, 0xC8, 0xAF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xC8, 0xAF, 0x00, 0x00,
    0xC8, 0xAF, 0x00, 0x00, 0xC8, 0xAF, 0x00, 0x00, 0x60, 0xEA, 0x00, 0x00, 0x57, 0x00, 0xFF, 0x00,
    0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0x04, 0x05, 0x07, 0x08,
    0x09, 0x0E, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x49, 0x00, 0x01, 0x00,
    0x00, 0x00, 0x29, 0x00, 0x00, 0x00, 0x32, 0x00, 0x79, 0x00, 0x07, 0x07, 0x04, 0x05, 0x00, 0x01,
    0x01, 0x00, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00, 0xC8, 0xAF, 0x00, 0x00, 0xC8, 0xAF, 0x00, 0x00,
    0xC8, 0xAF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xC8, 0xAF, 0x00, 0x00, 0xC8, 0xAF, 0x00, 0x00,
    0xC8, 0xAF, 0x00, 0x00, 0x60, 0xEA, 0x00, 0x00, 0x57, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00,
    0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0x04, 0x05, 0x07, 0x08, 0x09, 0x0A, 0x0E, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x49, 0x00, 0x01, 0x00, 0x00, 0x00, 0x50, 0x00,
    0x00, 0x00, 0x1D, 0x00, 0x7E, 0x00, 0x07, 0x07, 0x06, 0x05, 0x00, 0x01, 0x01, 0x00, 0x01, 0x00,
    0x00, 0x00, 0x00, 0x00, 0xAC, 0x07, 0x01, 0x00, 0xAC, 0x07, 0x01, 0x00, 0xAC, 0x07, 0x01, 0x00,
    0x00, 0x00, 0x00, 0x00, 0xAC, 0x07, 0x01, 0x00, 0xAC, 0x07, 0x01, 0x00, 0xAC, 0x07, 0x01, 0x00,
    0x90, 0x5F, 0x01, 0x00, 0x57, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00,
    0xFF, 0x00, 0xFF, 0x00, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0E, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0x49, 0x00, 0x01, 0x00, 0x00, 0x00, 0x36, 0x00, 0x00, 0x00, 0x1A, 0x00,
    0x8F, 0x00, 0x07, 0x07, 0x06, 0x05, 0x00, 0x01, 0x01, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x9F, 0x86, 0x01, 0x00, 0x9F, 0x86, 0x01, 0x00, 0x9F, 0x86, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x9F, 0x86, 0x01, 0x00, 0x9F, 0x86, 0x01, 0x00, 0x9F, 0x86, 0x01, 0x00, 0x40, 0x0D, 0x03, 0x00,
    0x57, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00,
    0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0E, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0x49, 0x00, 0x03, 0x00, 0x00, 0x00, 0x20, 0x00, 0x00, 0x00, 0x26, 0x00, 0xAC, 0x00, 0x07, 0x07,
    0x04, 0x05, 0x00, 0x01, 0x01, 0x00, 0x00, 0x01, 0x01, 0x00, 0x00, 0x00, 0x9F, 0x86, 0x01, 0x00,
    0x9F, 0x86, 0x01, 0x00, 0x9F, 0x86, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x9F, 0x86, 0x01, 0x00,
    0x9F, 0x86, 0x01, 0x00, 0x9F, 0x86, 0x01, 0x00, 0x40, 0x0D, 0x03, 0x00, 0x57, 0x00, 0x4B, 0x01,
    0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0x04, 0x05, 0x06, 0x07,
    0x08, 0x09, 0x0A, 0x0C, 0x0D, 0x0E, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x49, 0x00, 0x03, 0x00,
    0x00, 0x00, 0x1A, 0x00, 0x00, 0x80, 0x08, 0x00, 0x04, 0x00, 0x05, 0x0A, 0xFF, 0xFF, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00,
    0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xB7, 0x00,
    0x00, 0x80, 0x13, 0x00, 0xC7, 0x00, 0x07, 0x07, 0x04, 0x05, 0x00, 0x01, 0x01, 0x00, 0x01, 0x01,
    0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00,
    0xFF, 0x00, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x50, 0x00, 0x00, 0x00, 0x24, 0x00,
    0x0C, 0x00, 0x07, 0x00, 0x01, 0x05, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x9F, 0x86, 0x01, 0x00, 0x9F, 0x86, 0x01, 0x00, 0x9F, 0x86, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x9F, 0x86, 0x01, 0x00, 0x9F, 0x86, 0x01, 0x00, 0x9F, 0x86, 0x01, 0x00, 0x3F, 0x42, 0x0F, 0x00,
    0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x50, 0x00, 0x00, 0x00, 0x24, 0x00, 0x0C, 0x00, 0x07, 0x00,
    0x83, 0x84, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0x00, 0xFF, 0x00,
    0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00,
    0xFF, 0x8F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xF7, 0x00, 0x00, 0x00, 0x00, 0xFE,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x83, 0xFE, 0x80, 0xFF, 0x3F, 0x00, 0x00, 0x00, 0x00,
    0xFE, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0x3F, 0xFF, 0x1F, 0xF8,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x3F, 0x00, 0x80, 0xFF, 0x1F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0xFF, 0xFF, 0x3F, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xDF, 0xF1, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0x07, 0xFF, 0xFF, 0xF8, 0x3F, 0xFF, 0xFF, 0x1F, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x07, 0x60, 0xE0, 0xFF, 0xFF, 0xFF, 0xFD, 0x8F, 0xFF, 0xFF, 0xFF, 0x7F, 0x00, 0x00, 0x00, 0x00,
    0xF5, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x1F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x08, 0x00, 0x00, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x08, 0x00, 0x00, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x08, 0x00, 0x00, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x08, 0x00, 0x00, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x08, 0x00, 0x00, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x08, 0x00, 0x00, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x08, 0x00, 0x00, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0xF8, 0x00, 0x00, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0xF8, 0x00, 0x00, 0x0A, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0xF8, 0xC0, 0x00, 0x2A, 0x08, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0xF8, 0xC0, 0x00, 0x2A, 0x08, 0x00, 0x00, 0x00, 0x09, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0xF8, 0xC0, 0x00, 0x2A, 0x08, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0xF8, 0xC0, 0x00, 0x2A, 0x08, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0xF8, 0xC0, 0x00, 0x2A, 0x08, 0x02, 0x00, 0x00, 0x09, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0xF8, 0xC0, 0x00, 0x2A, 0x08, 0x62, 0x00, 0x00, 0x09, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0xF8, 0xC0, 0x00, 0x2A, 0x08, 0x62, 0x00, 0x00, 0x09, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0xF8, 0xC0, 0x00, 0x2A, 0x08, 0x62, 0x00, 0x00, 0x09, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0xF8, 0xC0, 0x00, 0x2A, 0x08, 0x62, 0x00, 0x00, 0x09, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0xF8, 0xC0, 0x00, 0x2A, 0x08, 0x62, 0x00, 0x00, 0x09, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0xF8, 0xC0, 0x00, 0x2A, 0x08, 0x62, 0x00, 0x00, 0x09, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
/* D_801EC354 */
u8 s_CampMenuPanelIds[8] = {0x02, 0x01, 0x00, 0x0A, 0x08, 0x13, 0x09, 0x00};
/* D_801EC35C */
Callback g_MenuStartStepHandlers[MENU_START_STEP_COUNT] = {Menu_StartInit, Menu_RunStartMain, Menu_UpdateItems, Menu_UpdateSkills, Menu_UpdateEquip, Menu_UpdatePartyScreen, Menu_RunStats, Menu_UpdateConfig, Menu_StartStep8};
/* D_801EC380 */
Callback g_MenuStartMainSubStepHandlers[3] = {Menu_StartChooseCampIcon, Menu_StartEnterCommand, func_801D1FB4};
static u8 s_gap_801EC38C[8] = {
    0x09, 0x0B, 0x0A, 0x0C, 0x08, 0x0D, 0x0E, 0x00,
};
/* D_801EC394 */
Callback g_MenuStatsSubStepHandlers[MENU_START_STEP6_COUNT] = {Menu_StatsOpen, Menu_StatsOpenWait, Menu_StatsChooseMember, Menu_StatsShowMember, Menu_StatsClose};
/* D_801EC3A8 */
Callback g_MenuItemsSubStepHandlers[MENU_START_STEP2_COUNT] = {Menu_ItemsOpen, Menu_ItemsOpenWait, Menu_ItemsChooseCommand, Menu_ItemsChooseItem, Menu_ItemsClose, Menu_UpdateItemsSort, Menu_ItemsConfirmDiscard, Menu_ItemsChooseTarget, Menu_ItemsIdle, Menu_ItemsBrowseVital, Menu_ItemsWaitUse};
/* D_801EC3D4 */
Callback g_MenuItemsSortStepHandlers[3] = {func_801D3884, func_801D3A98, func_801D3D00};
static u8 s_gap_801EC3E0[32] = {
    0x03, 0x00, 0x01, 0x02, 0x00, 0x00, 0x02, 0x00, 0x03, 0x00, 0x00, 0x00, 0x03, 0x00, 0x04, 0x05,
    0x00, 0x00, 0x02, 0x00, 0x05, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
/* D_801EC400 */
Callback g_MenuItemSortStepHandlers[7] = {Menu_ItemSortPack, Menu_ItemSortAllTargetsFirst, Menu_ItemSortSelectableFirst, Menu_ItemSortWeaponsByPower, Menu_ItemSortArmorsByPower, Menu_ItemSortAccessoriesByIcon, Menu_ItemSortEquippableFirst};
/* D_801EC41C */
Callback g_MenuEquipSubStepHandlers[9] = {Menu_EquipOpen, Menu_EquipOpenWait, Menu_EquipChooseCommand, Menu_StartChooseMember, func_801D59C4, func_801D5A28, func_801D5E90, func_801D62AC, func_801D639C};
static u8 s_gap_801EC440[24] = {
    0x22, 0x00, 0x23, 0x00, 0x29, 0x00, 0x2A, 0x00, 0x24, 0x00, 0x25, 0x00, 0x2B, 0x00, 0x1E, 0x00,
    0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00,
};
/* D_801EC458 */
u8 s_EquipSlotCategories[8] = {0x01, 0x02, 0x02, 0x02, 0x03, 0x03, 0x46, 0x5F};
/* D_801EC460 */
Callback g_MenuSkillsStepHandlers[10] = {Menu_StartCursorReset, Menu_SkillsOpenWait, Menu_SkillsChooseCommand, Menu_SkillOrderPickMember, func_801D78FC, func_801D7E4C, func_801D8188, Menu_UpdateSkillsSubStep, func_801D8BA0, Menu_UpdateStartSkillsListStep};
static u8 s_gap_801EC488[16] = {
    0x2C, 0x00, 0x00, 0x00, 0x2D, 0x00, 0x00, 0x00, 0x2E, 0x00, 0x00, 0x00, 0x26, 0x00, 0x00, 0x00,
};
/* D_801EC498 */
Callback g_MenuSkillsSubStepHandlers[3] = {func_801D8390, func_801D8680, Menu_ReorderSkills};
static u8 s_gap_801EC4A4[12] = {
    0x03, 0x00, 0x01, 0x02, 0x00, 0x00, 0x03, 0x00, 0x01, 0x02, 0x00, 0x00,
};
/* D_801EC4B0 */
Callback g_MenuSkillsListStepHandlers[5] = {Menu_SkillsListOpen, Menu_SkillsListSlideIn, Menu_SkillsListChoose, Menu_SkillsListSlideOut, Menu_SkillsListClose};
/* D_801EC4C4 */
Callback g_MenuSkillsSortHandlers[3] = {Menu_PackSkills, Menu_SortSkillsDescending, Menu_SortSkillsAscending};
static u8 s_gap_801EC4D0[72] = {
    0x11, 0x00, 0x3E, 0x00, 0x00, 0x00, 0x00, 0x00, 0x9A, 0x00, 0x3E, 0x00, 0x01, 0x00, 0x00, 0x00,
    0xE5, 0x00, 0x3E, 0x00, 0x01, 0x00, 0x00, 0x00, 0x11, 0x00, 0x74, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x9A, 0x00, 0x74, 0x00, 0x01, 0x00, 0x00, 0x00, 0xE5, 0x00, 0x74, 0x00, 0x01, 0x00, 0x00, 0x00,
    0x11, 0x00, 0xAA, 0x00, 0x00, 0x00, 0x00, 0x00, 0x9A, 0x00, 0xAA, 0x00, 0x01, 0x00, 0x00, 0x00,
    0xE5, 0x00, 0xAA, 0x00, 0x01, 0x00, 0x00, 0x00,
};
/* D_801EC518 */
Callback g_MenuPartySubStepHandlers[MENU_PARTY_STEP_COUNT] = {Menu_OpenPartyScreen, Menu_ChoosePartyCommand, Menu_RunFormation, Menu_RunPartyChange, Menu_ClosePartyScreen, Menu_OpenFormationScreen};
/* D_801EC530 */
Callback g_MenuFormationStepHandlers[MENU_FORMATION_STEP_COUNT] = {Menu_FormationOpen, Menu_UpdateFormation, Menu_FormationClose};
/* D_801EC53C */
Callback g_MenuPartyChangeStepHandlers[3] = {func_801DA35C, Menu_UpdatePartyChange, func_801DA8E0};
static u8 s_gap_801EC548[48] = {
    0x11, 0x00, 0x3E, 0x00, 0x01, 0x00, 0x00, 0x00, 0x9D, 0x00, 0x41, 0x00, 0x03, 0x00, 0x00, 0x00,
    0x11, 0x00, 0x74, 0x00, 0x01, 0x00, 0x00, 0x00, 0x9D, 0x00, 0x75, 0x00, 0x03, 0x00, 0x00, 0x00,
    0x11, 0x00, 0xAA, 0x00, 0x01, 0x00, 0x00, 0x00, 0x9D, 0x00, 0xA9, 0x00, 0x03, 0x00, 0x00, 0x00,
};
/* D_801EC578 */
Callback g_MenuStartStep8SubStepHandlers[4] = {Menu_DoNothing, Menu_DoNothing_801DB594, Menu_DoNothing_801DB59C, Menu_DoNothing_801DB5A4};
static u8 s_gap_801EC588[4] = {
    0x0A, 0x0B, 0x00, 0x00,
};
/* D_801EC58C */
Callback g_MenuConfigScreenSubStepHandlers[3] = {func_801DB5E8, func_801DB65C, func_801DB67C};
/* D_801EC598 */
SpriteRunPart g_MenuCharacterFrameSprites[47] = {
    {0, 0, 0}, {0, 2, 2}, {3, 0, 1}, {3, 2, 3},
    {3, 5, 4}, {4, 0, 1}, {4, 2, 3}, {4, 5, 4},
    {5, 0, 1}, {5, 2, 3}, {5, 5, 4}, {6, 0, 1},
    {6, 2, 3}, {6, 5, 4}, {7, 0, 1}, {7, 2, 3},
    {7, 5, 4}, {8, 0, 1}, {8, 2, 3}, {8, 5, 4},
    {9, 0, 1}, {9, 2, 5}, {9, 3, 6}, {9, 4, 6},
    {9, 5, 7}, {10, 0, 8}, {11, 0, 9}, {11, 1, 10},
    {11, 2, 10}, {11, 3, 10}, {11, 4, 10}, {11, 5, 11},
    {11, 6, 12}, {12, 0, 13}, {12, 5, 14}, {13, 0, 13},
    {13, 5, 14}, {14, 0, 13}, {14, 5, 14}, {15, 0, 18},
    {15, 1, 16}, {15, 2, 16}, {15, 3, 16}, {15, 4, 16},
    {15, 5, 19}, {16, 0, 49}, {0, 0, SPRITE_RUN_END},
};
/* D_801EC628 */
SpriteRunPart g_MenuStatFrameLeft[14] = {
    {0, 0, 15}, {0, 1, 16}, {0, 2, 16}, {0, 3, 16},
    {0, 4, 16}, {0, 5, 17}, {1, 0, 9}, {1, 1, 10},
    {1, 2, 10}, {1, 3, 10}, {1, 4, 10}, {1, 5, 11},
    {1, 6, 12}, {0, 0, SPRITE_RUN_END},
};
/* D_801EC654 */
SpriteRunPart g_MenuStatFrameMiddle[3] = {
    {2, 0, 13}, {2, 5, 14}, {0, 0, SPRITE_RUN_END},
};
/* D_801EC660 */
SpriteRunPart g_MenuStatFrameRight[8] = {
    {18, 0, 18}, {18, 1, 16}, {18, 2, 16}, {18, 3, 16},
    {18, 4, 16}, {18, 5, 19}, {19, 0, 49}, {0, 0, SPRITE_RUN_END},
};
/* D_801EC678 */
SpriteRunPart g_MenuCaptionLeft[4] = {
    {0, 0, 40}, {0, 1, 43}, {0, 2, 45}, {0, 0, SPRITE_RUN_END},
};
/* D_801EC684 */
SpriteRunPart g_MenuCaptionMiddle[3] = {
    {1, 0, 41}, {1, 2, 46}, {0, 0, SPRITE_RUN_END},
};
/* D_801EC690 */
SpriteRunPart g_MenuCaptionRight[4] = {
    {12, 0, 42}, {12, 1, 44}, {12, 2, 47}, {0, 0, SPRITE_RUN_END},
};
/* D_801EC69C */
SpriteRunPart g_MenuClockCaption[6] = {
    {0, 0, 48}, {0, 2, 45}, {1, 2, 46}, {2, 2, 46},
    {3, 2, 46}, {0, 0, SPRITE_RUN_END},
};
/* D_801EC6B0 */
SpriteRunPart g_MenuFormationFrameLeft[11] = {
    {0, 0, 28}, {0, 1, 29}, {0, 2, 29}, {0, 3, 29},
    {0, 4, 36}, {1, 0, 9}, {1, 1, 10}, {1, 2, 10},
    {1, 3, 10}, {1, 4, 37}, {0, 0, SPRITE_RUN_END},
};
/* D_801EC6D4 */
SpriteRunPart g_MenuFormationFrameMiddle[3] = {
    {2, 0, 13}, {2, 4, 38}, {0, 0, SPRITE_RUN_END},
};
/* D_801EC6E0 */
SpriteRunPart g_MenuFormationFrameRight[7] = {
    {8, 0, 18}, {8, 1, 16}, {8, 2, 16}, {8, 3, 16},
    {8, 4, 39}, {9, 0, 49}, {0, 0, SPRITE_RUN_END},
};
/* D_801EC6F8 */
SpriteRunPart g_MenuCommandFrame[8] = {
    {0, 0, 50}, {0, 2, 51}, {1, 2, 52}, {2, 2, 52},
    {3, 2, 52}, {4, 2, 52}, {5, 2, 53}, {0, 0, SPRITE_RUN_END},
};
/* D_801EC710 */
SpriteRunPart g_MenuCommandFrameSelected[8] = {
    {0, 0, 54}, {0, 2, 55}, {1, 2, 56}, {2, 2, 56},
    {3, 2, 56}, {4, 2, 56}, {5, 2, 57}, {0, 0, SPRITE_RUN_END},
};
/* D_801EC728 */
SpriteRunPart g_MenuEquipCompareSprites[14] = {
    {0, 0, 11}, {1, 0, 12}, {4, 0, 1}, {5, 0, 1},
    {6, 0, 1}, {7, 0, 1}, {8, 0, 1}, {9, 0, 1},
    {10, 0, 1}, {11, 0, 1}, {12, 0, 9}, {14, 0, 10},
    {15, 0, 3}, {0, 0, SPRITE_RUN_END},
};
/* D_801EC754 */
SpriteRunPart g_MenuListTab2OffSprites[4] = {
    {0, 0, 11}, {1, 0, 20}, {2, 0, 12}, {0, 0, SPRITE_RUN_END},
};
/* D_801EC760 */
SpriteRunPart g_MenuInventoryTab1OffSprites[4] = {
    {15, 0, 9}, {17, 0, 10}, {18, 0, 21}, {0, 0, SPRITE_RUN_END},
};
/* D_801EC76C */
SpriteRunPart g_MenuListTab2OnSprites[4] = {
    {0, 0, 11}, {1, 0, 45}, {2, 0, 12}, {0, 0, SPRITE_RUN_END},
};
/* D_801EC778 */
SpriteRunPart g_MenuInventoryTab1OnSprites[4] = {
    {15, 0, 9}, {17, 0, 10}, {18, 0, 46}, {0, 0, SPRITE_RUN_END},
};
/* D_801EC784 */
SpriteRunPart g_MenuListTab1OffSprites[4] = {
    {15, 0, 9}, {17, 0, 10}, {18, 0, 31}, {0, 0, SPRITE_RUN_END},
};
/* D_801EC790 */
SpriteRunPart g_MenuListTab1OnSprites[4] = {
    {15, 0, 9}, {17, 0, 10}, {18, 0, 47}, {0, 0, SPRITE_RUN_END},
};
/* D_801EC79C */
SpriteRunPart g_MenuExperienceSprites[30] = {
    {0, 0, 11}, {1, 0, 12}, {4, 0, 1}, {5, 0, 1},
    {6, 0, 1}, {7, 0, 1}, {8, 0, 1}, {9, 0, 1},
    {10, 0, 9}, {12, 0, 10}, {13, 0, 3}, {0, 3, 4},
    {0, 4, 4}, {13, 3, 8}, {13, 4, 8}, {0, 5, 5},
    {1, 5, 6}, {2, 5, 6}, {3, 5, 6}, {4, 5, 6},
    {5, 5, 6}, {6, 5, 6}, {7, 5, 6}, {8, 5, 6},
    {9, 5, 6}, {10, 5, 6}, {11, 5, 6}, {12, 5, 6},
    {13, 5, 7}, {0, 0, SPRITE_RUN_END},
};
/* D_801EC7F8 */
SpriteRunPart g_MenuEquipStatSprites[30] = {
    {0, 0, 23}, {1, 0, 24}, {2, 0, 24}, {3, 0, 24},
    {4, 0, 24}, {5, 0, 25}, {6, 0, 26}, {7, 0, 26},
    {8, 0, 27}, {9, 0, 9}, {9, 1, 10}, {9, 2, 10},
    {9, 3, 10}, {9, 4, 10}, {9, 5, 11}, {9, 6, 12},
    {10, 0, 13}, {10, 5, 14}, {11, 0, 13}, {11, 5, 14},
    {12, 0, 13}, {12, 5, 14}, {13, 0, 18}, {13, 1, 16},
    {13, 2, 16}, {13, 3, 16}, {13, 4, 16}, {13, 5, 19},
    {14, 0, 49}, {0, 0, SPRITE_RUN_END},
};
/* D_801EC854 */
SpriteRunPart g_SaveSlotFrameSprites[73] = {
    {0, 0, 0}, {3, 0, 1}, {4, 0, 1}, {5, 0, 1},
    {6, 0, 1}, {7, 0, 1}, {8, 0, 1}, {9, 0, 1},
    {0, 2, 20}, {6, 2, 21}, {7, 2, 21}, {8, 2, 21},
    {9, 2, 21}, {10, 0, 8}, {11, 0, 9}, {12, 0, 13},
    {13, 0, 13}, {14, 0, 13}, {15, 0, 15}, {11, 1, 10},
    {15, 1, 16}, {11, 2, 10}, {15, 2, 16}, {11, 3, 10},
    {15, 3, 16}, {11, 4, 10}, {15, 4, 16}, {11, 5, 11},
    {11, 6, 12}, {12, 5, 14}, {13, 5, 14}, {14, 5, 14},
    {15, 5, 17}, {16, 0, 9}, {17, 0, 13}, {18, 0, 13},
    {19, 0, 13}, {20, 0, 15}, {16, 1, 10}, {20, 1, 16},
    {16, 2, 10}, {20, 2, 16}, {16, 3, 10}, {20, 3, 16},
    {16, 4, 10}, {20, 4, 16}, {16, 5, 11}, {16, 6, 12},
    {17, 5, 14}, {18, 5, 14}, {19, 5, 14}, {20, 5, 17},
    {21, 0, 9}, {22, 0, 13}, {23, 0, 13}, {24, 0, 13},
    {25, 0, 18}, {21, 1, 10}, {25, 1, 16}, {21, 2, 10},
    {25, 2, 16}, {21, 3, 10}, {25, 3, 16}, {21, 4, 10},
    {25, 4, 16}, {21, 5, 11}, {21, 6, 12}, {22, 5, 14},
    {23, 5, 14}, {24, 5, 14}, {25, 5, 19}, {25, 5, 19},
    {0, 0, SPRITE_RUN_END},
};
/* D_801EC930 */
u8 g_MenuLabelPoison[8] = "Pois" T_END;
/* D_801EC938 */
u8 g_MenuLabelConfusion[8] = "Conf" T_END;
/* D_801EC940 */
u8 g_MenuLabelPower[] = "Pwr";
/* D_801EC944 */
u8 g_MenuLabelDefense[] = "Def";
/* D_801EC948 */
u8 g_MenuLabelIntelligence[] = "Int";
/* D_801EC94C */
u8 g_MenuLabelAgility[] = "Agl";
/* D_801EC950: the sprite of each equipment row, read by Menu_DrawEquipmentPanel. */
u8 g_MenuEquipRowIcons[8] = {8, 10, 9, 11, 12, 12};
/* D_801EC958: the equipment panel caption, drawn by Menu_DrawEquipmentPanel. */
u8 g_MenuLabelEquip[8] = "EQUIP";
/* D_801EC960 */
u8 g_MenuLabelExp[4] = "EXP" T_END;
/* D_801EC964 */
u8 g_MenuLabelNext[8] = "NEXT" T_END;
/* D_801EC96C */
u8 g_MenuPortraitAtlas[48] = {0x78, 0x00, 0xB0, 0x02, 0x28, 0x30, 0xF0, 0x02, 0x50, 0x00, 0x20, 0x02, 0xA0, 0x00, 0xC0, 0x02, 0xC8, 0x00, 0xD0, 0x02, 0x28, 0x00, 0x00, 0x02, 0x50, 0x30, 0xD0, 0x01, 0x00, 0x00, 0x10, 0x02, 0x78, 0x30, 0xE0, 0x01, 0x78, 0x00, 0xB0, 0x02, 0x00, 0x30, 0xE0, 0x02, 0xA0, 0x30, 0xF0, 0x01};
/* D_801EC99C */
u8 g_MenuStatLabels[24] = "Pwr" T_END3 "Def" T_END3 "Int" T_END3 "Agl";
u32 D_801EC9B4 = 0;
s32 D_801EC9B8[5] = {-12, -4, 12, 4, 12};
/* D_801EC9CC */
u8 g_MenuCaptionIcon[4] = "`" T_END;
/* D_801EC9D0 */
u8 g_MenuClockColon[4] = ">" T_END;
static u8 s_CommandUse[4] = "Use" T_END;
static u8 s_CommandSort[8] = "Sort" T_END;
static u8 s_CommandDrop[8] = "Drop" T_END;
static u8 s_CommandEquip[8] = "Eqip" T_END;
static u8 s_CommandOption[8] = "Opti" T_END;
static u8 s_CommandAbility[8] = "Abil" T_END;
static u8 s_CommandBuy[4] = "Buy" T_END;
static u8 s_CommandSell[8] = "Sell" T_END;
static u8 s_CommandChange[8] = "Chng" T_END;
static u8 s_CommandRead[8] = "Read" T_END;
static u8 s_CommandVital[8] = "Vtal" T_END;
static u8 s_CommandQuit[8] = "Quit" T_END;
static u8 s_CommandFormation[8] = "Form" T_END;
static u8 s_CommandButton[8] = "Bttn" T_END;
static u8 s_CommandInit[8] = "Init" T_END;
static u8 s_CommandNote[8] = "Note" T_END;
static u8 s_CommandFast[8] = "Fast" T_END;
static u8 s_CommandPool[8] = "Pool" T_END;
static u8 s_CommandAlly[8] = "Ally" T_END;
static u8 s_CommandGene[8] = "Gene" T_END;
static u8 s_CommandType[8] = "Knd" T_END;
static u8 s_CommandLook[8] = "Look" T_END;
static u8 s_CommandEnd[4] = "End" T_END;

/* D_801ECA80 */
u8* g_MenuCommandLabels[23] = {
    s_CommandUse, s_CommandSort, s_CommandDrop, s_CommandEquip, s_CommandOption, s_CommandAbility,
    s_CommandBuy, s_CommandSell, s_CommandChange, s_CommandRead, s_CommandVital, s_CommandQuit,
    s_CommandFormation, s_CommandButton, s_CommandInit, s_CommandNote, s_CommandFast, s_CommandPool,
    s_CommandAlly, s_CommandGene, s_CommandType, s_CommandLook, s_CommandEnd,
};
/* D_801ECADC */
u8 g_MenuCommandRows[9][5] = {
    {0x04, 0x00, 0x01, 0x02, 0x0A},
    {0x04, 0x03, 0x04, 0x10, 0x11},
    {0x04, 0x05, 0x01, 0x0F, 0x13},
    {0x02, 0x06, 0x07, 0x00, 0x00},
    {0x02, 0x15, 0x08, 0x00, 0x00},
    {0x03, 0x09, 0x01, 0x02, 0x00},
    {0x02, 0x0B, 0x0E, 0x00, 0x00},
    {0x02, 0x0C, 0x12, 0x00, 0x00},
    {0x02, 0x14, 0x16, 0x00, 0x00},
};
/* D_801ECB0C */
u8 g_MenuEquipCompareLabels[24] = "Pwr" T_END3 "Def" T_END3 "Int" T_END3 "Agl";
/* D_801ECB24 */
u8 g_MenuEquipSlotIcons[8] = {8, 10, 9, 11, 12, 12, 0, 0};
/* D_801ECB2C */
u8 g_MenuEquipStatLabels[20] = "Pwr" T_END3 "Def" T_END3 "Agl";
/* clang-format off */
/* D_801ECB40 */
UvRect g_MenuClutStripCells[43] = {
 {0x00, 0x00, 0x20, 0x10},
 {0x00, 0x10, 0x20, 0x10},
 {0x00, 0x20, 0x20, 0x10},
 {0x00, 0x30, 0x20, 0x10},
 {0x00, 0x40, 0x20, 0x20},
 {0x00, 0x60, 0x20, 0x20},
 {0x20, 0x00, 0x20, 0x10},
 {0x20, 0x10, 0x20, 0x10},
 {0x20, 0x20, 0x20, 0x10},
 {0x20, 0x30, 0x20, 0x10},
 {0x20, 0x40, 0x20, 0x20},
 {0x20, 0x60, 0x20, 0x10},
 {0x20, 0x70, 0x20, 0x10},
 {0x40, 0x00, 0x20, 0x10},
 {0x40, 0x10, 0x20, 0x10},
 {0x40, 0x20, 0x20, 0x10},
 {0x40, 0x30, 0x20, 0x10},
 {0x40, 0x40, 0x20, 0x20},
 {0x40, 0x60, 0x20, 0x20},
 {0x60, 0x00, 0x20, 0x20},
 {0x60, 0x20, 0x20, 0x20},
 {0x60, 0x40, 0x20, 0x20},
 {0x60, 0x60, 0x20, 0x10},
 {0x60, 0x70, 0x20, 0x10},
 {0x80, 0x00, 0x20, 0x10},
 {0x80, 0x10, 0x20, 0x10},
 {0x80, 0x20, 0x20, 0x20},
 {0x80, 0x40, 0x20, 0x20},
 {0x80, 0x60, 0x20, 0x20},
 {0xA0, 0x00, 0x20, 0x20},
 {0xA0, 0x20, 0x20, 0x20},
 {0xA0, 0x40, 0x20, 0x20},
 {0xA0, 0x60, 0x20, 0x10},
 {0xA0, 0x70, 0x20, 0x10},
 {0xC0, 0x00, 0x20, 0x20},
 {0xC0, 0x20, 0x20, 0x20},
 {0xC0, 0x40, 0x20, 0x20},
 {0xC0, 0x60, 0x20, 0x20},
 {0xE0, 0x00, 0x20, 0x20},
 {0xE0, 0x20, 0x20, 0x20},
 {0xE0, 0x40, 0x20, 0x20},
 {0xE0, 0x60, 0x20, 0x10},
 {0xE0, 0x70, 0x20, 0x10},
};
/* clang-format on */
/* D_801ECBEC */
u8 g_MenuClutStripEntries[0x4C] = {
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x04, 0x05, 0x06, 0x07, 0x08, 0x01, 0x0B, 0x03, 0x04, 0x05, 0x0A, 0x05, 0x0C,
    0x07, 0x08, 0x09, 0x0D, 0x0E, 0x0D, 0x0E, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x0F, 0x10, 0x0E, 0x11, 0x12, 0x13,
    0x14, 0x15, 0x16, 0x17, 0x19, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x20, 0x21, 0x1A, 0x1B, 0x1F, 0x1A, 0x1B,
    0x1C, 0x1E, 0x20, 0x29, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x2A,
};
/* D_801ECC38 */
u8        g_MenuClutStripPalettes[4] = {0x00, 0x16, 0x2A, 0x3C};
static u8 s_InventoryTitleItem[8]    = "ITEM" T_END;
static u8 s_InventoryTitleWeapon[8]  = "WEAPON" T_END;
static u8 s_InventoryTitleArmor[8]   = "ARMOR" T_END;
static u8 s_InventoryTitleOption[8]  = "OPTION" T_END;
static u8 s_InventoryTitleVital[8]   = "VITAL" T_END;
/* D_801ECC64 */
u8*       g_MenuInventoryTitles[5]   = {s_InventoryTitleItem, s_InventoryTitleWeapon, s_InventoryTitleArmor,
                                        s_InventoryTitleOption, s_InventoryTitleVital};
static u8 s_AbilityTitleHeal[8]      = "HEAL" T_END;
static u8 s_AbilityTitleAssist[8]    = "ASSIST" T_END;
static u8 s_AbilityTitleAttack[8]    = "ATTACK" T_END;
static u8 s_AbilityTitleSkill[8]     = "SKILL" T_END;
/* D_801ECC98 */
u8* g_MenuAbilityListNames[4]   = {s_AbilityTitleHeal, s_AbilityTitleAssist, s_AbilityTitleAttack, s_AbilityTitleSkill};
static u8 s_EquipTitleItem[8]   = "ITEM" T_END;
static u8 s_EquipTitleWeapon[8] = "WEAPON" T_END;
static u8 s_EquipTitleArmor[8]  = "ARMOR" T_END;
static u8 s_EquipTitleOption[8] = "OPTION" T_END;
static u8 s_EquipTitleVital[8]  = "VITAL" T_END;
/* D_801ECCD0 */
u8*       g_MenuEquipTitles[5]  = {s_EquipTitleItem, s_EquipTitleWeapon, s_EquipTitleArmor, s_EquipTitleOption,
                                   s_EquipTitleVital};
Callback  g_MenuConfigStepHandlers[5]     = {Menu_ConfigOpen, Menu_ConfigChooseHeader, Menu_ConfigChooseOption,
                                             Menu_ConfigChooseButtons, Menu_ConfigClose};
/* D_801ECCF8 */
Callback  g_MenuConfigOpenStepHandlers[3] = {Menu_ConfigFadeIn, Menu_ConfigShow, Menu_ConfigSlideIn};
static u8 s_gap_801ECD04[24]              = {
    0xBE, 0x00, 0x00, 0x00, 0xC7, 0x00, 0x00, 0x00, 0xBD, 0x00, 0x00, 0x00,
    0xBC, 0x00, 0x00, 0x00, 0x00, 0x01, 0x06, 0x02, 0x03, 0x04, 0x00, 0x00,
};
/* D_801ECD1C */
Callback   g_MenuConfigCloseStepHandlers[2] = {Menu_ConfigSlideOut, Menu_StartNewGame};
/* D_801ECD24 */
StartLabel g_MenuConfigLabels[17]           = {
    {4, 0x1E, "Fast"  },
    {4, 0x42, "Med>"  },
    {4, 0x66, "Slow"  },
    {1, 0x14, "1"     },
    {1, 0x33, "2"     },
    {1, 0x52, "3"     },
    {1, 0x71, "4"     },
    {1, 0x14, "1"     },
    {1, 0x33, "2"     },
    {1, 0x52, "3"     },
    {1, 0x71, "4"     },
    {6, 0x26, "Stereo"},
    {4, 0x66, "Mono"  },
    {6, 0x26, "Off"   },
    {4, 0x66, "On"    },
    {6, 0x26, "Manual"},
    {4, 0x66, "Auto"  },
};
/* D_801ECDAC */
u8 g_MenuConfigGroupFirstLabels[8] = {0x00, 0x03, 0x07, 0x0B, 0x0D, 0x0F, 0x00, 0x00};
/* D_801ECDB4 */
u8 g_MenuConfigGroupLabelCounts[8] = {0x03, 0x04, 0x04, 0x02, 0x02, 0x00, 0x08, 0x2E};
/* D_801ECDBC */
u8 g_NameEntryGrid[3][8][12]       = {
    {
     {0xAB, 0xAC, 0xAD, 0xAE, 0xAF, 0xD1, 0xD2, 0xD3, 0xD4, 0xD5, 0x5D, 0x5C},
     {0xB0, 0xB1, 0xB2, 0xB3, 0xB4, 0xE2, 0xE3, 0xE4, 0xE5, 0xE6, 0x3D, 0x92},
     {0xB5, 0xB6, 0xB7, 0xB8, 0xB9, 0xE7, 0xE8, 0xE9, 0xEA, 0xEB, 0xFB, 0xFF},
     {0xBA, 0xBB, 0xBC, 0xBD, 0xBE, 0xEC, 0xED, 0xEE, 0xEF, 0xF0, 0x01, 0x01},
     {0xBF, 0xC0, 0xC1, 0xC2, 0xC3, 0xF1, 0xF2, 0xF3, 0xF4, 0xF5, 0x02, 0x02},
     {0xC4, 0xC5, 0xC6, 0xC7, 0xC8, 0xF6, 0xF7, 0xF8, 0xF9, 0xFA, 0x03, 0x03},
     {0xC9, 0xCA, 0xCB, 0xCC, 0xCD, 0xD9, 0xDA, 0xDB, 0xDC, 0xDD, 0x04, 0x04},
     {0xCE, 0xCF, 0xD0, 0xD6, 0xD8, 0xD7, 0xDE, 0xDF, 0xE0, 0xE1, 0x05, 0x05},
     },
    {
     {0x5B, 0x5C, 0x5D, 0x5E, 0x5F, 0x81, 0x82, 0x83, 0x84, 0x85, 0x5D, 0x5C},
     {0x60, 0x61, 0x62, 0x63, 0x64, 0x92, 0x93, 0x94, 0x95, 0x96, 0xFC, 0x92},
     {0x65, 0x66, 0x67, 0x68, 0x69, 0x97, 0x98, 0x99, 0x9A, 0x9B, 0x3E, 0xFF},
     {0x6A, 0x6B, 0x6C, 0x6D, 0x6E, 0x9C, 0x9D, 0x9E, 0x9F, 0xA0, 0x01, 0x01},
     {0x6F, 0x70, 0x71, 0x72, 0x73, 0xA1, 0xA2, 0xA3, 0xA4, 0xA5, 0x02, 0x02},
     {0x74, 0x75, 0x76, 0x77, 0x78, 0xA6, 0xA7, 0xA8, 0xA9, 0xAA, 0x03, 0x03},
     {0x79, 0x7A, 0x7B, 0x7C, 0x7D, 0x89, 0x8A, 0x8B, 0x8C, 0x8D, 0x04, 0x04},
     {0x7E, 0x7F, 0x80, 0x86, 0x88, 0x87, 0x8E, 0x8F, 0x90, 0x91, 0x05, 0x05},
     },
    {
     {0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4A, 0x5D, 0x5C},
     {0x4B, 0x4C, 0x4D, 0x4E, 0x4F, 0x50, 0x51, 0x52, 0x53, 0x54, 0x3D, 0x3C},
     {0x55, 0x56, 0x57, 0x58, 0x59, 0x5A, 0x00, 0x00, 0x00, 0x00, 0x3E, 0xFF},
     {0x61, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69, 0x6A, 0x01, 0x01},
     {0x6B, 0x6C, 0x6D, 0x6E, 0x6F, 0x70, 0x71, 0x72, 0x73, 0x74, 0x02, 0x02},
     {0x75, 0x76, 0x77, 0x78, 0x79, 0x7A, 0x00, 0x00, 0x00, 0x00, 0x03, 0x03},
     {0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x04, 0x04},
     {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
     },
};
/* The parts of g_SaveSlotFrameSprites again; no image or the executable reads this copy. */
static SpriteRunPart s_SaveSlotFrameSpritesCopy[73] = {
    {0,  0, 0             },
    {3,  0, 1             },
    {4,  0, 1             },
    {5,  0, 1             },
    {6,  0, 1             },
    {7,  0, 1             },
    {8,  0, 1             },
    {9,  0, 1             },
    {0,  2, 20            },
    {6,  2, 21            },
    {7,  2, 21            },
    {8,  2, 21            },
    {9,  2, 21            },
    {10, 0, 8             },
    {11, 0, 9             },
    {12, 0, 13            },
    {13, 0, 13            },
    {14, 0, 13            },
    {15, 0, 15            },
    {11, 1, 10            },
    {15, 1, 16            },
    {11, 2, 10            },
    {15, 2, 16            },
    {11, 3, 10            },
    {15, 3, 16            },
    {11, 4, 10            },
    {15, 4, 16            },
    {11, 5, 11            },
    {11, 6, 12            },
    {12, 5, 14            },
    {13, 5, 14            },
    {14, 5, 14            },
    {15, 5, 17            },
    {16, 0, 9             },
    {17, 0, 13            },
    {18, 0, 13            },
    {19, 0, 13            },
    {20, 0, 15            },
    {16, 1, 10            },
    {20, 1, 16            },
    {16, 2, 10            },
    {20, 2, 16            },
    {16, 3, 10            },
    {20, 3, 16            },
    {16, 4, 10            },
    {20, 4, 16            },
    {16, 5, 11            },
    {16, 6, 12            },
    {17, 5, 14            },
    {18, 5, 14            },
    {19, 5, 14            },
    {20, 5, 17            },
    {21, 0, 9             },
    {22, 0, 13            },
    {23, 0, 13            },
    {24, 0, 13            },
    {25, 0, 18            },
    {21, 1, 10            },
    {25, 1, 16            },
    {21, 2, 10            },
    {25, 2, 16            },
    {21, 3, 10            },
    {25, 3, 16            },
    {21, 4, 10            },
    {25, 4, 16            },
    {21, 5, 11            },
    {21, 6, 12            },
    {22, 5, 14            },
    {23, 5, 14            },
    {24, 5, 14            },
    {25, 5, 19            },
    {25, 5, 19            },
    {0,  0, SPRITE_RUN_END},
};
/* D_801ECFB8 */
SpriteRunPart g_MenuCampMemberFrame[54] = {
    {0,  0, 28            },
    {0,  1, 29            },
    {0,  2, 29            },
    {0,  3, 29            },
    {0,  4, 29            },
    {0,  5, 30            },
    {1,  0, 9             },
    {1,  1, 10            },
    {1,  2, 10            },
    {1,  3, 10            },
    {1,  4, 10            },
    {1,  5, 11            },
    {1,  6, 12            },
    {2,  0, 13            },
    {2,  5, 14            },
    {3,  0, 13            },
    {3,  5, 14            },
    {4,  0, 13            },
    {4,  5, 14            },
    {5,  0, 15            },
    {5,  1, 16            },
    {5,  2, 16            },
    {5,  3, 16            },
    {5,  4, 16            },
    {5,  5, 17            },
    {6,  0, 31            },
    {6,  3, 10            },
    {6,  4, 10            },
    {6,  5, 11            },
    {6,  6, 12            },
    {7,  0, 32            },
    {7,  2, 35            },
    {7,  5, 14            },
    {8,  0, 13            },
    {8,  5, 14            },
    {9,  0, 13            },
    {9,  5, 14            },
    {10, 0, 13            },
    {10, 5, 14            },
    {11, 0, 13            },
    {11, 5, 14            },
    {12, 0, 13            },
    {12, 5, 14            },
    {13, 0, 13            },
    {13, 5, 14            },
    {14, 0, 13            },
    {14, 5, 33            },
    {15, 0, 18            },
    {15, 1, 16            },
    {15, 2, 16            },
    {15, 3, 16            },
    {15, 4, 34            },
    {16, 0, 49            },
    {0,  0, SPRITE_RUN_END},
};
/* D_801ED05C */
SpriteRunPart g_NameEntryControlsFrame[54] = {
    {0,  0, 28            },
    {0,  1, 29            },
    {0,  2, 29            },
    {0,  3, 29            },
    {0,  4, 29            },
    {0,  5, 30            },
    {1,  0, 9             },
    {1,  1, 10            },
    {1,  2, 10            },
    {1,  3, 10            },
    {1,  4, 10            },
    {1,  5, 11            },
    {1,  6, 12            },
    {2,  0, 13            },
    {2,  5, 14            },
    {3,  0, 13            },
    {3,  5, 14            },
    {4,  0, 13            },
    {4,  5, 14            },
    {5,  0, 13            },
    {5,  5, 14            },
    {6,  0, 13            },
    {6,  5, 14            },
    {7,  0, 13            },
    {7,  5, 14            },
    {8,  0, 13            },
    {8,  5, 14            },
    {9,  0, 15            },
    {9,  1, 16            },
    {9,  2, 16            },
    {9,  3, 16            },
    {9,  4, 16            },
    {9,  5, 17            },
    {10, 0, 9             },
    {10, 1, 10            },
    {10, 2, 10            },
    {10, 3, 10            },
    {10, 4, 10            },
    {10, 5, 11            },
    {10, 6, 12            },
    {11, 0, 13            },
    {11, 5, 14            },
    {12, 0, 13            },
    {12, 5, 14            },
    {13, 0, 13            },
    {13, 5, 14            },
    {14, 0, 18            },
    {14, 1, 16            },
    {14, 2, 16            },
    {14, 3, 16            },
    {14, 4, 16            },
    {14, 5, 19            },
    {15, 0, 49            },
    {0,  0, SPRITE_RUN_END},
};
/* D_801ED100 */
u8       s_CampMenuState[8] ALIGNED(4)   = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00};
Callback g_MenuCampStepHandlers[5]       = {Menu_CampInit, Menu_UpdateCampChoice, Menu_UpdateCamp, Menu_UpdateLoadGame,
                                            Menu_ExitCamp};
/* D_801ED11C */
Callback g_MenuCampChoiceStepHandlers[7] = {Menu_CampChoiceBegin,      Menu_CampChoiceDelay,   Menu_CampChoiceScanCards,
                                            Menu_CampChoiceSetupSlide, Menu_CampChoiceSlideIn, Menu_CampChoicePick,
                                            Menu_CampChoiceEnd};
Callback D_801ED138[4] = {Menu_NameEntryInit, Menu_NameEntryFadeIn, Menu_NameEntryPick, Menu_NameEntryEnd};
/* D_801ED148 */
Callback g_MenuLoadGameStepHandlers[17] = {
    Menu_LoadGameFadeIn,      Menu_LoadGameHeaderIn,     Menu_LoadGameShowChecking,  Menu_LoadGameScanCards,
    Menu_LoadGameCardPanelIn, Menu_LoadGameChooseCard,   Menu_LoadGameReadDirectory, Menu_LoadGameCardPanelOut,
    Menu_LoadGameSlotsIn,     Menu_LoadGameChooseSlot,   Menu_LoadGameConfirm,       SAVE_RunLoadVerify,
    Menu_LoadGameSlotsOut,    Menu_LoadGameReportStatus, Menu_LoadGameShowMessage,   Menu_LoadGameFadeOut,
    SAVE_RunLoadRestore};
u8        D_801ED18C               = 0x00;
static u8 s_gap_801ED18D           = 0x00;
static u8 s_gap_801ED18E           = 0x00;
static u8 s_gap_801ED18F           = 0x00;
static u8 s_gap_801ED190           = 0x4F;
static u8 s_gap_801ED191           = 0x4B;
static u8 s_gap_801ED192           = 0x00;
static u8 s_gap_801ED193           = 0x00;
static u8 s_gap_801ED194           = 0x44;
static u8 s_gap_801ED195           = 0x65;
static u8 s_gap_801ED196           = 0x6C;
static u8 s_gap_801ED197           = 0x00;
static u8 s_gap_801ED198           = 0x4E;
static u8 s_gap_801ED199           = 0x65;
static u8 s_gap_801ED19A           = 0x78;
static u8 s_gap_801ED19B           = 0x74;
static u8 s_gap_801ED19C           = 0x00;
static u8 s_gap_801ED19D           = 0x00;
static u8 s_gap_801ED19E           = 0x00;
static u8 s_gap_801ED19F           = 0x00;
static u8 s_gap_801ED1A0           = 0x42;
static u8 s_gap_801ED1A1           = 0x61;
static u8 s_gap_801ED1A2           = 0x63;
static u8 s_gap_801ED1A3           = 0x6B;
static u8 s_gap_801ED1A4           = 0x00;
static u8 s_gap_801ED1A5           = 0x00;
static u8 s_gap_801ED1A6           = 0x00;
static u8 s_gap_801ED1A7           = 0x00;
static u8 s_gap_801ED1A8           = 0x00;
static u8 s_gap_801ED1A9           = 0x00;
static u8 s_gap_801ED1AA           = 0x00;
static u8 s_gap_801ED1AB           = 0x00;
static u8 s_gap_801ED1AC           = 0x00;
static u8 s_gap_801ED1AD           = 0x00;
static u8 s_gap_801ED1AE           = 0x00;
static u8 s_gap_801ED1AF           = 0x00;
static u8 s_gap_801ED1B0           = 0x00;
static u8 s_gap_801ED1B1           = 0x00;
static u8 s_gap_801ED1B2           = 0x00;
static u8 s_gap_801ED1B3           = 0x00;
static u8 s_gap_801ED1B4           = 0x3E;
static u8 s_gap_801ED1B5           = 0x00;
static u8 s_gap_801ED1B6           = 0x00;
static u8 s_gap_801ED1B7           = 0x00;
static u8 s_gap_801ED1B8           = 0x90;
static u8 s_gap_801ED1B9           = 0xD1;
static u8 s_gap_801ED1BA           = 0x1E;
static u8 s_gap_801ED1BB           = 0x80;
static u8 s_gap_801ED1BC           = 0x94;
static u8 s_gap_801ED1BD           = 0xD1;
static u8 s_gap_801ED1BE           = 0x1E;
static u8 s_gap_801ED1BF           = 0x80;
static u8 s_gap_801ED1C0           = 0x98;
static u8 s_gap_801ED1C1           = 0xD1;
static u8 s_gap_801ED1C2           = 0x1E;
static u8 s_gap_801ED1C3           = 0x80;
static u8 s_gap_801ED1C4           = 0xA0;
static u8 s_gap_801ED1C5           = 0xD1;
static u8 s_gap_801ED1C6           = 0x1E;
static u8 s_gap_801ED1C7           = 0x80;
static u8 s_gap_801ED1C8           = 0xA8;
static u8 s_gap_801ED1C9           = 0xD1;
static u8 s_gap_801ED1CA           = 0x1E;
static u8 s_gap_801ED1CB           = 0x80;
static u8 s_gap_801ED1CC           = 0xAC;
static u8 s_gap_801ED1CD           = 0xD1;
static u8 s_gap_801ED1CE           = 0x1E;
static u8 s_gap_801ED1CF           = 0x80;
static u8 s_gap_801ED1D0           = 0xB0;
static u8 s_gap_801ED1D1           = 0xD1;
static u8 s_gap_801ED1D2           = 0x1E;
static u8 s_gap_801ED1D3           = 0x80;
static u8 s_gap_801ED1D4           = 0xB4;
static u8 s_gap_801ED1D5           = 0xD1;
static u8 s_gap_801ED1D6           = 0x1E;
static u8 s_gap_801ED1D7           = 0x80;
/* Stride 3: func_801E7210 takes the row at [panel_index * 3]. needs: type, the three members. */
/* D_801ED1D8 */
u8        s_PanelIconSelectors[24] = {0x01, 0x02, 0x04, 0x01, 0x03, 0x03, 0x00, 0x02, 0x04, 0x01, 0x02, 0x04,
                                      0x00, 0x04, 0x02, 0x01, 0x03, 0x03, 0x00, 0x0A, 0x01, 0x05, 0x05, 0x01};
/* D_801ED1F0 */
u8        s_PanelIconValues[52]    = {
    0xFD, 0xFE, 0xFE, 0xFF, 0xFF, 0x00, 0x01, 0x01, 0x02, 0x03, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x00,
    0xA0, 0x00, 0xE5, 0x01, 0x00, 0x00, 0xA0, 0x00, 0x30, 0x00, 0x30, 0x00, 0xE5, 0x01, 0x00, 0x00, 0x00, 0x00,
    0xE0, 0x00, 0x80, 0x00, 0xE4, 0x01, 0x00, 0x00, 0x80, 0x00, 0x60, 0x00, 0x80, 0x00, 0xE4, 0x01,
};
/* D_801ED224 */
MenuAbilityCallback g_MenuAbilityUseHandlers[10] = {func_801E792C,
                                                    Menu_Ability_RestoreHPByInt20,
                                                    Menu_Ability_RestoreHPByInt40,
                                                    Menu_Ability_RestoreHPFull,
                                                    Menu_Ability_RestoreHPByInt40Party,
                                                    Menu_Ability_RestoreHPByInt120Party,
                                                    Menu_Ability_CurePoison,
                                                    func_801E7C70,
                                                    Menu_Ability_CureConfusionPoison,
                                                    Menu_Ability_RestoreHPFullCureConfusionPoison};
/* D_801ED24C */
MenuItemCallback    g_MenuItemUseHandlers[34]    = {func_801E7EB4,
                                                    func_801E7EBC,
                                                    Menu_Item_RestoreHP40,
                                                    Menu_Item_RestoreHP100,
                                                    Menu_Item_RestoreHPFull,
                                                    Menu_Item_RestoreHP100Party,
                                                    Menu_Item_RestoreAP20,
                                                    Menu_Item_RestoreAP100,
                                                    Menu_Item_RestoreHP5CureStatusChance,
                                                    Item_CurePoison,
                                                    Item_CureBlind,
                                                    Menu_Item_CurePetrify,
                                                    Menu_Item_CureConfusionPoison,
                                                    Item_Revive,
                                                    Menu_Item_RestoreHPFullCureStatusParty,
                                                    Item_AddMaxHP,
                                                    Item_AddMaxAP,
                                                    Item_AddPower,
                                                    Item_AddDefense,
                                                    Item_AddAgility,
                                                    Item_AddIntelligence,
                                                    Item_AddWillpower,
                                                    Menu_Item_AddFatigueFullHP,
                                                    Menu_Item_RestoreHP1,
                                                    Menu_Item_RestoreAP5,
                                                    Menu_Item_RestoreHP80,
                                                    Menu_Item_RestoreHP80Party,
                                                    Menu_Item_RestoreHP240Party,
                                                    Item_CurePoisonParty,
                                                    Menu_Item_RestoreAP40,
                                                    Menu_Item_RestoreAP5_801E8B38,
                                                    Menu_Item_RestoreHP5,
                                                    func_801E8BA0,
                                                    Menu_Item_SetDesertReserve};
/* D_801ED2D4 */
u8                  g_SaveRecordTypeCommands[92] = {
    0x00, 0x01, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0F, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x00, 0x00, 0x00, 0x1F, 0x08, 0x00,
    0x00, 0x03, 0x01, 0x1F, 0x16, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x17,
    0x01, 0x00, 0x02, 0x1E, 0x00, 0x19, 0x00, 0x1A, 0x1B, 0x17, 0x01, 0x1C, 0x1E, 0x19, 0x06, 0x00, 0x00, 0x00, 0x1B,
    0x0E, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1F, 0x20, 0x00, 0x00, 0x03, 0x21};
/* D_801ED330 */
Callback g_MenuStartPanelModeHandlers[MENU_START_MODE_COUNT] = {
    Menu_CharacterPanel,   Menu_ZennyPanel,        Menu_PlayTimePanel,   Menu_CampIconsPanel,      Menu_TitlePanel,
    Menu_StatsPanel,       Menu_EquipmentPanel,    Menu_ExperiencePanel, Menu_ExperienceNextPanel, Menu_MessagePanel,
    Menu_CursorFramePanel, Menu_FormationPanel,    Menu_InventoryPanel,  Menu_CommandsPanel,       UI_CursorDrawPanel,
    Menu_SortPanel,        Menu_EquipComparePanel, Menu_AbilitiesPanel,  Menu_EquipChoicePanel,    Menu_PartyListPanel,
    Menu_GenePanel};
/* D_801ED384 */
Callback g_MenuStartCharacterStepHandlers[MENU_START_PANEL0_STATE_COUNT] = {Menu_PanelIdle,
                                                                            Menu_CharacterPanelSlideRight,
                                                                            Menu_CharacterPanelSlideEdge,
                                                                            Menu_CharacterPanelSlideLeft,
                                                                            Menu_CharacterPanelSlideRight2,
                                                                            Menu_CharacterPanelSlideUp,
                                                                            Menu_CharacterPanelAdvanceY,
                                                                            Menu_CharacterPanelSlideOut,
                                                                            Menu_CharacterPanelClamp,
                                                                            Menu_CharacterPanelSlideOutRight,
                                                                            Menu_CharacterPanelSlideLeft2};
/* D_801ED3B0 */
Callback g_MenuStartZennyStepHandlers[MENU_START_PANEL1_STATE_COUNT]     = {Menu_PanelIdle, Menu_ZennyPanelSlideOut,
                                                                            Menu_ZennyPanelSlideLeft};
/* D_801ED3BC */
Callback g_MenuStartPlayTimeStepHandlers[MENU_START_PANEL2_STATE_COUNT]  = {Menu_PanelIdle, Menu_PlayTimePanelSlideOut,
                                                                            Menu_PlayTimePanelClamp};
/* D_801ED3C8 */
Callback g_MenuStartCampIconsStepHandlers[MENU_START_PANEL3_STATE_COUNT] = {Menu_PanelIdle, Menu_CampIconsPanelSlideOut,
                                                                            Menu_CampIconsPanelSlideDown};
/* D_801ED3D4 */
Callback g_MenuStartTitleStepHandlers[MENU_START_PANEL4_STATE_COUNT]     = {Menu_PanelIdle, Menu_TitlePanelSlideOut,
                                                                            Menu_TitlePanelSlideIn};
/* D_801ED3E0 */
Callback g_MenuStartStatsStepHandlers[MENU_START_PANEL5_STATE_COUNT]     = {
    Menu_PanelIdle,          Menu_StatsPanelSlideOut,  Menu_StatsPanelSlideToCard, Menu_StatsPanelSlideUp,
    Menu_StatsPanelAdvanceY, Menu_StatsPanelSlideLeft, Menu_StatsPanelSlideRight};
/* D_801ED3FC */
Callback g_MenuStartEquipmentStepHandlers[MENU_START_PANEL6_STATE_COUNT] = {Menu_PanelIdle, Menu_EquipmentPanelSlideOut,
                                                                            Menu_EquipmentPanelSlideLeft};
/* D_801ED408 */
Callback g_MenuExperienceStepHandlers[MENU_START_PANEL7_STATE_COUNT] = {Menu_PanelIdle, Menu_ExperiencePanelSlideLeft,
                                                                        Menu_ExperiencePanelSlideRight};
/* D_801ED414 */
Callback g_MenuExperienceNextStepHandlers[MENU_START_PANEL8_STATE_COUNT] = {
    Menu_PanelIdle, Menu_ExperienceNextPanelSlideOut, Menu_ExperienceNextPanelSlideRight};
/* D_801ED420 */
Callback g_MenuStartMessageStepHandlers[MENU_START_PANEL9_STATE_COUNT] = {Menu_PanelIdle, Menu_MessagePanelSlideOut,
                                                                          Menu_MessagePanelSlideIn};
/* The width and height of the frame the cursor-frame panel draws, by its frame type (panel task byte 0x0A). */
/* D_801ED42C */
Vec2U16  g_MenuStartCursorFrames[4]                                    = {
    {0x0110, 0x34},
    {0x80,   0x34},
    {0x44,   0x34},
    {0x80,   0x30}
};
/* D_801ED43C */
Callback g_MenuFormationPanelStepHandlers[MENU_START_PANEL11_STATE_COUNT] = {
    Menu_PanelIdle, Menu_FormationPanelSlideOut, Menu_FormationPanelSlideIn};
/* D_801ED448 */
Callback g_MenuStartInventoryStepHandlers[MENU_START_PANEL12_STATE_COUNT] = {
    Menu_PanelIdle, Menu_InventoryPanelSlideOut, Menu_InventoryPanelSlideRight, Menu_InventoryPanelSlideOutRight,
    UI_PanelSlideLeft};
/* D_801ED45C */
Callback g_MenuStartCommandsStepHandlers[MENU_START_PANEL13_STATE_COUNT] = {Menu_PanelIdle, Menu_CommandsPanelSlideOut,
                                                                            Menu_AdvancePanelY};
/* D_801ED468 */
SpriteRunPart g_MenuSortWindowHeader[12]                                 = {
    {0,  0, 11            },
    {1,  0, 12            },
    {4,  0, 1             },
    {5,  0, 1             },
    {6,  0, 1             },
    {7,  0, 1             },
    {8,  0, 1             },
    {9,  0, 1             },
    {10, 0, 9             },
    {12, 0, 10            },
    {13, 0, 3             },
    {0,  0, SPRITE_RUN_END},
};
/* D_801ED48C */
SpriteRunPart g_MenuSortRowFrame[3] = {
    {0,  0, 4             },
    {13, 0, 8             },
    {0,  0, SPRITE_RUN_END},
};
/* D_801ED498 */
SpriteRunPart g_MenuSortWindowFooter[15] ALIGNED(4) = {
    {0,  0, 5             },
    {1,  0, 6             },
    {2,  0, 6             },
    {3,  0, 6             },
    {4,  0, 6             },
    {5,  0, 6             },
    {6,  0, 6             },
    {7,  0, 6             },
    {8,  0, 6             },
    {9,  0, 6             },
    {10, 0, 6             },
    {11, 0, 6             },
    {12, 0, 6             },
    {13, 0, 7             },
    {0,  0, SPRITE_RUN_END},
};
static u8 s_SortTitle[8]          = "SORT";
static u8 s_SortManual[12]        = "ManualSort";
static u8 s_SortNormalItem[12]    = "NormalItem";
static u8 s_SortCombatItem[12]    = "CombatItem";
static u8 s_SortPower[8]          = "Power";
static u8 s_SortDefense[8]        = "Defence";
static u8 s_SortType[8]           = "Kind";
static u8 s_SortHighAP[8]         = "High"
                                    "\xFF"
                                    "AP";
static u8 s_SortLowAP[8]          = "Low"
                                    "\xFF"
                                    "AP";
static u8 s_SortNormalAbility[12] = "NormalAbil";
static u8 s_SortCombatAbility[12] = "CombatAbil";
/* D_801ED534 */
u8*       g_MenuSortLabels[11]    = {s_SortTitle, s_SortManual,        s_SortNormalItem,   s_SortCombatItem,
                                     s_SortPower, s_SortDefense,       s_SortType,         s_SortHighAP,
                                     s_SortLowAP, s_SortNormalAbility, s_SortCombatAbility};
/* D_801ED560 */
u8        g_MenuSortLists[7][6]   = {
    {3, 1, 2, 3, 0, 0},
    {2, 1, 4, 0, 0, 0},
    {3, 1, 5, 6, 0, 0},
    {2, 1, 6, 0, 0, 0},
    {1, 1, 0, 0, 0, 0},
    {3, 1, 7, 8, 0, 0},
    {3, 1, 7, 8, 0, 0},
};
/* D_801ED58C */
Callback g_MenuStartEquipCompareStepHandlers[MENU_START_PANEL16_STATE_COUNT] = {
    Menu_PanelIdle, Menu_EquipComparePanelSlideOut, Menu_EquipComparePanelSlideLeft, Menu_EquipComparePanelSlideEdge,
    Menu_EquipComparePanelSlideRight};
/* D_801ED5A0 */
Callback g_MenuStartAbilitiesStepHandlers[MENU_START_PANEL17_STATE_COUNT] = {
    Menu_PanelIdle, Menu_AbilitiesPanelSlideOut, Menu_AbilitiesPanelSlideLeft, Menu_AbilitiesPanelSlideRight,
    Menu_AbilitiesPanelSlideEdge};
/* D_801ED5B4 */
Callback g_MenuEquipChoiceStepHandlers[MENU_START_PANEL18_STATE_COUNT] = {
    Menu_PanelIdle, Menu_EquipChoicePanelSlideOut, Menu_EquipChoicePanelSlideRight, Menu_EquipChoicePanelSlideOutRight,
    func_801EA900};
/* D_801ED5C8 */
Callback  g_MenuPartyListStepHandlers[MENU_START_PANEL19_STATE_COUNT] = {Menu_PanelIdle, Menu_PartyListPanelSlideOut,
                                                                         Menu_PartyListPanelSlideLeft};
static u8 s_gap_801ED5D4[16]                                          = {
    0xFF, 0xFF, 0xA0, 0x62, 0x00, 0x00, 0x00, 0x00, 0x64, 0x88, 0x81, 0x88, 0x00, 0x00, 0x00, 0x00,
};
/* D_801ED5E4 */
Callback      g_MenuGeneStepHandlers[MENU_START_PANEL20_STATE_COUNT] = {Menu_PanelIdle, Menu_GenePanelSlideOut,
                                                                        Menu_GenePanelSlideLeft};
/* D_801ED5F0 */
SpriteRunPart g_MenuGeneBarLeft[4]                                   = {
    {0, 0, 11            },
    {1, 0, 20            },
    {2, 0, 12            },
    {0, 0, SPRITE_RUN_END},
};
/* D_801ED5FC */
SpriteRunPart g_MenuGeneBarRight[4] = {
    {15, 0, 9             },
    {17, 0, 10            },
    {18, 0, 21            },
    {0,  0, SPRITE_RUN_END},
};
/* D_801ED608 */
u8 g_MenuGeneTitle[8] = {
    'G', 'E', 'N', 'E', 0x00, 0x66, 0x6C, 0x61, /* retail bytes after the terminator */
};
/* D_801ED610 */
u8        s_PartyCharacterIds[3]           = {0x00, 0x00, 0x00};
static u8 s_gap_801ED613                   = 0x00;
static u8 s_gap_801ED614                   = 0x00;
static u8 s_gap_801ED615                   = 0x00;
static u8 s_gap_801ED616                   = 0x00;
static u8 s_gap_801ED617                   = 0x00;
s8        D_801ED618                       = 0x00;
static u8 s_gap_801ED619                   = 0x00;
static u8 s_gap_801ED61A                   = 0x00;
static u8 s_gap_801ED61B                   = 0x00;
static u8 s_gap_801ED61C                   = 0x00;
static u8 s_gap_801ED61D                   = 0x00;
static u8 s_gap_801ED61E                   = 0x02;
static u8 s_gap_801ED61F                   = 0x64;
u8        D_801ED620                       = 0x00;
static u8 s_gap_801ED621                   = 0x00;
static u8 s_gap_801ED622                   = 0x00;
static u8 s_gap_801ED623                   = 0x00;
static u8 s_gap_801ED624                   = 0x00;
static u8 s_gap_801ED625                   = 0x00;
static u8 s_gap_801ED626                   = 0x00;
static u8 s_gap_801ED627                   = 0x00;
static u8 s_gap_801ED628                   = 0x00;
static u8 s_gap_801ED629                   = 0x00;
static u8 s_gap_801ED62A                   = 0x00;
static u8 s_gap_801ED62B                   = 0x00;
static u8 s_gap_801ED62C                   = 0x00;
static u8 s_gap_801ED62D                   = 0x00;
static u8 s_gap_801ED62E                   = 0x00;
static u8 s_gap_801ED62F                   = 0x00;
static u8 s_gap_801ED630                   = 0x00;
static u8 s_gap_801ED631                   = 0x00;
static u8 s_gap_801ED632                   = 0x00;
static u8 s_gap_801ED633                   = 0x00;
static u8 s_gap_801ED634                   = 0x00;
static u8 s_gap_801ED635                   = 0x00;
static u8 s_gap_801ED636                   = 0x00;
static u8 s_gap_801ED637                   = 0x00;
static u8 s_gap_801ED638                   = 0x00;
static u8 s_gap_801ED639                   = 0x00;
static u8 s_gap_801ED63A                   = 0x00;
static u8 s_gap_801ED63B                   = 0x00;
/* D_801ED63C */
u8        g_EquipPreview[EQUIP_SLOT_COUNT] = {0};
static u8 s_gap_801ED642                   = 0x00;
static u8 s_gap_801ED643                   = 0x00;
static u8 s_gap_801ED644                   = 0x00;
static u8 s_gap_801ED645                   = 0x08;
static u8 s_gap_801ED646                   = 0x00;
static u8 s_gap_801ED647                   = 0x08;
s8        D_801ED648                       = 0x00;
static u8 s_gap_801ED649                   = 0x00;
static u8 s_gap_801ED64A                   = 0x00;
static u8 s_gap_801ED64B                   = 0x00;
static u8 s_gap_801ED64C                   = 0x00;
static u8 s_gap_801ED64D                   = 0x00;
static u8 s_gap_801ED64E                   = 0x00;
static u8 s_gap_801ED64F                   = 0x00;
static u8 s_gap_801ED650                   = 0x00;
static u8 s_gap_801ED651                   = 0x00;
static u8 s_gap_801ED652                   = 0x00;
static u8 s_gap_801ED653                   = 0x00;
static u8 s_gap_801ED654                   = 0x00;
static u8 s_gap_801ED655                   = 0x00;
static u8 s_gap_801ED656                   = 0x00;
static u8 s_gap_801ED657                   = 0x00;
static u8 s_gap_801ED658                   = 0x00;
static u8 s_gap_801ED659                   = 0x00;
static u8 s_gap_801ED65A                   = 0x00;
static u8 s_gap_801ED65B                   = 0x00;
static u8 s_gap_801ED65C                   = 0x54;
static u8 s_gap_801ED65D                   = 0x42;
static u8 s_gap_801ED65E                   = 0x4C;
static u8 s_gap_801ED65F                   = 0x00;
static u8 s_gap_801ED660                   = 0x00;
static u8 s_gap_801ED661                   = 0x00;
static u8 s_gap_801ED662                   = 0x00;
static u8 s_gap_801ED663                   = 0x00;
static u8 s_gap_801ED664                   = 0x00;
static u8 s_gap_801ED665                   = 0x00;
static u8 s_gap_801ED666                   = 0x00;
static u8 s_gap_801ED667                   = 0x00;
static u8 s_gap_801ED668                   = 0x00;
static u8 s_gap_801ED669                   = 0x00;
static u8 s_gap_801ED66A                   = 0x00;
static u8 s_gap_801ED66B                   = 0x00;
static u8 s_gap_801ED66C                   = 0x00;
static u8 s_gap_801ED66D                   = 0x00;
static u8 s_gap_801ED66E                   = 0x00;
static u8 s_gap_801ED66F                   = 0x00;
static u8 s_gap_801ED670                   = 0x00;
static u8 s_gap_801ED671                   = 0x00;
static u8 s_gap_801ED672                   = 0x00;
static u8 s_gap_801ED673                   = 0x00;
static u8 s_gap_801ED674                   = 0x00;
static u8 s_gap_801ED675                   = 0x00;
static u8 s_gap_801ED676                   = 0x00;
static u8 s_gap_801ED677                   = 0x00;
static u8 s_gap_801ED678                   = 0x00;
static u8 s_gap_801ED679                   = 0x00;
static u8 s_gap_801ED67A                   = 0x00;
static u8 s_gap_801ED67B                   = 0x00;
static u8 s_gap_801ED67C                   = 0x00;
static u8 s_gap_801ED67D                   = 0x00;
static u8 s_gap_801ED67E                   = 0x00;
static u8 s_gap_801ED67F                   = 0x00;
static u8 s_gap_801ED680                   = 0x00;
static u8 s_gap_801ED681                   = 0x00;
static u8 s_gap_801ED682                   = 0x00;
static u8 s_gap_801ED683                   = 0x00;
static u8 s_gap_801ED684                   = 0x00;
static u8 s_gap_801ED685                   = 0x00;
static u8 s_gap_801ED686                   = 0x00;
static u8 s_gap_801ED687                   = 0x00;
static u8 s_gap_801ED688                   = 0x00;
static u8 s_gap_801ED689                   = 0x00;
static u8 s_gap_801ED68A                   = 0x00;
static u8 s_gap_801ED68B                   = 0x00;
/* D_801ED68C */
u8        g_MenuPartyCommand               = 0x00;
static u8 s_gap_801ED68D                   = 0x00;
static u8 s_gap_801ED68E                   = 0x00;
static u8 s_gap_801ED68F                   = 0x00;
static u8 s_gap_801ED690                   = 0x00;
static u8 s_gap_801ED691                   = 0x00;
static u8 s_gap_801ED692                   = 0x00;
static u8 s_gap_801ED693                   = 0x00;
static u8 s_gap_801ED694                   = 0x00;
static u8 s_gap_801ED695                   = 0x00;
static u8 s_gap_801ED696                   = 0x00;
static u8 s_gap_801ED697                   = 0x00;
static u8 s_gap_801ED698                   = 0x00;
static u8 s_gap_801ED699                   = 0x00;
static u8 s_gap_801ED69A                   = 0x00;
static u8 s_gap_801ED69B                   = 0x00;
static u8 s_gap_801ED69C                   = 0x00;
static u8 s_gap_801ED69D                   = 0x00;
static u8 s_gap_801ED69E                   = 0x00;
static u8 s_gap_801ED69F                   = 0x00;
u8        D_801ED6A0                       = 0x00;
static u8 s_gap_801ED6A1                   = 0x00;
static u8 s_gap_801ED6A2                   = 0x00;
static u8 s_gap_801ED6A3                   = 0x00;
static u8 s_gap_801ED6A4                   = 0x7A;
static u8 s_gap_801ED6A5                   = 0x06;
static u8 s_gap_801ED6A6                   = 0x00;
static u8 s_gap_801ED6A7                   = 0x00;
static u8 s_gap_801ED6A8                   = 0x00;
static u8 s_gap_801ED6A9                   = 0x00;
static u8 s_gap_801ED6AA                   = 0x00;
static u8 s_gap_801ED6AB                   = 0x00;
static u8 s_gap_801ED6AC                   = 0x00;
static u8 s_gap_801ED6AD                   = 0x00;
static u8 s_gap_801ED6AE                   = 0x00;
static u8 s_gap_801ED6AF                   = 0x00;
static u8 s_gap_801ED6B0                   = 0x00;
static u8 s_gap_801ED6B1                   = 0x00;
static u8 s_gap_801ED6B2                   = 0x00;
static u8 s_gap_801ED6B3                   = 0x00;
static u8 s_gap_801ED6B4                   = 0x00;
static u8 s_gap_801ED6B5                   = 0x00;
static u8 s_gap_801ED6B6                   = 0x00;
static u8 s_gap_801ED6B7                   = 0x00;
static u8 s_gap_801ED6B8                   = 0x00;
static u8 s_gap_801ED6B9                   = 0x00;
static u8 s_gap_801ED6BA                   = 0x00;
static u8 s_gap_801ED6BB                   = 0x00;
static u8 s_gap_801ED6BC                   = 0x00;
static u8 s_gap_801ED6BD                   = 0x00;
static u8 s_gap_801ED6BE                   = 0x00;
static u8 s_gap_801ED6BF                   = 0x00;
static u8 s_gap_801ED6C0                   = 0x00;
static u8 s_gap_801ED6C1                   = 0x00;
static u8 s_gap_801ED6C2                   = 0x00;
static u8 s_gap_801ED6C3                   = 0x00;
static u8 s_gap_801ED6C4                   = 0x00;
static u8 s_gap_801ED6C5                   = 0x00;
static u8 s_gap_801ED6C6                   = 0x00;
static u8 s_gap_801ED6C7                   = 0x00;
static u8 s_gap_801ED6C8                   = 0x00;
static u8 s_gap_801ED6C9                   = 0x00;
static u8 s_gap_801ED6CA                   = 0x00;
static u8 s_gap_801ED6CB                   = 0x00;
static u8 s_gap_801ED6CC                   = 0x00;
static u8 s_gap_801ED6CD                   = 0x00;
static u8 s_gap_801ED6CE                   = 0x00;
static u8 s_gap_801ED6CF                   = 0x00;
static u8 s_gap_801ED6D0                   = 0x00;
static u8 s_gap_801ED6D1                   = 0x00;
static u8 s_gap_801ED6D2                   = 0x00;
static u8 s_gap_801ED6D3                   = 0x00;
static u8 s_gap_801ED6D4                   = 0x00;
static u8 s_gap_801ED6D5                   = 0x00;
static u8 s_gap_801ED6D6                   = 0x00;
static u8 s_gap_801ED6D7                   = 0x00;
static u8 s_gap_801ED6D8                   = 0x00;
static u8 s_gap_801ED6D9                   = 0x00;
static u8 s_gap_801ED6DA                   = 0x00;
static u8 s_gap_801ED6DB                   = 0x00;
static u8 s_gap_801ED6DC                   = 0x00;
static u8 s_gap_801ED6DD                   = 0x00;
static u8 s_gap_801ED6DE                   = 0x00;
static u8 s_gap_801ED6DF                   = 0x00;
static u8 s_gap_801ED6E0                   = 0x00;
static u8 s_gap_801ED6E1                   = 0x00;
static u8 s_gap_801ED6E2                   = 0x00;
static u8 s_gap_801ED6E3                   = 0x00;
static u8 s_gap_801ED6E4                   = 0x00;
static u8 s_gap_801ED6E5                   = 0x00;
static u8 s_gap_801ED6E6                   = 0x00;
static u8 s_gap_801ED6E7                   = 0x00;
static u8 s_gap_801ED6E8                   = 0x00;
static u8 s_gap_801ED6E9                   = 0x00;
static u8 s_gap_801ED6EA                   = 0x00;
static u8 s_gap_801ED6EB                   = 0x00;
static u8 s_gap_801ED6EC                   = 0x00;
static u8 s_gap_801ED6ED                   = 0x00;
static u8 s_gap_801ED6EE                   = 0x00;
static u8 s_gap_801ED6EF                   = 0x00;
static u8 s_gap_801ED6F0                   = 0x00;
static u8 s_gap_801ED6F1                   = 0x00;
static u8 s_gap_801ED6F2                   = 0x00;
static u8 s_gap_801ED6F3                   = 0x00;
static u8 s_gap_801ED6F4                   = 0x00;
static u8 s_gap_801ED6F5                   = 0x00;
static u8 s_gap_801ED6F6                   = 0x00;
static u8 s_gap_801ED6F7                   = 0x00;
static u8 s_gap_801ED6F8                   = 0x00;
static u8 s_gap_801ED6F9                   = 0x00;
static u8 s_gap_801ED6FA                   = 0x00;
static u8 s_gap_801ED6FB                   = 0x00;
static u8 s_gap_801ED6FC                   = 0x00;
static u8 s_gap_801ED6FD                   = 0x00;
static u8 s_gap_801ED6FE                   = 0x00;
static u8 s_gap_801ED6FF                   = 0x00;
static u8 s_gap_801ED700                   = 0x00;
static u8 s_gap_801ED701                   = 0x00;
static u8 s_gap_801ED702                   = 0x00;
static u8 s_gap_801ED703                   = 0x00;
static u8 s_gap_801ED704                   = 0x00;
static u8 s_gap_801ED705                   = 0x00;
static u8 s_gap_801ED706                   = 0x00;
static u8 s_gap_801ED707                   = 0x00;
static u8 s_gap_801ED708                   = 0x00;
static u8 s_gap_801ED709                   = 0x00;
static u8 s_gap_801ED70A                   = 0x00;
static u8 s_gap_801ED70B                   = 0x00;
static u8 s_gap_801ED70C                   = 0x00;
static u8 s_gap_801ED70D                   = 0x00;
static u8 s_gap_801ED70E                   = 0x00;
static u8 s_gap_801ED70F                   = 0x00;
static u8 s_gap_801ED710                   = 0x00;
static u8 s_gap_801ED711                   = 0x00;
static u8 s_gap_801ED712                   = 0x00;
static u8 s_gap_801ED713                   = 0x00;
static u8 s_gap_801ED714                   = 0x00;
static u8 s_gap_801ED715                   = 0x00;
static u8 s_gap_801ED716                   = 0x00;
static u8 s_gap_801ED717                   = 0x00;
static u8 s_gap_801ED718                   = 0x00;
static u8 s_gap_801ED719                   = 0x00;
static u8 s_gap_801ED71A                   = 0x00;
static u8 s_gap_801ED71B                   = 0x00;
static u8 s_gap_801ED71C                   = 0x00;
static u8 s_gap_801ED71D                   = 0x00;
static u8 s_gap_801ED71E                   = 0x00;
static u8 s_gap_801ED71F                   = 0x00;
static u8 s_gap_801ED720                   = 0x00;
static u8 s_gap_801ED721                   = 0x00;
static u8 s_gap_801ED722                   = 0x00;
static u8 s_gap_801ED723                   = 0x00;
static u8 s_gap_801ED724                   = 0x00;
static u8 s_gap_801ED725                   = 0x00;
static u8 s_gap_801ED726                   = 0x00;
static u8 s_gap_801ED727                   = 0x00;
static u8 s_gap_801ED728                   = 0x00;
static u8 s_gap_801ED729                   = 0x00;
static u8 s_gap_801ED72A                   = 0x00;
static u8 s_gap_801ED72B                   = 0x00;
static u8 s_gap_801ED72C                   = 0x00;
static u8 s_gap_801ED72D                   = 0x00;
static u8 s_gap_801ED72E                   = 0x00;
static u8 s_gap_801ED72F                   = 0x00;
static u8 s_gap_801ED730                   = 0x00;
static u8 s_gap_801ED731                   = 0x00;
static u8 s_gap_801ED732                   = 0x00;
static u8 s_gap_801ED733                   = 0x00;
static u8 s_gap_801ED734                   = 0x00;
static u8 s_gap_801ED735                   = 0x00;
static u8 s_gap_801ED736                   = 0x00;
static u8 s_gap_801ED737                   = 0x00;
static u8 s_gap_801ED738                   = 0x00;
static u8 s_gap_801ED739                   = 0x00;
static u8 s_gap_801ED73A                   = 0x00;
static u8 s_gap_801ED73B                   = 0x00;
static u8 s_gap_801ED73C                   = 0x00;
static u8 s_gap_801ED73D                   = 0x00;
static u8 s_gap_801ED73E                   = 0x00;
static u8 s_gap_801ED73F                   = 0x00;
static u8 s_gap_801ED740                   = 0x00;
static u8 s_gap_801ED741                   = 0x00;
static u8 s_gap_801ED742                   = 0x00;
static u8 s_gap_801ED743                   = 0x00;
static u8 s_gap_801ED744                   = 0x00;
static u8 s_gap_801ED745                   = 0x00;
static u8 s_gap_801ED746                   = 0x00;
static u8 s_gap_801ED747                   = 0x00;
static u8 s_gap_801ED748                   = 0x00;
static u8 s_gap_801ED749                   = 0x00;
static u8 s_gap_801ED74A                   = 0x00;
static u8 s_gap_801ED74B                   = 0x00;
static u8 s_gap_801ED74C                   = 0x00;
static u8 s_gap_801ED74D                   = 0x00;
static u8 s_gap_801ED74E                   = 0x00;
static u8 s_gap_801ED74F                   = 0x00;
static u8 s_gap_801ED750                   = 0x00;
static u8 s_gap_801ED751                   = 0x00;
static u8 s_gap_801ED752                   = 0x00;
static u8 s_gap_801ED753                   = 0x00;
static u8 s_gap_801ED754                   = 0x00;
static u8 s_gap_801ED755                   = 0x00;
static u8 s_gap_801ED756                   = 0x00;
static u8 s_gap_801ED757                   = 0x00;
static u8 s_gap_801ED758                   = 0x00;
static u8 s_gap_801ED759                   = 0x00;
static u8 s_gap_801ED75A                   = 0x00;
static u8 s_gap_801ED75B                   = 0x00;
static u8 s_gap_801ED75C                   = 0x00;
static u8 s_gap_801ED75D                   = 0x00;
static u8 s_gap_801ED75E                   = 0x00;
static u8 s_gap_801ED75F                   = 0x00;
static u8 s_gap_801ED760                   = 0x00;
static u8 s_gap_801ED761                   = 0x00;
static u8 s_gap_801ED762                   = 0x00;
static u8 s_gap_801ED763                   = 0x00;
static u8 s_gap_801ED764                   = 0x00;
static u8 s_gap_801ED765                   = 0x00;
static u8 s_gap_801ED766                   = 0x00;
static u8 s_gap_801ED767                   = 0x00;
static u8 s_gap_801ED768                   = 0x00;
static u8 s_gap_801ED769                   = 0x00;
static u8 s_gap_801ED76A                   = 0x00;
static u8 s_gap_801ED76B                   = 0x00;
static u8 s_gap_801ED76C                   = 0x00;
static u8 s_gap_801ED76D                   = 0x00;
static u8 s_gap_801ED76E                   = 0x00;
static u8 s_gap_801ED76F                   = 0x00;
static u8 s_gap_801ED770                   = 0x00;
static u8 s_gap_801ED771                   = 0x00;
static u8 s_gap_801ED772                   = 0x00;
static u8 s_gap_801ED773                   = 0x00;
static u8 s_gap_801ED774                   = 0x00;
static u8 s_gap_801ED775                   = 0x00;
static u8 s_gap_801ED776                   = 0x00;
static u8 s_gap_801ED777                   = 0x00;
static u8 s_gap_801ED778                   = 0x00;
static u8 s_gap_801ED779                   = 0x00;
static u8 s_gap_801ED77A                   = 0x00;
static u8 s_gap_801ED77B                   = 0x00;
static u8 s_gap_801ED77C                   = 0x00;
static u8 s_gap_801ED77D                   = 0x00;
static u8 s_gap_801ED77E                   = 0x00;
static u8 s_gap_801ED77F                   = 0x00;
static u8 s_gap_801ED780                   = 0x00;
static u8 s_gap_801ED781                   = 0x00;
static u8 s_gap_801ED782                   = 0x00;
static u8 s_gap_801ED783                   = 0x00;
static u8 s_gap_801ED784                   = 0x00;
static u8 s_gap_801ED785                   = 0x00;
static u8 s_gap_801ED786                   = 0x00;
static u8 s_gap_801ED787                   = 0x00;
static u8 s_gap_801ED788                   = 0x00;
static u8 s_gap_801ED789                   = 0x00;
static u8 s_gap_801ED78A                   = 0x00;
static u8 s_gap_801ED78B                   = 0x00;
static u8 s_gap_801ED78C                   = 0x00;
static u8 s_gap_801ED78D                   = 0x00;
static u8 s_gap_801ED78E                   = 0x00;
static u8 s_gap_801ED78F                   = 0x00;
static u8 s_gap_801ED790                   = 0x00;
static u8 s_gap_801ED791                   = 0x00;
static u8 s_gap_801ED792                   = 0x00;
static u8 s_gap_801ED793                   = 0x00;
static u8 s_gap_801ED794                   = 0x00;
static u8 s_gap_801ED795                   = 0x00;
static u8 s_gap_801ED796                   = 0x00;
static u8 s_gap_801ED797                   = 0x00;
static u8 s_gap_801ED798                   = 0x00;
static u8 s_gap_801ED799                   = 0x00;
static u8 s_gap_801ED79A                   = 0x00;
static u8 s_gap_801ED79B                   = 0x00;
static u8 s_gap_801ED79C                   = 0x00;
static u8 s_gap_801ED79D                   = 0x00;
static u8 s_gap_801ED79E                   = 0x00;
static u8 s_gap_801ED79F                   = 0x00;
static u8 s_gap_801ED7A0                   = 0x00;
static u8 s_gap_801ED7A1                   = 0x00;
static u8 s_gap_801ED7A2                   = 0x00;
static u8 s_gap_801ED7A3                   = 0x00;
static u8 s_gap_801ED7A4                   = 0x00;
static u8 s_gap_801ED7A5                   = 0x00;
static u8 s_gap_801ED7A6                   = 0x00;
static u8 s_gap_801ED7A7                   = 0x00;
static u8 s_gap_801ED7A8                   = 0x00;
static u8 s_gap_801ED7A9                   = 0x00;
static u8 s_gap_801ED7AA                   = 0x00;
static u8 s_gap_801ED7AB                   = 0x00;
static u8 s_gap_801ED7AC                   = 0x00;
static u8 s_gap_801ED7AD                   = 0x00;
static u8 s_gap_801ED7AE                   = 0x00;
static u8 s_gap_801ED7AF                   = 0x00;
static u8 s_gap_801ED7B0                   = 0x00;
static u8 s_gap_801ED7B1                   = 0x00;
static u8 s_gap_801ED7B2                   = 0x00;
static u8 s_gap_801ED7B3                   = 0x00;
static u8 s_gap_801ED7B4                   = 0x00;
static u8 s_gap_801ED7B5                   = 0x00;
static u8 s_gap_801ED7B6                   = 0x00;
static u8 s_gap_801ED7B7                   = 0x00;
static u8 s_gap_801ED7B8                   = 0x00;
static u8 s_gap_801ED7B9                   = 0x00;
static u8 s_gap_801ED7BA                   = 0x00;
static u8 s_gap_801ED7BB                   = 0x00;
static u8 s_gap_801ED7BC                   = 0x00;
static u8 s_gap_801ED7BD                   = 0x00;
static u8 s_gap_801ED7BE                   = 0x00;
static u8 s_gap_801ED7BF                   = 0x00;
static u8 s_gap_801ED7C0                   = 0x00;
static u8 s_gap_801ED7C1                   = 0x00;
static u8 s_gap_801ED7C2                   = 0x00;
static u8 s_gap_801ED7C3                   = 0x00;
static u8 s_gap_801ED7C4                   = 0x00;
static u8 s_gap_801ED7C5                   = 0x00;
static u8 s_gap_801ED7C6                   = 0x00;
static u8 s_gap_801ED7C7                   = 0x00;
static u8 s_gap_801ED7C8                   = 0x00;
static u8 s_gap_801ED7C9                   = 0x00;
static u8 s_gap_801ED7CA                   = 0x00;
static u8 s_gap_801ED7CB                   = 0x00;
static u8 s_gap_801ED7CC                   = 0x00;
static u8 s_gap_801ED7CD                   = 0x00;
static u8 s_gap_801ED7CE                   = 0x00;
static u8 s_gap_801ED7CF                   = 0x00;
static u8 s_gap_801ED7D0                   = 0x00;
static u8 s_gap_801ED7D1                   = 0x00;
static u8 s_gap_801ED7D2                   = 0x00;
static u8 s_gap_801ED7D3                   = 0x00;
static u8 s_gap_801ED7D4                   = 0x00;
static u8 s_gap_801ED7D5                   = 0x00;
static u8 s_gap_801ED7D6                   = 0x00;
static u8 s_gap_801ED7D7                   = 0x00;
static u8 s_gap_801ED7D8                   = 0x00;
static u8 s_gap_801ED7D9                   = 0x00;
static u8 s_gap_801ED7DA                   = 0x00;
static u8 s_gap_801ED7DB                   = 0x00;
u8        D_801ED7DC                       = 0x00;
static u8 s_gap_801ED7DD                   = 0x00;
static u8 s_gap_801ED7DE                   = 0x00;
static u8 s_gap_801ED7DF                   = 0x00;
s8        D_801ED7E0                       = 0x00;
static u8 s_gap_801ED7E1                   = 0x00;
static u8 s_gap_801ED7E2                   = 0x00;
static u8 s_gap_801ED7E3                   = 0x00;
s8        D_801ED7E4                       = 0x00;
static u8 s_gap_801ED7E5                   = 0x00;
static u8 s_gap_801ED7E6                   = 0x00;
static u8 s_gap_801ED7E7                   = 0x00;
u8        D_801ED7E8                       = 0x00;
static u8 s_gap_801ED7E9                   = 0x00;
static u8 s_gap_801ED7EA                   = 0x00;
static u8 s_gap_801ED7EB                   = 0x00;
u8        D_801ED7EC                       = 0x00;
static u8 s_gap_801ED7ED                   = 0x00;
static u8 s_gap_801ED7EE                   = 0x00;
static u8 s_gap_801ED7EF                   = 0x00;
/* D_801ED7F0 */
s8        g_MenuStartTimer                 = 0x00;
static u8 s_gap_801ED7F1                   = 0x00;
static u8 s_gap_801ED7F2                   = 0x00;
static u8 s_gap_801ED7F3                   = 0x00;
u8        D_801ED7F4                       = 0x00;
static u8 s_gap_801ED7F5                   = 0x00;
static u8 s_gap_801ED7F6                   = 0x00;
static u8 s_gap_801ED7F7                   = 0x00;
u8        D_801ED7F8                       = 0x00;
static u8 s_gap_801ED7F9                   = 0x00;
static u8 s_gap_801ED7FA                   = 0x00;
static u8 s_gap_801ED7FB                   = 0x00;
static u8 s_gap_801ED7FC                   = 0x00;
static u8 s_gap_801ED7FD                   = 0x00;
static u8 s_gap_801ED7FE                   = 0x00;
static u8 s_gap_801ED7FF                   = 0x00;
static u8 s_gap_801ED800                   = 0x00;
static u8 s_gap_801ED801                   = 0x00;
static u8 s_gap_801ED802                   = 0x00;
static u8 s_gap_801ED803                   = 0x00;
/* D_801ED804 */
u8        g_SaveSlotFirst                  = 0x00;
static u8 s_gap_801ED805                   = 0x00;
static u8 s_gap_801ED806                   = 0x00;
static u8 s_gap_801ED807                   = 0x00;
/* D_801ED808 */
u8        g_SaveSlotCount                  = 0x00;
static u8 s_gap_801ED809                   = 0x00;
static u8 s_gap_801ED80A                   = 0x00;
static u8 s_gap_801ED80B                   = 0x00;
static u8 s_gap_801ED80C                   = 0x00;
static u8 s_gap_801ED80D                   = 0x00;
static u8 s_gap_801ED80E                   = 0x00;
static u8 s_gap_801ED80F                   = 0x00;
static u8 s_gap_801ED810                   = 0x00;
static u8 s_gap_801ED811                   = 0x00;
static u8 s_gap_801ED812                   = 0x00;
static u8 s_gap_801ED813                   = 0x00;
static u8 s_gap_801ED814                   = 0x00;
static u8 s_gap_801ED815                   = 0x00;
static u8 s_gap_801ED816                   = 0x00;
static u8 s_gap_801ED817                   = 0x00;
static u8 s_gap_801ED818                   = 0x00;
static u8 s_gap_801ED819                   = 0x00;
static u8 s_gap_801ED81A                   = 0x00;
static u8 s_gap_801ED81B                   = 0x00;
static u8 s_gap_801ED81C                   = 0x00;
static u8 s_gap_801ED81D                   = 0x00;
static u8 s_gap_801ED81E                   = 0x00;
static u8 s_gap_801ED81F                   = 0x00;
static u8 s_gap_801ED820                   = 0x00;
static u8 s_gap_801ED821                   = 0x00;
static u8 s_gap_801ED822                   = 0x00;
static u8 s_gap_801ED823                   = 0x00;
static u8 s_gap_801ED824                   = 0x00;
static u8 s_gap_801ED825                   = 0x00;
static u8 s_gap_801ED826                   = 0x00;
static u8 s_gap_801ED827                   = 0x00;
static u8 s_gap_801ED828                   = 0x00;
static u8 s_gap_801ED829                   = 0x00;
static u8 s_gap_801ED82A                   = 0x00;
static u8 s_gap_801ED82B                   = 0x00;
static u8 s_gap_801ED82C                   = 0x00;
static u8 s_gap_801ED82D                   = 0x00;
static u8 s_gap_801ED82E                   = 0x00;
static u8 s_gap_801ED82F                   = 0x00;
static u8 s_gap_801ED830                   = 0x00;
static u8 s_gap_801ED831                   = 0x00;
static u8 s_gap_801ED832                   = 0x00;
static u8 s_gap_801ED833                   = 0x00;
static u8 s_gap_801ED834                   = 0x00;
static u8 s_gap_801ED835                   = 0x00;
static u8 s_gap_801ED836                   = 0x00;
static u8 s_gap_801ED837                   = 0x00;
static u8 s_gap_801ED838                   = 0x00;
static u8 s_gap_801ED839                   = 0x00;
static u8 s_gap_801ED83A                   = 0x00;
static u8 s_gap_801ED83B                   = 0x00;
static u8 s_gap_801ED83C                   = 0x00;
static u8 s_gap_801ED83D                   = 0x00;
static u8 s_gap_801ED83E                   = 0x00;
static u8 s_gap_801ED83F                   = 0x00;
static u8 s_gap_801ED840                   = 0x00;
static u8 s_gap_801ED841                   = 0x00;
static u8 s_gap_801ED842                   = 0x00;
static u8 s_gap_801ED843                   = 0x00;
static u8 s_gap_801ED844                   = 0x00;
static u8 s_gap_801ED845                   = 0x00;
static u8 s_gap_801ED846                   = 0x00;
static u8 s_gap_801ED847                   = 0x00;
static u8 s_gap_801ED848                   = 0x00;
static u8 s_gap_801ED849                   = 0x00;
static u8 s_gap_801ED84A                   = 0x00;
static u8 s_gap_801ED84B                   = 0x00;
static u8 s_gap_801ED84C                   = 0x00;
static u8 s_gap_801ED84D                   = 0x00;
static u8 s_gap_801ED84E                   = 0x00;
static u8 s_gap_801ED84F                   = 0x00;
static u8 s_gap_801ED850                   = 0x00;
static u8 s_gap_801ED851                   = 0x00;
static u8 s_gap_801ED852                   = 0x00;
static u8 s_gap_801ED853                   = 0x00;
static u8 s_gap_801ED854                   = 0x00;
static u8 s_gap_801ED855                   = 0x00;
static u8 s_gap_801ED856                   = 0x00;
static u8 s_gap_801ED857                   = 0x00;
static u8 s_gap_801ED858                   = 0x00;
static u8 s_gap_801ED859                   = 0x00;
static u8 s_gap_801ED85A                   = 0x00;
static u8 s_gap_801ED85B                   = 0x00;
static u8 s_gap_801ED85C                   = 0x00;
static u8 s_gap_801ED85D                   = 0x00;
static u8 s_gap_801ED85E                   = 0x00;
static u8 s_gap_801ED85F                   = 0x00;
/* D_801ED860 */
u8        g_MenuCampStep                   = 0x00;
static u8 s_gap_801ED861                   = 0x00;
static u8 s_gap_801ED862                   = 0x00;
static u8 s_gap_801ED863                   = 0x00;
u8        D_801ED864                       = 0x00;
static u8 s_gap_801ED865                   = 0x00;
static u8 s_gap_801ED866                   = 0x00;
static u8 s_gap_801ED867                   = 0x00;
u8        D_801ED868                       = 0x00;
static u8 s_gap_801ED869                   = 0x00;
static u8 s_gap_801ED86A                   = 0x00;
static u8 s_gap_801ED86B                   = 0x00;
u8        D_801ED86C                       = 0x00;
static u8 s_gap_801ED86D                   = 0x00;
static u8 s_gap_801ED86E                   = 0x00;
static u8 s_gap_801ED86F                   = 0x00;
u8        D_801ED870                       = 0x00;
static u8 s_gap_801ED871                   = 0x00;
static u8 s_gap_801ED872                   = 0x00;
static u8 s_gap_801ED873                   = 0x00;
static u8 s_gap_801ED874                   = 0x00;
static u8 s_gap_801ED875                   = 0x00;
static u8 s_gap_801ED876                   = 0x00;
static u8 s_gap_801ED877                   = 0x00;
static u8 s_gap_801ED878                   = 0x00;
static u8 s_gap_801ED879                   = 0x00;
static u8 s_gap_801ED87A                   = 0x00;
static u8 s_gap_801ED87B                   = 0x00;
static u8 s_gap_801ED87C                   = 0x00;
static u8 s_gap_801ED87D                   = 0x00;
static u8 s_gap_801ED87E                   = 0x00;
static u8 s_gap_801ED87F                   = 0x00;
static u8 s_gap_801ED880                   = 0x00;
static u8 s_gap_801ED881                   = 0x00;
static u8 s_gap_801ED882                   = 0x00;
static u8 s_gap_801ED883                   = 0x00;
static u8 s_gap_801ED884                   = 0x00;
static u8 s_gap_801ED885                   = 0x00;
static u8 s_gap_801ED886                   = 0x00;
static u8 s_gap_801ED887                   = 0x00;
static u8 s_gap_801ED888                   = 0x00;
static u8 s_gap_801ED889                   = 0x00;
static u8 s_gap_801ED88A                   = 0x00;
static u8 s_gap_801ED88B                   = 0x00;
static u8 s_gap_801ED88C                   = 0x00;
static u8 s_gap_801ED88D                   = 0x00;
static u8 s_gap_801ED88E                   = 0x00;
static u8 s_gap_801ED88F                   = 0x00;
u8        D_801ED890                       = 0x00;
static u8 s_gap_801ED891                   = 0x00;
static u8 s_gap_801ED892                   = 0x00;
static u8 s_gap_801ED893                   = 0x00;
/* D_801ED894 */
u8        s_ChoiceMenuValues[8]            = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
/* D_801ED89C */
u8        s_ChoiceMenuCursors[12]          = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
/* D_801ED8A8 */
u8        s_SkillOrderCursors[4][4]        = {
    {0x00, 0x00, 0x00, 0x00},
    {0x00, 0x00, 0x00, 0x00},
    {0x00, 0x00, 0x00, 0x00},
    {0x00, 0x00, 0x00, 0x00},
};
/* D_801ED8B8 */
u8 s_SkillOrderGroups[4][6] = {
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
};
/* D_801ED8D0 */
u8 s_SkillOrderTypes[3][6] = {
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
};
