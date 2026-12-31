// shelf-compile-profile: g8_opt_stack_eeas_loop6_g0

#include "metropolis_quadword.h"

extern void playerAddMovementSpaceHeadingOffset_Metropolis(const unsigned char *player, float *out,
                                                          const float *src, float distance);
extern float vecDot3_Metropolis(const float *a, const float *b);

float playerDotWithMovementHeading_Metropolis(const unsigned char *player, const float *vector)
{
    struct { UyaQuadword input; UyaQuadword heading; } pair;

    pair.input = *(const UyaQuadword *)vector;
    clearQuadword(&pair.heading);
    playerAddMovementSpaceHeadingOffset_Metropolis(player, (float *)&pair.heading, (float *)&pair.heading, 1.0f);
    return vecDot3_Metropolis((const float *)&pair.input, (const float *)&pair.heading);
}
