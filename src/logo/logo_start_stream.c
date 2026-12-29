#include "logo/logo.h"
#include "hooks/safety.h"

/* func_801CE930 */
MATCH s32 Logo_StartStream(u32 disc_lba) {
    u32* vlc_data;
    u32* frame;
    s32  failures;
    s32  mode;
    PORT(CdlLOC loc = {0};)
    PORT(CdlFILTER filter = {0};)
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
    SAFETY_LOGO_CD_RETRY_BEGIN();
    do {
        SAFETY_LOGO_CD_RETRY_RESET(failures);
        if (CdControl(CdlSetfilter, PORT_EXPR(&g_LogoCDFilterFile, (void*)&filter), 0) == 0) {
            failures++;
        }
        if (CdControl(CdlSetloc, PORT_EXPR(&g_LogoStreamLoc, (void*)&loc), 0) == 0) {
            failures++;
        }
        if (CdRead2(mode) == 0) {
            failures++;
        }
        if (SAFETY_LOGO_CD_RETRY_EXHAUSTED(failures)) {
            return -1;
        }
    } while (failures != 0);
    do {
    } while (StGetNext(&vlc_data, &frame) != 0);
    g_LogoNextFrame = frame[2];
    DecDCTvlc(vlc_data, LOGO_VLC_BUFFER(g_LogoVlcBufferIndex));
    StFreeRing(vlc_data);
    return 0;
}
