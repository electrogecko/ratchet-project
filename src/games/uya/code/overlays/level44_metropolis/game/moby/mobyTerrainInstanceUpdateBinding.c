#include "metropolis_quadword.h"

typedef unsigned char u8;
typedef struct {
    u8 pad[16];
    short dirty;
    u8 pad2[12], flags, pad3;
} TerrainEntry;

extern TerrainEntry *D_00249064;
extern TerrainEntry *D_002490B8[];
extern int *D_002412A0;

typedef struct {
    float pos[4], angles[4];
    int status, index, color;
    short interval, phase;
} Binding;
extern float *D_0024906C;
extern int D_002412AC;
extern int D_002490D8[], D_00249074;
extern int terrainInstanceFindNearestFallbackAnyGroup_Metropolis(u8 *, int);
extern int randomIntRangeInclusive_Metropolis(int, int);
extern float vecDistance_Metropolis(const float *, const float *);
extern void matrixFromEuler3x3_Metropolis(float *, float *);
extern void gfxBuildTerrainInstanceTransform_Metropolis(int, int);
extern void gfxSetTerrainInstanceRgb_Metropolis(TerrainEntry *, int, int, int);

void mobyTerrainInstanceUpdateBinding_Metropolis(u8 *obj, Binding *state, int group)
{
    if (state->status == 0) {
        int index = terrainInstanceFindNearestFallbackAnyGroup_Metropolis(obj, group);
        if (index != -1) {
            state->index = index;
            state->status = 1;
        }
        if (state->status) {
            *(unsigned short *)(obj + 52) |= 0x41;
            state->interval = 8;
            state->phase = randomIntRangeInclusive_Metropolis(0, 7);
        } else {
            state->status = -1;
            goto mark;
        }
    } else {
        int moved, changed;
        float *pos = (float *)(obj + 16);
        if (state->status == -1)
            goto mark;
        moved = vecDistance_Metropolis(pos, state->pos) > 0.0001f;
        moved |= *(float *)(obj + 248) != state->angles[2] || *(float *)(obj + 244) != state->angles[1];
        changed = *(int *)(obj + 120) != state->color;
        if (!moved && !changed)
            goto mark;
        if (moved) {
            float *matrix = D_0024906C + 16 * state->index;
            matrix[12] = *(float *)(obj + 16);
            matrix[13] = *(float *)(obj + 20);
            matrix[14] = *(float *)(obj + 24);
            matrixFromEuler3x3_Metropolis(matrix, (float *)(obj + 240));
            {
                int update;
                if (!state->interval)
                    update = 1;
                else
                    update = D_002412AC % state->interval == state->phase;
                gfxBuildTerrainInstanceTransform_Metropolis(state->index, update);
            }
        }
        if (changed) {
            int b = obj[122], g = obj[121], r = obj[120];
            gfxSetTerrainInstanceRgb_Metropolis(&D_00249064[state->index], r, g, b);
            if (*D_002412A0 > 1) {
                int i;
                for (i = 1; i < *D_002412A0; ++i) {
                    D_00249074 = D_002490D8[i];
                    gfxSetTerrainInstanceRgb_Metropolis(&D_002490B8[i][state->index], r, g, b);
                }
                /* Restore the first buffer after mirroring the color. */
                D_00249074 = D_002490D8[0];
            }
        }
    }
    *(UyaQuadword *)state->pos = *(UyaQuadword *)(obj + 16);
    *(UyaQuadword *)state->angles = *(UyaQuadword *)(obj + 240);
    state->color = *(int *)(obj + 120);

mark:
    /* A failed lookup still marks the index retained in the binding. */
    D_00249064[state->index].dirty = 0x7f80;
    if (*D_002412A0 > 1) {
        int j;
        for (j = 1; j < *D_002412A0; ++j)
            D_002490B8[j][state->index].dirty = 0x7f80;
    }
}
