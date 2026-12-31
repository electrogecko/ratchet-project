// shelf-compile-profile: g8_opt_stack_fpu2_immnum_ps2eeas_g8

typedef unsigned char u8;

typedef struct { u8 pad[16], count; } Sequence;

typedef struct { u8 pad[72]; Sequence *seq[0]; } Model;

typedef struct {
    u8 pad[36];
    Model *model;
    u8 gap[27], sequence, gap2[24];
    float *pose;
} Moby;

typedef struct {
    u8 pad[1552];
    float speed, step;
    int gap, compressed;
    u8 gap2[8];
    float frame;
    u8 gap3[7928];
    Moby *moby;
} Player;

extern void dampFloatTowardTarget_Metropolis(float *, float, float);

void playerScaleAnimRateTowardFrame_Metropolis(Player *p, float input, float duration, float scale, float damping)
{
    float current = p->frame;
    register float target __asm__("$f3") = input;
    float left;
    float step;
    Moby *obj;

    if (current < target)
        left = target - current;
    else {
        /* Target is at or behind the current frame, so include one wrap. */
        step = 2.f;
        if (!p->compressed)
            step = .5f / p->step;
        obj = p->moby;
        left = target + (step * obj->model->seq[obj->sequence]->count - current);
    }

    if (duration > 0.f) {
        step = p->step;
        if (p->compressed)
            step = *p->moby->pose;
        current = scale * left / (duration * step);
        if (damping == -1.f)
            p->speed = current;
        else
            dampFloatTowardTarget_Metropolis(&p->speed, current, damping);
    }
}
