/* Recovered direct-call package install and GS texture-packet build (Task 16, unnamed
 * recovered-call tier -- not linked). Brief: .agents/tasks/16_unnamed_directcall_tier.md */
#include "uya_overlay_types.h"

typedef struct Task16QuadWord {
    unsigned long long lo;
    unsigned long long hi;
} Task16QuadWord;

extern int  g_packageInstallCounter;      /* 0x248fa0 -- read as word, byte and halfword */
extern unsigned char  g_installByteTable[];   /* 0x2b6f00, stride 1  */
extern unsigned short g_installHalfTable[];   /* 0x2b6e00, stride 2  */
extern void          *g_installPtrTable[];    /* 0x2b6c00, stride 4  */
extern int            g_installScaledTable[]; /* 0x2bdf00, stride 4  */
extern unsigned char  g_installQuadTable[];   /* 0x2ce300, stride 16 */
extern unsigned char  g_gsFallbackWords[];    /* 0x264d00, 8-byte entries */
extern int            g_texEnvWord;           /* 0x1fc5f0 */

#define P_TABLE_COUNTS 0x000C   /* three bytes: entry counts for the three sections */
#define P_FLAG_0D      0x000D
#define P_FLAG_0E      0x000E
#define P_PACKET_COUNT 0x000F
#define P_CLAMP_A      0x0014
#define P_CLAMP_B      0x0018
#define P_PACKET_BASE  0x001C
#define P_HANDLE       0x0020
#define P_SEQ          0x003E   /* short */
#define P_INDEX        0x0046   /* short */
#define P_TAIL_PTR     0x0034
#define P_ZERO_30      0x0030
#define P_SCALE_SRC    0x0048

#define PACKET_STRIDE  0x50

