// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    Vector pad[35], normal, pad1, inverse;
    char pad2[6054];
    unsigned char space;
} Player;

extern void vecNormalizeToLength_Metropolis(float *, const float *, float);
extern void playerSetMovementSpaceVectorLength_Metropolis(Player *, float *, const float *, float);
extern void playerSetMovementSpaceZ_Metropolis(Player *, float *, const float *, float);

static inline void addMovementOffsets(float *out, float *horizontal, float *vertical, float *temp)
{
    register UyaQuadword value __asm__("vf2");
    register UyaQuadword result __asm__("vf1");

    /* Stage the vertical term before updating the destination. */
    result = loadVector(horizontal);
    value = loadVector(out);
    __asm__ ("vadd.xyz %0,%0,%1" : "+j"(value) : "j"(result));
    __asm__ ("sqc2 %2,%0\n\tsqc2 %3,%1"
             : "=m"(*(UyaQuadword *)temp), "=m"(*(UyaQuadword *)out)
             : "j"(loadVector(vertical)), "j"(value));
    result = loadVector(out);
    __asm__ ("vadd.xyz %0,%0,%1" : "+j"(result) : "j"(*(UyaQuadword *)temp));
    storeVector(out, result);
}

void playerSubtractMovementSpaceVerticalOffset_Metropolis(Player *player, float *out, const float *src, float offset)
{
    Vector vertical, horizontal, temp1, temp2;

    switch (player->space) {
    case 0:
        out[2] = src[2] - offset;
        break;
    case 1:
        vecNormalizeToLength_Metropolis(vertical, player->normal, -offset);
        playerSetMovementSpaceVectorLength_Metropolis(player, horizontal, src, 0.0f);
        playerSetMovementSpaceZ_Metropolis(player, out, out, 0.0f);
        addMovementOffsets(out, horizontal, vertical, temp1);
        break;
    case 2:
        vecNormalizeToLength_Metropolis(vertical, player->inverse, offset);
        playerSetMovementSpaceVectorLength_Metropolis(player, horizontal, src, 0.0f);
        playerSetMovementSpaceZ_Metropolis(player, out, out, 0.0f);
        addMovementOffsets(out, horizontal, vertical, temp2);
        break;
    }
}
