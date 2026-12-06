/* OClass 1b3a child creation and deferred path-visual table setup
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void *vaMobyCreateFunc_Metropolis(int oClass, int pvarBytes); /* 0x46a400 */
extern float randomAngleRadians_Metropolis(void);                    /* 0x474840 */
extern void effectOClass1b3aFillPathVisualTable_Metropolis(
    void *table, int countA, int countB, int ten, int timing, int preset,
    float radius, float spread, float scale);                         /* 0x422798 */

extern int g_effect1b3aTiming;              /* 0x247aa0 */
extern int g_effect1b3aPrimaryPreset;       /* 0x247aa4 */
extern int g_effect1b3aSecondaryPreset;     /* 0x247aa8 */
extern short g_effect1b3aGlobalIndices[3];  /* 0x249a40 */
extern short g_effect1b3aGlobalValues[3];   /* 0x249a50 */
extern unsigned char g_effect1b3aPathTables[]; /* 0x397040, four * 0xa0 */

typedef struct Vec4 { float x, y, z, w; } Vec4;

#define MOBY_POSITION    0x0010
#define MOBY_STATE       0x0020
#define MOBY_UPDATE_DIST 0x0030
#define MOBY_DRAWN       0x0031
#define MOBY_DRAW_DIST   0x0032
#define MOBY_PVAR        0x0068
#define MOBY_PARENT      0x00B8
#define MOBY_ROTATION    0x00F0

/* effect109dGroupCreateOClass1b3aChild  336 bytes / 84 instructions
 * contract : (const Vec4 *position, void *parent, void *unused, const Vec4 *vector,
 *             int modeWord, float pvarFloat0c) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : global three-entry arrays are reset by every child creation
 *
 * ## `$6` IS UNUSED, WHILE `$8` AND `$f12` ARE HIDDEN
 *
 * Position, parent and vector use `$4/$5/$7`; mode word uses `$8`; pvar `+0x0c` uses `$f12`.
 * Parent is redundantly stored to moby `+0xb8` twice. Six independent random angles seed three
 * moby rotation components and three pvar floats.
 *
 * ## TIMING IS AN INTEGER WITH A FLOAT RECIPROCAL
 *
 * Global `0x247aa0` is stored raw at pvar `+0x10`, converted signed-int-to-float, and reciprocal
 * stored at `+0x14`. Creation also resets global shorts `0x249a40[0..2]` to -1 and parallel
 * `0x249a50[0..2]` to 24, affecting every 1b3a instance rather than just the new child.
 */
void *effect109dGroupCreateOClass1b3aChild_Metropolis(
    const Vec4 *position, void *parent, void *unused, const Vec4 *vector,
    int modeWord, float pvarFloat0c)
{
    unsigned char *moby = (unsigned char *)vaMobyCreateFunc_Metropolis(0x1B3A, 0x80);
    unsigned char *pvars;
    int i;
    (void)unused;
    if (moby == 0) return 0;
    *(unsigned short *)(moby + MOBY_DRAW_DIST) = 0x00FF;
    moby[MOBY_UPDATE_DIST] = 0xFF;
    moby[MOBY_DRAWN] = 1;
    moby[MOBY_STATE] = 0;
    *(void **)(moby + MOBY_PARENT) = parent;
    pvars = *(unsigned char **)(moby + MOBY_PVAR);
    *(Vec4 *)(pvars + 0x30) = *vector;
    *(Vec4 *)(moby + MOBY_POSITION) = *position;
    *(int *)(pvars + 0x1C) = modeWord;
    *(int *)(pvars + 0x10) = g_effect1b3aTiming;
    *(float *)(pvars + 0x14) = 1.0f / (float)g_effect1b3aTiming;
    *(float *)(moby + MOBY_ROTATION + 0) = randomAngleRadians_Metropolis();
    *(float *)(moby + MOBY_ROTATION + 4) = randomAngleRadians_Metropolis();
    *(float *)(moby + MOBY_ROTATION + 8) = randomAngleRadians_Metropolis();
    *(float *)(pvars + 0x00) = randomAngleRadians_Metropolis();
    *(float *)(pvars + 0x04) = randomAngleRadians_Metropolis();
    *(float *)(pvars + 0x08) = randomAngleRadians_Metropolis();
    *(void **)(moby + MOBY_PARENT) = parent;
    *(float *)(pvars + 0x0C) = pvarFloat0c;
    for (i = 0; i < 3; i++) {
        g_effect1b3aGlobalIndices[i] = -1;
        g_effect1b3aGlobalValues[i] = 24;
    }
    moby[MOBY_STATE] = 0;
    return moby;
}

/* effectOClass1b3aDeferredPathVisuals  272 bytes / 68 instructions
 * contract : (void *unusedMoby) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The moby argument is never read. Four adjacent 0xa0-byte tables are filled. Ghidra collapses
 * each nine-argument call to six and incorrectly repeats 0.2 as later spread; objdump proves the
 * last three use 0.09, while all four use hidden scale 0.15 and two hidden integer presets.
 */
void effectOClass1b3aDeferredPathVisuals_Metropolis(void *unusedMoby)
{
    (void)unusedMoby;
    effectOClass1b3aFillPathVisualTable_Metropolis(
        g_effect1b3aPathTables + 0x000, 50, 50, 10,
        g_effect1b3aTiming, g_effect1b3aPrimaryPreset, 0.07f, 0.2f, 0.15f);
    effectOClass1b3aFillPathVisualTable_Metropolis(
        g_effect1b3aPathTables + 0x0A0, 15, 15, 10,
        g_effect1b3aTiming, g_effect1b3aSecondaryPreset, 0.03f, 0.09f, 0.15f);
    effectOClass1b3aFillPathVisualTable_Metropolis(
        g_effect1b3aPathTables + 0x140, 15, 15, 10,
        g_effect1b3aTiming, g_effect1b3aSecondaryPreset, 0.03f, 0.09f, 0.15f);
    effectOClass1b3aFillPathVisualTable_Metropolis(
        g_effect1b3aPathTables + 0x1E0, 15, 15, 10,
        g_effect1b3aTiming, g_effect1b3aSecondaryPreset, 0.03f, 0.09f, 0.15f);
}
