#include "start_08.h"

/* clang-format off */
/* The stat format strings the item, party and save panels print numbers with. */
/* D_801D0C4C */
char g_MenuStatFormat[] = "%3d";
/* D_801D0C50 */
char g_MenuCurrentValueFormat[] = "%3d/   ";
/* D_801D0C58 */
char g_MenuMaxValueFormat[] = "   /%3d";
/* D_801D0C60 */
char g_MenuExperienceFormat[] = "%8d";
/* D_801D0C64 */
char g_MenuExperienceBlank[12] = "--------";

/* D_801D0C70 */
char g_MenuZennyFormat[] = "%7d";
/* D_801D0C74 */
char g_MenuNextExpBlank[] = "-------";

#include "overlays/menu/shared/Menu_FormationData.inc.c"
