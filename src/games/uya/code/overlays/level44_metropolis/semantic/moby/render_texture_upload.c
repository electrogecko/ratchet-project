/* Moby render texture-upload packet builder (Task 13, semantic reconstruction --
 * not linked). */
#include "uya_overlay_types.h"

typedef struct Task13QwordCopy {
    unsigned long long lo;
    unsigned long long hi;
} Task13QwordCopy;

/* Scratchpad. The selection pass runs entirely in SPR; only the packets it emits
 * and the page table it fills are in main memory. */
#define SPR_LOD_METRIC   0x70003A00u   /* one word per entry, 0x40000000 = absent */
#define SPR_LEVEL_FLAGS  0x70003E00u   /* 256 bytes, one per texture index */
#define LEVEL_FLAGS_SIZE 0x100

extern int g_texEntryCount;            /* %gp_rel 0x480  -> 0x1dcd30 */
extern int g_texIndexCount;            /* %gp_rel 0x48c  -> 0x1dcd3c */
extern unsigned char *g_gifCursor;     /* %gp_rel 0x1010 -> 0x1dd8c0 */
extern unsigned char g_gifPacketTemplate[]; /* %gp_rel -0x3c70 -> 0x1d8c40, 5 qw */

extern int g_texLodReference[];        /* 0x2712f0, one word per entry */
extern int g_texSelectedEntries[];     /* 0x2716b0, -1 terminated */
extern unsigned char g_texEntryMembers[][16]; /* 0x271a70, 0xFF-terminated rows */
extern unsigned short g_texPageSlots[][2];    /* 0x270ef0, {full, half} */
extern int g_texSourceDescriptor[];    /* 0x270af0, {4-bit size, 28-bit address} */

#define LOD_ABSENT      0x40000000
#define FLAG_HALF_ONLY  1              /* reference beats the metric */
#define FLAG_BOTH       3              /* both levels wanted */

#define GS_PAGES        16384          /* 4 MiB of VRAM in 256-byte pages */
#define GS_PAGE_LIMIT   16379          /* the loop stops once past this */

#define PACKET_BYTES    0x70

