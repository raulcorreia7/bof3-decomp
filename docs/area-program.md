# Area program format

An area image `emi/world<NN>/area<NNN>/{13,14}` loads at `0x801F2C00`. It is code (the overlay's functions) followed by a
tail. The tail is the `AreaLoad` record (`include/area/map.h`, 0x44 bytes) plus everything the record points to, plus a few
tables only the overlay's own code reads. 196 images follow this; 16 are data only (no function, no record in the tail).
`world00/area030` also loads two programs elsewhere (slots 04 and 05) and is not covered here.

## How the engine finds each section

The exe reads `g_AreaLoads[area]` (200 absolute addresses, `src/engine/slus/actor_owner_run_data_2.c`); 179 of the 180
areas with code point into the area's own tail. Every field of the record is an absolute address into that tail, so the
sections can sit in any order and a split of the tail must keep every byte in place.

| Offset | Member           | Section                                                        | Reader                                                        |       Tails |
| -----: | ---------------- | -------------------------------------------------------------- | ------------------------------------------------------------- | ----------: |
|   0x00 | `setup_stream`   | setup stream                                                   | `Area_RunSetupStream`                                         |         179 |
|   0x04 | `setup_lists`    | `u32[]` of setup chains, indexed by `message_id & 0xFFF`       | `actor_turn_step.c`, `actor_wander.c`                         |         103 |
|   0x08 | `def_rows`       | actor definition rows, 8 bytes each                            | `actor_spawn_from_def_row.c`, `actor_spawn_party.c`           |         179 |
|   0x0C | `route_points`   | route points, three `u16` (x, y, z) each                       | `area_move_route.c`                                           |          28 |
|   0x10 | `scripts`        | `u32[]` of actor scripts, by `ScriptState.script_index`        | `actor_wander.c`                                              |         179 |
|   0x14 | `scripts_14`     | `u32[]` of actor scripts; the 0x18 list is a later slice of it | none found                                                    |         127 |
|   0x18 | `actor_indices`  | `u32[]` by the `SET_RECORD_INDEX` operand and by party slot    | `script_ops_stage.c`, `scene_setup_party.c`                   |         127 |
|   0x1C | `camera_scripts` | `u32[]` of scripts, by `D_80143FBF`                            | `actor_move.c`                                                |         101 |
|   0x20 | `exits`          | 12-byte exit records, `last_exit + 1` of them                  | `Area_RequestLinkAtCell`                                      |         171 |
|   0x24 | `exit_lists`     | 10-byte rows of conditional exits                              | same                                                          |          10 |
|   0x28 | `exit_counts`    | one count per exit list                                        | same                                                          |          10 |
|   0x2C | `unk_2C`         | 8-byte rows, in front of the setup stream                      | none found                                                    |          91 |
|   0x30 | `last_exit`      | index of the last exit                                         | `Game_EnterArea`, `Area_RequestLinkAtCell`                    | 162 nonzero |
|   0x32 | `flags`          | `AreaLoadFlags`                                                | `Game_EnterArea`                                              |         179 |
|   0x34 | `steps`          | `Callback[]` by answer step id below 0x80                      | `ui_message_dispatch_answer_step.c`                           |         104 |
|   0x38 | `matrix`         | 32-byte GTE colour matrix                                      | `game_area_change.c`                                          | 1 (area 77) |
|   0x3C | `area_scripts`   | `Callback[]` of op `CALL_AREA_SCRIPT`                          | `script_ops_flow.c`, `script_ops_wait.c`, `area_action_run.c` |         119 |
|   0x40 | `callback`       | the overlay's own setup function                               | `Game_EnterArea`                                              |          67 |

The record is the last object in 80 tails; in the other 99 something follows it. Areas with conditional exits (0x24 and
0x28): 0, 3, 23, 87, 98, 102, 131, 135, 170 and 188. `flags` values seen: 0 (142), 0x10 fairy village (11), 0x01 world map
(9), 0x06 (9), 0x40 shop (6), 0x21 (2).

## Section formats

**Exits.** 12 bytes: `cx, cy, u16 key, u16 x, u16 y, u8 mode, u8 span, u8 kind, pad`
([wiki](https://raulcorreia7.github.io/bof3-wiki/systems/areas#doors)). The section ends exactly `12 * count` bytes before the
next one in 160 of 171 tails; the other 11 have 12 to 84 extra bytes.

**Setup stream and setup chains.** Records are `type << 4 | arg`. Their lengths are `s_ScriptOpcodeLengths`
(`area_run_setup_record.c`): 0x11, 0x10, 0x13, 0x12, 0x11, 0x12, 0x10, 0x11, 0x0C, 0x0D, 0x0E, 0x0E, 0x02, 0x04, 0x07 for
types 0 to E. Control records: `F0`/`F1` (test block), `F4` (if chain with `F6 arg`, `F7`, `F8`, `F5`), `F9 id`, `FA`, `FD`,
`FE`; `FF` ends the stream. A test is `F0 test arg`: one argument byte for tests 0, 2, 8 and 12, three for test 9
(`g_AreaScriptTests`). Walked with these lengths, 175 of 179 setup streams reach `FF`.

**Actor scripts (0x10, 0x14, 0x18, 0x1C).** Byte code run by `Script_Run`; the operand length of each opcode is
`s_ActorScriptLengths[256]` (`src/engine/game/00/data.c`). A walk with it lands on the next section start for 1,091 of
1,510 `scripts` entries, 1,669 of 2,043 `0x18` entries and 199 of 351 camera entries. The rest end in padding or in a
table the walk does not explain yet.

**Actor definition rows (0x08).** Bytes 0 to 3 are the scratchpad setup the row copies; bytes 4 to 7 are a pointer into the
tail. A setup record of type A or B names a row by `script[9]`.

**Handler tables.** `steps` and `area_scripts` hold function pointers into the overlay; they are the only code-side parts
of a tail.

## Order and size

The first occurrence of each section, over 179 tails: exits, the 0x2C block, setup stream, `scripts`, the 0x14 and 0x18
lists, camera list, setup lists, definition rows, `steps`, `area_scripts`, record. The 179 tails add up to 415,815 bytes:
actor scripts 48%, setup stream 21%, setup chains 13%, exits 4%, overlay-private tables 4%, record 3%, the rest 7%.

## Overlay-private tables

The overlay's own code reads 582 tables at fixed offsets in the tail (`AREA_PAYLOAD_FIELD`, `Area_ProbeParty`, the cell-actor
macros, `SYS_DISPATCH_BYTE`). They are parallel arrays indexed by a pair or an entry, for example in `area148` x at `0x40 +
pair`, y at `0x41 + pair`, z `u16` at `0x14 + pair`. Each tail keeps one `bin` row, `<archive>_<slot>_payload`, that covers
them.

## Deviations

- `world01/area049/13`: `g_AreaLoads[49]` is `0x8011818C`, outside the window; the tail has no record.
- The 16 data-only images have no record; `g_AreaLoads` repeats `D_801F2DD4`, `D_801F2EC8` and `D_801F2C9C` for them.
- 0x24 and 0x28 are used by 10 areas, 0x38 by area 77 only.
- 99 tails have bytes after the record (2,597 bytes the next section does not claim).
- 4 of 179 setup streams do not reach `FF` in a linear walk: a control record the grammar above misses.

## Open

1. A reader for `scripts_14` and `unk_2C` (nothing in `src/engine` references them; scenario code may).
2. The bytes 0 to 3 of a definition row and the row layout of `unk_2C`.
3. The opcodes whose lengths do not tile the actor scripts.
4. Tail bytes that neither a pointer nor a code read reaches.

Splitting a tail into one `bin` row per section waits for the actor-script streams to parse: each row would need an address
anchor, and a fifth of the streams do not tile.
