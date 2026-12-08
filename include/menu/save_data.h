#ifndef MENU_SAVE_DATA_H
#define MENU_SAVE_DATA_H

#include "types.h"
#include "area/fishing.h"
#include "game/character.h"
#include "game/fairy.h"
#include "menu/clock.h"
#include "menu/inventory.h"
#include "scenario/party.h"
#include "scenario/flags.h"
#include "scenario/state.h"

/* The persistent block: 4,272 bytes. */
#define SAVE_BLOCK_SIZE 0x10B0u

/* The Desert of Death crossing: area150 resets it on the way in, area189 runs it on every step. */
typedef struct DesertCrossing {
    /* 0x0 */ u16 clock;   /* walk ticks into the day: dusk at 480, the next day at 960 */
    /* 0x2 */ u8  days;    /* days the crossing has taken */
    /* 0x3 */ u8  reserve; /* 0xF0 on the way in; each step spends 3 by day and 1 by night */
} DesertCrossing;

ASSERT_SIZE(DesertCrossing, 0x4);

/* The world-map spot a field trip returns to: the start menu, the fairy entry and the desert keep it. */
typedef struct ReturnPoint {
    /* 0x0 */ u32 x; /* 16.16 */
    /* 0x4 */ u32 y;
    /* 0x8 */ u16 area_id;
    /* 0xA */ u8  pending; /* nonzero while the trip is away from the spot */
    /* 0xB */ u8  facing;
} ReturnPoint;

ASSERT_OFFSET(ReturnPoint, x, 0x00);
ASSERT_OFFSET(ReturnPoint, y, 0x04);
ASSERT_OFFSET(ReturnPoint, area_id, 0x08);
ASSERT_OFFSET(ReturnPoint, pending, 0x0A);
ASSERT_OFFSET(ReturnPoint, facing, 0x0B);
ASSERT_SIZE(ReturnPoint, 0xc);

/* What the save slot list shows of a save, kept in the save block at SaveData.summary: the leader's name (frame
 * offset 0xEA0), the three party portraits (0xEA5), the leader's level (0xEA8), the slot timer (0xEAC) and the
 * leader's experience. The memory card menu reads these bytes from the file with SAVE_AccessFile(..., 0x1C, 0xEA0). */
typedef struct SaveSlotSummary {
    /* 0x00 */ u8        name[CHARACTER_NAME_LENGTH];
    /* 0x05 */ u8        party_order[PARTY_SLOT_COUNT]; /* the three party portraits, the field order ids */
    /* 0x08 */ u8        level;
    /* 0x09 */ u8        window_style;
    /* 0x0A */ u8        window_clut;
    /* 0x0B */ u8        pad_0B;
    /* 0x0C */ GameClock play_clock; /* the slot timer */
    /* 0x10 */ u32       exp;
    /* 0x14 */ u8        event_flag;
    /* 0x15 */ u8        pad_15[3];
    /* 0x18 */ u8        unk_18[4]; /* copied with the rest into the 0x1C-byte slot row */
} SaveSlotSummary;

ASSERT_OFFSET(SaveSlotSummary, party_order, 0x05);
ASSERT_OFFSET(SaveSlotSummary, level, 0x08);
ASSERT_OFFSET(SaveSlotSummary, play_clock, 0x0C);
ASSERT_SIZE(SaveSlotSummary, 0x1C);

/* The persistent game state: SYS_StartFrontend clears it, SAVE_BuildSlotImage copies it to the memory card file
 * payload (file offset 0x200, so the frame-relative offsets of menu/save.h are these plus 0x200) and
 * SAVE_RunLoadRestore copies it back. */
