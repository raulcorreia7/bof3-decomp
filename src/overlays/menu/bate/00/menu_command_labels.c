#include "bate_00.h"

/* D_801D8BB4 */
u8 g_MenuCaptionIcon[4] = {0x60, 0x00, 0x00, 0x00};

/* D_801D8BB8 */
u8 g_MenuClockColon[4] = ">" T_END;

static u8 s_CommandUse[4]       = "Use" T_END;
static u8 s_CommandSort[8]      = "Sort" T_END;
static u8 s_CommandDrop[8]      = "Drop" T_END;
static u8 s_CommandEquip[8]     = "Eqip" T_END;
static u8 s_CommandOption[8]    = "Opti" T_END;
static u8 s_CommandAbility[8]   = "Abil" T_END;
static u8 s_CommandBuy[4]       = "Buy" T_END;
static u8 s_CommandSell[8]      = "Sell" T_END;
static u8 s_CommandChange[8]    = "Chng" T_END;
static u8 s_CommandRead[8]      = "Read" T_END;
static u8 s_CommandVital[8]     = "Vtal" T_END;
static u8 s_CommandQuit[8]      = "Quit" T_END;
static u8 s_CommandFormation[8] = "Form" T_END;
static u8 s_CommandButton[8]    = "Bttn" T_END;
static u8 s_CommandInit[8]      = "Init" T_END;
static u8 s_CommandNote[8]      = "Note" T_END;
static u8 s_CommandFast[8]      = "Fast" T_END;
static u8 s_CommandPool[8]      = "Pool" T_END;
static u8 s_CommandAlly[8]      = "Ally" T_END;
static u8 s_CommandGene[8]      = "Gene" T_END;
static u8 s_CommandType[8]      = "Knd" T_END;
static u8 s_CommandLook[8]      = "Look" T_END;
static u8 s_CommandEnd[4]       = "End" T_END;

/* D_801D8C68 */
u8* g_MenuCommandLabels[23] = {
    s_CommandUse,       s_CommandSort,   s_CommandDrop,   s_CommandEquip, s_CommandOption, s_CommandAbility,
    s_CommandBuy,       s_CommandSell,   s_CommandChange, s_CommandRead,  s_CommandVital,  s_CommandQuit,
    s_CommandFormation, s_CommandButton, s_CommandInit,   s_CommandNote,  s_CommandFast,   s_CommandPool,
    s_CommandAlly,      s_CommandGene,   s_CommandType,   s_CommandLook,  s_CommandEnd,
};
