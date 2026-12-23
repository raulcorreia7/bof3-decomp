#ifndef HOOKS_BOF3_HOOK_ABI_H
#define HOOKS_BOF3_HOOK_ABI_H

/* Layer 1: Zero-dependency C11 Inversion-of-Control Hook ABI.
 *
 * Exposes three minimal producer primitives with zero knowledge of external
 * consumers (cheats, scripting runtimes, haptics, or UI):
 *   1. Table/Data base indirection (HOOK_PRIMITIVE_DATA)
 *   2. Domain Events (HOOK_PRIMITIVE_EVENT)
 *   3. Priority-Ordered Interceptors (HOOK_PRIMITIVE_INTERCEPTOR) returning
 *      HOOK_CONTINUE, HOOK_MODIFY, or HOOK_CANCEL across standard priority bands.
 *
 * Layer 2 (include/hooks/mods.h) binds BOF3 domain hook identifiers onto these
 * primitives. Under MATCHING=1 this header emits zero symbols and zero bytes. */

#include "platform/config.h"

#define BOF3_HOOK_ABI_VERSION 1u

#if !MATCHING

  #include "platform/attributes.h"
  #include "platform/types.h"

  #ifdef __cplusplus
extern "C" {
  #endif

  #define BOF3_HOOK_MAX_ARGS         8u

    /* Generated descriptor count by tools/checks/mod_hooks.py --write. */
  #define BOF3_HOOK_DESCRIPTOR_COUNT 249u
/* End of generated descriptor count. */

/* The three minimal Inversion-of-Control hook primitives. */
typedef enum Bof3HookType {
    HOOK_PRIMITIVE_DATA        = 0, /* table/record base indirection and typed row overlays */
    HOOK_PRIMITIVE_EVENT       = 1, /* domain lifecycle notification (observe or cancel) */
    HOOK_PRIMITIVE_INTERCEPTOR = 2, /* priority-ordered value, cap, toggle, or function interceptor */
    HOOK_PRIMITIVE_COUNT       = 3
} Bof3HookType;

/* Verdict returned by an event observer or priority-ordered interceptor. */
typedef enum Bof3HookVerdict {
    HOOK_CONTINUE = 0, /* leave state unchanged and continue to lower-priority entries */
    HOOK_MODIFY   = 1, /* value or result was updated; continue to lower-priority entries */
    HOOK_CANCEL   = 2  /* short-circuit remaining entries and suppress retail body */
} Bof3HookVerdict;

/* Standard interceptor execution priority bands (ascending order). */
typedef enum Bof3HookPriority {
    HOOK_PRIORITY_VANILLA_FIX  = 100, /* retail bug fixes */
    HOOK_PRIORITY_DATA_MOD     = 200, /* balance and record overrides */
    HOOK_PRIORITY_BEHAVIOR_MOD = 300, /* gameplay rule interceptors */
    HOOK_PRIORITY_PLAYER_QOL   = 400, /* player-facing options and tuning */
    HOOK_PRIORITY_OBSERVER     = 900  /* read-only telemetry and observers */
} Bof3HookPriority;

typedef enum Bof3HookTier {
    HOOK_TIER_STABLE       = 0,
    HOOK_TIER_EXPERIMENTAL = 1,
    HOOK_TIER_INTERNAL     = 2
} Bof3HookTier;

enum Bof3HookFlags {
    HOOK_FLAG_NONE       = 0u,
    HOOK_FLAG_BASE       = 1u << 0,
    HOOK_FLAG_ROW        = 1u << 1,
    HOOK_FLAG_EVENT      = 1u << 2,
    HOOK_FLAG_VALUE      = 1u << 3,
    HOOK_FLAG_FUNC       = 1u << 4,
    HOOK_FLAG_CAP        = 1u << 5,
    HOOK_FLAG_FIX        = 1u << 6,
    HOOK_FLAG_FEATURE    = 1u << 7,
    HOOK_FLAG_CANCELABLE = 1u << 8,
    HOOK_FLAG_HAS_RANGE  = 1u << 9,
    HOOK_FLAG_APPLY_BOOT = 1u << 10,
    HOOK_FLAG_APPLY_AREA = 1u << 11
};

/* Request payload for Primitive 1: Table/Data base indirection and row overlays. */
typedef struct Bof3HookBaseRequest {
    u16                  id;
    u16                  flags;
    const char*          key;
    const volatile void* default_base;
    const void**         out_rows;
    u32*                 out_count;
} Bof3HookBaseRequest;

/* Mutable invocation frame for Primitive 3: Priority-Ordered Interceptors. */
typedef struct Bof3HookInvocation {
    u16         id;
    u16         flags;
    u8          arg_count;
    s64         value;
    s32         result;
    const char* key;
    const s64*  args;
} Bof3HookInvocation;

/* One priority-ordered interceptor entry registered by an external consumer. */
typedef struct Bof3HookInterceptor {
    s32   priority;
    void* user_context;
    Bof3HookVerdict (*run)(void* user_context, Bof3HookInvocation* call);
} Bof3HookInterceptor;

/* External host vtable plugging into the three minimal IoC primitives. */
typedef struct Bof3HookProvider {
    u32   abi_version;
    void* user_context;
    void* (*resolve_base)(void* user_context, const Bof3HookBaseRequest* request);
    Bof3HookVerdict (*emit_event)(void* user_context, u16 id, u8 arg_count, const s64* args);
    Bof3HookVerdict (*intercept)(void* user_context, Bof3HookInvocation* call);
} Bof3HookProvider;

/* Self-describing metadata for one registered BOF3 domain hook (zero consumer coupling). */
typedef struct Bof3HookDescriptor {
    u16         id;
    u8          type;
    u8          tier;
    u8          since;
    u8          arg_count;
    u16         flags;
    s32         range_min;
    s32         range_max;
    const char* name;
    const char* api;
    const char* symbol;
} Bof3HookDescriptor;

/* Opaque live-state handle bundle for external consumers reading or mutating game state. */
typedef struct Bof3StateView {
    u32   abi_version;
    u32   actor_capacity;
    void* save_data;
    void* scenario_state;
    void* script_vars;
    void* field_actors;
    void* spawned_actors;
    void* battle_state;
    void* party_state;
    void* area_state;
    void* camera_state;
} Bof3StateView;

DECOMP_STATIC_ASSERT(bof3_hook_type_count, HOOK_PRIMITIVE_COUNT == 3);
DECOMP_STATIC_ASSERT(bof3_hook_descriptor_complete, sizeof(Bof3HookDescriptor) > 0);
DECOMP_STATIC_ASSERT(bof3_state_view_complete, sizeof(Bof3StateView) > 0);

MOD_HELPER static inline void Bof3Hook_InitStateView(Bof3StateView* view, u32 actor_capacity, void* save_data,
                                                     void* scenario_state, void* script_vars, void* field_actors,
                                                     void* spawned_actors, void* battle_state, void* party_state,
                                                     void* area_state, void* camera_state) {
    if (view == NULL) {
        return;
    }
    view->abi_version    = BOF3_HOOK_ABI_VERSION;
    view->actor_capacity = actor_capacity;
    view->save_data      = save_data;
    view->scenario_state = scenario_state;
    view->script_vars    = script_vars;
    view->field_actors   = field_actors;
    view->spawned_actors = spawned_actors;
    view->battle_state   = battle_state;
    view->party_state    = party_state;
    view->area_state     = area_state;
    view->camera_state   = camera_state;
}

MOD_HELPER static inline int Bof3Hook_StringsEqual(const char* left, const char* right) {
    while (*left != '\0' && *left == *right) {
        left++;
        right++;
    }
    return *left == *right;
}

MOD_HELPER static inline const Bof3HookDescriptor* Bof3Hook_GetDescriptors(size_t* out_count) {
    /* clang-format off */
    static const Bof3HookDescriptor descriptors[BOF3_HOOK_DESCRIPTOR_COUNT] = {
    /* Generated by tools/checks/mod_hooks.py --write from config/hooks.toml. */
    {0u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_BASE | HOOK_FLAG_APPLY_BOOT, 0, 0, "ITEMS", "table.items", "items"},
    {1u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_BASE | HOOK_FLAG_APPLY_BOOT, 0, 0, "VITAL_ITEMS", "table.vital_items", "vital_items"},
    {2u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_BASE | HOOK_FLAG_APPLY_BOOT, 0, 0, "WEAPONS", "table.weapons", "weapons"},
    {3u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_BASE | HOOK_FLAG_APPLY_BOOT, 0, 0, "ARMORS", "table.armors", "armors"},
    {4u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_BASE | HOOK_FLAG_APPLY_BOOT, 0, 0, "ACCESSORIES", "table.accessories", "accessories"},
    {5u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_BASE | HOOK_FLAG_APPLY_BOOT, 0, 0, "ABILITIES", "table.abilities", "spells"},
    {6u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_BASE | HOOK_FLAG_APPLY_BOOT, 0, 0, "SHOPS", "table.shops", "shops"},
    {7u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_BASE | HOOK_FLAG_APPLY_BOOT, 0, 0, "LEVEL_GROWTH", "table.level_growth", "level_growth"},
    {8u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_BASE | HOOK_FLAG_APPLY_BOOT, 0, 0, "MASTERS", "table.masters", "masters"},
    {9u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_BASE | HOOK_FLAG_APPLY_BOOT, 0, 0, "MASTER_SKILLS", "table.master_skills", "master_skills"},
    {10u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_BASE | HOOK_FLAG_APPLY_BOOT, 0, 0, "MASTER_MODIFIERS", "table.master_modifiers", "master_modifiers"},
    {11u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_BASE | HOOK_FLAG_APPLY_AREA, 0, 0, "ENEMIES", "table.enemies", "enemies"},
    {12u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_BASE | HOOK_FLAG_APPLY_AREA, 0, 0, "FORMATIONS", "table.formations", "formations"},
    {13u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_BASE | HOOK_FLAG_APPLY_BOOT, 0, 0, "DRAGON_FORMS", "table.dragon_forms", "dragon_forms"},
    {14u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_BASE | HOOK_FLAG_APPLY_BOOT, 0, 0, "GENE_AP_COSTS", "table.gene_ap_costs", "gene_ap_costs"},
    {15u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_BASE | HOOK_FLAG_APPLY_BOOT, 0, 0, "DRAGON_RECIPES", "table.dragon_recipes", "dragon_recipes"},
    {16u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_BASE | HOOK_FLAG_APPLY_BOOT, 0, 0, "DRAGON_PALETTES", "table.dragon_palettes", "dragon_palettes"},
    {17u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_BASE | HOOK_FLAG_APPLY_BOOT, 0, 0, "GENE_AFFINITIES", "table.gene_affinities", "gene_affinities"},
    {18u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_BASE | HOOK_FLAG_APPLY_BOOT, 0, 0, "DRAGON_COMBO_ABILITIES", "table.dragon_combo_abilities", "dragon_combo_abilities"},
    {19u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_BASE | HOOK_FLAG_APPLY_BOOT, 0, 0, "DRAGON_FORM_ABILITIES", "table.dragon_form_abilities", "dragon_form_abilities"},
    {20u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_BASE | HOOK_FLAG_APPLY_BOOT, 0, 0, "AREA_LOADS", "table.area_loads", "area_loads"},
    {21u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_BASE | HOOK_FLAG_APPLY_BOOT, 0, 0, "WORLD_MAP_REGIONS", "table.world_map_regions", "world_map_regions"},
    {22u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_BASE | HOOK_FLAG_APPLY_BOOT, 0, 0, "WORLD_MAP_DESTINATIONS", "table.world_map_destinations", "world_map_destinations"},
    {23u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_BASE | HOOK_FLAG_APPLY_BOOT, 0, 0, "WORLD_MAP_BATTLEFIELDS", "table.world_map_battlefields", "world_map_battlefields"},
    {24u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_BASE | HOOK_FLAG_APPLY_BOOT, 0, 0, "SCENARIO_HANDLERS", "table.scenario_handlers", "scenario_handlers"},
    {25u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_BASE | HOOK_FLAG_APPLY_BOOT, 0, 0, "AREA_MUSIC", "table.area_music", "area_music"},
    {26u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_BASE | HOOK_FLAG_APPLY_AREA, 0, 0, "AREA_MESSAGES", "table.area_messages", "area_messages"},
    {27u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_BASE | HOOK_FLAG_APPLY_AREA, 0, 0, "FISHING_RODS", "table.fishing_rods", "fishing_rods"},
    {28u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_BASE | HOOK_FLAG_APPLY_AREA, 0, 0, "FISHING_LURES", "table.fishing_lures", "fishing_lures"},
    {29u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_BASE | HOOK_FLAG_APPLY_AREA, 0, 0, "FISHING_SPECIES", "table.fishing_species", "fishing_species"},
    {30u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_BASE | HOOK_FLAG_APPLY_AREA, 0, 0, "FISHING_TRADES", "table.fishing_trades", "fishing_trades"},
    {31u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_BASE | HOOK_FLAG_APPLY_AREA, 0, 0, "FAIRY_VILLAGE", "table.fairy_village", "fairy_village"},
    {32u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_BASE | HOOK_FLAG_APPLY_AREA, 0, 0, "FAIRY_GIFTS", "table.fairy_gifts", "fairy_gifts"},
    {33u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_BASE | HOOK_FLAG_APPLY_AREA, 0, 0, "FAIRY_EXPLORE_ROLLS", "table.fairy_explore_rolls", "fairy_explore_rolls"},
    {34u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_BASE | HOOK_FLAG_APPLY_AREA, 0, 0, "FAIRY_CULTURE_THRESHOLDS", "table.fairy_culture_thresholds", "fairy_culture_thresholds"},
    {35u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_BASE | HOOK_FLAG_APPLY_AREA, 0, 0, "FAIRY_JOB_PROGRESS_CAPS", "table.fairy_job_progress_caps", "fairy_job_progress_caps"},
    {36u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_BASE | HOOK_FLAG_APPLY_AREA, 0, 0, "FAIRY_MUSIC_LEVEL_CAPS", "table.fairy_music_level_caps", "fairy_music_level_caps"},
    {37u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_BASE | HOOK_FLAG_APPLY_AREA, 0, 0, "FAIRY_JOB_SPAWN_SPOTS", "table.fairy_job_spawn_spots", "fairy_job_spawn_spots"},
    {38u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_BASE | HOOK_FLAG_APPLY_BOOT, 0, 0, "BATTLE_LEARN_ODDS", "table.battle_learn_odds", "battle_learn_odds"},
    {39u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_BASE | HOOK_FLAG_APPLY_BOOT, 0, 0, "ENCOUNTER_SPAWN_OFFSETS", "table.encounter_spawn_offsets", "encounter_spawn_offsets"},
    {40u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_BASE | HOOK_FLAG_APPLY_AREA, 0, 0, "CASINO_HIGH_LOW_MULTIPLIERS", "table.casino_high_low_multipliers", "casino_high_low_multipliers"},
    {41u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_BASE | HOOK_FLAG_APPLY_AREA, 0, 0, "CASINO_NUMBERS_PRIZES", "table.casino_numbers_prizes", "casino_numbers_prizes"},
    {42u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_BASE | HOOK_FLAG_APPLY_AREA, 0, 0, "FISHING_SHOP_STOCK", "table.fishing_shop_stock", "fishing_shop_stock"},
    {43u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_BASE | HOOK_FLAG_APPLY_BOOT, 0, 0, "SHARED_MESSAGES", "table.shared_messages", "shared_messages"},
    {4u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_ROW | HOOK_FLAG_APPLY_BOOT, 0, 0, "ITEMS", "data.items", "g_Items"},
    {5u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_ROW | HOOK_FLAG_APPLY_BOOT, 0, 0, "ABILITIES", "data.abilities", "g_Abilities"},
    {6u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_ROW | HOOK_FLAG_APPLY_BOOT, 0, 0, "SHOP_STOCKS", "data.shops", "g_GameShopStock"},
    {7u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_ROW | HOOK_FLAG_APPLY_BOOT, 0, 0, "LEVEL_GROWTHS", "data.level_growth", "g_LevelGrowth"},
    {8u, HOOK_PRIMITIVE_DATA, HOOK_TIER_INTERNAL, 0u, 0u, HOOK_FLAG_ROW, 0, 0, "MASTER_MODIFIERS", NULL, NULL},
    {9u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_ROW | HOOK_FLAG_APPLY_BOOT, 0, 0, "WEAPONS", "data.weapons", "g_Weapons"},
    {10u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_ROW | HOOK_FLAG_APPLY_BOOT, 0, 0, "ARMORS", "data.armors", "g_Armors"},
    {11u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_ROW | HOOK_FLAG_APPLY_BOOT, 0, 0, "ACCESSORIES", "data.accessories", "g_Accessories"},
    {12u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_ROW | HOOK_FLAG_APPLY_BOOT, 0, 0, "VITAL_ITEMS", "data.vital_items", "g_VitalItems"},
    {13u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_ROW | HOOK_FLAG_APPLY_AREA, 0, 0, "ENEMIES", "row.enemies", "ENCOUNTER_ENEMIES"},
    {14u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_ROW | HOOK_FLAG_APPLY_AREA, 0, 0, "FORMATIONS", "row.formations", "ENCOUNTER_FORMATIONS"},
    {15u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_ROW | HOOK_FLAG_APPLY_AREA, 0, 0, "DRAGON_FORMS", "row.dragon_forms", "g_DragonFormStats"},
    {16u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_ROW | HOOK_FLAG_APPLY_AREA, 0, 0, "GENE_AP_COSTS", "row.gene_ap_costs", "g_GeneAPCosts"},
    {17u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_ROW | HOOK_FLAG_APPLY_AREA, 0, 0, "DRAGON_RECIPES", "row.dragon_recipes", "g_DragonFormRecipes"},
    {18u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_ROW | HOOK_FLAG_APPLY_AREA, 0, 0, "GENE_AFFINITIES", "row.gene_affinities", "g_GeneAffinityRows"},
    {19u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_ROW | HOOK_FLAG_APPLY_AREA, 0, 0, "DRAGON_FORM_ABILITIES", "row.dragon_form_abilities", "g_BattleFormAbilityIds"},
    {20u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_ROW | HOOK_FLAG_APPLY_BOOT, 0, 0, "AREA_LOADS", "row.area_loads", "g_AreaLoads"},
    {21u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_ROW | HOOK_FLAG_APPLY_BOOT, 0, 0, "WORLD_MAP_REGIONS", "row.world_map_regions", "g_WorldMapRegions"},
    {22u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_ROW | HOOK_FLAG_APPLY_BOOT, 0, 0, "WORLD_MAP_DESTINATIONS", "row.world_map_destinations", "g_WorldMapDestinations"},
    {23u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_ROW | HOOK_FLAG_APPLY_AREA, 0, 0, "FISHING_RODS", "row.fishing_rods", "g_FishingRods"},
    {24u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_ROW | HOOK_FLAG_APPLY_AREA, 0, 0, "FISHING_LURES", "row.fishing_lures", "g_FishingLures"},
    {25u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_ROW | HOOK_FLAG_APPLY_AREA, 0, 0, "FISHING_TRADES", "row.fishing_trades", "g_FishingTrades"},
    {26u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_ROW | HOOK_FLAG_APPLY_AREA, 0, 0, "FAIRY_GIFTS", "row.fairy_gifts", "g_FairyGifts"},
    {27u, HOOK_PRIMITIVE_DATA, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_ROW | HOOK_FLAG_APPLY_AREA, 0, 0, "FAIRY_EXPLORE_ROLLS", "row.fairy_explore_rolls", "g_FairyExploreRewardRolls"},
    {20u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_INTERNAL, 0u, 0u, HOOK_FLAG_EVENT, 0, 0, "STATS", NULL, NULL},
    {21u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_STABLE, 1u, 1u, HOOK_FLAG_EVENT, 0, 0, "BATTLE_BEFORE", "battle.before", NULL},
    {22u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_STABLE, 1u, 0u, HOOK_FLAG_EVENT, 0, 0, "BATTLE_START", "battle.start", NULL},
    {23u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_STABLE, 1u, 0u, HOOK_FLAG_EVENT, 0, 0, "ROUND_START", "battle.round_start", NULL},
    {24u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_STABLE, 1u, 0u, HOOK_FLAG_EVENT, 0, 0, "ROUND_END", "battle.round_end", NULL},
    {25u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_STABLE, 1u, 1u, HOOK_FLAG_EVENT, 0, 0, "TURN_START", "battle.turn_start", NULL},
    {26u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_STABLE, 1u, 1u, HOOK_FLAG_EVENT, 0, 0, "TURN_END", "battle.turn_end", NULL},
    {27u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_STABLE, 1u, 1u, HOOK_FLAG_EVENT, 0, 0, "ENEMY_SPAWN", "battle.enemy_spawn", NULL},
    {28u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_STABLE, 1u, 1u, HOOK_FLAG_EVENT, 0, 0, "ENEMY_DEFEATED", "battle.enemy_defeated", NULL},
    {29u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_STABLE, 1u, 1u, HOOK_FLAG_EVENT, 0, 0, "BATTLE_END", "battle.end", NULL},
    {30u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_STABLE, 1u, 1u, HOOK_FLAG_EVENT, 0, 0, "FIELD_STEP", "field.step", NULL},
    {31u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_EXPERIMENTAL, 1u, 4u, HOOK_FLAG_EVENT, 0, 0, "ITEM_USE", "inventory.item_use", NULL},
    {32u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_INTERNAL, 0u, 0u, HOOK_FLAG_EVENT, 0, 0, "TEXT_GET", NULL, NULL},
    {35u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_INTERNAL, 0u, 0u, HOOK_FLAG_EVENT, 0, 0, "TEXT_DRAW", NULL, NULL},
    {44u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_EVENT, 0, 0, "FAIRY_TICK", "minigame.fairy_tick", NULL},
    {45u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_STABLE, 1u, 2u, HOOK_FLAG_EVENT, 0, 0, "AREA_ENTER", "field.area_enter", NULL},
    {46u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_EXPERIMENTAL, 1u, 3u, HOOK_FLAG_EVENT, 0, 0, "ABILITY_USE", "battle.ability_use", NULL},
    {74u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_EXPERIMENTAL, 1u, 1u, HOOK_FLAG_EVENT, 0, 0, "FORM_CHANGE", "battle.form_change", NULL},
    {75u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_EXPERIMENTAL, 1u, 1u, HOOK_FLAG_EVENT, 0, 0, "ENEMIES_READY", "battle.enemies_ready", NULL},
    {76u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_EXPERIMENTAL, 1u, 1u, HOOK_FLAG_EVENT, 0, 0, "ESCAPE_RESULT", "battle.escape_result", NULL},
    {105u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_EXPERIMENTAL, 1u, 3u, HOOK_FLAG_EVENT | HOOK_FLAG_CANCELABLE, 0, 0, "ABILITY_EFFECT", "battle.ability_effect", NULL},
    {128u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_EXPERIMENTAL, 1u, 1u, HOOK_FLAG_EVENT, 0, 0, "PARTY_JOIN", "party.joined", NULL},
    {129u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_EXPERIMENTAL, 1u, 1u, HOOK_FLAG_EVENT, 0, 0, "PARTY_LEAVE", "party.left", NULL},
    {130u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_INTERNAL, 0u, 0u, HOOK_FLAG_EVENT, 0, 0, "MASTER_APPLIED", NULL, NULL},
    {132u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_EXPERIMENTAL, 1u, 1u, HOOK_FLAG_EVENT, 0, 0, "EQUIP", "party.equipped", NULL},
    {133u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_EXPERIMENTAL, 1u, 2u, HOOK_FLAG_EVENT, 0, 0, "SKILL_LEARNED", "party.skill_learned", NULL},
    {137u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_EXPERIMENTAL, 1u, 2u, HOOK_FLAG_EVENT, 0, 0, "MASTER_ENROLL", "party.master_enroll", NULL},
    {138u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_EXPERIMENTAL, 1u, 2u, HOOK_FLAG_EVENT, 0, 0, "MASTER_QUIT", "party.master_quit", NULL},
    {160u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_EXPERIMENTAL, 1u, 3u, HOOK_FLAG_EVENT, 0, 0, "ITEM_GAINED", "inventory.item_gained", NULL},
    {161u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_EXPERIMENTAL, 1u, 3u, HOOK_FLAG_EVENT, 0, 0, "ITEM_REMOVED", "inventory.item_removed", NULL},
    {162u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_EXPERIMENTAL, 1u, 1u, HOOK_FLAG_EVENT, 0, 0, "KEY_ITEM_GAINED", "inventory.key_item_gained", NULL},
    {163u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_EXPERIMENTAL, 1u, 3u, HOOK_FLAG_EVENT, 0, 0, "EQUIP_BOUGHT", "shop.equip_bought", NULL},
    {164u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_EXPERIMENTAL, 1u, 1u, HOOK_FLAG_EVENT, 0, 0, "PARTY_REST", "party.rest", NULL},
    {192u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_EXPERIMENTAL, 1u, 1u, HOOK_FLAG_EVENT | HOOK_FLAG_CANCELABLE, 0, 0, "INTERACT", "field.interact", NULL},
    {193u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_EXPERIMENTAL, 1u, 1u, HOOK_FLAG_EVENT | HOOK_FLAG_CANCELABLE, 0, 0, "CHEST_OPEN", "field.chest_open", NULL},
    {196u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_EXPERIMENTAL, 1u, 2u, HOOK_FLAG_EVENT, 0, 0, "WORLD_MAP_ENTER", "field.world_map_enter", NULL},
    {198u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_EXPERIMENTAL, 1u, 2u, HOOK_FLAG_EVENT, 0, 0, "AREA_LEAVE", "field.area_leave", NULL},
    {199u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_EXPERIMENTAL, 1u, 5u, HOOK_FLAG_EVENT, 0, 0, "ACTOR_SPAWN", "field.actor_spawn", NULL},
    {200u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_EXPERIMENTAL, 1u, 2u, HOOK_FLAG_EVENT, 0, 0, "ACTOR_DESPAWN", "field.actor_despawn", NULL},
    {201u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_EXPERIMENTAL, 1u, 4u, HOOK_FLAG_EVENT | HOOK_FLAG_CANCELABLE, 0, 0, "WARP_REQUEST", "field.warp_request", NULL},
    {202u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_EVENT, 0, 0, "CAMERA_RESET", "field.camera_reset", NULL},
    {203u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_EXPERIMENTAL, 1u, 4u, HOOK_FLAG_EVENT, 0, 0, "CAMERA_UPDATED", "field.camera_updated", NULL},
    {205u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_EXPERIMENTAL, 1u, 2u, HOOK_FLAG_EVENT | HOOK_FLAG_CANCELABLE, 0, 0, "CUSTOM_SCRIPT_OPCODE", "field.custom_script_opcode", NULL},
    {224u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_EXPERIMENTAL, 1u, 2u, HOOK_FLAG_EVENT, 0, 0, "FLAG_SET", "story.flag_set", NULL},
    {225u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_EXPERIMENTAL, 1u, 1u, HOOK_FLAG_EVENT, 0, 0, "SCRIPT_OPCODE", "field.script_opcode", NULL},
    {226u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_EXPERIMENTAL, 1u, 1u, HOOK_FLAG_EVENT | HOOK_FLAG_CANCELABLE, 0, 0, "MAP_OPCODE", "field.map_opcode", NULL},
    {228u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_EXPERIMENTAL, 1u, 2u, HOOK_FLAG_EVENT, 0, 0, "CHAPTER_CHANGE", "story.chapter_change", NULL},
    {229u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_EXPERIMENTAL, 1u, 2u, HOOK_FLAG_EVENT, 0, 0, "FLAG_CLEAR", "story.flag_clear", NULL},
    {230u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_EXPERIMENTAL, 1u, 2u, HOOK_FLAG_EVENT, 0, 0, "FLAG_TOGGLE", "story.flag_toggle", NULL},
    {256u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_EVENT, 0, 0, "MENU_OPEN", "menu.opened", NULL},
    {257u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_EVENT, 0, 0, "GAME_LOADED", "game.loaded", NULL},
    {258u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_EVENT, 0, 0, "GAME_SAVED", "game.saved", NULL},
    {260u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_EXPERIMENTAL, 1u, 2u, HOOK_FLAG_EVENT, 0, 0, "SORT_SELECTED", "inventory.sort_selected", NULL},
    {264u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_EVENT, 0, 0, "MENU_CLOSED", "menu.closed", NULL},
    {265u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_EVENT, 0, 0, "NEW_GAME", "game.new_game", NULL},
    {266u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_EVENT, 0, 0, "FRAME_TICK", "game.frame_tick", NULL},
    {288u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_EXPERIMENTAL, 1u, 3u, HOOK_FLAG_EVENT, 0, 0, "FISHING_CATCH", "minigame.fishing_catch", NULL},
    {289u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_EXPERIMENTAL, 1u, 3u, HOOK_FLAG_EVENT, 0, 0, "FISHING_TRADE", "minigame.fishing_trade", NULL},
    {291u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_EXPERIMENTAL, 1u, 1u, HOOK_FLAG_EVENT, 0, 0, "DISH_SCORE", "minigame.dish_score", NULL},
    {292u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_EXPERIMENTAL, 1u, 2u, HOOK_FLAG_EVENT, 0, 0, "WOODCHOP_RESULT", "minigame.woodchop_result", NULL},
    {321u, HOOK_PRIMITIVE_EVENT, HOOK_TIER_INTERNAL, 1u, 1u, HOOK_FLAG_EVENT, 0, 0, "SE_PLAY", NULL, NULL},
    {0u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_STABLE, 1u, 1u, HOOK_FLAG_VALUE, 0, 0, "REWARD_EXP", "reward.exp", NULL},
    {1u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_STABLE, 1u, 1u, HOOK_FLAG_VALUE, 0, 0, "REWARD_ZENNY", "reward.zenny", NULL},
    {2u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_STABLE, 1u, 3u, HOOK_FLAG_VALUE, 0, 0, "REWARD_ITEM_COUNT", "reward.item_count", NULL},
    {3u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_VALUE, 0, 0, "LIMIT_DAMAGE", "limit.damage", NULL},
    {4u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_VALUE, 0, 0, "LIMIT_HP", "limit.hp", NULL},
    {5u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_VALUE, 0, 0, "LIMIT_AP", "limit.ap", NULL},
    {6u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_VALUE, 0, 0, "LIMIT_STAT", "limit.stat", NULL},
    {7u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_VALUE, 0, 0, "LIMIT_ZENNY", "limit.zenny", NULL},
    {8u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_VALUE, 0, 0, "LIMIT_EXP", "limit.exp", NULL},
    {9u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_VALUE, 0, 0, "LIMIT_ITEM", "limit.item", NULL},
    {10u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_STABLE, 1u, 3u, HOOK_FLAG_VALUE, 0, 0, "DAMAGE", "battle.damage", NULL},
    {11u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 1u, HOOK_FLAG_VALUE, 0, 0, "HIT_HP", "battle.hit_hp", NULL},
    {12u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 1u, HOOK_FLAG_VALUE, 0, 0, "HIT_AP", "battle.hit_ap", NULL},
    {13u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 1u, HOOK_FLAG_VALUE, 0, 0, "STATUS", "battle.status", NULL},
    {14u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_STABLE, 1u, 2u, HOOK_FLAG_VALUE | HOOK_FLAG_HAS_RANGE, 0, 255, "DROP_CHANCE", "battle.drop_chance", NULL},
    {15u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 2u, HOOK_FLAG_VALUE, 0, 0, "AP_COST", "party.ap_cost", NULL},
    {16u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_STABLE, 1u, 1u, HOOK_FLAG_VALUE, 0, 0, "ENCOUNTER", "field.encounter", NULL},
    {17u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_STABLE, 1u, 2u, HOOK_FLAG_VALUE, 0, 0, "PRICE_BUY", "shop.price_buy", NULL},
    {18u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_STABLE, 1u, 2u, HOOK_FLAG_VALUE, 0, 0, "PRICE_SELL", "shop.price_sell", NULL},
    {19u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_STABLE, 1u, 3u, HOOK_FLAG_VALUE, 0, 0, "LEVEL_UP", "party.level_up", NULL},
    {33u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_INTERNAL, 0u, 0u, HOOK_FLAG_VALUE, 0, 0, "TEXT_ADVANCE", NULL, NULL},
    {34u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_INTERNAL, 0u, 0u, HOOK_FLAG_VALUE, 0, 0, "TEXT_WRAP", NULL, NULL},
    {36u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 2u, HOOK_FLAG_VALUE | HOOK_FLAG_HAS_RANGE, 1, 255, "LEARN_CHANCE", "battle.learn_chance", NULL},
    {37u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 2u, HOOK_FLAG_VALUE | HOOK_FLAG_HAS_RANGE, 0, 256, "STEAL_CHANCE", "battle.steal_chance", NULL},
    {38u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 1u, HOOK_FLAG_VALUE | HOOK_FLAG_HAS_RANGE, 0, 64, "ESCAPE_CHANCE", "battle.escape_chance", NULL},
    {39u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 1u, HOOK_FLAG_VALUE, 0, 0, "FISHING_TENSION", "minigame.fishing_tension", NULL},
    {40u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 3u, HOOK_FLAG_VALUE | HOOK_FLAG_HAS_RANGE, -25, 100, "HIT_CHANCE", "battle.hit_chance", NULL},
    {41u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 2u, HOOK_FLAG_VALUE | HOOK_FLAG_HAS_RANGE, 0, 100, "CRIT_CHANCE", "battle.crit_chance", NULL},
    {42u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 2u, HOOK_FLAG_VALUE, 0, 0, "DRAGON_AP_COST", "battle.dragon_ap_cost", NULL},
    {43u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 2u, HOOK_FLAG_VALUE, 0, 0, "MASTER_LEVELS", "party.master_levels", NULL},
    {47u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_VALUE, 0, 0, "DESERT_WATER", "field.desert_water", NULL},
    {48u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 1u, HOOK_FLAG_VALUE | HOOK_FLAG_HAS_RANGE, 0, 1, "FISHING_LURE_KEEP", "minigame.fishing_lure_keep", NULL},
    {49u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 3u, HOOK_FLAG_VALUE, 0, 0, "ENEMY_LEVEL", "battle.enemy_level", NULL},
    {50u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 6u, HOOK_FLAG_VALUE, 0, 0, "ENEMY_STAT", "battle.enemy_stat", NULL},
    {51u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 4u, HOOK_FLAG_VALUE, 0, 0, "ENEMY_EXP", "battle.enemy_exp", NULL},
    {72u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 1u, HOOK_FLAG_VALUE | HOOK_FLAG_HAS_RANGE, 0, 1, "PREEMPTIVE_TURN", "battle.preemptive_turn", NULL},
    {73u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 1u, HOOK_FLAG_VALUE | HOOK_FLAG_HAS_RANGE, 0, 1, "STATUS_RECOVERY", "battle.status_recovery", NULL},
    {96u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 1u, HOOK_FLAG_VALUE | HOOK_FLAG_HAS_RANGE, 0, 3, "ENEMY_ACTION", "battle.enemy_action", NULL},
    {97u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 2u, HOOK_FLAG_VALUE | HOOK_FLAG_HAS_RANGE, 0, 10, "RANDOM_ABILITY_TARGET", "battle.random_ability_target", NULL},
    {98u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 2u, HOOK_FLAG_VALUE | HOOK_FLAG_HAS_RANGE, -1, 150, "ELEMENT_RESISTANCE", "battle.element_resistance", NULL},
    {99u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 2u, HOOK_FLAG_VALUE | HOOK_FLAG_HAS_RANGE, 0, 1, "STATUS_HIT", "battle.status_hit", NULL},
    {100u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 1u, HOOK_FLAG_VALUE | HOOK_FLAG_HAS_RANGE, 0, 1, "GENE_EQUIPPED", "battle.gene_equipped", NULL},
    {101u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 1u, HOOK_FLAG_VALUE | HOOK_FLAG_HAS_RANGE, 0, 10, "DRAGON_FORM", "battle.dragon_form", NULL},
    {103u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 1u, HOOK_FLAG_VALUE | HOOK_FLAG_HAS_RANGE, -9999, 9999, "TURN_REGEN_HP", "battle.turn_regen_hp", NULL},
    {104u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 1u, HOOK_FLAG_VALUE | HOOK_FLAG_HAS_RANGE, -999, 999, "TURN_REGEN_AP", "battle.turn_regen_ap", NULL},
    {106u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 1u, HOOK_FLAG_VALUE, 0, 0, "TURN_SPEED", "battle.turn_speed", NULL},
    {107u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 1u, HOOK_FLAG_VALUE, 0, 0, "AI_TARGET", "battle.ai_target", NULL},
    {108u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 2u, HOOK_FLAG_VALUE, 0, 0, "HEAL_AMOUNT", "battle.heal_amount", NULL},
    {131u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 1u, HOOK_FLAG_VALUE | HOOK_FLAG_HAS_RANGE, 0, 1, "EXP_RECIPIENT", "party.exp_recipient", NULL},
    {134u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 2u, HOOK_FLAG_VALUE, 0, 0, "CAN_EQUIP", "party.can_equip", NULL},
    {136u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 2u, HOOK_FLAG_VALUE | HOOK_FLAG_HAS_RANGE, 0, 1, "MASTER_TEACH_AGAIN", "party.master_teach_again", NULL},
    {194u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 1u, HOOK_FLAG_VALUE | HOOK_FLAG_HAS_RANGE, 0, 255, "FLOOR_DAMAGE", "field.floor_damage", NULL},
    {195u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 3u, HOOK_FLAG_VALUE | HOOK_FLAG_HAS_RANGE, 0, 999, "EQUIP_REGEN", "party.equipment_regen", NULL},
    {197u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 2u, HOOK_FLAG_VALUE | HOOK_FLAG_HAS_RANGE, 1, 5, "WALK_SPEED", "field.walk_speed", NULL},
    {204u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_VALUE, 0, 0, "ROUTE_WAIT_TICKS", "field.route_wait_ticks", NULL},
    {206u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 1u, HOOK_FLAG_VALUE, 0, 0, "INN_COST", "field.inn_cost", NULL},
    {227u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 2u, HOOK_FLAG_VALUE | HOOK_FLAG_HAS_RANGE, 0, 7, "DIALOGUE_CHOICE", "story.dialogue_choice", NULL},
    {259u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_VALUE | HOOK_FLAG_HAS_RANGE, 0, 1, "SKILL_INK_FREE", "menu.skill_ink_free", NULL},
    {261u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 1u, HOOK_FLAG_VALUE | HOOK_FLAG_HAS_RANGE, -1, 6, "SORT_ORDER", "inventory.sort_order", NULL},
    {263u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 1u, HOOK_FLAG_VALUE | HOOK_FLAG_HAS_RANGE, 0, 1, "CAN_CAMP", "menu.can_camp", NULL},
    {267u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_VALUE | HOOK_FLAG_HAS_RANGE, 0, 1, "LOGO_SKIP", "game.logo_skip", NULL},
    {268u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 1u, HOOK_FLAG_VALUE | HOOK_FLAG_HAS_RANGE, 0, 1, "CAN_CHANGE_PARTY", "menu.can_change_party", NULL},
    {269u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 3u, HOOK_FLAG_VALUE | HOOK_FLAG_HAS_RANGE, -1, 254, "PARTY_COMPOSE_ARCHIVE", "party.compose_archive", NULL},
    {270u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_VALUE | HOOK_FLAG_HAS_RANGE, 0, 1, "NO_CLIP", "debug.noclip", NULL},
    {290u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 1u, HOOK_FLAG_VALUE | HOOK_FLAG_HAS_RANGE, 0, 13, "FAIRY_ROOM_NEWS", "minigame.fairy_room_news", NULL},
    {293u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 1u, HOOK_FLAG_VALUE, 0, 0, "CASINO_PAYOUT", "minigame.casino_payout", NULL},
    {294u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 1u, HOOK_FLAG_VALUE, 0, 0, "FAIRY_BUILD_POWER", "minigame.fairy_build_power", NULL},
    {295u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 1u, HOOK_FLAG_VALUE | HOOK_FLAG_HAS_RANGE, 0, 16, "FISHING_BITE_CHANCE", "minigame.fishing_bite_chance", NULL},
    {320u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_VALUE | HOOK_FLAG_HAS_RANGE, 0, 164, "BGM_TRACK", "audio.bgm_track", NULL},
    {0u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 3u, HOOK_FLAG_FUNC, 0, 0, "BATTLE_CALC_DAMAGE", "battle.calc_damage", NULL},
    {1u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_FUNC, 0, 0, "BATTLE_ROLL_DROPS", "battle.roll_drops", NULL},
    {2u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_FUNC, 0, 0, "BATTLE_LEARN_SKILL", "battle.learn_skill", NULL},
    {3u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 3u, HOOK_FLAG_FUNC, 0, 0, "ITEM_ADD", "inventory.item_add", NULL},
    {4u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 1u, HOOK_FLAG_FUNC, 0, 0, "CHAR_APPLY_LEVEL_UPS", "party.apply_level_ups", NULL},
    {5u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_FUNC, 0, 0, "BATTLE_TRY_ESCAPE", "battle.try_escape", NULL},
    {6u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_FUNC, 0, 0, "AREA_ENCOUNTER_CAN_RUN", "field.encounter_can_run", NULL},
    {7u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_INTERNAL, 0u, 0u, HOOK_FLAG_FUNC, 0, 0, "CHAR_REBUILD_STATS", NULL, NULL},
    {8u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 3u, HOOK_FLAG_FUNC, 0, 0, "CHAR_ABILITY_GET_COST", "party.ability_get_cost", NULL},
    {9u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 3u, HOOK_FLAG_FUNC, 0, 0, "CHAR_CAN_USE_ABILITY", "party.can_use_ability", NULL},
    {10u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 3u, HOOK_FLAG_FUNC, 0, 0, "ITEM_REMOVE", "inventory.item_remove", NULL},
    {11u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 2u, HOOK_FLAG_FUNC, 0, 0, "PARTY_ADD_ZENNY", "party.add_zenny", NULL},
    {12u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 1u, HOOK_FLAG_FUNC, 0, 0, "PARTY_SPEND_ZENNY", "party.spend_zenny", NULL},
    {13u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_FUNC, 0, 0, "BATTLE_BUILD_TURN_ORDER", "battle.build_turn_order", NULL},
    {14u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 1u, HOOK_FLAG_FUNC, 0, 0, "BATTLE_CHOOSE_ENEMY_ACTION", "battle.choose_enemy_action", NULL},
    {15u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 1u, HOOK_FLAG_FUNC, 0, 0, "BATTLE_GIVE_PARTY_EXP", "battle.give_party_exp", NULL},
    {16u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_FUNC, 0, 0, "BATTLE_REBUILD_FORM_BATTLER", "battle.rebuild_form_battler", NULL},
    {17u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 2u, HOOK_FLAG_FUNC, 0, 0, "AREA_ENCOUNTER_BUILD", "battle.encounter_build", NULL},
    {18u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 4u, HOOK_FLAG_FUNC, 0, 0, "GAME_AREA_LOAD", "field.area_load", NULL},
    {19u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 6u, HOOK_FLAG_FUNC, 0, 0, "ACTOR_SPAWN_AT", "field.actor_spawn_at", NULL},
    {20u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 4u, HOOK_FLAG_FUNC, 0, 0, "GAME_REQUEST_AREA_CHANGE", "field.request_area_change", NULL},
    {21u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_FUNC, 0, 0, "CAMERA_UPDATE", "field.camera_update", NULL},
    {22u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 1u, HOOK_FLAG_FUNC, 0, 0, "SCRIPT_READ_VALUE", "story.script_read_value", NULL},
    {23u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 1u, HOOK_FLAG_FUNC, 0, 0, "BATTLE_RESCALE_STATS", "battle.rescale_stats", NULL},
    {24u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_FUNC, 0, 0, "BATTLE_FLAG_PREEMPTIVE_TURNS", "battle.flag_preemptive_turns", NULL},
    {25u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 1u, HOOK_FLAG_FUNC, 0, 0, "BATTLE_CALC_HEAL", "battle.calc_heal", NULL},
    {26u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_FUNC, 0, 0, "BATTLE_CAN_PARTY_REPRISAL", "battle.can_party_reprisal", NULL},
    {27u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_FUNC, 0, 0, "FAIRY_SUM_BUILD_POWER", "minigame.fairy_sum_build_power", NULL},
    {28u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_FUNC, 0, 0, "SHOP_OPEN_BUY", "shop.open_buy", NULL},
    {0u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_CAP, 0, 0, "HP", "cap.hp", "hp"},
    {1u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_CAP, 0, 0, "AP", "cap.ap", "ap"},
    {2u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_CAP, 0, 0, "STAT", "cap.stat", "stat"},
    {3u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_CAP, 0, 0, "LEVEL", "cap.level", "level"},
    {4u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_CAP, 0, 0, "DAMAGE", "cap.damage", "damage"},
    {5u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_CAP, 0, 0, "ZENNY", "cap.zenny", "zenny"},
    {6u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_CAP, 0, 0, "EXP", "cap.exp", "exp"},
    {7u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_CAP, 0, 0, "STACK", "cap.stack", "stack"},
    {8u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_CAP, 0, 0, "ENEMY_LEVEL", "cap.enemy_level", "enemy_level"},
    {0u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_FIX, 0, 0, "ITEM_ROLLBACK", "fixes.item_rollback", NULL},
    {1u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_FIX, 0, 0, "RESCALE_RESIST_ZERO", "fixes.rescale_resist_zero", NULL},
    {2u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_FIX, 0, 0, "ENEMY_FOCUS_STACK", "fixes.enemy_focus_stack", NULL},
    {3u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_FIX, 0, 0, "ENEMY_CHIP_DAMAGE_BAND", "fixes.enemy_chip_damage_band", NULL},
    {4u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_FIX, 0, 0, "STATUS_IMMUNITY_OWNER", "fixes.status_immunity_owner", NULL},
    {5u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_FIX, 0, 0, "STOP_TURNS_ITEM_RESTORE", "fixes.stop_turns_item_restore", NULL},
    {6u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_FIX, 0, 0, "SCALE_ENEMY_LEVEL", "fixes.scale_enemy_level", NULL},
    {7u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_FIX, 0, 0, "EQUIP_TRIAL_ACCESSORY", "fixes.equip_trial_accessory", NULL},
    {8u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_FIX, 0, 0, "ENCOUNTER_ORIGIN_X", "fixes.encounter_origin_x", NULL},
    {9u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_FIX, 0, 0, "ENEMY_AP_HEAL_CAP", "fixes.enemy_ap_heal_cap", NULL},
    {10u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_FIX, 0, 0, "NOTING_TARGET_SLOT", "fixes.noting_target_slot", NULL},
    {11u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_FIX, 0, 0, "LIGHTEST_ARMOR_BEST", "fixes.lightest_armor_best", NULL},
    {12u, HOOK_PRIMITIVE_INTERCEPTOR, HOOK_TIER_EXPERIMENTAL, 1u, 0u, HOOK_FLAG_FIX, 0, 0, "SKILL_INK_KEEP_ON_FULL", "fixes.skill_ink_keep_on_full", NULL},
    /* Total: 249 descriptors. */
    /* End of the generated hook descriptors. */
    };
    /* clang-format on */

    if (out_count != NULL) {
        *out_count = BOF3_HOOK_DESCRIPTOR_COUNT;
    }
    return descriptors;
}

MOD_HELPER static inline const Bof3HookDescriptor* Bof3Hook_FindDescriptor(Bof3HookType type, u16 role_flag, u16 id) {
    size_t                    count;
    size_t                    index;
    const Bof3HookDescriptor* descriptors;

    descriptors = Bof3Hook_GetDescriptors(&count);
    for (index = 0; index < count; index++) {
        if (descriptors[index].type == (u8)type && descriptors[index].id == id &&
            (role_flag == HOOK_FLAG_NONE || (descriptors[index].flags & role_flag) != 0u)) {
            return &descriptors[index];
        }
    }
    return NULL;
}

MOD_HELPER static inline const Bof3HookDescriptor* Bof3Hook_FindByApi(const char* api) {
    size_t                    count;
    size_t                    index;
    const Bof3HookDescriptor* descriptors;

    if (api == NULL) {
        return NULL;
    }
    descriptors = Bof3Hook_GetDescriptors(&count);
    for (index = 0; index < count; index++) {
        if (descriptors[index].api != NULL && Bof3Hook_StringsEqual(descriptors[index].api, api)) {
            return &descriptors[index];
        }
    }
    return NULL;
}

/* Executes an array of interceptors in ascending priority order without dynamic allocation. */
MOD_HELPER static inline Bof3HookVerdict Bof3Hook_RunInterceptors(const Bof3HookInterceptor* chain, size_t count,
                                                                  Bof3HookInvocation* call) {
    Bof3HookVerdict outcome;
    s32             last_priority;
    size_t          last_index;
    int             has_last;
    size_t          step;

    if (chain == NULL || call == NULL || count == 0u) {
        return HOOK_CONTINUE;
    }
    outcome       = HOOK_CONTINUE;
    last_priority = 0;
    last_index    = 0u;
    has_last      = 0;
    for (step = 0u; step < count; step++) {
        size_t best_index;
        int    found;
        size_t i;

        best_index = 0u;
        found      = 0;
        for (i = 0u; i < count; i++) {
            if (has_last) {
                if (chain[i].priority < last_priority) {
                    continue;
                }
                if (chain[i].priority == last_priority && i <= last_index) {
                    continue;
                }
            }
            if (!found || chain[i].priority < chain[best_index].priority) {
                best_index = i;
                found      = 1;
            }
        }
        if (!found) {
            break;
        }
        last_priority = chain[best_index].priority;
        last_index    = best_index;
        has_last      = 1;
        if (chain[best_index].run != NULL) {
            Bof3HookVerdict verdict;

            verdict = chain[best_index].run(chain[best_index].user_context, call);
            if (verdict == HOOK_CANCEL) {
                return HOOK_CANCEL;
            }
            if (verdict == HOOK_MODIFY) {
                outcome = HOOK_MODIFY;
            }
        }
    }
    return outcome;
}

MOD_HELPER static inline void* Bof3Hook_DispatchBase(const Bof3HookProvider*    provider,
                                                     const Bof3HookBaseRequest* request) {
    if (request == NULL) {
        return NULL;
    }
    if (provider == NULL || provider->resolve_base == NULL) {
        if (request->out_count != NULL) {
            *request->out_count = 0u;
        }
        return (void*)(uptr)request->default_base;
    }
    return provider->resolve_base(provider->user_context, request);
}

/* Resolves the effective row count of a table through Primitive 1, falling back to default_count. */
MOD_HELPER static inline u32 Bof3Hook_DispatchRowCount(const Bof3HookProvider* provider, u16 id, const char* key,
                                                       const volatile void* default_base, u32 default_count) {
    Bof3HookBaseRequest request;
    u32                 count;

    if (provider == NULL || provider->resolve_base == NULL) {
        return default_count;
    }
    count                = default_count;
    request.id           = id;
    request.flags        = HOOK_FLAG_BASE;
    request.key          = key;
    request.default_base = default_base;
    request.out_rows     = NULL;
    request.out_count    = &count;
    (void)provider->resolve_base(provider->user_context, &request);
    return count != 0u ? count : default_count;
}

MOD_HELPER static inline Bof3HookVerdict Bof3Hook_DispatchEvent(const Bof3HookProvider* provider, u16 id, u8 arg_count,
                                                                const s64* args) {
    if (provider == NULL || provider->emit_event == NULL) {
        return HOOK_CONTINUE;
    }
    return provider->emit_event(provider->user_context, id, arg_count, args);
}

MOD_HELPER static inline Bof3HookVerdict Bof3Hook_DispatchInterceptor(const Bof3HookProvider* provider,
                                                                      Bof3HookInvocation*     call) {
    if (provider == NULL || provider->intercept == NULL || call == NULL) {
        return HOOK_CONTINUE;
    }
    return provider->intercept(provider->user_context, call);
}

/* Resolves a redirected data table base through Primitive 1, falling back to default_base. */
MOD_HELPER static inline void* Bof3Hook_ResolveBase(const Bof3HookProvider* provider, u16 id, const char* key,
                                                    const volatile void* default_base) {
    Bof3HookBaseRequest request;
    void*               resolved;

    if (provider == NULL || provider->resolve_base == NULL) {
        return (void*)(uptr)default_base;
    }
    request.id           = id;
    request.flags        = HOOK_FLAG_BASE;
    request.key          = key;
    request.default_base = default_base;
    request.out_rows     = NULL;
    request.out_count    = NULL;
    resolved             = provider->resolve_base(provider->user_context, &request);
    return resolved != NULL ? resolved : (void*)(uptr)default_base;
}

/* Resolves a single data row through Primitive 1, passing row_index via out_count. */
MOD_HELPER static inline const void* Bof3Hook_ResolveRow(const Bof3HookProvider* provider, u16 id,
                                                         const volatile void* default_row, u32 row_index) {
    Bof3HookBaseRequest request;
    const void*         replacement;
    u32                 index_io;

    if (provider == NULL || provider->resolve_base == NULL) {
        return (const void*)(uptr)default_row;
    }
    replacement          = NULL;
    index_io             = row_index;
    request.id           = id;
    request.flags        = HOOK_FLAG_ROW;
    request.key          = NULL;
    request.default_base = default_row;
    request.out_rows     = &replacement;
    request.out_count    = &index_io;
    (void)provider->resolve_base(provider->user_context, &request);
    return replacement != NULL ? replacement : (const void*)(uptr)default_row;
}

/* Emits a domain event through Primitive 2; returns 1 when canceled, 0 otherwise. */
MOD_HELPER static inline s32 Bof3Hook_EmitEventArgs(const Bof3HookProvider* provider, u16 id, u8 arg_count,
                                                    const s64* args) {
    return Bof3Hook_DispatchEvent(provider, id, arg_count, arg_count != 0u ? args : NULL) == HOOK_CANCEL ? 1 : 0;
}

/* Runs a priority-ordered value interceptor through Primitive 3 and returns the resulting value. */
MOD_HELPER static inline s64 Bof3Hook_InterceptValue(const Bof3HookProvider* provider, u16 id, s64 value, u8 arg_count,
                                                     const s64* args) {
    Bof3HookInvocation call;

    if (provider == NULL || provider->intercept == NULL) {
        return value;
    }
    call.id        = id;
    call.flags     = HOOK_FLAG_VALUE;
    call.arg_count = arg_count;
    call.value     = value;
    call.result    = 0;
    call.key       = NULL;
    call.args      = arg_count != 0u ? args : NULL;
    (void)provider->intercept(provider->user_context, &call);
    return call.value;
}

/* Runs a priority-ordered gameplay cap interceptor through Primitive 3. */
MOD_HELPER static inline s64 Bof3Hook_InterceptCap(const Bof3HookProvider* provider, u16 id, const char* key,
                                                   s64 default_val) {
    Bof3HookInvocation call;

    if (provider == NULL || provider->intercept == NULL) {
        return default_val;
    }
    call.id        = id;
    call.flags     = HOOK_FLAG_CAP;
    call.arg_count = 0u;
    call.value     = default_val;
    call.result    = 0;
    call.key       = key;
    call.args      = NULL;
    (void)provider->intercept(provider->user_context, &call);
    return call.value;
}

/* Runs a priority-ordered fix or feature toggle interceptor through Primitive 3. */
MOD_HELPER static inline s32 Bof3Hook_InterceptToggle(const Bof3HookProvider* provider, u16 id, u16 role_flag) {
    Bof3HookInvocation call;

    if (provider == NULL || provider->intercept == NULL) {
        return 0;
    }
    call.id        = id;
    call.flags     = role_flag;
    call.arg_count = 0u;
    call.value     = 0;
    call.result    = 0;
    call.key       = NULL;
    call.args      = NULL;
    (void)provider->intercept(provider->user_context, &call);
    return call.value != 0 ? 1 : 0;
}

/* Runs a priority-ordered function interceptor through Primitive 3; returns 1 when canceled. */
MOD_HELPER static inline s32 Bof3Hook_InterceptFunc(const Bof3HookProvider* provider, u16 id, s32* out_result,
                                                    u8 arg_count, const s64* args) {
    Bof3HookInvocation call;
    Bof3HookVerdict    verdict;

    if (provider == NULL || provider->intercept == NULL) {
        return 0;
    }
    call.id        = id;
    call.flags     = HOOK_FLAG_FUNC;
    call.arg_count = arg_count;
    call.value     = 0;
    call.result    = 0;
    call.key       = NULL;
    call.args      = arg_count != 0u ? args : NULL;
    verdict        = provider->intercept(provider->user_context, &call);
    if (verdict == HOOK_CANCEL) {
        if (out_result != NULL) {
            *out_result = call.result;
        }
        return 1;
    }
    return 0;
}

  #ifdef __cplusplus
}
  #endif

#else /* MATCHING */

typedef struct Bof3StateView Bof3StateView;

  #define Bof3Hook_InitStateView(view, cap, save, scen, vars, actors, spawned, battle, party, area, cam) ((void)(view))

#endif /* !MATCHING */

#endif /* HOOKS_BOF3_HOOK_ABI_H */
