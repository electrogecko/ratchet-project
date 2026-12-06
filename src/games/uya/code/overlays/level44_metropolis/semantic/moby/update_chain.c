/* Moby update chain, anim frame pointers and sequence config (Task 13, semantic
 * reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern Moby *mobyBuildActiveUpdateChainVu_Metropolis(void *arg);
extern void mobyAnimTickMain_Metropolis(Moby *m);
extern void mobyRefreshTransformBoundsAndGrid_Metropolis(Moby *m);

extern Moby *g_mobyActiveUpdateChain;   /* %gp_rel 0x1dcd58 */
extern unsigned char g_mobyUpdateChainSeed[];   /* 0x2485ec */

/* modeBits gates, all read from +0x34 during the chain walk. Each bit SKIPS its
 * stage rather than enabling it, so a zeroed modeBits runs everything. */
#define MOBY_MODE_SKIP_ANIM   0x40
#define MOBY_MODE_SKIP_UPDATE 0x02
#define MOBY_MODE_SKIP_BOUNDS 0x04

/* mobyDispatchBuiltActiveUpdateChain  30 instructions
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The per-frame moby update. Builds a chain, publishes it to a global, then walks
 * it running three stages per moby, each skippable by its own `modeBits` bit.
 *
 * Two things worth keeping:
 *
 * The chain is threaded through **+0x28**, which horizon names `pChain`. That
 * confirms the field from the use side -- it is the update chain, not a generic
 * sibling link.
 *
 * `state` at +0x20 is read with `lb`, **signed**, and a negative value skips the
 * moby entirely without running any stage. Since the targeting cluster showed 0xFE
 * and 0xFD are "dead" sentinels, and both are negative as signed bytes, the sign
 * test is how a dead moby is cheaply excluded. Reading +0x20 as unsigned here would
 * run every stage on dead mobies.
 *
 * The chain builder is declined (VU/COP2) and is called as an extern.
 */
void mobyDispatchBuiltActiveUpdateChain_Metropolis(void)
{
    Moby *m = mobyBuildActiveUpdateChainVu_Metropolis(g_mobyUpdateChainSeed);

    g_mobyActiveUpdateChain = m;
    if (m == 0) {
        return;
    }

    while (m != 0) {
        if (*(signed char *)((char *)m + 0x20) >= 0) {
            void (*update)(Moby *);

            if (!(m->modeBits & MOBY_MODE_SKIP_ANIM)) {
                mobyAnimTickMain_Metropolis(m);
            }

            update = (void (*)(Moby *))m->pUpdate;
            if (update != 0 && !(m->modeBits & MOBY_MODE_SKIP_UPDATE)) {
                update(m);
            }

            if (!(m->modeBits & MOBY_MODE_SKIP_BOUNDS)) {
                mobyRefreshTransformBoundsAndGrid_Metropolis(m);
            }
        }
        m = m->pChain;
    }
}

/* Default frame block, indexed by the frame byte shifted left 11 -- so 2 KB per
 * entry. Used only on the "no sequence" path below. */
extern unsigned char g_mobyDefaultFrameBlocks[];   /* 0x2657c0 */

/* Animation indices live in four adjacent bytes. 0xFF means "none", the same
 * sentinel mobyAnimLayerStartDirect writes into a layer's source fields. */
#define MOBY_ANIM_FRAME_A 0x40
#define MOBY_ANIM_FRAME_B 0x41
#define MOBY_ANIM_SEQ_A   0x42
#define MOBY_ANIM_SEQ_B   0x43

/* mobyAnimRefreshFramePointers  38 instructions
 * contract : (Moby *m) -> void
 * confidence: high on the instructions
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : it writes a byte to +0x6e, which horizon names `shadow`. The value
 *            comes from animation data (+0x12 of a frame record), so either
 *            horizon's name is wrong for this game or that byte genuinely is a
 *            shadow index carried in the animation. Recorded as a conflict; not
 *            renamed in the shared header on one writer.
 *
 * Recaches four derived values from the class's sequence tables, so the rest of the
 * animation code can read pointers instead of re-walking indices every frame.
 *
 * The primary sequence at +0x42 has a "none" path: when it is 0xFF, +0x58 points
 * into a default frame block indexed by the frame byte, +0x6c takes 0xFF and +0x6e
 * is zeroed. So 0xFF is not merely absent -- it selects a fallback.
 *
 * The secondary pair (+0x43 / +0x41) has no such path and is resolved
 * unconditionally at the end, which is why it sits outside the branch.
 */
