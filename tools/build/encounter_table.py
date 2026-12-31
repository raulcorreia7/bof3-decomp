#!/usr/bin/env python3
"""Export the canonical BOF3 encounter, arena, party, and ability table.

Usage: tools/build/encounter_table.py [--output FILE] [--check] [--verify-disc BIN_DIR]

Generates ``exports/encounter_table.json`` deterministically from committed
``bof3-decomp`` C headers, data tables, scenario triggers, and ``config/disc.toml``
with zero runtime dependency on retail disc files. Pass ``--verify-disc`` locally
to cross-check every encounter formation and enemy ability against extracted disc
``AREA*.EMI`` ``PSX_ARENA_ENCOUNTER`` sections.
"""

from __future__ import annotations

import argparse
import json
import re
import struct
import sys
import tomllib
from pathlib import Path

_TOOLS = str(Path(__file__).resolve().parents[1])
if _TOOLS not in sys.path:
    sys.path.insert(0, _TOOLS)

from bof3.core.io import repo_layout, write_atomic

DEFAULT_OUTPUT = Path("exports/encounter_table.json")
SCHEMA_VERSION = "bof3.encounter-table/v1"

CHAR_NAMES: dict[int, str] = {
    0: "Ryu (Young)",
    1: "Nina (Young)",
    2: "Garr",
    3: "Teepo",
    4: "Rei",
    5: "Momo",
    6: "Peco",
    7: "Ryu (Adult)",
    8: "Nina (Adult)",
    9: "Ryu (Pajamas)",
    10: "Whelp",
}

# Canonical 35 boss-overlay encounters in encounter-ID order (boss001..boss055).
BOSS_ROSTER: tuple[int, ...] = (
    1,
    2,
    4,
    7,
    8,
    12,
    13,
    14,
    15,
    17,
    18,
    21,
    22,
    23,
    24,
    25,
    28,
    29,
    30,
    31,
    32,
    33,
    34,
    35,
    36,
    37,
    38,
    40,
    42,
    49,
    50,
    51,
    52,
    54,
    55,
)

AREA_NAMES: tuple[str, ...] = (
    "McNeil",
    "Dauna Mine Adult",
    "Dauna Mine Worker",
    "Cedar Woods Bunyan",
    "Dauna Mine Intro",
    "Cedar Woods House",
    "Cedar Woods Ryu Found",
    "McNeil (Before Nue)",
    "Cedar Woods Bunyan (Before Nue)",
    "Cedar Woods (Before Nue)",
    "Cedar Woods House (Before Nue)",
    "Cedar Woods House (Balio & Sunder)",
    "Cedar Woods House (After Balio & Sunder)",
    "Farm",
    "Farm (Before Nue)",
    "McNeil Manor Area",
    "Yraall World Map",
    "McNeil Manor Area (Before Nue)",
    "Yraall Road",
    "Yraall Road (Before Nue)",
    "Yraall Battlefield",
    "Syn City",
    "Nue Cave",
    "Mount Glaus",
    "Dauna Mine Whelp",
    "Dauna Mine Train",
    "McNeil Manor Courtyard",
    "McNeil Manor",
    "McNeil Manor Roof",
    "Yraall Battlefield (Before Nue)",
    "Fishing Yraall",
    "Dauna Mine Cage Lift",
    "Dauna Mine Garr",
    "Yraall World Map (Before Nue)",
    "Dauna Mine Bais",
    "Ogre Road",
    "Yraall Portal Cottage",
    "Wyndia Lower",
    "Wyndia Upper",
    "Wyndia Castle",
    "Momo Tower First Floor",
    "Wyndia Castle Basement",
    "Momo Tower Outside",
    "Mikba Checkpoint",
    "Momo Tower Upper",
    "Wyndia World Map",
    "Rhapala Checkpoint",
    "Wyndia Honey Balcony",
    "Momo Tower Top",
    "Plant",
    "Genmel",
    "Mount Myrneg",
    "Dump",
    "Camp Before Angel Tower",
    "Rocket Landing",
    "Yggdrasil Master",
    "Wyndian Catacombs",
    "Rhapala Entrance",
    "Junk Town",
    "Durandal",
    "Checkpoint Bridge",
    "Mygas",
    "Bandit Hideout",
    "Wyndia Central Battlefield",
    "Wyndia Eastern Battlefield",
    "Momo Tower World Map",
    "Garr Deis Scene",
    "Maekyss Gorge",
    "Cafe",
    "Eygnock Road",
    "Mount Levett",
    "Mount Boumoure Second",
    "Rhapala Battlefield",
    "Urkan Battlefield",
    "Urkan Tapa",
    "Steel Beach",
    "Lighthouse Outside",
    "Lighthouse Inside",
    "Contest Outer",
    "Contest First Fight",
    "Contest Garr Fight",
    "Contest Emitai Fight",
    "Angel Tower Outside",
    "Angel Tower Upper",
    "Angel Tower Lower",
    "Angel Tower Garr Fight",
    "Steel Beach Freighter",
    "Rhapala World Map",
    "Urkan Tapa World Map",
    "Fishing Rhapala",
    "Camp Angel Tower",
    "Scramasax Woods",
    "Beyd Training",
    "Rhapala Hut",
    "Rhapala Dock",
    "Before Mount Glaus",
    "Before Mount Glaus (Before Nue)",
    "Mount Zublo Entrance",
    "Deis Room",
    "Mount Boumoure First",
    "Wyndia Basement Teleporter",
    "Legendary Mariner Hut",
    "Mount Zublo Early",
    "Mount Zublo Gisshan",
    "Tidal Caves Entrance",
    "Tidal Caves Outside",
    "Tidal Caves Inner",
    "Tidal Caves Inner Tidal",
    "Dauna Mine Zombie Dragon",
    "Dauna Mine Tracks",
    "Dauna Hills Battlefield",
    "Relay Point A Platform",
    "Relay Point A Portal",
    "Giotto",
    "Master Fisherman Hut",
    "Dauna World Map",
    "Emitai House",
    "Hidden Factory Entrance",
    "Hidden Factory Rooms",
    "Hidden Factory Huge Slug",
    "Cliff Gaist",
    "Steel Beach Map",
    "Yggdrasil Wyndia",
    "Yggdrasil Kombinat",
    "Lost Shore Battlefield",
    "Desert Battlefield",
    "Kombinat Arrival",
    "Steel Grave",
    "Machine Guild Dock",
    "Fishing Dauna",
    "Parch",
    "Zig Boat",
    "Boat From Junk Town",
    "Boat After Black Ship",
    "Black Ship Ammonite",
    "Black Ship Early",
    "Black Ship Boost Counter",
    "Black Ship Cargo Hold",
    "Factory Outside",
    "Factory Outside Second",
    "Factory Block Room",
    "Ryu Dream First",
    "Ryu Dream Last",
    "Dragnier Surface",
    "Dragnier Elder Fight",
    "Colony Outside",
    "Container Yard",
    "Caer Xhan Honey Room",
    "Caer Xhan Lift Area",
    "Caer Xhan Lift Ride",
    "Oasis",
    "Kombinat World Map",
    "Dragnier World Map",
    "Camp More",
    "Camp Even More",
    "Kombinat",
    "Zig Boat Arrival",
    "Caer Xhan Lock",
    "Boss Lookalike Sample 1",
    "Boss Lookalike Sample 2",
    "Boss Lookalike Sample 3",
    "Boss Lookalike Sample 4",
    "Boss Lookalike Sample 5 6",
    "Boss Lookalike Sample 7",
    "Boss Lookalike Sample 8",
    "Boss Lookalike Sample 9",
    "Boss Lookalike Sample 10 11 12",
    "Myria Station Workers",
    "Myria Station Main Hall",
    "Myria Station Heal",
    "Myria Station He Shells",
    "Myria Station Plant Room",
    "Eden Teepo Fight",
    "Myria Station After Samples",
    "Myria Station Myria Room",
    "Fairy Village Dolphin",
    "Fairy Village 176",
    "Fairy Village 177",
    "Fairy Village 178",
    "Fairy Village 179",
    "Fairy Village 180",
    "Fairy Village 181",
    "Fairy Village 182",
    "Fairy Village 183",
    "Fairy Village 184",
    "Fairy Village 185",
    "Myria Station Elevator",
    "Adult Camp",
    "Black Ship",
    "Desert of Death Map",
    "Unused Slot 190",
    "Desert Camp First",
    "Desert Camp Second",
    "Desert Entrance Camp",
    "Kombinat Camp",
    "Mount Zublo Entrance Adult",
    "Desert Manmo",
    "Myria Station Chimera",
    "Myria Station Myria Fight",
    "End Game Save",
)

