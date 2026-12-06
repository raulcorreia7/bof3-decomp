#ifndef OVERLAY_BMAGIC_MAGIC220_03_H
#define OVERLAY_BMAGIC_MAGIC220_03_H

/* The bmagic/magic220/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern s16 D_1F800004;

/* D_801F06E0 */
extern Callback g_BMagicGeoBreathChildStepHandlers[];
/* g_BMagicGeoBreathRecordModeHandlers */
/* D_801F0700 */
extern Callback g_BMagicGeoBreathRecordModeHandlers[];

extern Callback     D_801F0704[];
/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BattleEffect D_801F0710[];
#define BMAGIC_EFFECT_SLOTS     D_801F0710
#define BMAGIC_EFFECT_COUNT     64
#define BMAGIC_EFFECT_SLOT_STEP BMagic_GeoBreathRecordTask

/* Alternates the effect between both sides of the battler by unk_0C. */
#define MAGIC220_SWAY_AND_SPAWN()                                                                         \
    if (g_FrameCount & 0x1) {                                                                             \
        SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed + SELF(PartyMember)->vars[0]; \
        SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed - SELF(PartyMember)->vars[0]; \
    } else {                                                                                              \
        SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed - SELF(PartyMember)->vars[0]; \
        SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed + SELF(PartyMember)->vars[0]; \
    }                                                                                                     \
    if ((g_FrameCount & 0x7) == 0) {                                                                      \
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 2));                                              \
        for (i = 0; i < 16; i++) {                                                                        \
            slot = BMagic_AllocEffect();                                                                  \
            if (slot != GAME_NONE) {                                                                      \
                battler                                = g_BattleEffectBattler;                           \
                BMAGIC_EFFECT_SLOTS[slot].header.mode  = 0;                                               \
                BMAGIC_EFFECT_SLOTS[slot].param.timer  = i;                                               \
                BMAGIC_EFFECT_SLOTS[slot].target.party = battler;                                         \
                g_BattleEffectBattler->param.timer++;                                                     \
            }                                                                                             \
        }                                                                                                 \
    }
extern StepHandlers3 D_801EEC04;

void BMagic_GeoBreathChildBurst(void);
void BMagic_GeoBreathChildEnd(void);
void BMagic_GeoBreathChildJolt(void);
void BMagic_GeoBreathChildQuake(void);
void BMagic_GeoBreathChildSettle(void);
void BMagic_GeoBreathChildStart(void);
void BMagic_GeoBreathChildSwirl(void);
void Effect_StepWhileTickUnderThree(void);
void BMagic_GeoBreathRecordSpiralFast(void);
void BMagic_GeoBreathRecordSpiralSlow(void);
void BMagic_GeoBreathRecordStart(void);

#endif
