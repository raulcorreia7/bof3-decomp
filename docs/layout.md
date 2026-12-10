# Layout

Structural rules that are not mechanically checked by `make gate`. Header order (`order.py`),
linkage (`linkage.py`), include layers and format-header purity (`include_layers.py`,
`config/include_layers.toml`), and header guards (`check_tree.sh`) are enforced automatically.

## Shared code (`.inc.c`)

Code compiled into multiple images lives in a guard-less `.inc.c` file at the lowest folder that
covers every includer (`src/overlays/<group>/shared/<Name>.inc.c`, then `src/shared/<Name>.inc.c`).

- An `.inc.c` file has no header role and no standalone `check-plain` unit.
- Include it where retail's link order places the function; put one comment line above a mid-file
  include run: `/* Shared code, placed here for link order. */`.
- Group adjacent bodies into one `.inc.c` only when every includer takes them in the same order;
  keep bodies whose neighbours differ separate.
- Headers hold declarations only.

## Translation units and engine modules

- An image's contiguous text run is one translation unit (`<archive>_<slot>.c`) that `#include`s
  its function `.c` files and shared `.inc.c` files in link order under one `c` row in `splat.yaml`.
  A `.data`/`.rodata`/`.bss` run, a proven object edge (a function run recurring in the same order
  in three or more images), or the module-id word ends the unit.
- A designed engine module (`src/engine/<module>/<module>.c` + `<module>.h`) is one unit and one
  header. `game/00` is never one unit: `"%d"` is pooled twice in its `.rodata`, proving
  `Actor_DrawValueDigits` and `AreaAction_ShowSmallZenny` came from separate objects.
- `actor/ops`, `area/action`, and `gfx/palette` in `game/00` stay per-function because their
  jump-table `.rodata` alternates with `.data` rows of other objects.

### Order-sensitive macros

Four macros select a declaration variant when headers are first included, so their `#define` must
appear **before the unit's first `#include`**. Each pair shares one name with a different qualifier
or visibility; never merge them or move the `#define` into a header:

- `FAKE_DECL_SELF_VOLATILE` (`include/psx/mem.h`): `volatile` view of `g_Self`.
- `SCRIPT_VARS_VOLATILE` (`include/game/script.h`): `volatile u8 g_ScriptVars`.
- `FAKE_DECL_GRAPHICS_PALETTE_PENDING_VOLATILE` (`include/slus/data.h`): `volatile u8 g_GfxPalettePending`.
- `ENGINE_LOCAL_DECLS` (engine module headers): prototypes visible only to `slus` and `game/00`
  (hiding them from overlays is required because overlays without a prototype compile calls
  differently).

## `g_Self` and task header

- `g_Self` (`0x1F800044`, scratchpad) holds the record whose handler is running (`Actor`,
  `PartyMember`, spell effect, `FishingState`, etc.). `struct Self` is incomplete by design: read
  through `SELF(Type)->member`, set with `SELF_SET(record)`, save/restore through a typed local or
  `SELF(void)`.
- Every record `g_Self` points to starts with the three-byte task header `flags` (`0x00`), `mode`
  (`0x01`), `step` (`0x02`). Per-object scratch at the tail is a union (`ext.<role>`).
- A second width/`volatile` view of one address is a cast macro naming the object itself, never a
  second `extern` (taking the address hoists it and changes bytes).

### Runtime task records on 64-bit hosts

`Actor` (`0x98`), `PartyMember` (`0x140`), `FishingState` (`0x70`), and the seven other records
that share their three-pointer `+0x4C/+0x50/+0x54` prefix (`ActorBase`/`ScrollActor`,
`SpawnedActor`, `Battler`, `BattleEffect`, `EnemyBattler`, `Magic109Task`, `SceneEffect`) stay
native host structs (`ASSERT_PSX_SIZE`) rather than packing those pointer fields into 32-bit
`PsxAddress` cells.

Direct pointer-member access sites across `include/` and `src/`:

