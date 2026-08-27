/* Moby animation sequences and colour pulses (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void mobyAnimRefreshFramePointers_Metropolis(Moby *m);
extern void mobyGetColorRgb_Metropolis(Moby *m, unsigned int *r, unsigned int *g,
                                       unsigned int *b);

/* Frame times are stored in sixteenths: 0x3D800000 is 1/16. Joins the collected
 * scaling constants -- 1/60 and 1/3600 for rates, 4096 for fixed-point boundary
 * tests, 32 for the damage meter. */
#define FRAME_TIME_UNIT (1.0f / 16.0f)

/* mobyAnimGetScaledFrameTime  38 instructions
 * contract : (Moby *m) -> float, the playhead in frame-time units
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Three cases, and the middle one is easy to collapse by mistake:
 *
 *   blend == 0                    -> current frame's time alone
 *   sequences differ, or the
 *   frame pair is not ascending   -> current frame's time PLUS the blend
 *   otherwise                     -> linear interpolation between the two
 *                                    sequences' frame times by the blend
 *
 * The second case adds the raw blend fraction to a scaled time, which is
 * dimensionally odd but is what retail does -- the blend is being used as a
 * sub-frame offset there rather than as a weight. Reproduced rather than
 * normalised.
 *
 * Which record supplies the time depends on +0x42 being 0xFF, the same "no
 * sequence" sentinel mobyAnimRefreshFramePointers uses: 0xFF selects the secondary
 * pointer at +0x5c instead of the primary at +0x58.
 */
float mobyAnimGetScaledFrameTime_Metropolis(Moby *m)
{
    unsigned char *p = (unsigned char *)m;
    unsigned char *primary;
    float blend = *(float *)(p + 0x44);

    primary = (p[0x42] == 0xFF) ? *(unsigned char **)(p + 0x5C)
                                : *(unsigned char **)(p + 0x58);

    if (blend == 0.0f) {
        return (float)*(short *)(primary + 0x04) * FRAME_TIME_UNIT;
    }

    if (p[0x42] == p[0x43] && p[0x41] < p[0x40]) {
        unsigned char *secondary = *(unsigned char **)(p + 0x5C);
        float a = (float)*(short *)(primary + 0x04) * (1.0f - blend);
        float b = (float)*(short *)(secondary + 0x04) * blend;

        return (a + b) * FRAME_TIME_UNIT;
    }

    return (float)*(short *)(primary + 0x04) * FRAME_TIME_UNIT + blend;
}

/* mobyAnimSetSequenceImmediate  44 instructions
 * contract : (Moby *m, int sequence, int frame) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Snaps to a sequence and frame with no blend, then refreshes everything derived.
 *
 * The frame is clamped **three times**, against two different reads of the same
 * count, and the three are not redundant:
 *
 *   1. `frame` itself is clamped to `count - 1` on entry
 *   2. the NEXT frame (+0x41 = frame + 1) is clamped to `count - 1`
 *   3. after the class pointer is re-read, +0x41 is zeroed if it is not below the
 *      count -- i.e. it wraps to the start rather than sticking at the end
 *
 * Step 3 re-reads `pClass` and the sequence record from memory, so a class swap
 * between steps would be observed. Collapsing the three into one clamp changes
 * end-of-sequence behaviour from wrapping to sticking.
 *
 * Also clears bit 1 of +0x60 and caches the first frame's time at +0x4c, both after
 * the pointer refresh so they see the new sequence.
 */
