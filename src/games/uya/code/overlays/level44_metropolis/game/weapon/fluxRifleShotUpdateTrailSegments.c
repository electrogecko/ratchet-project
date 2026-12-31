// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef struct {
    char pad[32];
    float phase, unused, step, last;
} Trail;

typedef struct {
    char pad[48];
    short count, timer;
    char pad2[6];
    unsigned char index;
    char pad3[13];
    float offset;
} Shot;

typedef struct {
    char pad[104];
    Shot *shot;
} Moby;

extern Trail D_00389EE0[][100];
extern float angleAddWrapPi_Metropolis(float, float);
extern void fluxRifleShotUpdateTrailSegment_Metropolis(Trail *, int);
extern int vaFastDecTimeShort_Metropolis(short *);

int fluxRifleShotUpdateTrailSegments_Metropolis(Moby *moby)
{
    Shot *shot = moby->shot;
    Trail *trail = D_00389EE0[shot->index];
    int count = shot->count;
    int i;

    for (i = 0; i < count; ++i) {
        trail[i].phase = angleAddWrapPi_Metropolis(trail[i].phase, trail[i].step);
        fluxRifleShotUpdateTrailSegment_Metropolis(trail, i);
    }

    if (shot->offset > 7.0f || shot->offset < -7.0f)
        shot->offset = 0.0f;
    shot->offset -= 0.075f;
    if (shot->offset <= -4.0f)
        shot->offset += 4.0f;
    return !vaFastDecTimeShort_Metropolis(&shot->timer);
}
