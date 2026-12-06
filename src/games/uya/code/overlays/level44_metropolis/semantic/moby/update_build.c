/* Moby update chain construction and dispatch (Task 13, semantic reconstruction --
 * not linked). */
#include "uya_overlay_types.h"

extern void mobyAnimTickMain_Metropolis(Moby *m);
extern void mobyRefreshTransformBoundsAndGrid_Metropolis(Moby *m);

extern Moby *g_mobyPoolStart;          /* 0x2485dc */
extern Moby *g_mobyActiveChainRead;    /* 0x2485e8 -- read by the dispatch half */
extern Moby *g_mobyActiveChainWrite;   /* %gp_rel 0x1dcd58 -- written by the build half */
extern int g_mobyChainScratch;         /* 0x28eee0 */

#define MOBY_STATE_END   0xFF   /* pool terminator, distinct from the 0xFE/0xFD dead pair */
#define MOBY_STATE_DEAD  0x80   /* bit 7 -- excluded from the chain */
#define MOBY_MODE_SKIP_CHAIN  0x02
#define MOBY_MODE_SKIP_ANIM   0x40
#define MOBY_MODE_SKIP_BOUNDS 0x04

/* mobyBuildAndDispatchActiveUpdateChain  ~65 instructions
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The non-VU counterpart to mobyDispatchBuiltActiveUpdateChain, which delegates
 * chain construction to `mobyBuildActiveUpdateChainVu`. This one builds the chain
 * itself with a linear scan, then runs the identical three-stage dispatch.
 *
 * ## 0xFF at +0x20 is a pool terminator, not a dead marker
 *
 * The scan stops at the first moby whose state byte is exactly 0xFF, which is a
 * third meaning for that field alongside 0xFE/0xFD ("dead", from the targeting
 * cluster) and the negative-means-skip test the dispatch loop uses. Three
 * conventions on one byte, and the scan's stop condition is equality with 0xFF
 * specifically -- a signed test would stop at the first dead moby instead and
 * truncate the chain.
 *
 * ## Chaining and skipping use different fields
 *
 * A moby joins the chain unless bit 7 of its state is set, or bit 1 of modeBits is.
 * Once chained, the dispatch stages are gated by *different* modeBits bits (0x40
 * anim, 0x02 update, 0x04 bounds) -- so 0x02 both excludes a moby from the chain
 * here and suppresses its update callback there. The same bit doing both is why a
 * moby with 0x02 set is never reached at all rather than reached and skipped.
 *
 * ## A fourth absolute/gp-relative pair
 *
 * The chain head is written to `%gp_rel 0x1dcd58` and read back from `0x2485e8`,
 * which the function zeroes on entry. Those are different addresses -- the same
 * shape as mobyRefreshReusableDynamicSlotCount, mobyRegisterClassRecord and the DMA
 * flush pair, verified earlier not to be a symbolisation artifact.
 *
 * Taken at face value the dispatch loop below never runs, since it reads a variable
 * nothing in this function writes. Reproduced exactly rather than "corrected" to
 * read the one that was written: four instances make this a convention whose
 * purpose is not yet understood, and guessing at it here would bury the evidence.
 */
void mobyBuildAndDispatchActiveUpdateChain_Metropolis(void)
{
    Moby *scan = g_mobyPoolStart;
    Moby *prev = 0;
    Moby *m;

    g_mobyChainScratch = 0;
    g_mobyActiveChainRead = 0;

    while (*((unsigned char *)scan + 0x20) != MOBY_STATE_END) {
        unsigned char state = *((unsigned char *)scan + 0x20);

        if (!(state & MOBY_STATE_DEAD)
            && !(scan->modeBits & MOBY_MODE_SKIP_CHAIN)) {
            if (prev == 0) {
                g_mobyActiveChainWrite = scan;   /* see note: not the read side */
            } else {
                prev->pChain = scan;
            }
            prev = scan;
        }
        scan = (Moby *)((char *)scan + 0x100);
    }

    if (prev != 0) {
        prev->pChain = 0;
    }

    m = g_mobyActiveChainRead;
    while (m != 0) {
        if (*(signed char *)((char *)m + 0x20) >= 0) {
            void (*update)(Moby *);

            if (!(m->modeBits & MOBY_MODE_SKIP_ANIM)) {
                mobyAnimTickMain_Metropolis(m);
            }
            update = (void (*)(Moby *))m->pUpdate;
            if (update != 0 && !(m->modeBits & MOBY_MODE_SKIP_CHAIN)) {
                update(m);
            }
            if (!(m->modeBits & MOBY_MODE_SKIP_BOUNDS)) {
                mobyRefreshTransformBoundsAndGrid_Metropolis(m);
            }
        }
        m = m->pChain;
    }
}