void mobyAnimSetSequenceImmediate_Metropolis(Moby *m, int sequence, int frame)
{
    unsigned char *p = (unsigned char *)m;
    unsigned char **seqTable;
    unsigned char *rec;
    int count;

    seqTable = (unsigned char **)((char *)m->pClass + 0x48 + sequence * 4);
    rec = *seqTable;
    count = rec[0x10];

    p[0x42] = (unsigned char)sequence;
    p[0x40] = (unsigned char)((frame < count) ? frame : count - 1);
    p[0x41] = (unsigned char)(p[0x40] + 1);

    rec = *seqTable;
    if (rec[0x10] - 1 < p[0x41]) {
        p[0x41] = (unsigned char)(rec[0x10] - 1);
    }

    p[0x43] = (unsigned char)sequence;
    *(int *)(p + 0x44) = 0;

    rec = *(unsigned char **)((char *)m->pClass + sequence * 4 + 0x48);
    if (!(p[0x41] < rec[0x10])) {
        p[0x41] = 0;
    }

    mobyAnimRefreshFramePointers_Metropolis(m);

    *(float *)(p + 0x4C) = **(float **)(p + 0x58);
    p[0x60] &= (unsigned char)~0x02;

    rec = *(unsigned char **)((char *)m->pClass + sequence * 4 + 0x48);
    p[0x6C] = rec[0x11];
}

/* mobyStartColorPulse  44 instructions
 * contract : (Moby *m, void *pulse) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Starting a pulse that is already running does NOT restart it -- it **rescales the
 * remaining time** into the new duration:
 *
 *     remaining = remaining * newDuration / oldDuration
 *
 * clamped to at least 1 so a shortening pulse cannot land on zero and appear
 * finished. The clamp tests the low 16 bits as a signed short, which is why it is a
 * shift-and-compare rather than a plain test.
 *
 * Only when no pulse is running does it capture the moby's current colour into
 * +0x04..+0x06. So the captured base colour survives retriggering, which is what
 * keeps a repeatedly-pulsed moby from drifting toward its pulse colour.
 *
 * Note the byte order of the capture: red to +0x04, green to +0x05, blue to +0x06,
 * but written in the order red, blue, green. Scheduling, not meaning.
 */
void mobyStartColorPulse_Metropolis(Moby *m, void *pulse)
{
    unsigned char *q = (unsigned char *)pulse;
    short remaining = *(short *)(q + 0x00);
    unsigned short newDuration;

    if (remaining != 0 && *(short *)(q + 0x02) == 0) {
        return;
    }

    newDuration = *(unsigned short *)(q + 0x0C);
    *(short *)(q + 0x02) = 0;
    *(short *)(q + 0x00) = (short)newDuration;

    if (remaining != 0) {
        short oldDuration = *(short *)(q + 0x0E);
        int scaled = (int)((float)(short)newDuration
                           * ((float)remaining / (float)oldDuration));

        *(short *)(q + 0x00) = (short)scaled;
        if ((short)scaled <= 0) {
            *(short *)(q + 0x00) = 1;
        }
    } else {
        unsigned int r, g, b;

        mobyGetColorRgb_Metropolis(m, &r, &g, &b);
        q[0x04] = (unsigned char)r;
        q[0x06] = (unsigned char)b;
        q[0x05] = (unsigned char)g;
    }
}

extern int vaCollLineFix_Metropolis(float *from, float *to, int mask, Moby *self, int flags);
extern int vaCollHotspot_Metropolis(void);

/* mobyColorPulseResetMaskState  34 instructions
 * contract : (Moby *m, void *pulse) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Resets the pulse's surface index at +0x3a -- the value
 * mobyColorPulseMaskAllowsCurrentBit later shifts its mask by -- to -1, then tries
 * two different ways to find a real one.
 *
 * Setting -1 FIRST matters: every early return leaves it at -1, and -1 is exactly
 * the value the mask reader treats as "no bit". So the failure state is established
 * before anything can fail.
 *
 * The fast path uses the pVar's linked object at +0x1c when the moby is within
 * 0.5 of its +0x90 height, taking a precomputed index from +0xd8. Otherwise it
 * casts a short vertical probe -- from position with Z raised 1.0 down to Z lowered
 * 0.5 -- through vaCollLineFix and asks vaCollHotspot for the surface.
 *
 * The probe endpoints are built by copying `position` as a quadword to two stack
 * slots and then adjusting one component of each, which is why the same `lq` value
 * is stored twice before either is touched.
 */
