// shelf-compile-profile: g16_opt_stack_vu0_fpu1_ps2eeas_g8

typedef unsigned char u8;

typedef struct {
    char pad[16];
    float pos[4];
    char gap[35];
    u8 sequence;
    int unused;
    float speed;
} Moby;

typedef struct {
    char pad[73];
    u8 active;
    unsigned short mask;
} Linked;

typedef struct {
    int pad[2];
    float below, above, pitch;
    char gap[20];
    float base;
    int gap2[2];
    float threshold;
    union {unsigned flags; u8 low; } bits;
    char gap3[20];
    float direction[4];
    char gap4[48];
    float ground;
    unsigned result, unused;
    int control;
    int rest[2];
    float tolerance, scale, speed, turn;
    int rest2[2];
    short contact, air;
    int rest3[2];
    float distance, override, maximum;
    int index;
    char more[10];
    u8 left, right, idle, run, previous;
} Attitude;

extern void mobyAttitudeRefreshGroundContact_Metropolis(Moby *, Attitude *, float);
extern float vecLength3_Metropolis(float *);
extern float vaFastArcTan_Metropolis(float, float);
extern Linked *mobyGetLinkedStateObjectValue_Metropolis(Moby *);
extern void mobyAttitudeLoadCachedMobyPosition_Metropolis(Moby *, Attitude *);
extern float vecDistance_Metropolis(float *, float *);
extern float vecDistance3_Metropolis(float *, float *);
extern int mobyAttitudeCheckPathToIndexedTarget_Metropolis(Moby *);
extern void mobyAnimBlendToSequence_Metropolis(Moby *, int, int, int);
extern int mobyAttitudeShouldEmitLimitEffect_Metropolis(Moby *, Attitude *);
extern void mobyColorPulseQueuePushDefault_Metropolis(Moby *, int, int, float *, float);

void mobyAttitudeEvaluateLimitsAndAnimation_Metropolis(
    Moby *m, Attitude *p, float *target)
{
    int reset = 0;

    mobyAttitudeRefreshGroundContact_Metropolis(m, p, 0.f);
    if (m->pos[2] < p->ground - p->below) {
        p->result |= 2;
        reset = 1;
    }
    if (((p->bits.low ^ 1) & 1) && p->air < 5 && p->ground + p->above < m->pos[2]) {
        p->result |= 1;
        reset = 1;
    }
    if (p->contact &&
        vaFastArcTan_Metropolis(p->direction[2], vecLength3_Metropolis(p->direction)) > p->pitch) {
        p->result |= 4;
        reset = 1;
    }

    if (p->index != -1 && p->contact) {
        Linked *linked = mobyGetLinkedStateObjectValue_Metropolis(m);

        if (linked && linked->active && linked->mask && ((linked->mask >> p->index) & 1)) {
            p->result |= 512;
            reset = 1;
        }
    }

    if (reset) {
        mobyAttitudeLoadCachedMobyPosition_Metropolis(m, p);
        mobyAttitudeRefreshGroundContact_Metropolis(m, p, 0.f);
    }

    if (m->pos[2] <= p->ground) {
        if (p->ground <= m->pos[2] - p->tolerance)
            m->pos[2] = p->ground;
        p->air = 0;
        p->contact++;
    } else {
        p->contact = 0;
        p->air++;
    }

    if (p->bits.flags & 1024)
        p->distance = vecDistance_Metropolis(m->pos, target);
    else
        p->distance = vecDistance3_Metropolis(m->pos, target);
    if (p->distance <= p->threshold)
        p->result |= 128;
    if (p->control & 1) {
        if (mobyAttitudeCheckPathToIndexedTarget_Metropolis(m))
            p->control &= ~1;
        else
            p->result |= 256;
    }

    if ((p->bits.flags & 128) && (m->sequence == p->idle || m->sequence == p->run)) {
        float rate = p->override == 0.f ? p->base : p->override;

        m->speed = p->speed / rate;
        if (m->speed > p->maximum)
            m->speed = p->maximum;
        else if (m->speed < 1.f / p->maximum)
            m->speed = 1.f / p->maximum;
    }

    if (p->bits.flags & 64) {
        if ((p->control & 2) && p->turn != 0.f) {
            if (m->sequence == p->idle || m->sequence == p->run) {
                p->previous = m->sequence;
                mobyAnimBlendToSequence_Metropolis(m, p->turn > 0.f ? p->left : p->right, 0, 10);
            }
        } else if ((m->sequence == p->left || m->sequence == p->right) && p->previous != 255) {
            mobyAnimBlendToSequence_Metropolis(m, p->previous, 0, 10);
        }
    }

    if ((p->bits.flags & 512) && mobyAttitudeShouldEmitLimitEffect_Metropolis(m, p))
        mobyColorPulseQueuePushDefault_Metropolis(m, 0, 65536, m->pos, 255.f);
}
