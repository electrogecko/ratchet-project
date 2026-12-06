/* Indexed loading-sprite GS packet builder
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned long long g_mobyFallbackClassResourceGlobals_Metropolis[]; /* 0x264d00 */
extern unsigned long long g_levelIndexedSpriteFallback2_Metropolis[3];     /* 0x248470 */
extern unsigned long long g_levelIndexedSpriteFallback3_Metropolis[3];     /* 0x248488 */

/* levelLoadBuildIndexedSpriteGsPacket  83 instructions
 * contract : (packet,x,y,field10,field14,remappedIndex) -> void; patches four alternating qwords from indexed resource globals or one of three fallback descriptors
 * confidence: high -- corrected six-lane ABI, 24-byte resource stride, nonnegative and three negative cases, masks, shifts, constants, and four stores are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : a nonnegative index is unchecked; every input is packed without range masking beyond the resource flag's explicit 0x1c mask
 *
 * CORRECTION TO BATCH 299: Ghidra hid both `$t0` and `$t1`, not only `$t0`.
 * `$t0` is field14 and `$t1` is the remapped index. The delivered dispatcher
 * was corrected to forward the sixth lane.
 */
void levelLoadBuildIndexedSpriteGsPacket_Metropolis(
    unsigned long long *packet, int x, int y, unsigned long long field10,
    unsigned long long field14, int remappedIndex)
{
    if (remappedIndex >= 0) {
        unsigned long long *resource =
            g_mobyFallbackClassResourceGlobals_Metropolis + remappedIndex * 3;
        packet[0] = (resource[1] & 0x1C) |
            ((unsigned long long)(long long)y << 6) | 0x20ULL |
            ((unsigned long long)(long long)x << 32);
        packet[2] = field10 | (field14 << 2) |
            ((unsigned long long)(long long)remappedIndex << 24);
        packet[4] = resource[0];
        packet[6] = resource[2];
    } else if (remappedIndex < -1) {
        unsigned long long *fallback = remappedIndex == -3
            ? g_levelIndexedSpriteFallback3_Metropolis
            : g_levelIndexedSpriteFallback2_Metropolis;
        packet[0] = ((unsigned long long)(long long)y << 6) | 0x20ULL |
            ((unsigned long long)(long long)x << 32);
        packet[2] = 5;
        packet[4] = fallback[0];
        packet[6] = fallback[2];
    } else {
        packet[0] = ((unsigned long long)(long long)y << 6) | 0x20ULL |
            ((unsigned long long)(long long)x << 32);
        packet[2] = 5;
        packet[4] = 0x80000004CC007FFBULL;
        packet[6] = 0;
    }
}