void mobyAnimRefreshFramePointers_Metropolis(Moby *m)
{
    unsigned char *p = (unsigned char *)m;
    unsigned char **seqTable;
    unsigned char *rec;

    if (p[MOBY_ANIM_SEQ_A] == 0xFF) {
        p[0x6C] = 0xFF;
        p[0x6E] = 0;
        *(void **)(p + 0x58) = g_mobyDefaultFrameBlocks
                             + ((unsigned int)p[MOBY_ANIM_FRAME_A] << 11);
    } else {
        seqTable = (unsigned char **)((char *)m->pClass + 0x48);

        rec = seqTable[p[MOBY_ANIM_SEQ_A]] + (unsigned int)p[MOBY_ANIM_FRAME_A] * 4;
        *(void **)(p + 0x58) = *(void **)(rec + 0x1C);

        p[0x6E] = seqTable[p[MOBY_ANIM_SEQ_A]][0x12];
        p[0x6C] = seqTable[p[MOBY_ANIM_SEQ_A]][0x11];
    }

    {
        unsigned char **t = (unsigned char **)((char *)m->pClass
                                               + (unsigned int)p[MOBY_ANIM_SEQ_B] * 4
                                               + 0x48);
        unsigned char *r = *t + (unsigned int)p[MOBY_ANIM_FRAME_B] * 4;

        *(void **)(p + 0x5C) = *(void **)(r + 0x1C);
    }
}

/* mobyLoadSequenceDamagePulseConfig  35 instructions
 * contract : (Moby *m, int seqIndex, float *out0, float *out1, float *out2,
 *             float *out3, float *out4, float *out5, float *out6,
 *             unsigned char *outFlag) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : ten arguments -- four in $a0..$a3, four more in $t0..$t3, and two read
 *            from the stack at sp+0x0 and sp+0x8. The EE ABI passes eight integer
 *            arguments in registers, so arguments nine and ten spill. Getting this
 *            arity wrong shifts every output pointer.
 *
 * ## The constants are frame-rate conversions
 *
 * Two literals multiply the stored values:
 *
 *   0x3C888889 = 1/60      applied to +0x08 and +0x0c
 *   0x3991A2B4 = 1/3600    applied to +0x10, +0x14 and +0x04
 *
 * 1/60 converts a per-second rate to per-frame at 60 Hz; 1/3600 is 1/60 squared,
 * which is the per-frame conversion for an acceleration. So the config is authored
 * in seconds and consumed in frames, and the two groups are velocities and
 * accelerations respectively.
 *
 * +0x18 and +0x1c are copied unscaled, so they are already frame-relative or
 * dimensionless.
 *
 * The trailing byte flag is written only when non-zero, so a zero leaves the
 * caller's variable untouched rather than clearing it.
 */
void mobyLoadSequenceDamagePulseConfig_Metropolis(Moby *m, int seqIndex,
                                                  float *out0, float *out1,
                                                  float *out2, float *out3,
                                                  float *out4, float *out5,
                                                  float *out6,
                                                  unsigned char *outFlag)
{
    unsigned char *entry = (unsigned char *)m->pClass + (unsigned int)seqIndex * 4;
    unsigned char *cfg = *(unsigned char **)(*(unsigned char **)(entry + 0x48) + 0x14);

    if (cfg == 0) {
        return;
    }

    *out0 = *(float *)(cfg + 0x08) * (1.0f / 60.0f);
    *out1 = *(float *)(cfg + 0x0C) * (1.0f / 60.0f);
    *out2 = *(float *)(cfg + 0x10) * (1.0f / 3600.0f);
    *out3 = *(float *)(cfg + 0x14) * (1.0f / 3600.0f);
    *out4 = *(float *)(cfg + 0x04) * (1.0f / 3600.0f);
    *out5 = *(float *)(cfg + 0x18);
    *out6 = *(float *)(cfg + 0x1C);

    if (cfg[1] != 0) {
        *outFlag = cfg[1];
    }
}
