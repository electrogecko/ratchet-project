/* shelf-compile-profile: opt_stack */
/* Subsystem: camera | Shelf: cameraEaseVector3 */

#include "uya_overlay_types.h"

typedef struct Vec4 { float x, y, z, w; } Vec4;

extern float cameraEaseScalarSpring_Metropolis(
    float *velocity, float current, float target,
    float rate, float damping, float maxSpeed);

#define CAMERA_STATE 0x0070

void cameraEaseVector3_Metropolis(
    void *cameraCtxPtr, Vec4 *current, const Vec4 *target,
    float rate, float damping, float maxSpeed)
{
    unsigned char *cameraCtx = (unsigned char *)cameraCtxPtr;
    unsigned char *state = *(unsigned char **)(cameraCtx + CAMERA_STATE);

    current->x = cameraEaseScalarSpring_Metropolis(
        (float *)(state + 0x120), current->x, target->x, rate, damping, maxSpeed);
    current->y = cameraEaseScalarSpring_Metropolis(
        (float *)(state + 0x124), current->y, target->y, rate, damping, maxSpeed);
    current->z = cameraEaseScalarSpring_Metropolis(
        (float *)(state + 0x128), current->z, target->z, rate, damping, maxSpeed);
}
