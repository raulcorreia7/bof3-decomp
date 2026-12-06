#include "start_08.h"

/* clang-format off */
/* The stat format strings the item, party and save panels print numbers with. */
char g_MenuStatFormat[] = "%3d";
char g_MenuCurrentValueFormat[] = "%3d/   ";
char g_MenuMaxValueFormat[] = "   /%3d";
char g_MenuExperienceFormat[] = "%8d";
char g_MenuExperienceBlank[12] = "--------";

char g_MenuZennyFormat[] = "%7d";
char g_MenuNextExpBlank[] = "-------";

#include "overlays/menu/shared/Menu_FormationData.inc.c"