# Per-encounter canonical arena, party, and target metadata derived from scenario triggers
# and verified against retail PSX_ARENA_ENCOUNTER records.
# Tuple layout:
#   (area_id, label, tier, origin_x, origin_y, camera_offset_y, scroll_mode_override,
#    era, party_members, recommended_level, enemies, notes)
# Note: camera_offset_y is a signed s16 preview-staging vertical view-matrix translation
# offset (g_AreaCameraOffsetY / g_AreaCameraMotion.offset_y, applied as
# g_CameraMatrix.t[1] = trans.vy + g_AreaCameraOffsetY in
# src/engine/camera/camera_update.c:Camera_Update), not a camera rotation angle.
SCRIPTED_ENCOUNTER_SPECS: dict[int, tuple] = {
    1: (
        24,
        "Gary & Mogu",
        "story",
        100.0,
        13.0,
        0,
        None,
        "whelp",
        (10,),
        1,
        ("Gary", "Mogu"),
        "Opening Dauna Mine Whelp encounter.",
    ),
    2: (
        23,
        "Nue (Mount Glaus)",
        "major_boss",
        30.0,
        26.0,
        0,
        None,
        "kid",
        (0, 3, 4),
        5,
        ("Nue",),
        "Mount Glaus scripted encounter; Nue flees after HP threshold.",
    ),
    3: (
        22,
        "Nue (Cave)",
        "major_boss",
        63.0,
        50.0,
        0,
        None,
        "kid",
        (0, 3, 4),
        6,
        ("Nue",),
        "Nue Cave rematch.",
    ),
    4: (
        24,
        "Miner & Engineer",
        "story",
        22.0,
        20.0,
        0,
        None,
        "whelp",
        (10,),
        1,
        ("Miner", "Engineer"),
        "Dauna Mine Whelp intro fight.",
    ),
    5: (
        24,
        "Engineer & Foreman",
        "story",
        145.5,
        27.0,
        0,
        None,
        "whelp",
        (10,),
        1,
        ("Engineer", "Foreman"),
        "Dauna Mine Whelp second guard pair.",
    ),
    6: (
        24,
        "Miner & Foreman",
        "story",
        166.0,
        21.5,
        0,
        None,
        "whelp",
        (10,),
        1,
        ("Miner", "Foreman"),
        "Dauna Mine Whelp third guard pair.",
    ),
    7: (
        2,
        "Worker & Operator",
        "story",
        44.0,
        35.0,
        0,
        None,
        "adult",
        (7,),
        22,
        ("Worker", "Operator"),
        "Adult Ryu prologue encounter in Dauna Mine.",
    ),
    8: (
        27,
        "Torast",
        "mini_boss",
        32.0,
        38.0,
        0,
        None,
        "kid",
        (0, 3, 4),
        7,
        ("Torast",),
        "McNeil Manor guard.",
    ),
    9: (
        27,
        "Kassen",
        "mini_boss",
        5.0,
        55.0,
        0,
        None,
        "kid",
        (0, 3, 4),
        7,
        ("Kassen",),
        "McNeil Manor guard.",
    ),
    10: (
        27,
        "Galtel",
        "mini_boss",
        16.0,
        7.0,
        0,
        None,
        "kid",
        (0, 3, 4),
        7,
        ("Galtel",),
        "McNeil Manor guard.",
    ),
    11: (
        27,
        "Doksen",
        "mini_boss",
        59.0,
        72.5,
        0,
        None,
        "kid",
        (0, 3, 4),
        8,
        ("Doksen",),
        "McNeil Manor guard.",
    ),
    12: (
        28,
        "Amalgam",
        "major_boss",
        28.0,
        91.0,
        0,
        None,
        "kid",
        (0, 3, 4),
        8,
        ("Amalgam",),
        "McNeil Manor rooftop boss.",
    ),
    13: (
        11,
        "Balio & Sunder (Capture)",
        "story",
        30.0,
        17.0,
        0,
        None,
        "kid",
        (0, 3, 4),
        9,
        ("Balio", "Sunder"),
        "Cedar Woods House scripted loss.",
    ),
    14: (
        26,
        "Rocky",
        "mini_boss",
        7.0,
        14.0,
        0,
        None,
        "kid",
        (0, 3, 4),
        7,
        ("Rocky",),
        "McNeil Manor courtyard guard dog.",
    ),
    15: (
        26,
        "Pooch",
        "mini_boss",
        64.0,
        39.5,
        0,
        None,
        "kid",
        (0, 3, 4),
        7,
        ("Pooch",),
        "McNeil Manor courtyard guard dog.",
    ),
    16: (
        41,
        "Balio & Sunder (Rescue)",
        "story",
        92.0,
        7.0,
        0,
        None,
        "kid",
        (0,),
        10,
        ("Balio", "Sunder", "Nina"),
        "Wyndia Castle basement; Nina occupies third enemy slot.",
    ),
    17: (
        52,
        "Mutant",
        "major_boss",
        62.0,
        32.0,
        0,
        None,
        "kid",
        (0, 1, 5),
        11,
        ("Mutant",),
        "Dump boss.",
    ),
    18: (
        79,
        "Contest Claw",
        "mini_boss",
        195.0,
        14.0,
        100,
        None,
        "kid_solo",
        (0,),
        13,
        ("Claw", "Dodai 1", "Dodai 2"),
        "Contest of Champions lava arena; Dodai platforms support combatants.",
    ),
    19: (
        79,
        "Contest Cawer",
        "mini_boss",
        195.0,
        14.0,
        100,
        None,
        "kid_solo",
        (1,),
        13,
        ("Cawer", "Dodai 1", "Dodai 2"),
        "Contest of Champions lava arena; Dodai platforms support combatants.",
    ),
    20: (
        79,
        "Contest Patrio",
        "mini_boss",
        195.0,
        14.0,
        100,
        None,
        "kid_solo",
        (5,),
        13,
        ("Patrio", "Dodai 1", "Dodai 2"),
        "Contest of Champions lava arena; Dodai platforms support combatants.",
    ),
    21: (
        81,
        "Contest Emitai",
        "major_boss",
        197.0,
        14.0,
        100,
        None,
        "kid",
        (0, 1, 5),
        14,
        ("Emitai", "Golem", "Golem"),
        "Contest of Champions semifinal.",
    ),
    22: (
        80,
        "Contest Garr",
        "major_boss",
        198.0,
        15.5,
        0,
        None,
        "kid_solo",
        (0,),
        15,
        ("Garr",),
        "Contest of Champions final solo duel.",
    ),
    23: (
        67,
        "Bully",
        "mini_boss",
        29.0,
        29.0,
        0,
        None,
        "kid",
        (0, 1, 2),
        15,
        ("Bully 1", "Bully 2", "Bully 3"),
        "Maekyss Gorge bridge.",
    ),
    24: (
        67,
        "Stallion",
        "major_boss",
        29.0,
        29.0,
        0,
        None,
        "kid",
        (0, 1, 2),
        16,
        ("Stallion",),
        "Maekyss Gorge boss.",
    ),
    25: (
        92,
        "Beyd Training 1",
        "story",
        25.0,
        65.0,
        0,
        None,
        "kid_solo",
        (0,),
        17,
        ("Beyd",),
        "Rhapala sparring session 1.",
    ),
    26: (
        92,
        "Beyd Training 2",
        "story",
        25.0,
        65.0,
        0,
        None,
        "kid_solo",
        (0,),
        17,
        ("Beyd",),
        "Rhapala sparring session 2.",
    ),
    27: (
        92,
        "Beyd Zig Duel",
        "story",
        29.0,
        62.0,
        0,
        None,
        "kid_solo",
        (0,),
        17,
        ("Beyd", "Zig"),
        "Rhapala Beyd vs Zig scripted duel.",
    ),
    28: (
        77,
        "Gazer",
        "major_boss",
        46.0,
        6.0,
        229,
        None,
        "kid",
        (0, 1, 2),
        18,
        ("Gazer",),
        "Lighthouse boss; sole canonical caster of Eye Beam (ability 150).",
    ),
    29: (
        175,
        "Dolphin",
        "major_boss",
        36.0,
        28.5,
        0,
        None,
        "kid",
        (0, 1, 2),
        19,
        ("Dolphin",),
        "Fairy Village beach boss.",
    ),
    30: (
        103,
        "Gisshan",
        "major_boss",
        74.0,
        34.0,
        142,
        None,
        "kid",
        (0, 1, 2),
        20,
        ("Scylla", "Charyb", "Gisshan"),
        "Mt. Zublo boss with Scylla and Charyb.",
    ),
    31: (
        85,
        "Garr (Angel Tower)",
        "major_boss",
        37.5,
        65.0,
        0,
        None,
        "kid_solo",
        (0,),
        21,
        ("Garr",),
        "Angel Tower solo duel.",
    ),
    32: (
        108,
        "Dragon Zombie",
        "major_boss",
        28.5,
        65.5,
        0,
        None,
        "adult",
        (2, 7, 8),
        24,
        ("Dragon Zombie",),
        "Dauna Mine undead dragon boss.",
    ),
    33: (
        35,
        "Weretiger",
        "major_boss",
        67.0,
        56.0,
        0,
        None,
        "adult",
        (2, 7, 8),
        25,
        ("Weretiger",),
        "Ogre Road Rei boss.",
    ),
    34: (
        43,
        "Mikba",
        "major_boss",
        21.0,
        25.0,
        0,
        None,
        "adult",
        (4, 7, 8),
        26,
        ("Mikba",),
        "Checkpoint boss.",
    ),
    35: (
        120,
        "Gaist",
        "major_boss",
        37.0,
        116.5,
        96,
        None,
        "adult_solo",
        (7,),
        28,
        ("Gaist", "Torch", "Torch"),
        "Mt. Zublo cliff solo duel with two targetable torches.",
    ),
    36: (
        75,
        "Angler",
        "major_boss",
        34.0,
        26.5,
        45,
        None,
        "adult",
        (2, 7, 8),
        29,
        ("Angler",),
        "Steel Beach open pier arena; origin (34.0, 26.5) avoids the western container room.",
    ),
    37: (
        144,
        "Elder",
        "major_boss",
        40.5,
        29.5,
        48,
        None,
        "adult_solo",
        (7,),
        30,
        ("Elder",),
        "Dragnier solo duel; Accession (ability 151) is blocked by char_can_use_ability.",
    ),
    38: (
        134,
        "Ammonite",
        "major_boss",
        52.5,
        37.5,
        180,
        None,
        "adult",
        (2, 7, 8),
        31,
        ("Ammonite", "Ammonite", "Ammonite", "Ammonite"),
        "Black Ship hull boss (four segments).",
    ),
    39: (
        158,
        "Sample 1",
        "mini_boss",
        7.5,
        24.0,
        0,
        None,
        "adult",
        (2, 7, 8),
        33,
        ("Sample 1", "Sample 1", "Sample 1"),
        "Myria Station specimen room 1.",
    ),
    40: (
        159,
        "Sample 2",
        "mini_boss",
        7.0,
        24.0,
        0,
        None,
        "adult",
        (2, 7, 8),
        33,
        ("Sample 2", "Sample 2"),
        "Myria Station specimen room 2.",
    ),
    41: (
        160,
        "Sample 3",
        "mini_boss",
        33.0,
        10.0,
        40,
        None,
        "adult",
        (2, 7, 8),
        34,
        ("Sample 3", "Sample 3"),
        "Myria Station specimen room 3.",
    ),
    42: (
        161,
        "Sample 4",
        "mini_boss",
        35.5,
        12.0,
        0,
        None,
        "adult",
        (2, 7, 8),
        34,
        ("Sample 4",),
        "Myria Station specimen room 4.",
    ),
    43: (
        162,
        "Sample 5",
        "mini_boss",
        12.0,
        19.5,
        0,
        None,
        "adult",
        (2, 7, 8),
        35,
        ("Sample 5",),
        "Myria Station specimen room 5.",
    ),
    44: (
        162,
        "Sample 6",
        "mini_boss",
        36.0,
        10.0,
        132,
        None,
        "adult",
        (2, 7, 8),
        35,
        ("Sample 6", "Sample 6"),
        "Myria Station specimen room 6.",
    ),
    45: (
        163,
        "Sample 7",
        "mini_boss",
        7.0,
        22.0,
        0,
        None,
        "adult",
        (2, 7, 8),
        35,
        ("Sample 7",),
        "Myria Station specimen room 7.",
    ),
    46: (
        164,
        "Sample 8",
        "mini_boss",
        7.0,
        22.0,
        0,
        None,
        "adult",
        (2, 7, 8),
        36,
        ("Sample 8", "Sample 8", "Sample 8", "Sample 8", "Sample 8"),
        "Myria Station specimen room 8.",
    ),
    47: (
        165,
        "Sample 9",
        "mini_boss",
        38.0,
        7.5,
        126,
        None,
        "adult",
        (2, 7, 8),
        36,
        ("Sample 9",),
        "Myria Station specimen room 9; clean open arena for general spell showcases.",
    ),
    48: (
        166,
        "Sample 10",
        "mini_boss",
        7.5,
        24.0,
        30,
        None,
        "adult",
        (2, 7, 8),
        36,
        ("Sample 10", "Sample 11", "Sample 12"),
        "Myria Station specimen room 10.",
    ),
    49: (
        196,
        "Manmo",
        "major_boss",
        24.5,
        22.5,
        45,
        None,
        "adult",
        (2, 7, 8),
        32,
        ("Manmo",),
        "Desert of Death optional boss.",
    ),
    50: (
        197,
        "Chimera",
        "major_boss",
        11.5,
        114.5,
        0,
        37,
        "adult",
        (2, 7, 8),
        37,
        ("Chimera",),
        "Myria Station boss; reuses Elder scroll mode (37).",
    ),
    51: (
        142,
        "Arwan",
        "major_boss",
        44.5,
        39.5,
        62,
        37,
        "adult",
        (2, 7, 8),
        37,
        ("Arwan",),
        "Ryu Dream boss; reuses Elder scroll mode (37).",
    ),
    52: (
        172,
        "Dragon Lord",
        "super_boss",
        37.5,
        39.5,
        0,
        34,
        "adult",
        (2, 7, 8),
        38,
        ("Dragon Lord",),
        "Eden Teepo boss; reuses Mikba scroll mode (34).",
    ),
    53: (
        119,
        "Huge Slug",
        "mini_boss",
        13.5,
        52.5,
        0,
        None,
        "adult",
        (2, 7, 8),
        31,
        ("Huge Slug",),
        "Hidden Factory optional boss.",
    ),
    54: (
        119,
        "Shroom",
        "mini_boss",
        14.5,
        14.5,
        33,
        None,
        "adult",
        (2, 7, 8),
        31,
        ("Shroom",),
        "Hidden Factory optional boss.",
    ),
    55: (
        198,
        "Myria",
        "super_boss",
        23.0,
        18.0,
        230,
        34,
        "adult",
        (2, 7, 8),
        40,
        ("Myria",),
        "Final boss in Myria Station; reuses Mikba scroll mode (34).",
    ),
}

