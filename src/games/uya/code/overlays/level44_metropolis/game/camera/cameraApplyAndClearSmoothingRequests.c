// shelf-compile-profile: g16_opt_stack_ps2eeas_g16
// shelf-hoist-only: D_001DC4AC D_001DC4B0 D_001DC4B4 D_001DC4B8

typedef unsigned char u8;
typedef struct {
    short pad, active;
    u8 pad1[24];
    float min, max;
    int unused;
    float value, target, velocity, rate, accel;
    int unused1;
} Blend;
typedef struct {
    u8 pad[208];
    float z, target, gain, velocity;
    u8 pad1[25], mode;
    short active;
    u8 pad2[8];
    float speed, rate;
    unsigned short flags;
    u8 pad3[18];
} Motion;
typedef struct {
    u8 pad[44];
    float x, y;
    u8 pad1[8];
    short activeX, activeY;
    float targetX, velocityX, gainX, targetY, velocityY, gainY, lastX;
    int unused;
} Angles;
typedef struct {
    u8 pad[16];
    float value, scale, unused, limit, speed, accel;
    u8 pad1[8];
} Smooth;
typedef struct {
    u8 pad[60];
    float a, b, c;
    int value;
    short unused, active;
} Params;
typedef struct { u8 pad[6]; short active; int unused; float value; } Tail;
typedef struct {
    u8 pad[16];
    short active;
    u8 pad1[14];
    Blend blend;
    Motion motion;
    Angles angles;
    Smooth smooth;
    Params params;
    Tail tail;
} State;
typedef struct {
    u8 pad[112];
    State *state;
    u8 gap[32];
    int index;
    u8 pad1[24];
} Camera;
extern Camera D_002536D0[];
extern float D_00242518[4];
extern int D_00247EF8[4];
extern float D_001DC4AC, D_001DC4B0, D_001DC4B4;
extern unsigned short D_001DC4B8;
extern float cameraEaseScalarSpring_Metropolis(float, float, float, float, float, float *);
extern float springFloatToTarget_Metropolis(float *, float *, float, float, float, float);
extern void cameraSetModeBlendRates_Metropolis(int, float, float);

void cameraApplyAndClearSmoothingRequests_Metropolis(Camera *camera)
{
    Smooth *s = &camera->state->smooth;
    Angles *a, *base;
    Motion *m, *ref;
    Blend *b;
    Params *p;
    Tail *tail;

    s->scale = D_00242518[camera->index];
    s->limit = 0;
    s->speed = 0;
    s->value = 0;
    s->accel = 0;

    a = &camera->state->angles;
    m = &camera->state->motion;
    base = &((Camera *)(camera->index * sizeof(Camera) + (unsigned)D_002536D0))->state->angles;
    ref = &((Camera *)(camera->index * sizeof(Camera) + (unsigned)D_002536D0))->state->motion;

    if (a->activeX)
        a->x = cameraEaseScalarSpring_Metropolis(a->x, a->targetX, a->gainX, 0.2f, s->limit, &a->velocityX);
    else
        a->x = cameraEaseScalarSpring_Metropolis(a->x, base->x, a->gainX, 0.2f, s->limit, &a->velocityX);
    if (a->activeY)
        a->y = cameraEaseScalarSpring_Metropolis(a->y, a->targetY, a->gainY, 0.2f, 0.0f, &a->velocityY);
    else
        a->y = cameraEaseScalarSpring_Metropolis(a->y, base->y, a->gainY, 0.2f, 0.0f, &a->velocityY);
    if (m->active)
        m->z = cameraEaseScalarSpring_Metropolis(m->z, m->target, m->gain, 0.2f, 0.0f, &m->velocity);
    else
        m->z = cameraEaseScalarSpring_Metropolis(m->z, ref->z, m->gain, 0.2f, 0.0f, &m->velocity);

    a->activeX = 0;
    a->activeY = 0;
    a->targetX = 0;
    a->targetY = 0;
    a->lastX = base->x;
    m->active = 0;
    m->target = 0;

    camera->state->active = 1;
    b = &camera->state->blend;
    b->min = 0.005f;
    b->max = 0.2f;
    b->active = 0;
    if (b->target != 0.0f)
        springFloatToTarget_Metropolis(&b->value, &b->velocity, b->target, b->rate, b->accel, 1.0f);
    else if (b->value != 0.0f)
        springFloatToTarget_Metropolis(&b->value, &b->velocity, 0.0f, b->rate, b->accel, 1.0f);
    b->target = 0;

    cameraSetModeBlendRates_Metropolis(camera->index, D_001DC4AC, D_001DC4B4);
    m->speed = D_001DC4B0;
    m->rate = D_001DC4B4;
    m->mode = 0;
    m->flags = D_001DC4B8;

    p = &camera->state->params;
    p->c = 0.1f;
    p->a = 1.0f;
    p->b = 8.0f;
    p->value = D_00247EF8[camera->index];
    p->active = 0;

    tail = &camera->state->tail;
    tail->value = 6.0f;
    tail->active = 0;
}
