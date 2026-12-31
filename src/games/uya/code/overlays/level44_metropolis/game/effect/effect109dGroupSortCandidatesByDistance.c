// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    char pad[16];
    Vector position;
} Moby;


extern float vecDot3_Metropolis(const float *, const float *);

void effect109dGroupSortCandidatesByDistance_Metropolis(const float *axis, const float *point, Moby **candidates, int count)
{
    Vector flat;
    float scores[5];
    Vector copy, delta;
    int i, j;

    if (count > 5)
        return;

    for (i = 0; i < count; ++i) {
        storeLoadedDifferenceXYZ(delta, candidates[i]->position, point);
        *(UyaQuadword *)flat = *(UyaQuadword *)copy = *(UyaQuadword *)delta;
        flat[2] = 0.0f;
        scores[i] = vecDot3_Metropolis(flat, axis);
    }

    for (i = 0; i < count; ++i) {
        for (j = i + 1; j < count; ++j) {
            if (scores[i] < scores[j]) {
                Moby *swap = candidates[i];
                float old = scores[i];
                scores[i] = scores[j];
                candidates[i] = candidates[j];
                scores[j] = old;
                candidates[j] = swap;
            }
        }
    }
}