# Master-taught abilities from Master_ApplySkills / master tables.
MASTER_ABILITIES: dict[int, list[str]] = {
    3: ["Bunyan", "Bais", "Lang", "Lee", "Wynn"],
    6: ["Emitai"],
    10: ["Durandal"],
    15: ["Fahl"],
    19: ["Ladon"],
    20: ["Bunyan"],
    26: ["Fahl"],
    36: ["Yggdrasil"],
    38: ["Meryleep"],
    39: ["Bunyan", "Bais", "Lang", "Lee", "Wynn"],
    40: ["Emitai"],
    41: ["Giotto"],
    42: ["Ladon"],
    43: ["Ladon"],
    58: ["Yggdrasil"],
    62: ["Deis"],
    63: ["Giotto"],
    140: ["Giotto"],
    153: ["Fahl"],
    154: ["Hachio"],
    156: ["Ladon"],
    157: ["Hachio"],
    158: ["Meryleep"],
    163: ["Mygas"],
    164: ["Durandal"],
    165: ["Durandal"],
    166: ["D'lonzo"],
    169: ["Hondara"],
    170: ["Bunyan", "Bais", "Lang", "Lee", "Wynn"],
    171: ["Meryleep"],
    172: ["Mygas"],
    173: ["D'lonzo"],
    179: ["Hondara"],
    185: ["Yggdrasil"],
    188: ["Emitai"],
    195: ["Deis"],
    196: ["Mygas"],
    198: ["Deis"],
    201: ["Deis"],
    203: ["Mygas"],
    206: ["Deis"],
    207: ["Hondara"],
    216: ["D'lonzo"],
}

