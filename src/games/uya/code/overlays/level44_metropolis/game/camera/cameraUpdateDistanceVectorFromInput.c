typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    Vector direction, previous;
    float pad[5], yaw, pitch;
} Distance;
typedef struct {
    float turn, turnSpeed, tilt, tiltSpeed, pad, rate, limit, pad2, drift;
} Input;
typedef struct {
    char pad[34];
    short negative;
    char gap[348];
    Distance distance;
    char gap2[32];
    Input input;
    char gap3[68];
    short timer;
} State;
typedef struct {
    char pad[112];
    State *state;
    char gap[32];
    int player;
} Camera;
typedef struct {
    Vector pad[2], up;
    char gap[1072];
} Basis;

extern Basis D_0024A0A0[];
extern int *D_002412A0;
extern int D_0024129C;
extern float D_00247DA0[4];
extern float cameraEaseScalarSpring_Metropolis(float, float, float *, float, float, float);
extern void vecRotateAroundAxis_Metropolis(float *, float *, float *, float);
extern float vecDot3_Metropolis(float *, float *);
extern float vecLength_Metropolis(float *);
extern void vecCross_Metropolis(float *, float *, float *);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern float vaFastArcTan_Metropolis(float, float);
extern float angleAddWrapPi_Metropolis(float, float);
extern float angleSubWrapPi_Metropolis(float, float);

static inline float magnitude(float v)
{
    float out;
    __asm__("abs.s %0,%1" : "=f"(out) : "f"(v));
    return out;
}

void cameraUpdateDistanceVectorFromInput_Metropolis(Camera *camera, float x, float y)
{
    Vector axis;
    Basis *basis = &D_0024A0A0[camera->player];
    Input *input = &camera->state->input;
    Distance *distance = &camera->state->distance;
    float rate = input->rate;
    float ease, target, dot, length, angle;

    input->turn = cameraEaseScalarSpring_Metropolis(input->turn, x, &input->turnSpeed, 2.f, 4.f, 0.f);
    if (*D_002412A0 >= 2 && D_0024129C == 1)
        rate = rate * 60.f / 30.f;
    distance->yaw = rate * input->turn;

    if (y < -.3f)
        y = (y + .3f) * 1.42857146f;
    else if (y > .3f)
        y = (y - .3f) * 1.42857146f;
    else
        y = 0.f;

    if (y == 0.f || (magnitude(y) < magnitude(input->tilt) &&
        ((y > 0.f && input->tilt > 0.f) || (y < 0.f && input->tilt < 0.f))))
        ease = .01f;
    else
        ease = .02f;

    input->tilt = cameraEaseScalarSpring_Metropolis(input->tilt, y, &input->tiltSpeed, 2.f, 4.f, ease);
    target = input->tilt * .69813168f;
    if (x == 0.f)
        vecRotateAroundAxis_Metropolis(distance->direction, distance->direction, basis->up, input->drift);
    else
        vecRotateAroundAxis_Metropolis(distance->direction, distance->direction, basis->up, distance->yaw);

    dot = vecDot3_Metropolis(distance->direction, basis->up);
    length = vecLength_Metropolis(distance->direction);
    vecCross_Metropolis(axis, basis->up, distance->direction);
    vecNormalizeToLength_Metropolis(axis, axis, 1.f);
    angle = vaFastArcTan_Metropolis(length, dot);
    if (magnitude(angle) < magnitude(target) && ease == .01f)
        input->tilt = angle / .69813168f;

    if (angle < target) {
        if (angleAddWrapPi_Metropolis(angle, D_00247DA0[D_0024129C]) > target)
            distance->pitch = angleSubWrapPi_Metropolis(target, angle);
        else
            distance->pitch = D_00247DA0[D_0024129C];
    } else if (angle > target && camera->state->timer >= 0) {
        if (angleAddWrapPi_Metropolis(angle, -D_00247DA0[D_0024129C]) < target)
            distance->pitch = angleSubWrapPi_Metropolis(target, angle);
        else
            distance->pitch = -D_00247DA0[D_0024129C];
    } else {
        distance->pitch = 0.f;
    }

    if (target < 0.f)
        camera->state->negative = 1;
    vecRotateAroundAxis_Metropolis(distance->direction, distance->direction, axis, distance->pitch);
}
