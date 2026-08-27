/* Unnamed camera request, pvar-pool setup, and animation probe helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char g_playerCameraBlocks[]; /* 0x24a040, stride 0x460 */

extern void *mobyPVarDescriptorBase_Metropolis;       /* 0x2585fc */
extern void *mobyPVarAllocListHead_Metropolis;        /* 0x258600 */
extern void *mobyPVarNextFreeDescriptor_Metropolis;   /* 0x258608 */
extern void *mobyPVarDescriptorEnd_Metropolis;        /* 0x25860c */
extern void *mobyPVarAllocListTail_Metropolis;        /* gp +0x4c4 */
extern void memFill32_Metropolis(void *dst, int value, int bytes);         /* 0x451c90 */

extern void *volatile g_animProbeMobys[2]; /* 0x248780..0x248784 */

/* func_0042EE88  26 instructions
 * contract : (view index, request value, two angular rates) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : request pointers are trusted; angular units are inferred from constants
 *
 * ## GHIDRA LOST TWO OF THREE INDEPENDENT FLOAT LANES
 *
 * Retail consumes f12, f13, and f14 independently. The latter two are each
 * multiplied by pi/180 and then 1/3600, in that order, before being stored at
 * request +0x54/+0x58. The raw f12 value is stored at +0x4c.
 */
void func_0042EE88(
    int viewIndex, float requestValue, float rateF13, float rateF14)
{
    unsigned char *block = g_playerCameraBlocks + viewIndex * 0x460;
    unsigned char *cameraCtx = *(unsigned char **)(block + 0x50);

    if (*(short *)(cameraCtx + 0x86) == 0) {
        unsigned char *request = *(unsigned char **)(cameraCtx + 0x70);
        float convertedF14 = rateF14 * 0.017453292f * 0.00027777778f;
        float convertedF13 = rateF13 * 0.017453292f * 0.00027777778f;
        *(float *)(request + 0x4C) = requestValue;
        *(float *)(request + 0x58) = convertedF14;
        *(float *)(request + 0x54) = convertedF13;
    }
}

/* func_0046A878  26 instructions
 * contract : (descriptor count, storage) -> first 64-byte-aligned address after descriptors
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : count multiplication and address alignment use unchecked 32-bit arithmetic
 *
 * ## FIVE GLOBALS ARE PUBLISHED BEFORE THE DESCRIPTOR ARRAY IS CLEARED
 *
 * End, base, next-free, head, and tail state are installed before memFill32.
 * The return reloads the published end pointer and rounds it upward to 64 bytes.
 */
void *func_0046A878(int descriptorCount, void *storage)
{
    unsigned char *end = (unsigned char *)storage + descriptorCount * 4;

    mobyPVarDescriptorEnd_Metropolis = end;
    mobyPVarDescriptorBase_Metropolis = storage;
    mobyPVarNextFreeDescriptor_Metropolis = storage;
    mobyPVarAllocListHead_Metropolis = 0;
    mobyPVarAllocListTail_Metropolis = 0;
    memFill32_Metropolis(storage, 0, descriptorCount * 4);
    return (void *)(((unsigned int)mobyPVarDescriptorEnd_Metropolis + 0x3Fu) &
                    0xFFFFFFC0u);
}

/* func_00474D00  26 instructions
 * contract : (moby) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the purpose of the two-entry global membership probe is unknown
 *
 * ## THE TWO POINTER COMPARISONS HAVE NO OBSERVABLE RESULT
 *
 * Eligible mobies increment byte +0x7f modulo 256. Retail then compares the
 * moby against globals 0x248784 and 0x248780, but every arm only returns; the
 * volatile spelling below preserves the otherwise dead reads and decisions.
 */
void func_00474D00(unsigned char *moby)
{
    if (*(short *)(moby + 0xB2) < 0 || (moby[0xB1] & 0x80) != 0)
        return;

    moby[0x7F] = (unsigned char)(moby[0x7F] + 1);
    if (moby == g_animProbeMobys[1])
        return;
    if (moby == g_animProbeMobys[0])
        return;
}