# Curated showcase overrides for abilities with special authentic caster/arena requirements.
ABILITY_SHOWCASE_OVERRIDES: dict[int, dict[str, object]] = {
    1: {
        "source": "enemy_only",
        "authentic_casters": ["Nue"],
        "canonical_encounter_id": 2,
        "fallback_open_encounter_id": 47,
        "target_side": "party",
        "notes": "Enemy-only Nue signature attack; stage in Mount Glaus (area 23) or Nue Cave (area 22).",
    },
    64: {
        "source": "natural",
        "authentic_casters": ["Rei"],
        "canonical_encounter_id": 47,
        "fallback_open_encounter_id": 36,
        "target_side": "self",
        "notes": "Rei's Weretiger transformation ability.",
    },
    105: {
        "canonical_encounter_id": 32,
        "fallback_open_encounter_id": 36,
        "notes": "Holy undead-slaying spell; Dragon Zombie (area 108) or Angler (area 75) provides an open battle arena.",
    },
    128: {
        "source": "enemy_only",
        "authentic_casters": ["Shroom"],
        "canonical_encounter_id": 54,
        "fallback_open_encounter_id": 47,
        "notes": "Boss Shroom signature attack in Hidden Factory (encounter 54, area 119).",
    },
    139: {
        "source": "enemy_only",
        "authentic_casters": ["Chimera"],
        "canonical_encounter_id": 50,
        "fallback_open_encounter_id": 47,
        "notes": "Boss Chimera signature ability in Myria Station (encounter 50, area 197).",
    },
    150: {
        "source": "enemy_only",
        "authentic_casters": ["Gazer"],
        "canonical_encounter_id": 28,
        "fallback_open_encounter_id": 47,
        "target_side": "party",
        "notes": "Enemy-only Gazer beam (Lighthouse Inside, area 77, origin 46.0/6.0 camera_offset_y 229). BMagic_EyeBeamStart offsets origin by (+0x14000, 0, +0x2C0<<16) from target.party->pos and sweeps +X; tight indoor rooms such as area 2 clip the beam off-screen.",
    },
    151: {
        "source": "dragon",
        "authentic_casters": ["Ryu (Adult)", "Ryu (Young)"],
        "canonical_encounter_id": 47,
        "fallback_open_encounter_id": 36,
        "target_side": "self",
        "notes": "Dragon transformation; never stage in BATTLE_ENC_ELDER (37) where char_can_use_ability blocks Accession.",
    },
    217: {
        "source": "dragon",
        "authentic_casters": ["Ryu (Adult)", "Ryu (Young)", "Whelp"],
        "canonical_encounter_id": 47,
        "fallback_open_encounter_id": 36,
        "target_side": "self",
        "notes": "Restores Ryu from an active Dragon form; stage in Sample 9 (encounter 47, area 165) matching Accession (#151).",
    },
}


def _strip_comments(text: str) -> str:
    return re.sub(r"/\*.*?\*/|//[^\n]*", "", text, flags=re.S)


def _decode_c_string(expr: str) -> str:
    expr = expr.replace("T_SP", '" "').replace("T_DASH", '"-"')
    parts = re.findall(r'"((?:\\.|[^"\\])*)"', expr)
    return "".join(parts).strip()


def _parse_enum(text: str, enum_name: str) -> dict[str, int]:
    m = re.search(rf"typedef enum {enum_name}\s*\{{(.*?)\}}\s*{enum_name};", text, re.S)
    if not m:
        raise RuntimeError(f"Could not locate enum {enum_name}")
    body = _strip_comments(m.group(1))
    out: dict[str, int] = {}
    cur = -1
    for entry in body.split(","):
        entry = entry.strip()
        if not entry:
            continue
        if "=" in entry:
            k, v = entry.split("=", 1)
            k = k.strip()
            v = v.strip()
            if "<<" in v:
                a, b = v.split("<<", 1)
                cur = int(a.strip(), 0) << int(b.strip(), 0)
            else:
                cur = int(v, 0)
        else:
            k = entry
            cur += 1
        out[k] = cur
    return out


