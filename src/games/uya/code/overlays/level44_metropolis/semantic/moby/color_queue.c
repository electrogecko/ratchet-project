/* Moby colour-pulse request queue (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern float vecLength_Metropolis(const float *v);

/* A 64-entry ring of 64-byte requests, with the write index held separately. The
 * index is masked with 0x3f on advance, which is what makes it a ring rather than
 * a bounded list -- entry 64 overwrites entry 0 with no check. */
extern unsigned char g_colorPulseQueue[];    /* 0x25fc80, stride 0x40 */
extern unsigned char g_colorPulseQueueHdr[]; /* 0x25ba00, write index at +0x14 */

#define PULSE_QUEUE_MASK 0x3F
#define MOBY_PULSE_SLOT  0xA8   /* which queue entry this moby last claimed, 0xFF none */

/* 0x38D1B717 is about 1.0e-4 -- a "is this direction non-degenerate" epsilon rather
 * than a physical quantity. */
#define PULSE_DIR_EPSILON 1.0e-4f

/* mobyColorPulseQueuePush  74 instructions
 * contract : (Moby *m, int a1, unsigned int flags, const float *vec0,
 *             const float *vec1, float strength) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `a1` and `flags` are moved through untouched and stored, so nothing
 *            here types them beyond "a word" and "a bit set".
 *
 * ## A weaker request merges; a stronger one allocates
 *
 * When the moby already owns a queue entry that still points back at it, the two
 * strengths are compared:
 *
 *   new  <  stored  -> OR the new flags into the EXISTING entry and return
 *   new >=  stored  -> allocate a fresh entry, carrying the old entry's flags
 *
 * So a stronger pulse supersedes with inheritance, and a weaker one only
 * contributes its flags. Getting that comparison backwards would make the queue
 * keep the weakest request, which still runs and looks plausible.
 *
 * The back-pointer check matters: a moby's remembered slot can have been recycled
 * by the ring, and `entry[+0x38] == m` is what detects that. Without it a moby
 * would merge into a stranger's request.
 *
 * ## Two quadword copies carry the vectors
 *
 * The two 16-byte arguments are moved with `lq`/`sq` into the entry's first 32
 * bytes. Reproduced as element copies; the width is a compiler choice, not a
 * requirement.
 *
 * The direction flag at +0x30 is set only when the second vector's length exceeds
 * ~1e-4, so a zero-length direction is recorded as "none" rather than normalised.
 */
void mobyColorPulseQueuePush_Metropolis(Moby *m, int a1, unsigned int flags,
                                        const float *vec0, const float *vec1,
                                        float strength)
{
    unsigned char *p = (unsigned char *)m;
    int index = *(int *)(g_colorPulseQueueHdr + 0x14);
    unsigned int inherited = 0;
    unsigned char *entry;

    if (p[MOBY_PULSE_SLOT] != 0xFF) {
        unsigned char *existing = g_colorPulseQueue
                                + (unsigned int)p[MOBY_PULSE_SLOT] * 0x40;

        if (*(Moby **)(existing + 0x38) == m) {
            if (strength < *(float *)(existing + 0x2C)) {
                *(unsigned int *)(existing + 0x24) |= flags;
                return;
            }
            inherited = *(unsigned int *)(existing + 0x24);
        }
    }

    entry = g_colorPulseQueue + (unsigned int)index * 0x40;

    *(unsigned int *)(entry + 0x24) = flags | inherited;
    *(int *)(entry + 0x20) = a1;
    *(float *)(entry + 0x34) = strength;
    entry[0x28] = 0;
    *(Moby **)(entry + 0x38) = m;
    *(float *)(entry + 0x2C) = strength;
    *(int *)(entry + 0x3C) = 0;

    *(int *)(entry + 0x30) =
        (vecLength_Metropolis(vec1) > PULSE_DIR_EPSILON) ? 1 : 0;

    {
        int i;

        for (i = 0; i < 4; i++) {
            *(float *)(entry + 0x00 + i * 4) = vec0[i];
            *(float *)(entry + 0x10 + i * 4) = vec1[i];
        }
    }

    p[MOBY_PULSE_SLOT] = (unsigned char)index;
    *(int *)(g_colorPulseQueueHdr + 0x14) = (index + 1) & PULSE_QUEUE_MASK;
}

typedef struct FuncPulseQword {
    unsigned int word[4];
} FuncPulseQword;

/* func_00476590  62 instructions
 * contract : (moby, packed pulse request) -> merge or append zero-origin request
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : packed request pointer is trusted; the 64-entry ring overwrites without a fullness check
 *
 * ## QUEUES A PREPACKED PULSE REQUEST WITH A ZERO FIRST VECTOR
 *
 * This sibling of `mobyColorPulseQueuePush` consumes a 0x2c-byte packed request.
 * A weaker request for a still-owned slot only contributes flags. A replacement
 * inherits those flags, zeros entry +0x00..+0x0f, copies the request qword to
 * +0x10, transfers the remaining scalar fields, and advances the masked ring.
 */
void func_00476590(Moby *moby, const unsigned char *request)
{
    unsigned char *mobyBytes = (unsigned char *)moby;
    unsigned int inheritedFlags = 0;
    int index;
    unsigned char *entry;

    if (mobyBytes[MOBY_PULSE_SLOT] != 0xFF) {
        unsigned char *existing = g_colorPulseQueue
            + (unsigned int)mobyBytes[MOBY_PULSE_SLOT] * 0x40;

        if (*(Moby **)(existing + 0x38) == moby) {
            if (*(const float *)(request + 0x1C) < *(float *)(existing + 0x2C)) {
                *(unsigned int *)(existing + 0x24) |=
                    *(const unsigned int *)(request + 0x14);
                return;
            }
            inheritedFlags = *(unsigned int *)(existing + 0x24);
        }
    }

    index = *(int *)(g_colorPulseQueueHdr + 0x14);
    entry = g_colorPulseQueue + index * 0x40;

    *(unsigned long long *)(entry + 0x00) = 0;
    *(unsigned long long *)(entry + 0x08) = 0;
    *(FuncPulseQword *)(entry + 0x10) = *(const FuncPulseQword *)(request + 0x00);
    *(unsigned int *)(entry + 0x20) = *(const unsigned int *)(request + 0x10);
    *(unsigned int *)(entry + 0x24) =
        *(const unsigned int *)(request + 0x14) | inheritedFlags;
    entry[0x28] = request[0x18];
    entry[0x29] = request[0x19];
    *(unsigned short *)(entry + 0x2A) = *(const unsigned short *)(request + 0x1A);
    *(float *)(entry + 0x2C) = *(const float *)(request + 0x1C);
    *(unsigned int *)(entry + 0x30) = *(const unsigned int *)(request + 0x20);
    *(unsigned int *)(entry + 0x34) = *(const unsigned int *)(request + 0x24);
    *(Moby **)(entry + 0x38) = moby;
    *(unsigned int *)(entry + 0x3C) = *(const unsigned int *)(request + 0x28);

    mobyBytes[MOBY_PULSE_SLOT] = (unsigned char)index;
    *(int *)(g_colorPulseQueueHdr + 0x14) = (index + 1) & PULSE_QUEUE_MASK;
}
