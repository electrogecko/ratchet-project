/* Moby terrain instance binding (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int terrainInstanceFindNearestFallbackAnyGroup_Metropolis(Moby *m, int group);
extern int randomIntRangeInclusive_Metropolis(int lo, int hi);
extern float vecDistance_Metropolis(const float *a, const float *b);
extern void matrixFromEuler3x3_Metropolis(float *out, const float *euler);
extern void gfxBuildTerrainInstanceTransform_Metropolis(int index, int full);
extern void gfxSetTerrainInstanceRgb_Metropolis(void *state, int r, int g, int b);

extern unsigned char *g_terrainInstanceTransforms;   /* 0x24906c, stride 0x40 */
extern unsigned char *g_terrainInstanceStates;       /* 0x249064, stride 0x20 */
extern unsigned char *g_terrainInstanceRgb;          /* %gp_rel 0x1dd7d4, stride 0x20 */
extern unsigned char *g_terrainGroupRgb[];           /* 0x2490b8 */
extern void *g_terrainGroupAux[];                    /* 0x2490d8 */
extern void *g_terrainCurrentAux;                    /* 0x249074 */
extern int *g_terrainGroupCount;                     /* 0x2412a0 */
extern int g_terrainFrameCounter;                    /* %gp_rel 0x1d5a1c */

/* Binding record:
 *   +0x00 cached position   +0x10 cached rotation   +0x20 bound flag
 *   +0x24 instance index    +0x28 cached colour word
 *   +0x2c stagger period    +0x2e stagger phase
 */
#define BIND_POS     0x00
#define BIND_ROT     0x10
#define BIND_BOUND   0x20
#define BIND_INDEX   0x24
#define BIND_COLOR   0x28
#define BIND_PERIOD  0x2C
#define BIND_PHASE   0x2E

#define MOVE_EPSILON 1.0e-4f   /* 0x38D1B717 */

/* mobyTerrainInstanceUpdateBinding  198 instructions
 * contract : (Moby *m, void *binding, int group) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The incremental counterpart to mobyTerrainInstancePlaceOnce. Where that one
 * places unconditionally, this one caches the moby's position, rotation and colour
 * in the binding and only does work when one of them actually changed.
 *
 * ## Full transform rebuilds are staggered across frames
 *
 * On first bind the record takes a period of **8** and a random phase in 0..7. The
 * `full` flag passed to `gfxBuildTerrainInstanceTransform` is then
 * `frameCounter % period == phase` -- so each instance does its expensive rebuild on
 * a different frame, and the cost is spread eight ways rather than spiking.
 *
 * A period of zero means `full` is unconditionally 1, so an unstaggered binding
 * rebuilds fully every frame. That is the fallback, not the default.
 *
 * ## Movement and colour are tested separately and act separately
 *
 * Position uses a distance epsilon; rotation uses **exact** equality on two of the
 * three euler components (+0xf4 and +0xf8, not +0xf0); colour is an exact word
 * compare. A moved instance rebuilds its transform, a recoloured one re-sends RGB,
 * and neither implies the other. When nothing changed, the function skips straight
 * to refreshing the state halfword.
 *
 * Only two rotation components are compared. Reproduced as written -- checking all
 * three would be the natural "fix" and would make the test strictly more sensitive
 * than retail's.
 *
 * ## The cache is written last, from the moby, as quadwords
 *
 * Position and rotation are copied wholesale after the work, so the next frame's
 * comparison is against exactly what was used this frame. Writing them earlier
 * would make the comparison always report no change.
 */
void mobyTerrainInstanceUpdateBinding_Metropolis(Moby *m, void *binding, int group)
{
    unsigned char *b = (unsigned char *)binding;
    unsigned char *p = (unsigned char *)m;
    int index;
    int moved, recoloured;
    int i, g;

    if (*(int *)(b + BIND_BOUND) == 0) {
        index = terrainInstanceFindNearestFallbackAnyGroup_Metropolis(m, group);
        if (index != -1) {
            *(int *)(b + BIND_INDEX) = index;
            *(int *)(b + BIND_BOUND) = 1;
        }
        if (*(int *)(b + BIND_BOUND) == 0) {
            return;
        }
        m->modeBits |= 0x41;
        *(short *)(b + BIND_PERIOD) = 8;
        *(short *)(b + BIND_PHASE) =
            (short)randomIntRangeInclusive_Metropolis(0, 7);
        goto cache;
    }

    if (*(int *)(b + BIND_INDEX) == -1) {
        goto refresh;
    }

    moved = (vecDistance_Metropolis(m->position, (float *)b) > MOVE_EPSILON);
    if (*(float *)(p + 0xF8) != *(float *)(b + 0x18)
        || *(float *)(p + 0xF4) != *(float *)(b + 0x14)) {
        moved = 1;
    }
    recoloured = (*(unsigned int *)(p + 0x78) != *(unsigned int *)(b + BIND_COLOR));

    if (!moved && !recoloured) {
        goto refresh;
    }

    index = *(int *)(b + BIND_INDEX);

    if (moved) {
        unsigned char *xf = g_terrainInstanceTransforms + (unsigned int)index * 0x40;
        int full;

        *(float *)(xf + 0x30) = m->position[0];
        *(float *)(xf + 0x34) = m->position[1];
        *(float *)(xf + 0x38) = m->position[2];
        matrixFromEuler3x3_Metropolis((float *)xf, m->rotation);

        if (*(short *)(b + BIND_PERIOD) == 0) {
            full = 1;
        } else {
            full = (g_terrainFrameCounter % *(short *)(b + BIND_PERIOD))
                 == *(short *)(b + BIND_PHASE);
        }
        gfxBuildTerrainInstanceTransform_Metropolis(index, full);
    }

    if (recoloured) {
        int r = p[0x78], gg = p[0x79], bl = p[0x7A];

        gfxSetTerrainInstanceRgb_Metropolis(
            g_terrainInstanceRgb + (unsigned int)index * 0x20, r, gg, bl);

        for (g = 1; g < *g_terrainGroupCount; g++) {
            g_terrainCurrentAux = g_terrainGroupAux[g];
            gfxSetTerrainInstanceRgb_Metropolis(
                g_terrainGroupRgb[g] + (unsigned int)index * 0x20, r, gg, bl);
        }
        g_terrainCurrentAux = g_terrainGroupAux[0];
    }

cache:
    for (i = 0; i < 4; i++) {
        *(float *)(b + BIND_POS + i * 4) = m->position[i];
        *(float *)(b + BIND_ROT + i * 4) = m->rotation[i];
    }
    *(unsigned int *)(b + BIND_COLOR) = *(unsigned int *)(p + 0x78);

refresh:
    index = *(int *)(b + BIND_INDEX);
    *(unsigned short *)(g_terrainInstanceStates
                        + (unsigned int)index * 0x20 + 0x10) = 0x7F80;
    for (g = 1; g < *g_terrainGroupCount; g++) {
        *(unsigned short *)(g_terrainGroupRgb[g]
                            + (unsigned int)index * 0x20 + 0x10) = 0x7F80;
    }
}
