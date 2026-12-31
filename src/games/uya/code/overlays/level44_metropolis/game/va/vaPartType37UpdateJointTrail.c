// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_particle.h"
#include "metropolis_vector.h"

extern void vaDeletePart_Metropolis(void *part);
extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern float randomFloatRange_Metropolis(float low, float high);
extern void mobyGetJointWorldPosition_Metropolis(void *moby, int joint, float *out);
extern float vecDistance_Metropolis(const float *a, const float *b);

typedef struct {
    unsigned char *moby;
    int joint;
    int oClass;
    float width;
} TrailState;

typedef struct TrailParticle {
    unsigned char header[16];
    float start[4];
    float end[4];
    TrailState state;
} TrailParticle;

void func_00492380(TrailParticle *part)
{
    TrailState *state = &part->state;
    float *position;
    float previous[4] __attribute__((aligned(16)));
    float width, endWidth;

    if (!state->moby || *(short *)(state->moby + 0xAA) != state->oClass ||
        state->moby[0x20] == 0xFE || state->moby[0x20] == 0xFD) {
        vaDeletePart_Metropolis(part);
        return;
    }
    position = part->start;
    width = state->width * randomFloatRange_Metropolis(0.5f, 1.0f);
    endWidth = part->end[3];
    *(UyaQuadword *)previous = *(UyaQuadword *)position;
    if (state->joint > 0)
        mobyGetJointWorldPosition_Metropolis(state->moby, state->joint, position);
    else
        *(UyaQuadword *)position = *(UyaQuadword *)(state->moby + 0x10);

    if (vecDistance_Metropolis(position, part->end) > 1.5f) {
        subtractLoadedOffset(previous, previous, part->start);
        vecNormalizeToLength_Metropolis(previous, previous, 1.5f);
        advanceLoadedParticle(part->end, part->start, previous);
    }
    part->start[3] = width;
    part->end[3] = endWidth;
}