/* metropolisRecoveredDirectCall_00460908  980 bytes / 245 instructions
 * proposed : levelPackageInstallAndBuildGsPackets  == metropolisRecoveredDirectCall_00460908 0x460908
 * evidence : sole caller `levelLoadInstallRuntimePackage`; it registers the package in four
 *            parallel side tables, relocates three pointer sections, and emits one 80-byte GS
 *            packet per entry.
 * contract : (unsigned char *package, void *b, const void *quadSource, int index) -> void
 * confidence: medium
 * matchable: NO -- hand-written assembly (`plzcw`, an MMI instruction)
 * risks    : the bit layout below is transcribed operation by operation from the assembly, **not**
 *            interpreted against a GS register reference. Field *positions* are faithful; the
 *            names I have not attempted. `b` (`$5`/`$22`) selects which of two packet forms is
 *            emitted and is otherwise only used as a table base.
 *
 * ## `plzcw` IS AN MMI INSTRUCTION, AND THE SCANNER CANNOT SEE IT
 *
 *     plzcw $3,$3        ; 0x460b34
 *     plzcw $7,$7        ; 0x460b60
 *
 * Parallel leading-zero-count-word. Task 13 catalogues MMI (`pmaxw`, `pcpyld`, `por`, `psubw`) as
 * a hand-written assembly tell, and records that **MMI detection is a documented gap in
 * `scan_untranslatable.py`** -- its `VU` and `COP0` regexes do not cover it.
 *
 * That gap matters here concretely: the bulk decline pass (batch 22 of this task) classified this
 * function as "reconstructable" because it contains no VU/COP2 marker. It is reconstructable --
 * MMI is not an architectural decline, C can express a leading-zero count -- but it is **not
 * matchable**, and nothing in the tooling would have told anyone that.
 *
 * Both `plzcw` results are used as `30 - lzc`, the standard log2-of-a-texture-dimension trick.
 *
 * ## FOUR PARALLEL SIDE TABLES FROM ONE COUNTER, READ AT THREE WIDTHS
 *
 *     lw  $10,-28576($10)      ; 0x248fa0 as a WORD     -> indexes three tables
 *     lbu $11,-28576($11)      ; the same address as a BYTE
 *     lhu $2,-28576($2)        ; and as a HALFWORD      -> package[+0x46]
 *
 * One global, three load widths, in one prologue. The byte goes to `0x2b6f00 + index`, the
 * halfword into the package, and the word (pre-increment) indexes `0x2b6e00` (stride 2),
 * `0x2b6c00` (stride 4) and `0x2bdf00` (stride 4). Then the word is incremented and stored back.
 *
 * Same three-width pattern as `rocketTubeReleaseSlot` (batch 13), but on a global rather than a
 * pvar field, and here the widths address *different* tables rather than the same value.
 *
 * ## A SECOND RELOCATION PASS, RICHER THAN BATCH 3's
 *
 *     for (i = 0; i < 3; i++) {
 *         if (!package[i * 4]) break;
 *         package[i * 4] += package;
 *         if (!package[12 + i]) break;
 *         for (j = 0; j < package[12 + i]; j++)
 *             entry[j * 16] += entry_base;
 *     }
 *
 * `levelRelocateRuntimePackageTables` (batch 3) rebases three sections of one table. This rebases
 * three *sections* and then each section's entries, with the per-section count held in a byte at
 * `package[+0x0c + i]`. Both use the same in-place `ptr += base` shape and neither is idempotent.
 *
 * Note both inner and outer loops `break` rather than `continue` on a zero -- a missing section
 * stops the walk, so sections are ordered and a hole truncates the rest.
 *
 * ## Two defaulting stores through annulled slots
 *
 *     if (!package[+0x0d]) package[+0x14] = 8190.0f;   /- 0x45fff000 -/
 *     if (!package[+0x0e]) package[+0x18] = 8192.0f;   /- 0x46000000 -/
 *
 * Both are `bnezl` with the *next* guard's load in the annulled slot, so the second flag is
 * fetched during the first test. Clamp limits, one just under a power of two and one exactly on
 * it.
 *
 * ## THE PACKET LOOP EMITS ONE OF TWO 80-BYTE FORMS
 *
 * Guarded by `package[+0x0f]`, iterating `$15` (the rebased `package[+0x1c]`) by `0x50`:
 *
 *   - **`b` non-null**: four 64-bit words assembled from a 16-byte descriptor at
 *     `b + entry * 16`, with `0x1300000` and `0x40000000` folded in, `0x8000000000000000` set on
 *     the first word and `0x8000 << 39` on the third. This is the branch containing both `plzcw`
 *     calls.
 *   - **`b` null**: three 64-bit words copied straight from `0x264d00 + entry * 24` and one
 *     assembled, with the copied middle word masked `& 0x1c` before being merged.
 *
 * Both forms write `+0x00`, `+0x10`, `+0x20`, `+0x30` of the 80-byte slot and leave `+0x40`
 * untouched. The C below follows the assembly's operation order exactly rather than grouping by
 * destination word.
 */
