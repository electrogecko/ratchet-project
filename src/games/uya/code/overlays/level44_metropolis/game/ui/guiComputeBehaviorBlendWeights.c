/* shelf-compile-profile: g8_opt_stack */

#include "uya_overlay_types.h"

extern char D_245290[];
extern char D_2452A8[];
extern void func_118E98(const char *file, int line, const char *msg);

void guiComputeBehaviorBlendWeights_Metropolis(void *unused, float t, float *out)
{
    float inv;

    if (out == 0) {
        func_118E98(D_245290, 61, D_2452A8);
    }
    inv = 1.0f - t;
    out[0] = t;
    out[2] = inv;
    out[1] = t * 0.5f;
    out[3] = inv * 0.5f;
}
