// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Mat[16] __attribute__((aligned(16)));
extern float *mobyGetLinkedTransformState_Metropolis(u8 *);
extern void matrixFromEuler4x4_Metropolis(float *, const float *);
extern void matrixTranspose3x3To4x4_Metropolis(float *, const float *);
extern void vecTransformByMatrix3_Metropolis(float *, const float *, const void *);
extern void matrixMultiply4x4_Metropolis(float *, const float *, const float *);
extern void matrixExtractEulerLikeRotation_Metropolis(const float *, float *);

int mobyApplyLinkedTransformState_Metropolis(int unused, u8 *obj, float *pos, float *angles, float *out, float *outAngles)
{
    Mat change, work, original;
    float *state = mobyGetLinkedTransformState_Metropolis(obj);

    if (!state) {
        *(UyaQuadword *)out = *(UyaQuadword *)pos;
        *(UyaQuadword *)outAngles = *(UyaQuadword *)angles;
        return 0;
    }
    matrixFromEuler4x4_Metropolis(change, state);
    storeLoadedSumXYZ(out, pos, state + 4);
    storeLoadedDifferenceXYZ(out, out, (float *)(obj + 16));
    /* Flag 2 maps the point from the saved basis to the current one. */
    if (*(int *)(state + 15) & 2) {
        matrixFromEuler4x4_Metropolis(original, state + 8);
        matrixTranspose3x3To4x4_Metropolis(work, original);
        vecTransformByMatrix3_Metropolis(out, out, work);
        vecTransformByMatrix3_Metropolis(out, out, obj + 192);
    } else {
        vecTransformByMatrix3_Metropolis(out, out, change);
    }
    storeLoadedSumXYZ(out, out, (float *)(obj + 16));
    matrixFromEuler4x4_Metropolis(work, angles);
    matrixMultiply4x4_Metropolis(work, change, work);
    matrixExtractEulerLikeRotation_Metropolis(work, outAngles);
    return 1;
}