void levelPackageInstallAndBuildGsPackets_Metropolis(unsigned char *package, unsigned char *b,
                                                     const void *quadSource, int index)
{
    int counter = g_packageInstallCounter;
    unsigned char *slot;
    unsigned char *descriptors;
    int i;
    int j;
    int n;

    g_installByteTable[index] = (unsigned char)counter;
    g_installHalfTable[counter] = (unsigned short)index;
    g_installPtrTable[counter] = package;
    g_installScaledTable[counter] =
        (int)(*(float *)(package + P_SCALE_SRC) * 1024.0f);
    *(short *)(package + P_INDEX) = (short)counter;
    g_packageInstallCounter = counter + 1;

    *(int *)(package + P_HANDLE) = -1;
    *(short *)(package + P_SEQ) = 0;

    for (i = 0; i < 3; i++) {
        if (*(int *)(package + i * 4) == 0) {
            break;
        }
        *(unsigned char **)(package + i * 4) =
            *(unsigned char **)(package + i * 4) + (int)(long)package;
        n = package[P_TABLE_COUNTS + i];
        if (n == 0) {
            break;
        }
        {
            unsigned char *entries = *(unsigned char **)(package + i * 4);

            for (j = 0; j < n; j++) {
                *(unsigned char **)(entries + j * 16) =
                    *(unsigned char **)(entries + j * 16) + (int)(long)entries;
            }
        }
    }

    if (package[P_FLAG_0D] == 0) {
        *(float *)(package + P_CLAMP_A) = 8190.0f;
    }
    if (package[P_FLAG_0E] == 0) {
        *(float *)(package + P_CLAMP_B) = 8192.0f;
    }

    *(int *)(package + P_ZERO_30) = 0;
    *(unsigned char **)(package + P_TAIL_PTR) =
        *(unsigned char **)(package + P_TAIL_PTR) + (int)(long)package;
    *(unsigned char **)(package + P_PACKET_BASE) =
        *(unsigned char **)(package + P_PACKET_BASE) + (int)(long)package;

    descriptors = g_installQuadTable + g_installByteTable[index] * 16;
    *(Task16QuadWord *)descriptors = *(const Task16QuadWord *)quadSource;

    slot = *(unsigned char **)(package + P_PACKET_BASE);
    for (i = 0; i < package[P_PACKET_COUNT]; i++) {
        unsigned int entry = descriptors[i];
        unsigned long long w0;
        unsigned long long w1;
        unsigned long long w2;
        unsigned long long w3;
        unsigned int f10 = *(unsigned int *)(slot + 0x10);
        unsigned int f14 = *(unsigned int *)(slot + 0x14);
        unsigned int f30 = *(unsigned int *)(slot + 0x30);
        unsigned int f34 = *(unsigned int *)(slot + 0x34);

        if (b != 0) {
            unsigned char *d = b + entry * 16;
            int raw = (int)((unsigned int)*(unsigned short *)(d + 4) << 16);
            int env = g_texEnvWord >> 8;
            int hiA = raw >> 22;
            int hiB = raw >> 23;
            int lzA = 30 - __builtin_clrsb(raw >> 16);
            int lzB = 30 - __builtin_clrsb((int)*(short *)(d + 6));
            int selA = (0 < hiA) ? hiA : 1;
            int selB = (0 < hiB) ? hiB : 1;

            w0 = ((unsigned long long)lzA << 26) | 0x1300000ULL;
            w0 |= (unsigned long long)selA << 14;
            w0 |= (unsigned long long)lzB << 30;
            w0 |= (((unsigned long long)(*(short *)(d + 10) + env) << 37) | 0x40000000ULL);
            w0 |= 0x8000000000000000ULL;

            w1 = ((unsigned long long)(*(short *)(d + 8) - 1) << 2)
               | (((unsigned long long)f14 << 6) | 32ULL)
               | ((unsigned long long)f10 << 32);

            w2 = ((unsigned long long)selB << 14)
               | ((unsigned long long)(*(short *)(d + 12) + env) << 20)
               | (((unsigned long long)(*(short *)(d + 14) + env) << 40) | 0x40000000ULL)
               | ((unsigned long long)0x8000ULL << 39);

            w3 = ((unsigned long long)f30 | ((unsigned long long)f34 << 2))
               | ((unsigned long long)entry << 24);
        } else {
            unsigned char *base = g_gsFallbackWords + entry * 24;
            unsigned long long mid = *(unsigned long long *)(g_gsFallbackWords + (entry * 3 + 1) * 8);

            w0 = *(unsigned long long *)base;
            w1 = (mid & 0x1CULL)
               | (((unsigned long long)f14 << 6) | 32ULL)
               | ((unsigned long long)f10 << 32);
            w2 = *(unsigned long long *)(g_gsFallbackWords + (entry * 3 + 2) * 8);
            w3 = ((unsigned long long)f30 | ((unsigned long long)f34 << 2))
               | ((unsigned long long)entry << 24);
        }

        *(unsigned long long *)(slot + 0x00) = w0;
        *(unsigned long long *)(slot + 0x10) = w1;
        *(unsigned long long *)(slot + 0x20) = w2;
        *(unsigned long long *)(slot + 0x30) = w3;

        slot += PACKET_STRIDE;
    }
}
