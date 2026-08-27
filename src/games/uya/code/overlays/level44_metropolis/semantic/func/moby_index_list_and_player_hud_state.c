/* Unnamed moby-index list removal and player-HUD state helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char *vaBEGIN_MOBY_PTR_Metropolis; /* 0x2585dc */

extern int g_playerHudValues[];             /* gp-relative 0x243728 */
extern unsigned char g_playerHudEnabled[];  /* gp-relative 0x243738 */
extern void *g_playerHudOwners[];           /* gp-relative 0x243740 */
extern void vaWidgetSetFrameContainerFlags_Metropolis(
    int mask, int enabled, int immediate);                                  /* 0x4d54a8 */

/* func_0047B8A0  30 instructions
 * contract : (moby, counted signed-short index list, capacity) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : malformed negative counts and wrapped unsigned increments can address outside the list
 *
 * ## DUPLICATES RETURN BEFORE CAPACITY IS CONSIDERED
 *
 * The moby pointer becomes a signed-short 0x100-byte pool index. Retail scans
 * the current signed count first; only a missing index and count<capacity append
 * one entry. The count is reloaded unsigned for the increment and destination.
 */
void func_0047B8A0(void *moby, unsigned short *list, short capacity)
{
    int mobyIndex =
        (int)(((unsigned int)((unsigned char *)moby -
                             vaBEGIN_MOBY_PTR_Metropolis) << 8)) >> 16;
    int count = (short)list[0];
    int i;

    for (i = 1; i <= count; ++i) {
        if ((short)list[i] == mobyIndex)
            return;
    }

    if ((short)list[0] < capacity) {
        unsigned short newCount = (unsigned short)(list[0] + 1);
        list[0] = newCount;
        list[(short)newCount] = (unsigned short)mobyIndex;
    }
}

/* func_0047B918  29 instructions
 * contract : (moby, counted signed-short index list) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : count and indices are trusted; signed indices can address before the moby pool
 *
 * ## REMOVAL SWAPS IN THE LAST INDEX WITHOUT PRESERVING ORDER
 *
 * List element zero is a signed count and elements 1..count are 0x100-byte
 * moby indices. On a match, retail copies list[count] over the matching slot,
 * decrements the count in the return delay slot, and leaves the old tail intact.
 */
void func_0047B918(void *moby, unsigned short *list)
{
    int count = (short)list[0];
    unsigned short lastIndex = list[0];
    int i;

    if (count <= 0)
        return;
    for (i = 1; i <= count; ++i) {
        int index = (short)list[i];
        if (vaBEGIN_MOBY_PTR_Metropolis + index * 0x100 ==
            (unsigned char *)moby) {
            list[i] = list[lastIndex];
            list[0] = (unsigned short)(list[0] - 1);
            return;
        }
        count = (short)list[0];
        lastIndex = list[0];
    }
}

/* func_0049BAC0  29 instructions
 * contract : (HUD value, player pointer) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the derived player index is unchecked before all three global accesses
 *
 * ## PLAYER INDEX IS RECOVERED WITH A LOW-WORD MAGIC MULTIPLY
 *
 * For valid pointers this is `(player-0x2f77c0)/0x4500`. Retail instead keeps
 * the low 32 bits of multiplication by 0xa33f128d and arithmetic-shifts by 8.
 * Disabled HUD slots perform no stores and do not call the frame helper.
 */
void func_0049BAC0(int value, void *player)
{
    unsigned int delta = (unsigned int)player - 0x002F77C0u;
    int playerIndex = (int)(delta * 0xA33F128Du) >> 8;

    if (g_playerHudEnabled[playerIndex] != 0) {
        g_playerHudValues[playerIndex] = value;
        g_playerHudOwners[playerIndex] = player;
        vaWidgetSetFrameContainerFlags_Metropolis(0x90000, 1, 1);
    }
}
