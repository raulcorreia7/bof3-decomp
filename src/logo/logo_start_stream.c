#include "logo/logo.h"

/* func_801CE930 */
MATCH s32 Logo_StartStream(u32 disc_lba) {
    u32* vlc_data;
    u32* frame;
    s32  failures;
    s32  mode;
    PORT(u32 attempts = 0;)
    PORT(u32 polls = 0;)
    PORT(CdlLOC loc = {0};)
    PORT(CdlFILTER filter = {0};)
    PORT(g_LogoNextFrame = -1;)
    g_LogoVlcBufferIndex = 0;
    g_LogoSlicePending   = 0;
    g_LogoCurrentFrame   = 0;
    DecDCTReset(0);
    DecDCToutCallback(Logo_DecodeSlice);
    mode = CdlModeStream | CdlModeSpeed | CdlModeRT | CdlModeSF;
    StSetRing(MEM_PTR(u32, g_LogoRingBuffer), 15);
    StSetStream(1, 1, 0x0FFFFFFF, 0, 0);
    g_LogoCDFilterFile    = 1;
    g_LogoCDFilterChannel = 1;
    PORT(filter.file = g_LogoCDFilterFile;)
    PORT(filter.chan = g_LogoCDFilterChannel;)
    CdIntToPos(disc_lba, PORT_EXPR((CdlLOC*)&g_LogoStreamLoc, &loc));
    failures = 0;
    do {
        /* A transient CD error belongs only to the failed attempt. */
        ReturnValueIfOob(attempts++, LOGO_CD_ATTEMPTS, -1);
        PORT(failures = 0;)
        if (CdControl(CdlSetfilter, PORT_EXPR(&g_LogoCDFilterFile, (void*)&filter), 0) == 0) {
            failures++;
        }
        if (CdControl(CdlSetloc, PORT_EXPR(&g_LogoStreamLoc, (void*)&loc), 0) == 0) {
            failures++;
        }
        if (CdRead2(mode) == 0) {
            failures++;
        }
    } while (failures != 0);
    do {
        ReturnValueIfOob(polls++, LOGO_POLL_LIMIT, -1);
    } while (StGetNext(&vlc_data, &frame) != 0);
    ReturnValueIfNull(frame, -1);
    ReturnValueIfNull(vlc_data, -1);
    g_LogoNextFrame = frame[2];
    DecDCTvlc(vlc_data, LOGO_VLC_BUFFER(g_LogoVlcBufferIndex));
    StFreeRing(vlc_data);
    return 0;
}