def _parse_disc_iso_paths(root: Path) -> list[str]:
    doc = tomllib.loads((root / "config/disc.toml").read_text(encoding="utf-8"))
    return [entry["path"] for entry in doc["iso"]["files"]]


def _parse_battle_encounters(
    root: Path,
) -> tuple[list[tuple[int, int, int, int]], list[int], list[tuple[int, int]]]:
    data_c = (root / "src/engine/game/00/data.c").read_text(encoding="utf-8")

    m_be = re.search(
        r"BattleEncounter s_BattleEncounters\[BATTLE_ENC_COUNT\]\s*=\s*\{(.*?)\};",
        data_c,
        re.S,
    )
    if not m_be:
        raise RuntimeError("Could not parse s_BattleEncounters")
    encounters = [
        tuple(int(x, 0) for x in row)
        for row in re.findall(
            r"\{(0x[0-9A-Fa-f]+|\d+),\s*(0x[0-9A-Fa-f]+|\d+),\s*(0x[0-9A-Fa-f]+|\d+),\s*(0x[0-9A-Fa-f]+|\d+)\}",
            m_be.group(1),
        )
    ]

    m_bs = re.search(
        r"u16 g_BossArchiveSlots\[BOSS_ARCHIVE_SLOT_COUNT\]\s*=\s*\{(.*?)\};",
        data_c,
        re.S,
    )
    if not m_bs:
        raise RuntimeError("Could not parse g_BossArchiveSlots")
    boss_slots = [int(x, 0) for x in re.findall(r"0x[0-9A-Fa-f]+|\d+", m_bs.group(1))]

    m_sc = re.search(
        r"Step2 s_BattleScrollCellSteps\[CAMERA_DIR_COUNT\]\s*=\s*\{(.*?)\};",
        data_c,
        re.S,
    )
    if not m_sc:
        raise RuntimeError("Could not parse s_BattleScrollCellSteps")
    scroll_steps = [
        (int(x, 0), int(y, 0))
        for x, y in re.findall(r"\{\s*(-?\d+)\s*,\s*(-?\d+)\s*\}", m_sc.group(1))
    ]
    return encounters, boss_slots, scroll_steps


def _parse_party_archives_and_zones(root: Path) -> tuple[list[list[int]], set[int]]:
    src = (root / "src/engine/actor/task/actor_owner_run.c").read_text(encoding="utf-8")

    m_pa = re.search(
        r"const u8 g_PartyArchiveMembers\[PARTY_ARCHIVE_COUNT\]\[PARTY_SLOT_COUNT\]\s*=\s*\{(.*?)\};",
        src,
        re.S,
    )
    if not m_pa:
        raise RuntimeError("Could not parse g_PartyArchiveMembers")
    rows = [
        [int(a, 0), int(b, 0), int(c, 0)]
        for a, b, c in re.findall(r"\{(\d+),\s*(\d+),\s*(\d+)\s*\}", m_pa.group(1))
    ]
    # First 19 rows are the valid retail party archives (row 19 is the {0,0,0} sentinel).
    archives = rows[:19]

    m_ez = re.search(
        r"StoredEncounterZone\*\s+const\s+g_EncounterZones\[MAP_ZONE_LIST_COUNT\]\s*=\s*\{(.*?)\};",
        src,
        re.S,
    )
    if not m_ez:
        raise RuntimeError("Could not parse g_EncounterZones")
    offsets = [
        int(x) for x in re.findall(r"&g_AreaEncounterZones\[(\d+)\]", m_ez.group(1))
    ]
    has_random: set[int] = set()
    for area_id in range(len(offsets)):
        nxt = (
            offsets[area_id + 1] if area_id + 1 < len(offsets) else offsets[area_id] + 1
        )
        if nxt > offsets[area_id]:
            has_random.add(area_id)
    return archives, has_random


def _parse_setup_handlers(root: Path) -> list[str]:
    src = (root / "src/overlays/battle/battle/15/battle_enemy_setup.c").read_text(
        encoding="utf-8"
    )
    m = re.search(
        r"Callback g_BattleLoadScriptedEncounterHandlers\[BATTLE_ENC_COUNT\]\s*=\s*\{(.*?)\};",
        src,
        re.S,
    )
    if not m:
        raise RuntimeError("Could not parse g_BattleLoadScriptedEncounterHandlers")
    return [
        tok.strip() for tok in _strip_comments(m.group(1)).split(",") if tok.strip()
    ]


def _parse_trigger_sources(root: Path, enc_enum: dict[str, int]) -> dict[int, str]:
    triggers: dict[int, str] = {}
    scen_dir = root / "src/overlays/scenario"
    for path in sorted(scen_dir.rglob("*.c")):
        rel = path.relative_to(root).as_posix()
        txt = path.read_text(encoding="utf-8", errors="ignore")
        for m in re.finditer(
            r"Game_BattleStartScripted\s*\(\s*(BATTLE_ENC_[A-Z0-9_]+)\s*\)", txt
        ):
            eid = enc_enum.get(m.group(1))
            if eid is not None and eid not in triggers:
                triggers[eid] = rel
    # Sample 1..10 are dispatched from g_SampleEncounters in scena15/00/scene_frame.c.
    for eid in range(39, 49):
        triggers.setdefault(eid, "src/overlays/scenario/scena15/00/scene_frame.c")
    # Shroom (54) and Huge Slug (53) are triggered via area script in Hidden Factory (area 119).
    triggers.setdefault(53, "src/overlays/area/area119")
    triggers.setdefault(54, "src/overlays/area/area119")
    return triggers


