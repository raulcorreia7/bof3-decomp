#ifndef OVERLAY_BMAGIC_MAGIC151_03_H
#define OVERLAY_BMAGIC_MAGIC151_03_H

/* The bmagic/magic151/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern u8          D_800B4C90[];
extern u8          D_80149298[];
extern PartyMember s_BattleBattlerTemplates[BATTLE_PARTY_CHARACTERS_COUNT];

/* The effects the sequence spawns: header.mode picks the routine g_BMagicEffectModeRoutines runs. */
typedef enum BMagicAccessionEffectMode {
    BMAGIC_ACCESSION_EFFECT_DOME,
    BMAGIC_ACCESSION_EFFECT_RAY,
    BMAGIC_ACCESSION_EFFECT_BAND,
    BMAGIC_ACCESSION_EFFECT_GLOW,
    BMAGIC_ACCESSION_EFFECT_SEQUENCE
} BMagicAccessionEffectMode;

/* The steps of a stage of the transformation. */
#define BMAGIC_ACCESSION_STAGE_STEP_COUNT 5

typedef struct BMagicAccessionStageStepRoutines {
    Callback steps[BMAGIC_ACCESSION_STAGE_STEP_COUNT];
} BMagicAccessionStageStepRoutines;

/* The palette row the battle load copies. */
extern BattlePanel D_80148332[];
/* The panel x offsets by scroll direction. */
extern s8          D_801EAEA4[];
/* The panel x and y offsets of each battler facing, two bytes a facing. */
extern s8          D_801EB0B0[];
extern s8          D_801EB0B1[];
/* The staged encounter origin and ground height. */
extern s32         D_801EC364;
extern s32         D_801EC368;
extern s32         D_801EC36C;
/* func_801EEE38 */
void               BMagic_AccessionSoloUpdate(void);
/* func_801EF318 */
void               BMagic_AccessionMergeUpdate(void);

/* D_801EEC10 */
extern BMagicAccessionStageStepRoutines g_BMagicAccessionSoloStepRoutines;
/* D_801EEC24 */
extern BMagicAccessionStageStepRoutines g_BMagicAccessionMergeStepRoutines;

/* D_801EEC38 */
extern BMagicEffectStepRoutines g_BMagicAccessionSequenceStepRoutines;
void                            func_800A68A4(void);
void                            func_801DE190(u8 slot);
void                            func_801DE1B0(u8 slot);
/* func_801F026C */
void                            BMagic_AccessionDrawDome(void);
/* func_801F0648 */
void                            BMagic_AccessionDrawFlare(void);
/* func_801F0D0C */
void                            BMagic_AccessionDrawRay(u8 azimuth, u8 polar);
/* func_801F14D0 */
void                            BMagic_AccessionDrawBand(s16 band_height, s16 radius, u16 jitter_mask);

/* D_801F24B8 */
extern Callback g_BMagicAccessionDomeStepRoutines[];
/* The azimuth and polar angle of each ray by ray index. */
/* D_801F24D0 */
extern u8       g_BMagicAccessionRayAngles[][2];
/* D_801F24F0 */
extern Callback g_BMagicAccessionRayStepRoutines[];
/* D_801F24FC */
extern Callback g_BMagicAccessionBandStepRoutines[];
/* D_801F250C */
extern Callback g_BMagicAccessionGlowStepRoutines[];
void            Effect_SetActorMatrix5(void);
void            BMagic_DrawGlowRingInner(void);
void            BMagic_DrawGlowRingOuter(void);

#endif