| Record         | Member (PS1 offset)        | Type                                | Access sites | Files |
| -------------- | -------------------------- | ----------------------------------- | -----------: | ----: |
| `Actor`        | `sprite_section` (`+0x4C`) | `void*`                             |           15 |     8 |
| `Actor`        | `script` (`+0x50`)         | `u8*`                               |           40 |    13 |
| `Actor`        | `range_54` (`+0x54`)       | `ActorRange` (`s8*`/`uptr`)         |           33 |    16 |
| `PartyMember`  | `linked` (`+0x4C`)         | `PartyMember*`                      |            5 |     3 |
| `PartyMember`  | `script` (`+0x50`)         | `u8*`                               |            5 |     3 |
| `PartyMember`  | `range_54` (`+0x54`)       | `s8*`                               |            6 |     4 |
| `PartyMember`  | `u.field.index` (`+0x124`) | `PsxAddress`                        |            4 |     4 |
| `SpawnedActor` | `sprite_section` (`+0x4C`) | `void*`                             |            1 |     1 |
| `BattleEffect` | `linked` (`+0x4C`)         | `PartyMember*`                      |            1 |     1 |
| `SceneEffect`  | `unk_54` (`+0x54`)         | `ActorRange` (`s8*`/`uptr`)         |            1 |     1 |
| `FishingState` | `item` (`+0x50`)           | `FishingItemPointer` (`u8*`/`sptr`) |           10 |     1 |
| `FishingState` | `text` (`+0x54`)           | `FishingItemPointer` (`u8*`/`sptr`) |            2 |     1 |

Why these records remain native (`ASSERT_PSX_SIZE`) despite the modest per-member site counts
(88 in `Actor`, 20 in `PartyMember`, 15 across siblings):

1. **`PsxAddress` stays pointer-width outside `-DBOF3_PORT`.** In `include/psx/mem.h`, `PsxAddress`
   is `u8*` (8 bytes on 64-bit hosts) in standalone native builds (`native-smoke`, `native-clang`),
   so converting members to `PsxAddress` still cannot satisfy `ASSERT_SIZE` (just as `FieldMode`
   and `EMIDecodeContext` already use `PsxAddress` and keep `ASSERT_PSX_SIZE`).
2. **The `+0x4C/+0x50/+0x54` slots hold arbitrary host `.bss`/`.data` pointers, not only fixed PS1
   arenas.** Alongside `PSX_ARENA_*` pointers, they store live pointers to resident `.bss` records
   (`g_Self` in `area174_13.h`, `SELF(PartyMember)` in `leech_power.c`) and overlay `.data`/`.rodata`
   tables (`&D_801F5990[...]` in `area170_13.c`, `AreaDefRow`/`PanelPiece` in `sys_scratchpad.c`,
   `g_FishingMessages[].text` in `area030_04.c`), which cannot round-trip through a 32-bit
   `PSX_GUEST_ADDR` without mapping every C global into a single 32-bit guest address space.
3. **Ten-way `g_Self` polymorphism.** Shared engine routines (`Script_Seek`, `Script_AnimStageStep`,
   `Actor_SelectSprite`, `GFX_PaletteLoad`, `Area_DrawObjectSprite`) reach `+0x4C/+0x50/+0x54` and
   later fields (`tint`, `angle`, `voice_flags`) polymorphically through `SELF(Actor)`, enforced by
   `DECOMP_STATIC_ASSERT(*_parity)` across `ActorBase`, `Battler`, `PartyMember`, `BattleEffect`,
   and `EnemyBattler` and stride-matched views (`FishingSelectionState`, `BattlePlayerDamageStatus`,
   `BattleSelectionPlayer`, `EnemyStealRow`, `ScrollActor`, `GameState`, `AreaEncounterScratch`).

## Code-side data vs asset data

Programmer tables live in C; designer/tool payloads stay as `bin` rows extracted from the retail
disc into `build/assets/` and linked byte-for-byte. Decide in this order and stop at the first match:

1. **Code-side**: C indexes it through a typed access with visible element type and stride (e.g.
   `g_Weapons[i].price`, `Callback` table, `Vec2U8[]`).
2. **Code-side**: under 256 bytes.
3. **Asset**: the EMI table of contents or wiki format spec lists it as its own section/entry.
4. **Asset**: C only passes its address to a loader, decoder, renderer, or interpreter, or reads it
   at raw byte offsets through a cast.

A mixed block splits where the typed table meets the payload (e.g. `area067/14`: leading `Callback`
pointers in C, trailing payload as a `bin` row). Asset rows take `<archive>_<slot>_payload` unless a
reader identifies their format and role.

## Symbols and the link

Each named symbol has one row in `config/symbols/<image>.toml` (address-ordered; keys: `addr`,
optional `type`, `size`, `source`, `alias = true` for link-only aliases). `tools/link_symbols.py`
emits `PROVIDE(NAME = 0xADDR);` for undefined symbols (visible from the image's own table, resident
tables in `config/link.toml`, and `symbol_owners` in `splat.yaml`, except `exe/logo` which is
isolated) and `ASSERT(NAME == 0xADDR, ...)` for every defined symbol to prove placement at link time.