def _parse_abilities(root: Path, iso_paths: list[str]) -> list[dict[str, object]]:
    ability_h = (root / "include/game/ability.h").read_text(encoding="utf-8")
    ab_enum = _parse_enum(ability_h, "AbilityId")
    ab_name_by_id = {v: k for k, v in ab_enum.items()}

    data_c = (root / "src/engine/game/00/data.c").read_text(encoding="utf-8")

    # Natural character learnsets from LEVEL(...) rows grouped by /* CHAR_INDEX_* */.
    char_index_names = {
        "CHAR_INDEX_RYU": "Ryu (Adult)",
        "CHAR_INDEX_NINA": "Nina (Adult)",
        "CHAR_INDEX_GARR": "Garr",
        "CHAR_INDEX_TEEPO": "Teepo",
        "CHAR_INDEX_REI": "Rei",
        "CHAR_INDEX_MOMO": "Momo",
        "CHAR_INDEX_PECO": "Peco",
    }
    natural_casters: dict[int, list[str]] = {}
    m_lt = re.search(r"g_CharacterLevelTables|/\*\s*CHAR_INDEX_RYU\s*\*/", data_c)
    if m_lt:
        # Walk lines from first CHAR_INDEX_RYU until end of the array.
        start = data_c.find("/* CHAR_INDEX_RYU */")
        end = data_c.find("};", start)
        block = data_c[start:end]
        cur_char: str | None = None
        for line in block.splitlines():
            cm = re.search(r"/\*\s*(CHAR_INDEX_[A-Z]+)\s*\*/", line)
            if cm:
                cur_char = char_index_names.get(cm.group(1))
            if cur_char:
                for ab_sym in re.findall(r"\b(ABILITY_[A-Z0-9_]+)\b", line):
                    aid = ab_enum.get(ab_sym, 0)
                    if aid != 0:
                        natural_casters.setdefault(aid, [])
                        if cur_char not in natural_casters[aid]:
                            natural_casters[aid].append(cur_char)

    # Dragon abilities from battle_gene_menu.c (hex/numeric IDs across base, combo, and fixed forms).
    dragon_ids: set[int] = set()
    gene_c = (root / "src/overlays/battle/battle/15/battle_gene_menu.c").read_text(
        encoding="utf-8"
    )
    for sym in (
        "g_DragonBaseAbilities",
        "g_DragonComboAbilities",
        "g_BattleFormAbilityIds",
    ):
        m_dr = re.search(
            rf"{sym}\[[^\]]+\]\[[^\]]+\][^=]*=\s*\{{(.*?)\n\}};", gene_c, re.S
        )
        if m_dr:
            for tok in re.findall(
                r"0x[0-9A-Fa-f]+|\d+", _strip_comments(m_dr.group(1))
            ):
                aid = int(tok, 0)
                if aid != 0:
                    dragon_ids.add(aid)

    # Ability -> bmagic archive ID from battle_action_effect.c.
    bae = (root / "src/overlays/battle/battle/15/battle_action_effect.c").read_text(
        encoding="utf-8"
    )
    m_as = re.search(
        r"u8 g_BattleActionSelection\[BATTLE_ACTION_SELECTION_COUNT\]\s*=\s*\{(.*?)\};",
        bae,
        re.S,
    )
    action_sel = (
        [int(x, 0) for x in re.findall(r"0x[0-9A-Fa-f]+|\d+", m_as.group(1))]
        if m_as
        else []
    )
    m_bs = re.search(
        r"BattleSelection g_BattleSelections\[BATTLE_SELECTION_COUNT\]\s*=\s*\{(.*?)\};",
        bae,
        re.S,
    )
    sel_ids = (
        [int(x, 0) for x in re.findall(r"\{(0x[0-9A-Fa-f]+|\d+),", m_bs.group(1))]
        if m_bs
        else []
    )

    # Map magic### -> overlay source path under src/overlays/bmagic/.
    bmagic_overlay_by_stem: dict[str, str] = {}
    bmagic_dir = root / "src/overlays/bmagic"
    if bmagic_dir.is_dir():
        for magic_dir in sorted(bmagic_dir.iterdir()):
            if not magic_dir.is_dir() or magic_dir.name == "shared":
                continue
            c_files = sorted(
                p for p in magic_dir.rglob("*.c") if not p.name.startswith("overlay_")
            )
            if c_files:
                bmagic_overlay_by_stem[magic_dir.name.upper()] = (
                    c_files[0].relative_to(root).as_posix()
                )

    # Parse g_Abilities[228] rows from data.c with balanced parenthesis scanning.
    m_ab = re.search(r"g_Abilities\[ABILITY_COUNT\]\s*=\s*\{(.*?)\n\};", data_c, re.S)
    if not m_ab:
        raise RuntimeError("Could not parse g_Abilities")
    ab_body = m_ab.group(1)
    raw_rows: list[str] = []
    pos = 0
    while True:
        hit = re.search(r"\bABILITY\s*\(", ab_body[pos:])
        if not hit:
            break
        start = pos + hit.end()
        depth = 1
        i = start
        while i < len(ab_body) and depth > 0:
            if ab_body[i] == "(":
                depth += 1
            elif ab_body[i] == ")":
                depth -= 1
            i += 1
        raw_rows.append(ab_body[start : i - 1])
        pos = i

    abilities: list[dict[str, object]] = []
    for aid, raw in enumerate(raw_rows):
        # Split top-level commas (respecting ABILITY_SKILL(learn_level, type)).
        parts: list[str] = []
        depth = 0
        cur: list[str] = []
        for ch in raw:
            if ch == "(":
                depth += 1
            elif ch == ")":
                depth -= 1
            if ch == "," and depth == 0:
                parts.append("".join(cur).strip())
                cur = []
            else:
                cur.append(ch)
        if cur:
            parts.append("".join(cur).strip())

        name = _decode_c_string(parts[0]) if len(parts) > 0 else ""
        target_flags = " ".join(parts[1].split()) if len(parts) > 1 else ""
        skill_expr = " ".join(parts[2].split()) if len(parts) > 2 else ""
        m_sk = re.search(r"ABILITY_SKILL\s*\(\s*([^,]+),\s*([^)]+)\)", skill_expr)
        ability_type = m_sk.group(2).strip() if m_sk else skill_expr
        ap_cost = int(parts[3], 0) if len(parts) > 3 else 0

        # Target scope & default target side (matching include/game/ability.h AbilityAim bits).
        if target_flags == "ABILITY_TARGET_NONE" or not target_flags:
            target_scope = "none"
            target_side = "none"
        elif "USER" in target_flags:
            target_scope = "self"
            target_side = "self"
        elif "ALL_ALLIES" in target_flags or "ALL_PARTY" in target_flags:
            target_scope = "all_allies"
            target_side = "party"
        elif "ONE_ALLY" in target_flags:
            target_scope = "single_ally"
            target_side = "party"
        elif "EVERYONE" in target_flags:
            target_scope = "everyone"
            target_side = "both"
        elif "ALL_EITHER_ENEMY" in target_flags:
            target_scope = "all_either"
            target_side = "enemy"
        elif "ONE_EITHER_ENEMY" in target_flags:
            target_scope = "single_either"
            target_side = "enemy"
        elif "ALL_EITHER" in target_flags:
            target_scope = "all_either"
            target_side = "party"
        elif "ONE_EITHER" in target_flags:
            target_scope = "single_either"
            target_side = "party"
        elif "ALL_ENEMIES" in target_flags or "ENEMIES_SELECT" in target_flags:
            target_scope = "all_enemies"
            target_side = "enemy"
        else:
            target_scope = "single_enemy"
            target_side = "enemy"

        # Resolve BMAGIC archive ID and path.
        bmagic_archive_id: int | None = None
        bmagic_emi_path: str | None = None
        bmagic_overlay: str | None = None
        if aid < len(action_sel):
            sel_idx = action_sel[aid]
            if sel_idx < len(sel_ids):
                arc_id = sel_ids[sel_idx]
                if arc_id != 0xFFFF and arc_id < len(iso_paths):
                    bmagic_archive_id = arc_id
                    bmagic_emi_path = iso_paths[arc_id]
                    stem = Path(bmagic_emi_path).stem.upper()
                    bmagic_overlay = bmagic_overlay_by_stem.get(stem)

        # Determine source and authentic casters.
        enum_name = ab_name_by_id.get(aid, f"ABILITY_{aid}")
        if aid == 0 or "NOTING" in enum_name:
            source = "placeholder"
            casters: list[str] = []
        elif aid in natural_casters:
            source = "natural"
            casters = list(natural_casters[aid])
            if aid in dragon_ids:
                casters.append("Ryu (Dragon)")
        elif aid in MASTER_ABILITIES:
            source = "master"
            casters = [f"Master:{m}" for m in MASTER_ABILITIES[aid]]
            if aid in dragon_ids:
                casters.append("Ryu (Dragon)")
        elif aid in dragon_ids:
            source = "dragon"
            casters = ["Ryu (Dragon)"]
        else:
            source = "enemy_only"
            casters = ["Enemy"]

        canonical_enc = 47  # Sample 9: clean open arena for general spell previews.
        fallback_enc = 36  # Angler (Steel Beach open pier).
        notes = ""

        override = ABILITY_SHOWCASE_OVERRIDES.get(aid)
        if override:
            if "source" in override:
                source = str(override["source"])
            if "authentic_casters" in override:
                casters = list(override["authentic_casters"])  # type: ignore[arg-type]
            if "canonical_encounter_id" in override:
                canonical_enc = int(override["canonical_encounter_id"])  # type: ignore[arg-type]
            if "fallback_open_encounter_id" in override:
                fallback_enc = int(override["fallback_open_encounter_id"])  # type: ignore[arg-type]
            if "target_side" in override:
                target_side = str(override["target_side"])
            if "notes" in override:
                notes = str(override["notes"])

        canonical_area = SCRIPTED_ENCOUNTER_SPECS[canonical_enc][0]
        abilities.append(
            {
                "ability_type": ability_type,
                "ap_cost": ap_cost,
                "authentic_casters": casters,
                "bmagic_archive_id": bmagic_archive_id,
                "bmagic_emi_path": bmagic_emi_path,
                "bmagic_overlay": bmagic_overlay,
                "canonical_area_id": canonical_area,
                "canonical_encounter_id": canonical_enc,
                "enum_name": enum_name,
                "fallback_open_encounter_id": fallback_enc,
                "id": aid,
                "name": name,
                "notes": notes,
                "source": source,
                "target_flags": target_flags,
                "target_scope": target_scope,
                "target_side": target_side,
            }
        )
    return abilities


