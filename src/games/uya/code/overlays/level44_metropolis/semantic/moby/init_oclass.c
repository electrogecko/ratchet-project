/* Moby initialisation from an oClass (Task 13, semantic reconstruction -- not
 * linked). */
#include "uya_overlay_types.h"

extern void memFill32_Metropolis(void *dst, unsigned int value, int bytes);
extern void mobyAnimRefreshFramePointers_Metropolis(Moby *m);

extern unsigned char g_mobyOClassIndexMap[];   /* 0x26e850 */
extern short g_mobyRegisteredOClasses[];       /* 0x26e670 */
extern void *g_mobyClassRecords[];             /* 0x26de00 */
extern void *g_mobyBoundFuncMapA[];            /* 0x26e1c0 */
extern void *g_mobyBoundFuncMapB[];            /* 0x270850 */
extern Moby *g_mobyPoolStart;                  /* 0x2485dc */

/* mobyInitFromOClass  ~170 instructions
 * contract : (Moby *m, int oClass) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Zeroes a moby and populates it from its class record. The counterpart to
 * mobyRegisterClassRecord, which built the tables this reads.
 *
 * ## The whole structure is cleared first, so absent fields mean zero
 *
 * `memFill32(m, 0, 0x100)` -- the full `sizeof(Moby)`. Every default below is an
 * explicit store after that, so a field this function does not mention is genuinely
 * zero rather than merely unmentioned. Same property the player constructor has.
 *
 * ## The moby's own index is derived from its address
 *
 * `(m - poolStart) >> 8 << 16` is stored at +0xac -- the pool index recovered by
 * pointer arithmetic, shifted into the high halfword. That is the same
 * `sizeof(Moby) == 0x100` shift the bucket walker uses, here running in reverse.
 * Nothing stores the index; it is always recomputed from position.
 *
 * ## Two class tables, chosen by whether the oClass is registered
 *
 * `g_mobyRegisteredOClasses[index]` is compared against the requested oClass. A
 * match takes the primary map at 0x26e1c0; a mismatch takes 0x270850 and
 * additionally sets modeBits bit 0 and bit 2. So an unregistered class still gets a
 * moby, just flagged differently -- and in that case `pClass` is left NULL, which is
 * why the second half is skipped entirely.
 *
 * A null update function in either map sets modeBits bit 1, which
 * mobyBuildAndDispatchActiveUpdateChain reads as "exclude from the chain". So a
 * class with no update callback is never even linked, rather than linked and
 * skipped.
 *
 * ## The 0x8080_8000 doubleword is two colour fields at once
 *
 * `lights` and `primaryColor` are seeded together with one `sd`, the seventh
 * appearance of that pairing. The value is built by shifting rather than loaded, so
 * it never appears in the constant pool.
 *
 * ## Single-frame sequences disable animation
 *
 * When the first sequence has fewer than two frames, modeBits bit 1 is cleared;
 * when the class has exactly one sequence AND that sequence is short AND its +0x11
 * is non-negative, bit 6 is set -- the "skip anim" flag. So a one-frame,
 * one-sequence class is marked static at construction rather than being ticked
 * every frame and doing nothing.
 */
void mobyInitFromOClass_Metropolis(Moby *m, int oClass)
{
    unsigned char *p = (unsigned char *)m;
    unsigned char index;
    unsigned char *cls;

    memFill32_Metropolis(m, 0, 0x100);

    index = g_mobyOClassIndexMap[oClass];

    p[0x23] = 0x80;
    p[0x22] = index;
    p[0xA8] = 0xFF;
    p[0x21] = 0xFF;
    p[0x61] = 0xFF;
    p[0x62] = 0xFF;
    p[0x6D] = 0xFF;
    p[0x6C] = 0xFF;
    p[0x6E] = 0;
    p[0xA5] = 0x7F;
    p[0xA4] = 0x7F;
    p[0xA7] = 0x80;
    p[0xA6] = 0x80;

    *(unsigned long long *)(p + 0x38) = 0x8080800000000000ULL;
    *(short *)(p + 0x36) = 0x7F80;
    *(short *)(p + 0xAA) = (short)oClass;
    *(int *)(p + 0xAC) =
        (int)(((char *)m - (char *)g_mobyPoolStart) >> 8) << 16;

    if (g_mobyRegisteredOClasses[index] != (short)oClass) {
        /* unregistered: no class record, different function map, extra flags */
        m->modeBits |= 0x5;
        *(void **)(p + 0x24) = 0;
        *(int *)(p + 0x98) = 0;
        m->pUpdate = g_mobyBoundFuncMapB[index];
        if (m->pUpdate == 0) {
            m->modeBits |= 0x2;
        }
        return;
    }

    m->pUpdate = g_mobyBoundFuncMapA[index];
    if (m->pUpdate == 0) {
        m->modeBits |= 0x2;
    }

    cls = (unsigned char *)g_mobyClassRecords[index];
    *(void **)(p + 0x24) = cls;

    p[0x62] = cls[0x0E];
    m->modeBits |= *(unsigned short *)(cls + 0x44);
    *(int *)(p + 0x98) = *(int *)(cls + 0x10);
    m->scale = *(float *)(cls + 0x24);
    *(float *)(p + 0x4C) = 1.0f;
    *(float *)(p + 0x48) = 1.0f;

    if (*(int *)(cls + 0x40) != 0) {
        m->modeBits |= 0x10;
        *(int *)(p + 0x78) = *(int *)(cls + 0x40);
    }

    if (cls[0x0F] != 0) {
        p[0x6F] = 0x18;
        m->modeBits |= 0x400;
        *(int *)(p + 0x70) = 0;
        *(int *)(p + 0x74) = 0;
        p[0xBD] = 0;
    }
    if (cls[0x06] != 0) {
        p[0x63] = 0x18;
    }

    if (*(void **)(cls + 0x48) != 0) {
        unsigned char *seq;

        mobyAnimRefreshFramePointers_Metropolis(m);

        seq = *(unsigned char **)(cls + 0x48);
        if (seq[0x10] < 2) {
            m->modeBits &= (unsigned short)~0x2;
        }
        if (cls[0x0C] == 1
            && seq[0x10] < 2
            && (signed char)seq[0x11] >= 0) {
            *(int *)(p + 0x48) = 0;
            m->modeBits |= 0x40;
        }
    }

    p[0x7E] |= cls[0x47];
}
