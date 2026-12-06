#ifndef SLUS_DATA_H
#define SLUS_DATA_H

#include "psx/psyq.h"
#include "types.h"
#include "common/util.h"
#include "common/geometry.h"
#include "area/area.h"
#include "scenario/flags.h"
#include "scenario/party.h"

/* Set: the battle end does not stop the BGM or the sound sequences. */
#define BATTLE_OPT_KEEP_BGM 0x40

/* SLUS_004.22 data the overlays share, in address order. */
extern u16         D_80033A08[];
/* Main-executable RAM state shared with overlays. */
/* retail addresses */
extern u16         D_800C1A70;
extern volatile u8 D_80140000[];
extern u32         g_UIPopupRequest;
extern u16         g_GameAreaId;
/* The party's field position, 16.16; g_ScrollHeight is the integer half of z. */
/* D_80143F7C */
extern Coord3      g_PartyPos;
extern s32         g_PartyX; /* 0x80143F7C */
/* D_80143F80 */
extern s32         g_PartyY; /* 0x80143F80 */
/* D_80144E88 */
extern u16         g_SaveAreaId;
extern u8          g_SaveEntryFacing;
extern u32         g_SaveEntryX;
extern u32         g_SaveEntryY;
extern u8          g_SceneFlagRows[SCENARIO_COUNT][SCENE_FLAG_ROW_BYTES]; /* 0x80144E88 */
/* D_80144950 */
extern s8          g_MessageSpeed;
/* D_80144953 */
extern u8          g_WindowClut;
extern u8          D_80144954;
/* D_80144956 */
extern u8          g_AutoRun;
/* D_80144F28 */
extern u8          g_SceneEventFlags[];
/* D_80144F58 */
extern u8          g_PartyFormation;
/* D_80144F59. Bits 3, 4 and 5 (1 << CharacterIndex of Teepo, Rei, Momo): the first reward of that
 * character's special master was given. The master menu sets them, the start menu arms a choice
 * panel for each and the shop enables item classes 11, 13 and 14 from them. */
extern u8          g_PartyMenuFlags;
/* The battle order: one character id per party slot, FORMATION_SLOT_EMPTY for an empty one. */
extern u8          g_PartyBattleOrder[PARTY_SLOT_COUNT];
/* One bit per ability id: set once a party member has learned the ability, from a master or by watching an enemy. */
extern u32         g_LearnedAbilities[BIT_ARRAY_WORDS(BYTE_VALUE_COUNT)];
/* One bit per enemy type byte: set once Identify has examined that type. */
extern u32         g_IdentifiedEnemies[BIT_ARRAY_WORDS(BYTE_VALUE_COUNT)];
/* g_SaveData.return_point.x and .y as scalars. */
/* The abilities the shop offers, packed to the front. */
#define ABILITY_STOCK_SLOT_COUNT 128

extern u8 D_8014546C[ABILITY_STOCK_SLOT_COUNT];
extern u8 D_801454F4[][3];
/* A unit that must re-read the cell after every store (etc/game/00) defines FAKE_DECL_GRAPHICS_PALETTE_PENDING_VOLATILE before its first include. */
#ifdef FAKE_DECL_GRAPHICS_PALETTE_PENDING_VOLATILE
/* D_80145988 */
extern volatile u8 g_GfxPalettePending; /* 0x80145988 */
#else
/* D_80145988 */
extern u8 g_GfxPalettePending; /* 0x80145988 */
#endif
extern u8                  D_80145E91[];
extern u8                  D_80145E92[];
extern u8                  D_80145E93[];
extern s32                 D_80145EC8;
/* Player battle-record copies (stride 0x140), selected by g_Battle.active_battler. */
extern u8                  D_80145F04[];
extern u8                  D_80145F10[];
extern u16                 D_80145F1A[];
extern s8                  D_80145FBC;
/* FAKE: g_Battle.phase.mode as a global of its own; the sites that use it match only with a separate symbol. */
extern u8                  g_BattleMode;
/* FAKE: g_Battle.phase.step as a global of its own; the sites that use it match only with a separate symbol. */
extern u8                  g_BattleStep;
/* FAKE: g_Battle.phase.sub_step as a global of its own; the sites that use it match only with a separate symbol. */
extern u8                  g_BattleSubStep;
/* FAKE: g_Battle.flags as a global of its own; the sites that use it match only with a separate symbol. */
extern u16                 g_BattleState;
/* FAKE: g_Battle.active_actor as a global of its own; the sites that use it match only with a separate symbol. */
extern struct PartyMember* g_BattleActiveActor;
/* FAKE: g_Battle.target_selector as a global of its own; the sites that use it match only with a separate symbol. */
extern volatile u8         g_BattleTargetSelector;
/* D_80146854 */
extern u8                  g_EmiStreamFlags;
/* D_8014686C */
extern u32*                g_SceneFlags; /* 0x8014686C */
extern u8                  D_8014688E[];
extern u8                  D_801468BC[];
extern u8                  D_801468C0[];
extern s16                 D_80146916;
/* The area's focus point, 16.16. */
/* D_80147A8C */
extern Coord3              g_AreaFocus;
extern s32                 D_80147A8C;
/* Per-slot effect work arrays at a 0x30-byte stride. */
/* D_80148208 */
extern struct Actor*       g_ScriptWorkRecord;
extern s16                 D_80148334;
extern u16                 D_80148336;
extern u8                  D_8014837B;
extern u8                  D_8014839F;
extern s8                  D_801484EA;
/* D_80148573 */
extern u8                  g_BattleChoicePhase;
extern volatile u8         D_80148597;
extern u8                  D_80148624;
extern u8                  D_80148625;
extern u8                  D_80148626;
extern volatile u8         D_80148627;
/* D_801492D8 */
extern AreaCamera          g_AreaCamera;
/* D_801492E8 */
extern MATRIX              g_CameraMatrix;

