#include "shisu_00.h"

/* clang-format off */
/* The format strings, the ten formation layouts of the party formation menu, and the address runs ahead of the code. */
char g_MenuStatFormat[] = "%3d";
static char s_gap_801D0C08[] = "%3d/   ";
static char s_gap_801D0C10[] = "   /%3d";
static char s_gap_801D0C18[] = "%8d";
static char s_gap_801D0C1C[12] = "--------";
char g_MenuZennyFormat[] = "%7d";
char g_MenuNextExpBlank[] = "-------";

#include "overlays/menu/shared/Menu_FormationData.inc.c"
