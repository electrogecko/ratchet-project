typedef unsigned char u8;
typedef struct {
    u8 pad[1056];
    float velocity, target, angle, spring, damping, limit;
    u8 mode, active;
    short timer;
    float rate, start;
    u8 tail[28];
} Camera;

extern Camera D_0024A040[];
extern int *D_002412A0;
extern float D_00259A30[];
extern float cameraEaseAngleSpring_Metropolis(float *, float, float, float, float, float);
extern int vaFastDecTimeShort_Metropolis(short *);
extern float easeCosinePulse_Metropolis(float, float, float);
extern float vaFastSinf_Metropolis(float);
extern float vaFastCosf_Metropolis(float);
extern void renderRefreshProjectionScalars_Metropolis(void);

void cameraUpdateProjectionScaleController_Metropolis(int player)
{
    Camera *p = &D_0024A040[player];

    if (p->active != 1)
        return;

    switch (p->mode) {
        case 0:
            if (*D_002412A0 == 1)
                p->active = 0;
            p->angle = p->target;
            break;
        case 3: {
            float angle = cameraEaseAngleSpring_Metropolis(&p->velocity, p->angle, p->target,
                p->spring, p->damping, p->limit);
            *(volatile float *)&p->angle = angle;
            if (__builtin_fabsf(angle - p->target) < 0.0001f && *D_002412A0 == 1)
                p->active = 0;
            break;
        }
        case 1:
            if (vaFastDecTimeShort_Metropolis(&p->timer))
                p->active = 0;
            {
                float progress = p->timer * p->rate;
                float difference = p->start - p->target;
                p->angle = p->target + difference * progress;
            }
            break;
        case 2:
            if (vaFastDecTimeShort_Metropolis(&p->timer))
                p->active = 0;
            p->angle = easeCosinePulse_Metropolis(p->target, p->start, p->timer * p->rate);
            break;
    }

    if (*D_002412A0 == 1) {
        float half = p->angle * 0.5f;
        float sine = vaFastSinf_Metropolis(half);
        D_00259A30[0] = sine / vaFastCosf_Metropolis(half);
        renderRefreshProjectionScalars_Metropolis();
    }
}
