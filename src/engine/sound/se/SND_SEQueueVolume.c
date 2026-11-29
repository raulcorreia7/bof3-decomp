#include "engine/slus/slus.h"

/* latches the g_SndVolumeLevels u16 level-table entries at left_index and right_index
 * into the volume cells g_SndSEVolumeL (volL) and g_SndSEVolumeR (volR) that
 * SND_SEPlay forwards to SsUtSetDetVVol, then queues SE id se_id.
 */
MATCH void SND_SEQueueVolume(s32 se_id, s32 left_index, s32 right_index) {
    g_SndSEVolumeL = g_SndVolumeLevels[left_index & HALF_MASK];
    g_SndSEVolumeR = g_SndVolumeLevels[right_index & HALF_MASK];
    SND_SEPlay(se_id & HALF_MASK);
}
