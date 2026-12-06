/* shelf-compile-profile: opt_stack */
/* Subsystem: player | Shelf: playerMeasureTransformedVectorYaw */

#include "uya_overlay_types.h"

extern void vecTransformByMatrix4_Metropolis(float *dst, const float *src, const float *matrix);
extern float vaFastArcTan_Metropolis(float dy, float dx);
extern float normalizeAngleSigned_Metropolis(float target, float current, int direction);

float playerMeasureTransformedVectorYaw_Metropolis(const unsigned char *p, const float *v, int direction) {
    float transformed[4];

    vecTransformByMatrix4_Metropolis(transformed, v, (const float *)(p + 0x60));
    return normalizeAngleSigned_Metropolis(
        vaFastArcTan_Metropolis(transformed[0], transformed[1]),
        0.0f,
        direction
    );
}
