#ifndef OVERLAY_BMAGIC_MAGIC151_03_H
#define OVERLAY_BMAGIC_MAGIC151_03_H

/* The bmagic/magic151/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern u8          g_DragonFormMessageIds[];
extern u8          D_80149298[];
extern PartyMember s_BattleBattlerTemplates[BATTLE_PARTY_CHARACTERS_COUNT];

/* The effects the sequence spawns: header.mode picks the routine g_BMagicEffectModeHandlers runs. */
typedef enum BMagicAccessionEffectMode {
    BMAGIC_ACCESSION_EFFECT_DOME,
    BMAGIC_ACCESSION_EFFECT_RAY,
    BMAGIC_ACCESSION_EFFECT_BAND,
    BMAGIC_ACCESSION_EFFECT_GLOW,
    BMAGIC_ACCESSION_EFFECT_SEQUENCE
} BMagicAccessionEffectMode;

/* The steps of a stage of the transformation. */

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

/* D_801EEC10 */
extern const StepHandlers5 g_BMagicAccessionSoloStepHandlers;
/* D_801EEC24 */
extern const StepHandlers5 g_BMagicAccessionMergeStepHandlers;

/* D_801EEC38 */
extern const StepHandlers6 g_BMagicAccessionSequenceStepHandlers;
void                       func_800A68A4(void);
void                       func_801DE190(u8 slot);
void                       func_801DE1B0(u8 slot);
/* func_801F14D0 */
void                       BMagic_AccessionDrawBand(s16 band_height, s16 radius, u16 jitter_mask);

/* D_801F24B8 */
extern Callback g_BMagicAccessionDomeStepHandlers[];
/* The azimuth and polar angle of each ray by ray index. */
/* D_801F24D0 */
extern u8       g_BMagicAccessionRayAngles[][2];
/* D_801F24F0 */
extern Callback g_BMagicAccessionRayStepHandlers[];
/* D_801F24FC */
extern Callback g_BMagicAccessionBandStepHandlers[];
/* D_801F250C */
extern Callback g_BMagicAccessionGlowStepHandlers[];

void BMagic_AccessionCastStart(void);
void BMagic_AccessionCastWait(void);
void BMagic_AccessionSoloLoad(void);
void BMagic_AccessionSoloShow(void);
void BMagic_AccessionTransformEnd(void);
void BMagic_AccessionMerge(void);
void BMagic_AccessionMergeLoad(void);
void BMagic_AccessionSequenceEnd(void);
void BMagic_AccessionSequenceSpawnBand(void);
void BMagic_AccessionSequenceSpawnDome(void);
void BMagic_AccessionSequenceSpawnGlow(void);
void BMagic_AccessionSequenceWait(void);
void func_801EFD80(void);
void BMagic_AccessionDomeDim(void);
void BMagic_AccessionDomeEnd(void);
void BMagic_AccessionDomeGrow(void);
void BMagic_AccessionDomeSpawnRays(void);
void BMagic_AccessionDomeStart(void);
void Effect_StepOnZeroTick(void);
void BMagic_AccessionRayFade(void);
void BMagic_AccessionRayGrow(void);
void BMagic_AccessionRayStart(void);
void BMagic_AccessionBandGrow(void);
void BMagic_AccessionBandStart(void);
void Effect_CountDownByTwoAndEnd(void);
void Effect_Wait(void);
void BMagic_AccessionGlowGrow(void);
void BMagic_AccessionGlowStart(void);
void Effect_RiseUntilTimerZero(void);

void BMagic_AccessionBandUpdate(void);
void BMagic_AccessionDomeUpdate(void);
void BMagic_AccessionRayUpdate(void);
void BMagic_AccessionSequenceUpdate(void);

#endif