/* mobyRenderUploadFrameBaseMatrix  172 instructions
 * contract : (unsigned int vramByteAddress) -> unsigned int, the address after the
 *            last page allocated
 * confidence: high on the mechanism; medium on what the two source tables mean
 *            used to splat a packet template, no stack frame and no prologue at all
 *            (it works out of $t8/$t9 and $at, which GCC never leaves live across a
 *            function body).
 * matchable : no -- hand-written. Trapping `add`/`addi`/`sub` throughout, `lq`/`sq`
 *            used to splat a packet template, no stack frame and no prologue at all
 *            (it works out of $t8/$t9 and $at, which GCC never leaves live across a
 *            function body).
 * risks    : the comparison `2 * reference - metric` is reproduced exactly but the
 *            units of the two tables are not established, so "near/far" below is an
 *            inference from the shape of the test, not a reading of the data.
 *
 * MISNOMER: this function builds **texture upload packets**. There is no matrix in
 * it anywhere -- no float arithmetic at all, in fact. The name predates reading the
 * body and is kept only because the symbol tables and the label script use it.
 * `mobyRenderBuildTextureUploadPackets` is what it does.
 *
 * ## Two passes over two different index spaces
 *
 * The first pass walks `g_texEntryCount` *entries*, each of which names a set of
 * texture indices through a 16-byte membership row. The second walks
 * `g_texIndexCount` *texture indices* and emits packets. The bridge between them is
 * the 256-byte flag map in scratchpad: pass one ORs a level flag into every index an
 * entry mentions, pass two reads the accumulated flag per index.
 *
 * The two counts come from adjacent gp words (+0x480 and +0x48c) and are **not** the
 * same number. Using one for both loops would look plausible and quietly truncate or
 * overrun the other space.
 *
 * ## The selected-entry list is written speculatively and committed by the cursor
 *
 * `g_texSelectedEntries[cursor] = i - 1` is stored before the test that decides
 * whether entry `i` survives, and the cursor only advances when it does. So a
 * rejected entry's index sits in the array until the next accepted one overwrites
 * it, and the terminating -1 lands wherever the cursor stopped. Writing it after the
 * test would be equivalent and is not what the code does.
 *
 * ## Three outcomes from two subtractions
 *
 * With `r` the reference and `m` the metric:
 *
 *   - `m >= 2r`      -> the entry is skipped entirely
 *   - `m < r`        -> flag 3, both levels
 *   - otherwise      -> flag 1, only the smaller level
 *
 * A monotone ladder: the metric below the reference gets full detail, between `r`
 * and `2r` gets half, at or beyond `2r` gets nothing. Note the second test lives in
 * a branch delay slot -- `$3` is set to 1 there and overwritten with 3 on the
 * fall-through, so the *branch-taken* case is the smaller level. Reading the two
 * `blez`es without tracking the delay slot inverts the ladder, which produces a
 * reconstruction that loads full detail for distant objects and looks like a
 * performance bug rather than a transcription one.
 *
 * Flags are ORed together across entries, so an index named by two entries gets the
 * union -- one entry asking for both levels wins over another asking for one. Bit 1
 * is the only bit the second pass tests; bit 0 exists so that "wanted at all" is
 * distinguishable from the zero the map was cleared to.
 *
 * ## The size nibble drives everything in the packet
 *
 * Each descriptor packs a 4-bit size code `c` and a 28-bit source address. The
 * packet's width and height words are both `1 << c`, and the byte count is
 * `1 << 2c` -- so the textures are square and one byte per texel. `>> 4` turns that
 * into 16-byte units for the GS transfer fields and `>> 8` into 256-byte pages for
 * the VRAM allocator.
 *
 * When `c > 6` an extra byte at +0x26 gets `1 << (c - 6)`. Below that the field
 * keeps whatever the template left, which is why the store is conditional rather
 * than clamped.
 *
 * ## The second packet is always emitted, and always one level smaller
 *
 * Both blocks are the same 0x70 bytes of stores. The differences are exactly two:
 * the second decrements `c` before using it, and it advances the source address by
 * `1 << 2c` scaled by 4 -- the size of the level it is skipping over. The flag only
 * decides whether the **first** (full size) block runs; the smaller one runs
 * unconditionally.
 *
 * That is worth stating plainly because it inverts the obvious reading: the flag
 * does not select between two packets, it adds one. The two blocks are close enough
 * to merge by accident and the merge would drop the `c - 1`.
 *
 * ## The VRAM cursor is checked after the fact and the packet is rewound
 *
 * `page > 16379` ends the loop -- but the test happens after the packet has been
 * written and the GIF cursor advanced, so the exit path subtracts 0x70 to
 * un-commit it. The packet's bytes stay in the buffer; only the cursor moves back,
 * which is what makes the next writer overwrite them. 16384 pages is exactly the
 * PS2's 4 MiB of VRAM, so the five-page margin is deliberate headroom.
 *
 * Both blocks carry this check, and block A's version jumps past block B, so an
 * overflow detected on the full-size level suppresses the smaller one too rather
 * than emitting a half-finished pair.
 *
 * ## Each index records up to two pages
 *
 * `g_texPageSlots[i]` is zeroed at the top of the iteration and then written as two
 * halfwords: the full level's page at +0, the smaller level's at +2. An index that
 * only got the smaller level therefore reads 0 in the first slot, which is what
 * makes zero usable as "not resident".
 */
