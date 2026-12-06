/* shelf-compile-profile: g8_o1_opt_stack */

#include "uya_overlay_types.h"
/* StreamScratch -- semantic reconstruction (Task 13, stream cluster).
 *
 * SEMANTIC, NOT BYTE-EXACT. Not linked. See .agents/tasks/13_semantic_reconstruction.md.
 *
 * A mode-driven staging buffer sitting between the DMA ring and the decoder.
 * Layout constrained by Init (13 field stores), Reset (8) and HasEnoughBuffered
 * (3), which agree with each other: every offset Reset clears is one Init also
 * clears, and the two fields Init sets from arguments are exactly the two Reset
 * leaves alone.
 *
 * DMA-driving members originally excluded from this file have since been reconstructed in
 * focused companion shelves, with their transfer contracts and remaining platform risks stated
 * beside each implementation.
 */

typedef struct StreamScratch {
    int state;               /* +0x00  [inferred] zeroed by Init and Reset      */
    int mode;                /* +0x04  [inferred] Init's 4th argument; 2, 3, 4  */
    char unk_08[0x28];       /* +0x08                                            */
    int unk_30;              /* +0x30  [inferred] zeroed by Init and Reset      */
    void *source;            /* +0x34  [inferred] Init's 2nd argument           */
    int unk_38;              /* +0x38  [inferred] zeroed by both                */
    int unk_3c;              /* +0x3c  [inferred] zeroed by both                */
    int unk_40;              /* +0x40  [inferred] Init's 3rd argument           */
    int unk_44;              /* +0x44  [inferred] zeroed by both                */
    int handle;              /* +0x48  [inferred] result of func_194DB8         */
    int threshold;           /* +0x4c  [inferred] mode-dependent, see below     */
    int buffered;            /* +0x50  [inferred] compared against threshold    */
    char unk_54[0x4];        /* +0x54                                            */
    int unk_58;              /* +0x58  [inferred] zeroed by both                */
    int unk_5c;              /* +0x5c  [inferred] zeroed by both                */
} StreamScratch;             /* extends to at least +0x60 -- PumpMode3 reads it */

extern int  streamScratchAlloc(int size, int a, int b, int c, int mode, int e); /* func_194DB8 */
extern void streamScratchFree(StreamScratch *s);                                /* func_194DF8 */

/* streamScratchInit  38 instructions
 * contract : (scratch, void *source, int a3, int mode) -> int, nonzero on success
 * confidence: high -- every store and both branches accounted for
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none directly; the buffer it allocates is later used for DMA
 * note     : the threshold at +0x4c is chosen by mode --
 *              mode 2 -> 0x6000, mode 3 -> 0x400, anything else -> 0xC000.
 *            Reconstructing that needed care: the 0xC000 sits in the delay slot
 *            of the mode==3 test, so it is assigned unconditionally and then
 *            overwritten by 0x400 when the branch falls through. Reading the
 *            delay slot as part of the taken path only would inverse it.
 * returns  : success is `allocation >= 0`, not `!= 0`.
 */

extern int streamScratchInit_Metropolis(StreamScratch *s, void *source, int a3, int mode);
extern int streamScratchHasEnoughBuffered_Metropolis(StreamScratch *s);

void streamScratchReset_Metropolis(StreamScratch *s)
{
    streamScratchFree(s);

    s->unk_5c = 0;
    s->state = 0;
    s->unk_30 = 0;
    s->unk_38 = 0;
    s->unk_3c = 0;
    s->unk_44 = 0;
    s->buffered = 0;
    s->unk_58 = 0;
}