/* Load the GTE with `matrix`, rotated by `rot` and viewed through the camera: the model matrix a 3D effect or scene part draws with. */
static inline void Camera_SetModelMatrix(SVECTOR* rot, MATRIX* matrix) {
    RotMatrix(rot, matrix);
    MulMatrix2(&g_CameraMatrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
}

/* The X and Y scroll targets as the one record retail reads them as: the second read stays behind the first store. */
typedef Vec2S32 AreaScrollTarget;

/* D_80149308 */
/* A unit that must re-read the target after storing it defines FAKE_DECL_AREA_SCROLL_TARGET_VOLATILE before its first include. */
#ifdef FAKE_DECL_AREA_SCROLL_TARGET_VOLATILE
extern volatile s32 g_AreaScrollTargetX;
#else
extern s32 g_AreaScrollTargetX;
#endif
/* The targets as Coord members: a member read stays behind a pointer store, a plain s32 read moves ahead of it. */
extern Coord g_AreaScrollTargetCoordX;
/* D_8014930C */
#ifdef FAKE_DECL_AREA_SCROLL_TARGET_Y_VOLATILE
extern volatile s32 g_AreaScrollTargetY;
#else
extern s32 g_AreaScrollTargetY; /* 0x8014930C */
#endif
extern Coord       g_AreaScrollTargetCoordY;
/* D_80149310 */
extern s32         g_AreaCameraX;
/* D_80149318 */
extern s32         g_AreaCameraHeight;
/* D_8014931C */
extern AreaMap     g_AreaMap;
/* D_80149320 */
extern s16         g_AreaTileOriginX;
extern s16         g_AreaTileOriginY;
/* D_80149328 */
extern s16         g_AreaCameraOffsetX;
/* D_8014932A */
extern s16         g_AreaCameraOffsetY;
/* D_8014932C */
extern s16         g_AreaCameraOffsetZ;
/* D_8014932E */
extern s16         g_AreaCameraSpeed;
/* D_80149330 */
extern s16         g_AreaCameraHeightDelta;
/* D_80149332 */
extern u8          g_AreaCameraMoving;
/* D_80149333 */
extern u8          g_AreaCameraRefreshCount;
extern u8          D_8014933A;
/* D_8014933B */
extern u8          g_AreaSceneMode;
/* D_8017F974 */
extern u8          g_AreaHeightOffsetEnabled;
extern void* const g_AreaLoads[200]; /* 0x8017F974 */
extern u8          D_8014933C;
/* D_80181B10 */
extern const u8    D_80149C78[0x18]; /* clut row per icon cell */
/* In .rodata; the matching build declares it writable, since a const declaration changes the bytes of its readers. */
#ifdef MATCHING
extern u8 g_CharSlot[12];
#else
extern const u8 g_CharSlot[12];
#endif
/* D_80181B88 */
extern const u8 g_AreaClimbRiseSteps[12];
/* D_80181BD4 */
extern const u8 g_RouteSpeedScale[]; /* 0x80181BD4 */

/* D_80143F22 */
extern s16      g_EncounterSteps;
extern u8       D_80145E44;
extern const u8 D_80181B34[20][3];
/* The main executable keeps the interrupt dispatcher table and SPU handles.
 * D_80185690 stores the table address 0x80185670; libetc wrappers load it and
 * fetch one slot: DMACallback 0x04, InterruptCallback 0x08, ResetCallback
 * 0x0C, StopCallback 0x10 (`lw v0, 0x10(v0); jalr v0`,
 * exe/slus_004_22@0x801749E8) and VSyncCallback 0x14, called with (4,
 * callback). Slots stay offset-named.
 *
 * _spu_RXX and D_80183AC4 point at SPU registers 0x1F801C00 and
 * 0x1F801014 (u16 array read at exe/slus_004_22@0x801690F8, u32
 * read-modify-write at @0x80168E68). D_80184448 and D_8018444C are the sound
 * callbacks the engine installs (0x8016C548 sits in the image, the second is
 * null-checked before the call). D_801856A4 is an s32 slot array whose address
 * is taken (`addiu v0, v0, %lo(D_801856A4)`, exe/slus_004_22@0x801750C4). */
#endif