unsigned int mobyRenderUploadFrameBaseMatrix_Metropolis(unsigned int vramAddress)
{
    const int *metric = (const int *)SPR_LOD_METRIC;
    const int *reference = g_texLodReference;
    unsigned char *flags = (unsigned char *)SPR_LEVEL_FLAGS;
    unsigned char *cur = g_gifCursor;
    unsigned int page = vramAddress >> 8;
    int selected = 0;
    int i;

    for (i = 0; i < LEVEL_FLAGS_SIZE; i++) {
        flags[i] = 0;
    }

    for (i = 0; i < g_texEntryCount; i++) {
        const unsigned char *members = g_texEntryMembers[i];
        int level;
        int k;

        if (metric[i] == LOD_ABSENT) {
            continue;
        }

        /* Written before the test that decides whether it counts. */
        g_texSelectedEntries[selected] = i;

        if (reference[i] * 2 - metric[i] <= 0) {
            continue;
        }
        level = (reference[i] - metric[i] > 0) ? FLAG_BOTH : FLAG_HALF_ONLY;
        selected++;

        for (k = 0; members[k] != 0xFF; k++) {
            flags[members[k]] |= (unsigned char)level;
        }
    }
    g_texSelectedEntries[selected] = -1;

    for (i = 0; i < g_texIndexCount; i++) {
        unsigned char want = flags[i];
        int descriptor = g_texSourceDescriptor[i];
        int size = (int)((unsigned int)descriptor >> 28);
        unsigned int source = (unsigned int)descriptor & 0x0FFFFFFFu;
        unsigned int units;

        g_texPageSlots[i][0] = 0;
        g_texPageSlots[i][1] = 0;
        if (want == 0) {
            continue;
        }

        if (want & 2) {
            /* Full size. */
            *(Task13QwordCopy *)(cur + 0x00) =
                *(const Task13QwordCopy *)(g_gifPacketTemplate + 0x00);
            *(Task13QwordCopy *)(cur + 0x10) =
                *(const Task13QwordCopy *)(g_gifPacketTemplate + 0x10);
            *(Task13QwordCopy *)(cur + 0x20) =
                *(const Task13QwordCopy *)(g_gifPacketTemplate + 0x20);
            *(Task13QwordCopy *)(cur + 0x30) =
                *(const Task13QwordCopy *)(g_gifPacketTemplate + 0x30);
            *(long long *)(cur + 0x40) = 0;
            *(long long *)(cur + 0x48) = 0;
            *(int *)(cur + 0x48) = 0x53;
            *(Task13QwordCopy *)(cur + 0x50) =
                *(const Task13QwordCopy *)(g_gifPacketTemplate + 0x40);
            *(unsigned short *)(cur + 0x24) = (unsigned short)page;

            if (size - 6 > 0) {
                cur[0x26] = (unsigned char)(1 << (size - 6));
            }
            *(int *)(cur + 0x30) = 1 << size;
            *(int *)(cur + 0x34) = 1 << size;

            units = (unsigned int)(1 << (size * 2)) >> 4;
            *(int *)(cur + 0x50) = (int)(0x8000u + units);
            *(long long *)(cur + 0x60) = 0;
            *(long long *)(cur + 0x68) = 0;
            *(int *)(cur + 0x64) = (int)source;
            *(int *)(cur + 0x60) = (int)(0x30000000u + units);
            *(int *)(cur + 0x6C) = (int)(0x50000000u + units);

            g_texPageSlots[i][0] = (unsigned short)page;
            page += units >> 4;
            cur += PACKET_BYTES;

            if (page > GS_PAGE_LIMIT) {
                cur -= PACKET_BYTES;   /* un-commit the overflowing packet */
                break;
            }
        }

        /* Half size. Emitted whether or not the block above ran. */
        *(Task13QwordCopy *)(cur + 0x00) =
            *(const Task13QwordCopy *)(g_gifPacketTemplate + 0x00);
        *(Task13QwordCopy *)(cur + 0x10) =
            *(const Task13QwordCopy *)(g_gifPacketTemplate + 0x10);
        *(Task13QwordCopy *)(cur + 0x20) =
            *(const Task13QwordCopy *)(g_gifPacketTemplate + 0x20);
        *(Task13QwordCopy *)(cur + 0x30) =
            *(const Task13QwordCopy *)(g_gifPacketTemplate + 0x30);
        *(long long *)(cur + 0x40) = 0;
        *(long long *)(cur + 0x48) = 0;
        *(int *)(cur + 0x48) = 0x53;
        *(Task13QwordCopy *)(cur + 0x50) =
            *(const Task13QwordCopy *)(g_gifPacketTemplate + 0x40);
        *(unsigned short *)(cur + 0x24) = (unsigned short)page;

        size -= 1;
        if (size - 6 > 0) {
            cur[0x26] = (unsigned char)(1 << (size - 6));
        }
        *(int *)(cur + 0x30) = 1 << size;
        *(int *)(cur + 0x34) = 1 << size;

        units = (unsigned int)(1 << (size * 2)) >> 4;
        source += units << 2;          /* skip the level just described */
        *(int *)(cur + 0x50) = (int)(0x8000u + units);
        *(long long *)(cur + 0x60) = 0;
        *(long long *)(cur + 0x68) = 0;
        *(int *)(cur + 0x64) = (int)source;
        *(int *)(cur + 0x60) = (int)(0x30000000u + units);
        *(int *)(cur + 0x6C) = (int)(0x50000000u + units);

        g_texPageSlots[i][1] = (unsigned short)page;
        page += units >> 4;
        cur += PACKET_BYTES;

        if (page > GS_PAGE_LIMIT) {
            cur -= PACKET_BYTES;
            break;
        }
    }

    g_gifCursor = cur;
    return page << 8;
}
