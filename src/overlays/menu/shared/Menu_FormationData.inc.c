/* The ten formation layouts the party formation menu offers (Menu_DrawFormationPreview copies them to the stack). */
FormationLayout g_MenuFormations[FORMATION_COUNT] = {
    {"Normal", 6, {{0, 0}, {0, 0}, {0, 0}}},     {"Normal", 6, {{-8, -8}, {8, -8}, {0, 0}}},  {"Attack", 6, {{0, -8}, {0, 8}, {0, 0}}},  {"Defense", 7, {{-4, 0}, {4, 0}, {0, 0}}},
    {"Normal", 6, {{-8, -8}, {8, -8}, {0, 8}}},  {"Attack", 6, {{0, -8}, {-8, 8}, {8, 8}}},   {"Defense", 7, {{0, 0}, {-8, 0}, {8, 0}}}, {"Chain", 5, {{-4, -12}, {0, 0}, {4, 12}}},
    {"Magic", 5, {{-12, -4}, {12, -4}, {0, 4}}}, {"Refuge", 6, {{0, -12}, {-8, 0}, {8, 12}}},
};

FormationOrder g_MenuFormationOrder = {{0, 1, 2}};

char g_MenuClockFormat[12] = "%02d";
