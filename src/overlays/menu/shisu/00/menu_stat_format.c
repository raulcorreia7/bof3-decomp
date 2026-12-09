#include "shisu_00.h"

/* clang-format off */
/* The format strings, the ten formation layouts of the party formation menu, and the address runs ahead of the code. */
/* D_801D0C04 */
char g_MenuStatFormat[] = "%3d";
/* D_801D0C08 */
char g_MenuCurrentValueFormat[] = "%3d/   ";
/* D_801D0C10 */
char g_MenuMaxValueFormat[] = "   /%3d";
/* D_801D0C18 */
char g_MenuExperienceFormat[] = "%8d";
/* D_801D0C1C */
char g_MenuExperienceBlank[12] = "--------";
/* D_801D0C28 */
char g_MenuZennyFormat[] = "%7d";
/* D_801D0C2C */
char g_MenuNextExpBlank[] = "-------";

#include "overlays/menu/shared/Menu_FormationData.inc.c"
