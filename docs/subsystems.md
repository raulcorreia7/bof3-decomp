# Subsystems

Which part of `src/` does which job, which records and headers it owns, and how much readability debt it holds. The path rules are in [conventions: files and headers](layout.md#files-and-headers). The metrics are defined in [tools: quality](../tools/README.md#quality).

## Map

Every `src/` directory belongs to one row (the engine rows follow `src/engine/<module>`), except `overlays/area/area175` to `area185`: the Area row and the Fairy Village row both name them. A `Name.inc.c` shared body sits at the folder named in its row. `tools/tests/test_subsystems_doc.py` fails when a row names a directory, header or record that does not exist.

| Subsystem        | `src/` directories                                                                  | Main records                                                                                               | Headers that declare them                                                                   | Shared helpers                                                                       |
| ---------------- | ----------------------------------------------------------------------------------- | ---------------------------------------------------------------------------------------------------------- | ------------------------------------------------------------------------------------------- | ------------------------------------------------------------------------------------ |
| System           | `engine/sys`                                                                        | `ScratchPad`, `Thread`, `InterruptHooks`, `GameRequest`                                                    | `sys/*.h`, `slus/system.h`                                                                  | `common/util.h`, `common/geometry.h`, `psx/*.h`                                      |
| Input            | `engine/input`                                                                      | none                                                                                                       | `slus/system.h`                                                                             | `psx/*.h`                                                                            |
| Disc             | `engine/cd`                                                                         | none                                                                                                       | `sys/cd.h`, `sys/lz77.h`                                                                    | `psyq/*.h`                                                                           |
| EMI              | `engine/emi`                                                                        | `EMILoaderState`                                                                                           | `sys/emi.h`                                                                                 | `psyq/*.h`                                                                           |
| Graphics         | `engine/gfx`                                                                        | `PaletteFade`                                                                                              | `gfx/*.h`                                                                                   | `psyq/*.h`                                                                           |
| Sound            | `engine/sound`                                                                      | `XAState`                                                                                                  | `slus/sound.h`, `audio/*.h`                                                                 | `psyq/*.h`                                                                           |
| SDK              | `engine/sdk`                                                                        | none                                                                                                       | `psyq/*.h`                                                                                  | `psyq/*.h`                                                                           |
| Actor            | `engine/actor`                                                                      | `Actor`, `SpawnedActor`                                                                                    | `sys/actor.h`, `slus/actor.h`, `game/spawn.h`                                               | `common/util.h`                                                                      |
| Area engine      | `engine/area`                                                                       | `Encounter`                                                                                                | `slus/area.h`, `game/enemy.h`                                                               | `common/facing.h`                                                                    |
| Camera           | `engine/camera`                                                                     | none                                                                                                       | `slus/area.h`                                                                               | none                                                                                 |
| World map        | `engine/worldmap`                                                                   | none                                                                                                       | `slus/area.h`                                                                               | none                                                                                 |
| UI               | `engine/ui`                                                                         | `TextCommand`                                                                                              | `slus/ui.h`, `game/text.h`                                                                  | `shared/*.h`                                                                         |
| Party            | `engine/party`                                                                      | `Character`, `Enemy`, `Item`, `Ability`, `Gene`                                                            | `slus/party.h`, `game/character.h`, `game/item.h`, `game/ability.h`                         | `common/util.h`                                                                      |
| Game state       | `engine/state`                                                                      | `SceneEventMode`, `Fairy`                                                                                  | `slus/exports.h`, `game/functions.h`, `game/game.h`, `game/fairy.h`                         | the executable's helpers                                                             |
| Engine images    | `engine/slus`, `engine/game`                                                        | none                                                                                                       | `engine/slus/slus.h`, `slus/data.h`, `slus/functions.h`                                     | unnamed `func_` files and data files of the two images                               |
| Shared bodies    | `shared`                                                                            | none                                                                                                       | the `Name.h` bodies themselves, `shared/etc.h`                                              | used by two or more overlay groups                                                   |
| Area             | `overlays/area` (`area<NNN>/<slot>`; `area175` to `area185` count as Fairy Village) | `AreaActorDef`, `AreaMapBundle`, `AreaLoad`, `AreaVertex`, `AreaTrail`, `WorldMapMarker`, `Fishing*`       | `area/area.h`, `area/map.h`, `area/fishing.h`, `overlays/area/area.h`, `area<NNN>_<slot>.h` | `overlays/area/Actor_*.h`, `Area_*.h`                                                |
| Battle           | `overlays/battle` (`battle`, `batl_end`, `batl_ovr`)                                | `BattleWork`, `BattleEffect`, `EnemyBattler`, `BattlePanel`, `BattleSelection`, `BattleDrops`              | `battle/records.h`, `battle/handlers.h`, `overlays/battle/battle.h`, `battle_<slot>.h`      | `Battle_*.h` in the image folders                                                    |
| Battle magic     | `overlays/bmagic` (`magic<NNN>`, `func_*`)                                          | `MagicModule`, `BMagicEffect`, `TrailPoint`, `MagicModuleStepHandlers`                                     | `battle/bmagic.h`, `battle/handlers.h`, `overlays/bmagic/bmagic.h`                          | `overlays/bmagic/Effect_*.h`, `BMagic_*.h`                                           |
| Boss             | `overlays/boss` (`boss<NNN>`)                                                       | `Boss054ModeHandlers`, `Boss055ScriptIds`                                                                  | `overlays/boss/boss.h`, `battle/records.h`, `boss<NNN>_<slot>.h`                            | `overlays/boss/Boss_*.h`                                                             |
| Fairy Village    | `overlays/commu` (`commu00` to `commu05`), `overlays/area/area175` to `area185`     | `FairyVillage`, `FairyVariant`, `Fairy`, `FairyGift`                                                       | `game/fairy.h`, `commu00_00.h`                                                              | `overlays/commu/Commu_*.h`, `Fairy_*.h`, `overlays/area/Fairy*.h` (28 answer bodies) |
| Menu             | `overlays/menu` (`bate`, `shisu`, `shop`, `sisyou`, `start`)                        | `MenuPanelTask`, `MenuChoicePanel`, `SaveSlotRow`, `MenuListPanel`, `SaveFile`, `GameClock`, `MasterSkill` | `menu/*.h`, `bate_00.h`, `shop_00.h`, `sisyou_00.h`, `start_<slot>.h`                       | `overlays/menu/Menu_*.h`, `Char_*.h`, `Item_*.h`                                     |
| Player character | `overlays/plchar`                                                                   | `Actor`, `ActorFlags`, `ActorRange`                                                                        | `sys/actor.h`, `overlays/plchar/plchar.h`                                                   | `overlays/plchar/Char_*.h`                                                           |
| Scenario         | `overlays/scenario` (`scena<NN>`, `sce<NN>ef<N>`)                                   | `ScenarioState`, `PartyState`, `SceneRequest`, `SceneEffect`, `OverlayHeader`                              | `scenario/*.h`, `overlays/scenario/scenario.h`, `scena<NN>_<slot>.h`                        | `overlays/scenario/Scene_*.h`                                                        |
| Title            | `overlays/title` (`game`)                                                           | `InputFlags`, `GameUIBannerState`                                                                          | `game_01.h`, `menu/gameui.h`                                                                | the executable's helpers                                                             |
| Logo             | `logo`                                                                              | none of its own                                                                                            | `logo/logo.h`, `sys/*.h`                                                                    | `psx/*.h`, `psyq/*.h`                                                                |

The Menu row's `shop` folder keeps the disc name SHOP.EMI, which is not only the shop. Its `g_MenuScreenStepHandlers` run
the town screens a field actor or `Scene_RunInn` opens: buying and selling (`Shop_`), the inn with its save screen
(`SAVE_`), inoculations, the party swap and skill ink. Its panels (`Menu_`) are shared with the START, BATE and
SHISU overlays.

## Debt

`tools/quality.py --markdown --update` rewrites the table; run it in its own pull request. `addr` counts matched functions still named `func_<ADDR>`; `names` counts `D_` and `unk_` tokens and `FIELD(...)` offset accesses in matched bodies.

<!-- quality:begin (tools/quality.py --markdown) -->

| Subsystem        | Matched functions | `addr` | `names` | `casts` | `harmful` | `twins` | `pasted` |
| ---------------- | ----------------: | -----: | ------: | ------: | --------: | ------: | -------: |
| System           |                38 |      0 |       7 |       3 |         5 |       0 |        0 |
| Input            |                 1 |      0 |       0 |       0 |         0 |       0 |        0 |
| Disc             |                11 |      0 |       2 |       4 |         0 |       0 |        0 |
| EMI              |                27 |      0 |      33 |       9 |         2 |       0 |        0 |
| Graphics         |                47 |      0 |      14 |       9 |         6 |       0 |        0 |
| Sound            |                54 |      0 |      62 |      11 |        10 |       0 |        0 |
| SDK              |                 5 |      0 |       3 |       0 |         0 |       0 |        0 |
| Actor            |               134 |      0 |     376 |      36 |        14 |       0 |        0 |
| Area engine      |               157 |      0 |     200 |      70 |        10 |       0 |        0 |
| Camera           |                20 |      0 |      47 |       1 |         0 |       0 |        0 |
| World map        |                 4 |      0 |       1 |       0 |         0 |       0 |        0 |
| UI               |               129 |      0 |     111 |      21 |         6 |       0 |        0 |
| Party            |               125 |      0 |     164 |       4 |         2 |       0 |        0 |
| Game state       |               121 |      0 |     125 |      20 |         4 |       0 |        0 |
| Engine images    |               261 |    256 |     549 |      59 |        14 |       2 |        0 |
| Logo             |                12 |      0 |      54 |       0 |         0 |       0 |        0 |
| Shared bodies    |                30 |      0 |      18 |       0 |         0 |       0 |        0 |
| Area             |              2955 |   2591 |    4156 |      94 |        45 |      70 |        0 |
| Battle           |               955 |    597 |    1865 |     129 |        56 |       1 |        0 |
| Battle magic     |              1883 |   1225 |    6822 |       3 |         3 |      40 |        3 |
| Boss             |               729 |    564 |     828 |       6 |         1 |       0 |        0 |
| Fairy Village    |               270 |    197 |    1257 |      12 |         2 |       0 |        0 |
| Menu             |               711 |    506 |    2542 |      44 |        20 |       0 |        0 |
| Player character |               286 |    225 |     287 |       0 |         1 |       2 |        0 |
| Scenario         |              1293 |   1165 |    1641 |      16 |         3 |      12 |        0 |
| Title            |                20 |      0 |       7 |       3 |         0 |       0 |        0 |
| Other            |                 0 |      0 |       0 |       0 |         0 |       0 |        0 |
| Total            |             10278 |   7326 |   21171 |     554 |       204 |     127 |        3 |

<!-- quality:end -->