def _find_party_archive_slot(
    members: tuple[int, ...], archives: list[list[int]]
) -> int:
    for slot, triple in enumerate(archives):
        if all(m in triple for m in members):
            return slot
    raise RuntimeError(f"No g_PartyArchiveMembers slot contains party {members}")


def _parse_camera_defaults(root: Path) -> dict[str, object]:
    """Parse retail default g_AreaCameraAngle and verify g_AreaCameraOffsetY formula."""
    math_h = _strip_comments((root / "include/sys/math.h").read_text(encoding="utf-8"))
    one_m = re.search(r"#\s*define\s+ONE\s+(\d+)\b", math_h)
    one = int(one_m.group(1), 0) if one_m else 4096
    angle_consts: dict[str, int] = {
        "ONE": one,
        "ANGLE_45": one // 8,
        "ANGLE_90": one // 4,
        "ANGLE_180": one // 2,
        "ANGLE_270": (one * 3) // 4,
    }

    def eval_angle(tok: str) -> int:
        token = tok.strip()
        if token in angle_consts:
            return angle_consts[token]
        return int(token, 0)

    cell_c = _strip_comments(
        (root / "src/engine/area/map/area_cell.c").read_text(encoding="utf-8")
    )
    m_vec = re.search(
        r"setVector\s*\(\s*&g_AreaCameraAngle\s*,\s*([^,]+),\s*([^,]+),\s*([^)]+)\)",
        cell_c,
    )
    if not m_vec:
        raise RuntimeError(
            "Could not parse setVector(&g_AreaCameraAngle, ...) in area_cell.c"
        )
    vx, vy, vz = (eval_angle(m_vec.group(i)) for i in (1, 2, 3))

    cam_c = _strip_comments(
        (root / "src/engine/camera/camera_update.c").read_text(encoding="utf-8")
    )
    formula = "g_CameraMatrix.t[1] = trans.vy + g_AreaCameraOffsetY"
    if not re.search(
        r"g_CameraMatrix\.t\[1\]\s*=\s*trans\.vy\s*\+\s*g_AreaCameraOffsetY\s*;",
        cam_c,
    ):
        raise RuntimeError(
            "Could not verify g_AreaCameraOffsetY translation formula in camera_update.c"
        )

    return {
        "angle": {
            "source": "src/engine/area/map/area_cell.c:Area_InitMapRenderer",
            "units": "psx_4096_per_turn",
            "vx": vx,
            "vy": vy,
            "vz": vz,
        },
        "camera_offset_y": {
            "c_symbol": "g_AreaCameraOffsetY",
            "field": "g_AreaCameraMotion.offset_y",
            "formula": formula,
            "retail_default": 0,
            "source": "src/engine/camera/camera_update.c:Camera_Update",
            "type": "s16",
            "units": "psx_view_matrix_y",
        },
    }


