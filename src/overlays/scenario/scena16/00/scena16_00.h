#ifndef OVERLAY_SCENARIO_SCENA16_00_H
#define OVERLAY_SCENARIO_SCENA16_00_H

/* The scena16 scenario overlay's local declarations. */
#include "overlays/scenario/scenario.h"

#define SCENA16_PALETTE_SRC g_AreaPaletteArena[0]
#define SCENA16_VRAM_BASE   (0x80010000u)

/* D_801448FC */
/* D_801448FF */
/* D_80144900 */
/* D_80144904 */
extern volatile u16 SCENA16_D_80010004;
extern volatile u16 SCENA16_D_80010006;
extern volatile u16 SCENA16_D_80010008;
extern u16          SCENA16_D_80010020;
extern volatile u16 SCENA16_D_80010022;
extern volatile u8  SCENA16_D_80143C30;
extern volatile u8  SCENA16_D_80143F03;
extern u8           SCENA16_D_80143F1D;
extern s32          SCENA16_D_80143F80;
extern volatile u8  SCENA16_D_80145988;
extern u32          SCENA16_D_80145EC4;
extern u32          SCENA16_D_80145EC8;
extern volatile u16 SCENA16_D_80146258;
extern volatile u32 SCENA16_D_80149308;
extern s32          SCENA16_D_8014930C;
extern volatile u32 SCENA16_D_80149314;
extern volatile u16 SCENA16_D_80149322;
extern volatile u16 SCENA16_D_8014932C;

/* Functions, in address order. */
extern ScenarioHandlers g_Scenario16Handlers;
/* D_801F8570 */
extern Callback         g_Scenario16RunHandlers[];
/* D_801F8574 */
extern Callback         g_Scenario16DispatchHandlers[];

#endif
