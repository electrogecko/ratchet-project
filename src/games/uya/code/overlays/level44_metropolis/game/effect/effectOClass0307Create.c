// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D72AC

#include "metropolis_quadword.h"

typedef unsigned char u8;
typedef float Vec[4] __attribute__((aligned(16)));
extern int D_001D72AC;
extern u8 *vaMobyCreateFunc_Metropolis(int, int);
extern void mobyCopyCurrentPlayerMobyLightState_Metropolis(u8 *);
extern void mobySetColorRgb_Metropolis(u8 *, int, int, int);
extern float randomAngleRadians_Metropolis(void);
extern void effectMotionGetMovementAxisVector_Metropolis(float *, float *, int);
extern void matrixOrientToNegatedVector_Metropolis(void *, float *, float *);
extern void matrixExtractEulerLikeRotation_Metropolis(void *, float *);
extern void mobyRefreshTransformBoundsAndGrid_Metropolis(u8 *);

u8 *effectOClass0307Create_Metropolis(float *position, float *angles, u8 kind, float scale, float speed)
{
    Vec axis, work[3];
    u8 *obj = vaMobyCreateFunc_Metropolis(775, 128);

    if (obj) {
        u8 *vars = *(u8 **)(obj + 104);

        mobyCopyCurrentPlayerMobyLightState_Metropolis(obj);
        mobySetColorRgb_Metropolis(obj, 40, 40, 70);
        obj[48] = 255;
        *(short *)(obj + 50) = 64;
        *(float *)(obj + 44) *= scale;
        *(float *)vars = speed;
        vars[4] = kind;
        *(UyaQuadword *)(obj + 16) = *(UyaQuadword *)position;
        *(float *)(obj + 248) = randomAngleRadians_Metropolis();

        if (angles[0] && angles[1] && angles[2]) {
            *(UyaQuadword *)(obj + 240) = *(UyaQuadword *)angles;
        } else if (D_001D72AC) {
            effectMotionGetMovementAxisVector_Metropolis((float *)(obj + 16), axis, 0);
            matrixOrientToNegatedVector_Metropolis(obj + 192, axis, work[0]);
            matrixExtractEulerLikeRotation_Metropolis(obj + 192, (float *)(obj + 240));
        }
        mobyRefreshTransformBoundsAndGrid_Metropolis(obj);
    }
    return obj;
}