typedef struct SaveData {
    /* 0x000 */ ScenarioState    scene_state; /* a snapshot of g_ScenarioState */
    /* 0x010 */ u8               unk_10[3];
    /* 0x013 */ SceneEventState  scene_event;
    /* 0x016 */ u16              scene_event_timer; /* the scene event countdown, in thirtieths of a second */
    /* 0x018 */ u8               unk_18[8];
    /* 0x020 */ u8               script_vars[4]; /* a copy of g_ScriptVars[0..3] */
    /* 0x024 */ u16              area_id;        /* the area the save resumes in */
    /* 0x026 */ u8               unk_26;
    /* 0x027 */ u8               entry_facing;
    /* 0x028 */ u32              entry_x; /* the party position in the area, 16.16 */
    /* 0x02C */ u32              entry_y;
    /* 0x030 */ u8               unk_30[0x40];
    /* 0x070 */ u16              checksum; /* zeroed while the payload is summed, then holds the sum */
    /* 0x072 */ u8               unk_72[6];
    /* 0x078 */ s8               message_speed;
    /* 0x079 */ u8               snd_mono;
    /* 0x07A */ u8               window_style; /* the last argument of UI_WindowDraw */
    /* 0x07B */ u8               window_clut;
    /* 0x07C */ u8               unk_7C[2];
    /* 0x07E */ u8               auto_run;
    /* 0x07F */ u8               unk_7F[0x11];
    /* 0x090 */ Character        characters[CHAR_INDEX_COUNT];
    /* 0x5B0 */ u8               scene_flag_rows[SCENARIO_COUNT][SCENE_FLAG_ROW_BYTES]; /* the flag bits of each scenario */
    /* 0x650 */ u8               scene_event_flags[40];
    /* 0x678 */ u32              zenny;
    /* 0x67C */ DesertCrossing   desert;
    /* 0x680 */ PartyOrders      party;
    /* 0x688 */ u8               unk_688[0x20];
    /* 0x6A8 */ u32              learned_abilities[8];
    /* 0x6C8 */ u32              identified_enemies[8];
    /* 0x6E8 */ GameClock        play_clock;
    /* 0x6EC */ u8               unk_6EC[0x20];
    /* 0x70C */ u8               fish_best_catch[FISHING_RECORD_COUNT];
    /* 0x72C */ u8               unk_72C[0x20];
    /* 0x74C */ u8               emi_loaded_character_index;
    /* 0x74D */ u8               unk_74D;
    /* 0x74E */ FishingEquipment fishing_equipment;
    /* 0x751 */ u8               snd_bgm_id;
    /* 0x752 */ u8               unk_752[2];
    /* 0x754 */ u32              battle_count;
    /* 0x758 */ u8               unk_758[0x10];
    /* 0x768 */ ReturnPoint      return_point;
    /* 0x774 */ u8               inventory_ids[4][INV_SLOTS_PER_CATEGORY];
    /* 0x974 */ u8               inventory_counts[4][INV_SLOTS_PER_CATEGORY];
    /* 0xB74 */ u8               vital_item_ids[INV_VITAL_ITEM_SLOTS];
    /* 0xB94 */ u8               ability_stock[ABILITY_STOCK_SLOT_COUNT]; /* the abilities the party carries unequipped, packed to the front */
    /* 0xC14 */ u8               unk_C14[0x14];
    /* 0xC28 */ u8               battle_target_rows[6][4];
    /* 0xC40 */ u8               unk_C40[0x30];
    /* 0xC70 */ u32              found_genes; /* bit n set: the dragon gene of picker cell n is found (18 genes) */
    /* 0xC74 */ u8               unk_C74[8];
    /* 0xC7C */ GameClock        celerity_timer;
    /* 0xC80 */ GameClock        bonebreak_timer;
    /* 0xC84 */ u8               unk_C84[0x1C];
    /* 0xCA0 */ SaveSlotSummary  summary;
    /* 0xCBC */ u16              input_masks[9];
    /* 0xCCE */ u8               unk_CCE[0x1C];
    /* 0xCEA */ s8               fairy_count;        /* fairies living in the village */
    /* 0xCEB */ u8               fairy_job_progress; /* the village job step; the copy shop opens at 0xA */
    /* 0xCEC */ u8               fairy_culture;      /* the village culture level; the fairy code tests it against 7 */
    /* 0xCED */ u8               unk_CED[3];
    /* 0xCF0 */ FairyJob         fairy_jobs[FAIRY_JOB_COUNT];
    /* 0xED0 */ u8               fairy_rooms[16][4];
    /* 0xF10 */ u8               unk_F10[0x1A0];
} SaveData;

