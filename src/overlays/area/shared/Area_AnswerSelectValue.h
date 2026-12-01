/* Shared by 2 units; verify every image after a change. */
MATCH static s32 Area_AnswerSelectValue(void) {
    WorldMap_SelectAnswerValue(0xFFFF, 0x64, 0x65);
}