def build_encounter_table(root: Path | None = None) -> dict[str, object]:
    root = Path(root) if root is not None else Path(repo_layout().root)
    iso_paths = _parse_disc_iso_paths(root)
    records_h = (root / "include/battle/records.h").read_text(encoding="utf-8")
    enc_enum = _parse_enum(records_h, "BattleEncounterId")
    opt_enum = _parse_enum(records_h, "BattleOptionFlags")
    enc_name_by_id = {v: k for k, v in enc_enum.items() if k != "BATTLE_ENC_COUNT"}

    enc_rows, boss_slots, scroll_steps = _parse_battle_encounters(root)
    party_archives_raw, random_areas = _parse_party_archives_and_zones(root)
    setup_handlers = _parse_setup_handlers(root)
    trigger_sources = _parse_trigger_sources(root, enc_enum)

    # Map area_id (0..199) -> BIN/WORLD##/AREA###.EMI from config/disc.toml.
    area_emi_by_id: dict[int, str] = {}
    for path in iso_paths:
        m = re.match(r"BIN/WORLD\d+/AREA(\d+)\.EMI$", path)
        if m:
            area_emi_by_id[int(m.group(1))] = path

    boss_index_by_enc = {eid: idx for idx, eid in enumerate(BOSS_ROSTER)}

    encounters: list[dict[str, object]] = []
    encounters_by_area: dict[int, list[int]] = {}
    for eid in range(1, 56):
        (
            area_id,
            label,
            tier,
            origin_x,
            origin_y,
            camera_offset_y,
            scroll_mode_override,
            era,
            members,
            rec_level,
            enemies,
            notes,
        ) = SCRIPTED_ENCOUNTER_SPECS[eid]
        options, scroll_dir_self, enemy_group, boss_slot = enc_rows[eid]
        scroll_mode = scroll_mode_override if scroll_mode_override is not None else eid
        scroll_dir = enc_rows[scroll_mode][1]
        dx, dy = scroll_steps[scroll_dir]
        boss_archive_id = boss_slots[boss_slot] if boss_slot < len(boss_slots) else None
        boss_emi_path = (
            iso_paths[boss_archive_id]
            if boss_archive_id is not None and boss_archive_id < len(iso_paths)
            else None
        )
        option_flags = [
            name
            for name, bit in sorted(opt_enum.items(), key=lambda kv: kv[1])
            if options & bit
        ]
        archive_slot = _find_party_archive_slot(members, party_archives_raw)
        encounters_by_area.setdefault(area_id, []).append(eid)
        default_slot = {27: 1, 30: 2}.get(eid, 0)

        encounters.append(
            {
                "battle_arena": {
                    "boss_archive_id": boss_archive_id,
                    "boss_emi_path": boss_emi_path,
                    "boss_slot": boss_slot,
                    "camera_offset_y": camera_offset_y,
                    "enemy_group": enemy_group,
                    "option_flags": option_flags,
                    "options": options,
                    "origin_x": origin_x,
                    "origin_x_q16": int(round(origin_x * 65536)),
                    "origin_y": origin_y,
                    "origin_y_q16": int(round(origin_y * 65536)),
                    "party_warp_x": int(origin_x),
                    "party_warp_y": int(origin_y),
                    "scroll_dir": scroll_dir,
                    "scroll_mode": scroll_mode,
                    "scroll_step": {"dx": dx, "dy": dy},
                    "setup_handler": setup_handlers[eid],
                    "trigger_source": trigger_sources.get(eid, ""),
                },
                "boss_index": boss_index_by_enc.get(eid),
                "enum_name": enc_name_by_id[eid],
                "field_area": {
                    "area_id": area_id,
                    "area_name": AREA_NAMES[area_id],
                    "emi_path": area_emi_by_id[area_id],
                },
                "id": eid,
                "label": label,
                "party": {
                    "era": era,
                    "member_names": [CHAR_NAMES[m] for m in members],
                    "members": list(members),
                    "party_archive_slot": archive_slot,
                    "recommended_level": rec_level,
                    "solo": len(members) == 1,
                },
                "target": {
                    "default_enemy_slot": default_slot,
                    "enemies": list(enemies),
                    "enemy_count": len(enemies),
                    "notes": notes,
                    "primary_target": enemies[default_slot],
                },
                "tier": tier,
            }
        )

    party_archives = [
        {
            "member_names": [CHAR_NAMES[m] for m in triple],
            "members": triple,
            "slot": slot,
        }
        for slot, triple in enumerate(party_archives_raw)
    ]

    areas = [
        {
            "area_id": area_id,
            "emi_path": area_emi_by_id[area_id],
            "has_random_encounters": area_id in random_areas,
            "name": AREA_NAMES[area_id],
            "scripted_encounter_ids": encounters_by_area.get(area_id, []),
        }
        for area_id in range(len(AREA_NAMES))
    ]

    abilities = _parse_abilities(root, iso_paths)
    camera_defaults = _parse_camera_defaults(root)

    return {
        "abilities": abilities,
        "areas": areas,
        "boss_roster": list(BOSS_ROSTER),
        "camera_defaults": camera_defaults,
        "encounters": encounters,
        "party_archives": party_archives,
        "provenance": {
            "preview_staging_defaults": [
                "encounters[*].battle_arena.camera_offset_y",
                "encounters[*].party",
                "encounters[*].target.default_enemy_slot",
                "abilities[*].canonical_encounter_id",
                "abilities[*].canonical_area_id",
                "abilities[*].fallback_open_encounter_id",
            ],
            "retail_decomp_tables": [
                "camera_defaults",
                "encounters[*].field_area",
                "encounters[*].battle_arena (except camera_offset_y)",
                "boss_roster",
                "party_archives",
                "areas",
                "abilities[*].ability_type",
                "abilities[*].ap_cost",
                "abilities[*].target_flags",
                "abilities[*].target_scope",
                "abilities[*].target_side",
                "abilities[*].bmagic_archive_id",
                "abilities[*].bmagic_emi_path",
                "abilities[*].bmagic_overlay",
                "abilities[*].source",
                "abilities[*].authentic_casters",
            ],
        },
        "schema": SCHEMA_VERSION,
    }


def format_encounter_table(table: dict[str, object]) -> str:
    return json.dumps(table, indent=2, sort_keys=True) + "\n"


def check_encounter_table(
    root: Path | None = None, output: Path | None = None
) -> list[str]:
    root = Path(root) if root is not None else Path(repo_layout().root)
    target = output if output is not None else root / DEFAULT_OUTPUT
    expected = format_encounter_table(build_encounter_table(root))
    if not target.is_file():
        return [f"missing {target.relative_to(root).as_posix()}"]
    actual = target.read_text(encoding="utf-8")
    if actual != expected:
        return [
            f"{target.relative_to(root).as_posix()} is out of date; run tools/build/encounter_table.py"
        ]
    return []


def verify_against_disc(table: dict[str, object], disc_bin_dir: Path) -> list[str]:
    """Cross-verify all 55 scripted encounters and Eye Beam against extracted AREA*.EMI files."""
    errors: list[str] = []

    def read_enc_block(emi_rel: str) -> bytes | None:
        # emi_rel is "BIN/WORLD##/AREA###.EMI"; disc_bin_dir points at ".../BIN".
        rel_under_bin = emi_rel.removeprefix("BIN/")
        emi_path = disc_bin_dir / rel_under_bin
        if not emi_path.is_file():
            return None
        data = emi_path.read_bytes()
        cnt = struct.unpack_from("<I", data, 0)[0]
        off = 0x800
        for i in range(cnt):
            sz, addr, _f2, _f3 = struct.unpack_from("<4I", data, 16 + i * 16)
            if addr == 0x800E4000:
                return data[off : off + sz]
            off += (sz + 0x7FF) & ~0x7FF
        return None

    for enc in table["encounters"]:  # type: ignore[index]
        eid = enc["id"]
        area = enc["field_area"]
        arena = enc["battle_arena"]
        target = enc["target"]
        blk = read_enc_block(area["emi_path"])
        if blk is None or len(blk) < 0x48:
            errors.append(
                f"encounter {eid}: missing PSX_ARENA_ENCOUNTER in {area['emi_path']}"
            )
            continue
        grp = arena["enemy_group"]
        slots = [s for s in blk[grp * 9 : grp * 9 + 8] if s != 0xFF]
        if len(slots) != target["enemy_count"]:
            errors.append(
                f"encounter {eid} ({enc['label']}): enemy_count={target['enemy_count']} != disc {len(slots)}"
            )

    # Verify Gazer in AREA077.EMI actually carries ABILITY_EYE_BEAM (150) in its AI rules.
    blk77 = read_enc_block("BIN/WORLD02/AREA077.EMI")
    if blk77 is None:
        errors.append("missing BIN/WORLD02/AREA077.EMI for Eye Beam verification")
    else:
        gazer_rec = blk77[0x48 + 2 * 0x88 : 0x48 + 3 * 0x88]
        ai_bytes = gazer_rec[0x34:0x74]
        if 150 not in ai_bytes:
            errors.append(
                "Gazer (AREA077.EMI enemy[2]) missing ABILITY_EYE_BEAM (150) in AI rules"
            )

    return errors


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--output",
        type=Path,
        default=None,
        help=f"Output JSON path (default: {DEFAULT_OUTPUT}).",
    )
    parser.add_argument(
        "--check",
        action="store_true",
        help="Verify the checked-in table matches freshly generated output.",
    )
    parser.add_argument(
        "--verify-disc",
        type=Path,
        default=None,
        help="Optional path to extracted disc BIN/ directory for local formation verification.",
    )
    args = parser.parse_args(argv)

    root = Path(repo_layout().root)
    output = args.output if args.output is not None else root / DEFAULT_OUTPUT
    table = build_encounter_table(root)

    if args.verify_disc is not None:
        disc_errors = verify_against_disc(table, args.verify_disc)
        if disc_errors:
            for err in disc_errors:
                print(f"encounter_table: {err}", file=sys.stderr)
            return 1
        print(
            f"encounter_table: verified 55/55 encounters + Eye Beam against {args.verify_disc}"
        )

    if args.check:
        errors = check_encounter_table(root, output)
        if errors:
            for err in errors:
                print(f"encounter_table: {err}", file=sys.stderr)
            return 1
        return 0

    write_atomic(output, format_encounter_table(table))
    print(f"wrote {output}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
