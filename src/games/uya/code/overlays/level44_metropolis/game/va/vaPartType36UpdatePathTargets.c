// shelf-compile-profile: g8_opt_stack_ps2eeas

#include "metropolis_quadword.h"

extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(void *part);
extern void func_0049AA90(void *path, int *index, float *distance, UyaQuadword *out,
                          float progress, float spacing);
extern unsigned int packColorRgba8_Metropolis(float r, float g, float b, float a);
extern int vaCollMobysSphereFix_Metropolis(void *center, int flags, void *source, int mode, float radius);
extern void *D_25FA80[];
extern void effectEmitTowardMobyTargetList_Metropolis(
    void *source, const UyaQuadword *origin, void *const *targets, int count,
    void *skip, int word, unsigned char byteA, unsigned char byteB,
    int trailingWord, float payload, float speed, float verticalSpeed);

typedef struct {
    void *path;
    float progress;
    float step;
    float spacing;
    int reserved;
    void *source;
} PathState;

void func_00492228(unsigned char *part)
{
    PathState *state = (PathState *)(part + 0x20);
    UyaQuadword *position = (UyaQuadword *)(part + 0x10);
    UyaQuadword points[2];
    int index;
    float distance;
    int count;
    float life;

    points[0] = *position;
    state->progress += state->step;
    func_0049AA90(state->path, &index, &distance, position, state->progress, state->spacing);
    if (vaFastDecTimeShort_Metropolis((short *)(part + 0xA))) {
        vaDeletePart_Metropolis(part);
        return;
    }
    life = *(short *)(part + 0xA);
    if (life < 7.5f)
        *(unsigned int *)(part + 4) = packColorRgba8_Metropolis(
            0.7f, 0.7f, 0.7f, life * 0.08f / 7.5f);
    count = vaCollMobysSphereFix_Metropolis(position, 16, state->source, 0, 0.15f);
    points[1] = *position;
    effectEmitTowardMobyTargetList_Metropolis(
        state->source, &points[1], D_25FA80, count, 0, 0x01010001, 2, 1, -1, 2.0f, 1.0f, 1.0f);
}