ASSERT_OFFSET(SaveData, scene_event, 0x013);
ASSERT_OFFSET(SaveData, scene_event_timer, 0x016);
ASSERT_OFFSET(SaveData, script_vars, 0x020);
ASSERT_OFFSET(SaveData, area_id, 0x024);
ASSERT_OFFSET(SaveData, entry_facing, 0x027);
ASSERT_OFFSET(SaveData, entry_x, 0x028);
ASSERT_OFFSET(SaveData, entry_y, 0x02C);
ASSERT_OFFSET(SaveData, checksum, 0x070);
ASSERT_OFFSET(SaveData, message_speed, 0x078);
ASSERT_OFFSET(SaveData, snd_mono, 0x079);
ASSERT_OFFSET(SaveData, window_style, 0x07A);
ASSERT_OFFSET(SaveData, window_clut, 0x07B);
ASSERT_OFFSET(SaveData, auto_run, 0x07E);
ASSERT_OFFSET(SaveData, characters, 0x090);
ASSERT_OFFSET(SaveData, scene_flag_rows, 0x5B0);
ASSERT_OFFSET(SaveData, scene_event_flags, 0x650);
ASSERT_OFFSET(SaveData, zenny, 0x678);
ASSERT_OFFSET(SaveData, desert, 0x67C);
ASSERT_OFFSET(SaveData, party, 0x680);
ASSERT_OFFSET(SaveData, play_clock, 0x6E8);
ASSERT_OFFSET(SaveData, fish_best_catch, 0x70C);
ASSERT_OFFSET(SaveData, emi_loaded_character_index, 0x74C);
ASSERT_OFFSET(SaveData, fishing_equipment, 0x74E);
ASSERT_OFFSET(SaveData, snd_bgm_id, 0x751);
ASSERT_OFFSET(SaveData, battle_count, 0x754);
ASSERT_OFFSET(SaveData, return_point, 0x768);
ASSERT_OFFSET(SaveData, inventory_ids, 0x774);
ASSERT_OFFSET(SaveData, inventory_counts, 0x974);
ASSERT_OFFSET(SaveData, vital_item_ids, 0xB74);
ASSERT_OFFSET(SaveData, ability_stock, 0xB94);
ASSERT_OFFSET(SaveData, found_genes, 0xC70);
ASSERT_OFFSET(SaveData, celerity_timer, 0xC7C);
ASSERT_OFFSET(SaveData, bonebreak_timer, 0xC80);
ASSERT_OFFSET(SaveData, summary, 0xCA0);
ASSERT_OFFSET(SaveData, fairy_job_progress, 0xCEB);
ASSERT_OFFSET(SaveData, fairy_culture, 0xCEC);
ASSERT_OFFSET(SaveData, fairy_jobs, 0xCF0);
ASSERT_SIZE(SaveData, SAVE_BLOCK_SIZE);

/* g_SaveCardStatus holds a CardEvent (0 to 4) from the card driver. */
enum {
    SAVE_WRITE_STATUS_NO_FILE       = 5,  /* GAME_TEXT_NO_SAVE_FILE */
    SAVE_WRITE_STATUS_WRITE_FAILED  = 6,  /* the write ended in a card error */
    SAVE_WRITE_STATUS_FORMAT_FAILED = 7,  /* the card format failed */
    SAVE_WRITE_STATUS_SAVED         = 8,  /* GAME_TEXT_SAVE_COMPLETE */
    SAVE_WRITE_STATUS_FORMATTED     = 9,  /* GAME_TEXT_INIT_COMPLETE */
    SAVE_WRITE_STATUS_CREATED       = 10, /* a new file was saved */
};

enum {
    SAVE_LOAD_STATUS_LOADED       = 5, /* the load verified; the slots show */
    SAVE_LOAD_STATUS_NO_FILE      = 6, /* the card directory has no save file */
    SAVE_LOAD_STATUS_BAD_CHECKSUM = 7, /* the loaded file failed its checksum */
    SAVE_LOAD_STATUS_NO_CARD      = 8, /* neither port holds a usable card */
};

/* D_801448D8 */
extern SaveData g_SaveData;

/* The seven PsyQ memory-card event descriptors at 0x80145E14..0x80145E2F. */
typedef struct SysCardEvents {
    s32 software_io;      /* 0x00 - g_SysCardSoftwareIoEvent */
    s32 software_timeout; /* 0x04 - g_SysCardSoftwareTimeoutEvent */
    s32 software_new;     /* 0x08 - g_SysCardSoftwareNewEvent */
    s32 software_error;   /* 0x0C - g_SysCardSoftwareErrorEvent */
    s32 hardware_io;      /* 0x10 - g_SysCardHardwareIoEvent */
    s32 hardware_timeout; /* 0x14 - g_SysCardHardwareTimeoutEvent */
    s32 hardware_error;   /* 0x18 - g_SysCardHardwareErrorEvent */
} SysCardEvents;

ASSERT_OFFSET(SysCardEvents, hardware_io, 0x10);
ASSERT_SIZE(SysCardEvents, 0x1C);

#endif
