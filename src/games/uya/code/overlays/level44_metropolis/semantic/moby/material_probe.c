/* Moby material register patching and overlay probe lists (Task 13, semantic
 * reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int g_mobyPatchClassList[];    /* 0x2716b0, negative-terminated */
extern void *g_mobyClassRecords[];    /* 0x26de00 */
extern short g_mobyMaterialRegTable[];/* 0x270ef0, 4-byte entries */

/* mobyRenderPatchClassMaterialRegs  54 instructions
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Walks three nested lists patching two 14-bit fields into GS register words.
 *
 * ## Three different terminator conventions, one function
 *
 *   - the class index list ends at the first **negative** entry
 *   - the material list ends when a material's +0x0c goes **negative** (its top bit
 *     doubles as the terminator, which is why +0x0c is masked with 0x7fffffff
 *     before being used as a pointer)
 *   - the per-material byte list ends at **0xFF**
 *
 * Getting any of the three wrong runs off its list. The middle one is the subtle
 * case: the same word is both a link and a flag, so a reconstruction that used it
 * as a pointer without masking would dereference an address with the top bit set,
 * and one that tested it after masking would never terminate.
 *
 * ## The patch is a masked field insert
 *
 * Both +0x30 and +0x40 keep their high bits (`& 0xffffc000`) and take the low 14
 * from the table. A zero table entry means "leave this field alone", tested
 * separately for each of the two, so one can be patched while the other is not.
 *
 * The material record stride is 0x40 and it advances only inside the byte loop, so
 * consecutive bytes patch consecutive material records rather than the same one.
 */
void mobyRenderPatchClassMaterialRegs_Metropolis(void)
{
    int *classEntry;

    if (g_mobyPatchClassList[0] < 0) {
        return;
    }

    for (classEntry = g_mobyPatchClassList; *classEntry >= 0; classEntry++) {
        unsigned char *material =
            *(unsigned char **)((char *)g_mobyClassRecords[*classEntry] + 0x20);

        for (;;) {
            unsigned char *regs = (unsigned char *)
                (*(unsigned int *)(material + 0x0C) & 0x7FFFFFFF);
            unsigned char *code = material;

            if (material[0] != 0xFF) {
                while (*code != 0xFF) {
                    short *pair = &g_mobyMaterialRegTable[*code * 2];

                    if (pair[0] != 0) {
                        *(unsigned int *)(regs + 0x30) =
                            (*(unsigned int *)(regs + 0x30) & 0xFFFFC000u)
                            | (unsigned short)pair[0];
                    }
                    if (pair[1] != 0) {
                        *(unsigned int *)(regs + 0x40) =
                            (*(unsigned int *)(regs + 0x40) & 0xFFFFC000u)
                            | (unsigned short)pair[1];
                    }
                    code++;
                    regs += 0x40;
                }
            }

            if (*(int *)(material + 0x0C) < 0) {
                break;
            }
            material += 0x10;
        }
    }
}

extern void gfxBuildOverlayShapePacketList_Metropolis(void *dst, int size);

extern void *g_mobyOverlayProbeMoby;    /* 0x28edc0 */
extern int g_mobyOverlayProbeSize;      /* 0x28f6e4 */
extern int g_mobyOverlayEnabled;        /* 0x248620 */

/* Scratchpad staging: the builder writes its result at 0x70002000, a count first
 * then 0x30-byte records from 0x70002030. */
#define SPR_PROBE_RESULT ((volatile int *)0x70002000)
#define SPR_PROBE_FIRST  ((unsigned char *)0x70002030)

/* mobyBuildOverlayShapeProbeList  ~55 instructions
 * contract : (Moby *m, void *out) -> int, the number of shapes produced
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Builds an overlay shape list for one moby into scratchpad, then compacts the
 * results into the caller's buffer.
 *
 * ## A null output means "write to scratchpad"
 *
 * `movn` selects between the caller's pointer and 0x70000000 -- if `out` is zero
 * the destination becomes scratchpad itself. So the second argument is optional in
 * the strong sense: the function has a working default, not a null check.
 *
 * ## Two record shapes in one pass
 *
 * Each staged record's first halfword selects how it is consumed: zero copies one
 * quadword and zeroes a second, advancing the source by 0x20; the value 1 copies
 * two quadwords and advances by 0x30. Anything else advances the source without
 * copying and without advancing the destination, so unrecognised records are
 * dropped rather than passed through.
 *
 * The destination advances by 0x20 for both accepted shapes, so the output is a
 * uniform array regardless of which input form produced each entry -- that is the
 * compaction.
 *
 * The count is re-read from scratchpad on every iteration and again at the end,
 * because the builder wrote it there and nothing has cached it.
 */
int mobyBuildOverlayShapeProbeList_Metropolis(Moby *m, void *out)
{
    unsigned char *dst = (out != 0) ? (unsigned char *)out
                                    : (unsigned char *)0x70000000;
    unsigned char *src;
    int i;

    if (m == 0 || m->pClass == 0
        || *((unsigned char *)m->pClass + 0x0F) == 0) {
        return 0;
    }

    g_mobyOverlayProbeMoby = m;
    g_mobyOverlayProbeSize = 0x1000;
    g_mobyOverlayEnabled = 1;

    gfxBuildOverlayShapePacketList_Metropolis((void *)0x70002000, 0x2000);

    if (*SPR_PROBE_RESULT == 0) {
        return 0;
    }

    src = SPR_PROBE_FIRST;
    for (i = 0; i < *SPR_PROBE_RESULT; i++) {
        short kind = *(short *)src;

        if (kind == 0) {
            int k;

            for (k = 0; k < 4; k++) {
                *(int *)(dst + k * 4) = *(int *)(src + 0x10 + k * 4);
                *(int *)(dst + 0x10 + k * 4) = 0;
            }
            src += 0x20;
            dst += 0x20;
        } else if (kind == 1) {
            int k;

            for (k = 0; k < 4; k++) {
                *(int *)(dst + k * 4) = *(int *)(src + 0x10 + k * 4);
                *(int *)(dst + 0x10 + k * 4) = *(int *)(src + 0x20 + k * 4);
            }
            src += 0x30;
            dst += 0x20;
        }
    }
    return *SPR_PROBE_RESULT;
}
