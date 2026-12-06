/* Collision-package relocation and terrain material-word patching
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char *vaCollOutput_Metropolis;                /* 0x25ba00 */
extern int *vaCollPrimaryMobyListPtr_Metropolis;               /* 0x248280 */
extern int *vaCollExtraMobyListPtr_Metropolis;                 /* 0x248284 */

extern unsigned char *g_gfxTerrainClassTable_Metropolis[];     /* 0x2b6c00 */
extern short g_gfxTerrainScratchBatchOffsets_Metropolis[][2];  /* 0x2bdb00 */
extern int g_gfxTerrainScratchVisibleIndices_Metropolis[];     /* 0x2be100 */

static void relocateCollisionMobyList(unsigned char *listBase)
{
    int count = *(int *)listBase;
    int i;

    for (i = 0; i < count; ++i) {
        int *relativePointer = (int *)(listBase + 0x1C + i * 0x10);
        *relativePointer += (int)listBase;
    }
}

/* func_00461540  48 instructions
 * contract : packed collision package -> publish and relocate its three regions
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : offsets, counts, and embedded relative pointers are trusted without bounds checks
 *
 * ## PUBLISHES COLLISION REGIONS AND RELOCATES TWO MOBY LISTS IN PLACE
 *
 * Header words are base-relative offsets. A zero output offset deliberately
 * leaves the old output pointer intact, while zero moby-list offsets clear the
 * corresponding globals. Each present list has a count at +0 and one embedded
 * relative pointer per 0x10-byte entry, beginning at list +0x1c.
 */
void func_00461540(int *package)
{
    unsigned char *base = (unsigned char *)package;

    if (package[0] != 0)
        vaCollOutput_Metropolis = base + package[0];

    if (package[1] != 0) {
        vaCollPrimaryMobyListPtr_Metropolis = (int *)(base + package[1]);
        relocateCollisionMobyList((unsigned char *)vaCollPrimaryMobyListPtr_Metropolis);
    } else {
        vaCollPrimaryMobyListPtr_Metropolis = 0;
    }

    if (package[2] != 0) {
        vaCollExtraMobyListPtr_Metropolis = (int *)(base + package[2]);
        relocateCollisionMobyList((unsigned char *)vaCollExtraMobyListPtr_Metropolis);
    } else {
        vaCollExtraMobyListPtr_Metropolis = 0;
    }
}

static unsigned int patchTerrainLow14(unsigned int word, short patch)
{
    /* Retail uses LH followed by OR: a negative patch sign-extends through the
     * upper bits rather than being narrowed to an unsigned 14-bit value. */
    return (word & 0xFFFFC000u) | (int)patch;
}

/* func_004BA5C0  48 instructions
 * contract : patch every terrain batch selected by the negative-terminated index list
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : class indices, material indices, records, and the sentinel are all trusted
 *
 * ## APPLIES TWO SIGNED MATERIAL PATCHES TO EACH SELECTED TERRAIN RECORD
 *
 * Every visible index selects a terrain class. Its byte at +0x0f is the record
 * count and +0x1c points to 0x50-byte records. The material byte at record +0x33
 * selects two signed halfwords; nonzero values replace the low 14 bits of words
 * +0 and +0x20. The outer list ends at its first negative index.
 */
void func_004BA5C0(void)
{
    int listPosition = 0;
    int classIndex = g_gfxTerrainScratchVisibleIndices_Metropolis[0];

    while (classIndex >= 0) {
        unsigned char *terrainClass = g_gfxTerrainClassTable_Metropolis[classIndex];
        unsigned int *record = *(unsigned int **)(terrainClass + 0x1C);
        int recordIndex;

        for (recordIndex = 0; recordIndex < terrainClass[0x0F]; ++recordIndex) {
            unsigned int material = *((unsigned char *)record + 0x33);
            short first = g_gfxTerrainScratchBatchOffsets_Metropolis[material][0];
            short second = g_gfxTerrainScratchBatchOffsets_Metropolis[material][1];

            if (first != 0)
                record[0] = patchTerrainLow14(record[0], first);
            if (second != 0)
                record[8] = patchTerrainLow14(record[8], second);

            record += 0x14;
        }

        classIndex = g_gfxTerrainScratchVisibleIndices_Metropolis[++listPosition];
    }
}