void mobyColorPulseResetMaskState_Metropolis(Moby *m, void *pulse)
{
    unsigned char *q = (unsigned char *)pulse;
    unsigned char *linked;

    *(short *)(q + 0x3A) = -1;
    if (q[0x49] == 0) {
        return;
    }

    linked = *(unsigned char **)((char *)m->pVar + 0x1C);
    if (linked != 0) {
        if (*(float *)((char *)m + 0x18) - *(float *)(linked + 0x90) < 0.5f) {
            *(short *)(q + 0x3A) = (short)*(unsigned short *)(linked + 0xD8);
        }
        return;
    }

    {
        float from[4];
        float to[4];

        from[0] = m->position[0]; from[1] = m->position[1];
        from[2] = m->position[2]; from[3] = m->position[3];
        to[0] = from[0]; to[1] = from[1]; to[2] = from[2]; to[3] = from[3];

        from[2] += 1.0f;
        to[2]   -= 0.5f;

        if (vaCollLineFix_Metropolis(from, to, 0x1F, m, 0) == 0) {
            return;
        }
        *(short *)(q + 0x3A) = (short)vaCollHotspot_Metropolis();
    }
}

/* Two pairs of destination arrays, selected by the second argument. */
extern void **g_mobyBoundFuncMapA;      /* 0x26e1c0 */
extern unsigned char g_mobyBoundIndexA[];  /* 0x26e580 */
extern void **g_mobyBoundFuncMapB;      /* 0x270850 */
extern unsigned char g_mobyBoundIndexB[];  /* 0x270a50 */
extern int g_mobyBoundCountA;   /* 0x2485c0 */
extern int g_mobyBoundCountB;   /* 0x2485c4 */
extern unsigned int g_mobyClassIndex[];    /* 0x3bb100, 12-byte records */

/* mobyBindFunctionMapForOClass  46 instructions
 * contract : (int oClass, int which) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## This independently confirms the class-table geometry
 *
 * The function derives a table index with the exact-division idiom:
 *
 *     (record[+0x08] - 0x3bb778) * 0x38E38E39 >> 2
 *
 * 0x38E38E39 is the modular inverse of 9, so multiply-by-inverse then shift-by-2 is
 * a division by **36**. That is the same trick guberFamily5InitInstance used for
 * /72, and it settles two things the earlier read of this region inferred:
 *
 *   - the function tables begin at **0x3bb778**, exactly where the 12-byte class
 *     index ends
 *   - their stride is **36 bytes**, i.e. 9 slots
 *
 * Both were derived earlier from where `mobyGetDamagerFromUid90`'s address happened
 * to appear. Here the compiler states them outright, in the divisor it chose.
 *
 * The search reuses the same 12-byte walk as mobyHasFunctionMapForOClass but keeps
 * a running index, and its not-found case falls through to index 0 rather than
 * bailing -- so an unknown oClass binds the first class's map.
 */
void mobyBindFunctionMapForOClass_Metropolis(int oClass, int which)
{
    unsigned int *record = g_mobyClassIndex;
    int index = 0;

    if ((int)record[0] != -1 && (int)record[0] != oClass) {
        record += 3;
        while ((int)record[0] != -1 && (int)record[0] != oClass) {
            index++;
            record += 3;
        }
        index++;
    }

    {
        unsigned int *entry = g_mobyClassIndex + (unsigned int)index * 3;
        void *funcs = (void *)entry[1];
        unsigned int slot = (unsigned int)((char *)(unsigned int *)entry[2]
                                           - (char *)0x3BB778) / 36;

        if (which != 0) {
            g_mobyBoundFuncMapB[g_mobyBoundCountB] = funcs;
            g_mobyBoundIndexB[g_mobyBoundCountB] = (unsigned char)slot;
        } else {
            g_mobyBoundFuncMapA[g_mobyBoundCountA] = funcs;
            g_mobyBoundIndexA[g_mobyBoundCountA] = (unsigned char)slot;
        }
    }
}
