/* Unnamed lookup, camera-request, color, and pool-reset helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

extern unsigned char family2ObjectTable_Metropolis[]; /* 0x337360, 50 x 0x44 */
extern void *g_effectOwnerSlots_Metropolis[8];        /* 0x2495c0 */
extern unsigned char g_playerCameraBlocks[];          /* 0x24a040, stride 0x460 */
extern float g_cameraFadeTargets[];                   /* 0x248050 */

extern void cameraUpdateForwardProjectionFromTarget_Metropolis(
    void *cameraCtx, const Vec4 *target, float inheritedScale);            /* 0x42f3c0 */
extern void mobyGetColorRgb_Metropolis(
    void *moby, int *red, int *green, int *blue);                          /* 0x46c8f0 */

/* func_003E1200  18 instructions
 * contract : (int ownerKey) -> matching family-table handle, or -1
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the meanings of record byte +0x31 and word +0x1c remain semantic
 *
 * ## THE TYPE TEST PRECEDES THE OWNER TEST
 *
 * Retail scans exactly fifty 0x44-byte records. Only type byte 1 makes word
 * +0x1c eligible for comparison; a match returns the record's first word.
 * Both failed tests advance the cursor in branch-likely delay slots.
 */
int func_003E1200(int ownerKey)
{
    unsigned char *record = family2ObjectTable_Metropolis;
    unsigned char *end = record + 50 * 0x44;

    while (record < end) {
        if (record[0x31] == 1 && *(int *)(record + 0x1C) == ownerKey)
            return *(int *)record;
        record += 0x44;
    }
    return -1;
}

/* func_003E67D8  18 instructions
 * contract : (int ownerHandle) -> matching owner-state handle, or 0
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : slot objects and their +0x68 state pointers are unchecked when nonnull
 *
 * ## NULL SLOTS STILL CONSUME ONE OF EIGHT PROBES
 */
int func_003E67D8(int ownerHandle)
{
    int i;
    for (i = 0; i < 8; ++i) {
        unsigned char *object = (unsigned char *)g_effectOwnerSlots_Metropolis[i];
        if (object != 0) {
            unsigned char *state = *(unsigned char **)(object + 0x68);
            if (*(int *)(state + 4) == ownerHandle)
                return *(int *)state;
        }
    }
    return 0;
}

/* func_0042F458  18 instructions
 * contract : (view index, target, angle, inherited scale) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the final float is a live implicit lane consumed below the direct callee
 *
 * ## F13 SURVIVES THROUGH A CALLEE THAT NEVER READS IT
 *
 * Retail saves f12 as the request angle, moves independent f13 into f12, then
 * calls 0x42f3c0. That callee forwards the float lane to its own request helper.
 * Omitting the apparently unused move changes behavior below the direct call.
 */
void func_0042F458(
    int viewIndex, const Vec4 *target, float angle, float inheritedScale)
{
    unsigned char *block = g_playerCameraBlocks + viewIndex * 0x460;
    unsigned char *cameraCtx = *(unsigned char **)(block + 0x50);

    if (*(short *)(cameraCtx + 0x86) == 0) {
        unsigned char *request = *(unsigned char **)(cameraCtx + 0x70);
        *(float *)(request + 0x1F4) = angle;
        cameraUpdateForwardProjectionFromTarget_Metropolis(
            cameraCtx, target, inheritedScale);
    }
}

/* func_0043C0E8  18 instructions
 * contract : (view index, duration) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : duration is not guarded against zero
 *
 * ## ZERO DURATION IS DELIBERATELY NOT SPECIAL-CASED
 *
 * The helper publishes target 1.0, clears the current fade, and stores its
 * reciprocal step. IEEE division therefore preserves retail's zero behavior.
 */
void func_0043C0E8(int viewIndex, float duration)
{
    unsigned char *block = g_playerCameraBlocks + viewIndex * 0x460;
    g_cameraFadeTargets[viewIndex] = 1.0f;
    *(float *)(block + 0x12C) = 0.0f;
    *(float *)(block + 0x128) = 1.0f / duration;
}

/* func_0047CB88  18 instructions
 * contract : (moby) -> 0x80BBGGRR packed color
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : RGB outputs are trusted to fit in bytes; retail applies no masks
 *
 * ## THE HIGH BIT IS A FORMAT TAG, NOT AN ALPHA SAMPLE
 *
 * Three full words returned on the stack are shifted and ORed without masking.
 * The constant 0x80000000 is always installed in the packed result.
 */
unsigned int func_0047CB88(void *moby)
{
    int red;
    int green;
    int blue;
    mobyGetColorRgb_Metropolis(moby, &red, &green, &blue);
    return 0x80000000u | (unsigned int)red |
           ((unsigned int)green << 8) | ((unsigned int)blue << 16);
}

/* func_00483410  18 instructions
 * contract : () -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : fixed pool addresses and the two-record extent are overlay-specific
 *
 * ## THE LOOP REINITIALIZES EXACTLY TWO 0XA430-BYTE RECORDS
 *
 * Word zero is cleared and word four receives -1 in each record. The first
 * record's sentinel is written before the loop; the loop back-edge writes the
 * second sentinel before advancing. Global 0x242b88 is cleared independently.
 */
void func_00483410(void)
{
    volatile int *globalReset = (volatile int *)0x00242B88;
    unsigned char *record = (unsigned char *)0x003A1980;
    int i;

    *globalReset = 0;
    for (i = 0; i < 2; ++i, record += 0xA430) {
        *(int *)(record + 0) = 0;
        *(int *)(record + 4) = -1;
    }
}
