// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef unsigned char u8;
extern int vaFastDecTimeShort_Metropolis(short *);
extern void cameraResolveModeOffset_Metropolis(u8 *, u8 *, float *, int);
extern void cameraEaseVector3_Metropolis(u8 *, float *, float *, float, float, float);

void cameraUpdateModeOffset_Metropolis(u8 *camera, u8 *player)
{
    u8 *p = *(u8 **)(camera + 112) + 96;
    float offset[4] __attribute__((aligned(16)));
    float fraction, step, limit;

    if (vaFastDecTimeShort_Metropolis((short *)(p + 230)))
        p[229] = p[228];

    fraction = *(short *)(p + 230) * *(float *)(p + 232);
    cameraResolveModeOffset_Metropolis(camera, player, offset, p[228]);

    if (p[228] == 3 || p[228] == 5 || p[228] == 6 || p[228] == 7 || p[228] == 1) {
        step = fraction * (.01f - .06f) + .06f;
        limit = fraction * (.2f - .4f) + .4f;
    } else {
        step = .01f;
        limit = .2f;
    }

    cameraEaseVector3_Metropolis(camera, (float *)(p + 176), offset, step, limit, 0.f);
}
