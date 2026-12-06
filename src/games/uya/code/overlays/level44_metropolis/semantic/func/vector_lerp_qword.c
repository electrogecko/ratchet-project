/* Unnamed qword-copied four-component vector lerp
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

extern float lerpFloat_Metropolis(float a, float b, float t); /* 0x477bd8 */

/* func_00477BE8  38 instructions
 * contract : (dst, start, end, t) -> void
 * confidence: high
 * matchable: NO -- retail copies both source vectors with aligned R5900 lq/sq
 * risks    : source pointers must satisfy qword alignment
 *
 * ## BOTH SOURCES ARE SNAPSHOTTED BEFORE ANY DESTINATION STORE
 *
 * This makes all dst/start/end alias combinations behave as a true vector
 * operation. Each component then calls the scalar helper separately with
 * `start + (end-start)*t`; the fourth call reverses only load scheduling, not
 * argument order.
 */
void func_00477BE8(
    Vec4 *dst, const Vec4 *start, const Vec4 *end, float t)
{
    Vec4 localStart = *start;
    Vec4 localEnd = *end;

    dst->x = lerpFloat_Metropolis(localStart.x, localEnd.x, t);
    dst->y = lerpFloat_Metropolis(localStart.y, localEnd.y, t);
    dst->z = lerpFloat_Metropolis(localStart.z, localEnd.z, t);
    dst->w = lerpFloat_Metropolis(localStart.w, localEnd.w, t);
}
