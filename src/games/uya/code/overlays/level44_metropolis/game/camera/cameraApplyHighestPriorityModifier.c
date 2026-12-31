// shelf-compile-profile: g16_opt_stack_ps2eeas_g16

typedef struct {
    float distance, offset, height, collision, projection, scale;
    unsigned char reset, smooth;
    short flags;
    unsigned char priority, active, forward, timed;
    float direction[4];
    short timer, duration;
    int degrees, life, override;
} Modifier;

extern Modifier D_00255D10[][32];
extern int D_00248000[4];
extern float *D_002412E4;
extern void cameraModifierExpireSlot_Metropolis(int, Modifier *);
extern void cameraRequestProjectionScaleTransition_Metropolis(int, float, float, float, int, int, float);
extern void cameraRequestDistanceSpring_Metropolis(int, float, float, int);
extern void cameraRequestCollisionDistanceReset_Metropolis(int);
extern void cameraRequestDistanceOffset_Metropolis(int, float, float);
extern void cameraSetCollisionDistanceTarget_Metropolis(int, float);
extern void cameraRequestHeightOffset_Metropolis(int, float, float, int);
extern void cameraSetDistanceScalePlayerIndex_Metropolis(int, float);
extern void cameraOrDistanceRequestFlags_Metropolis(int, int);
extern void cameraMarkPlayerOverrideReady_Metropolis(int);
extern void cameraSetFollowModeShort_Metropolis(int, int);
extern void cameraMarkSmoothingRequestDirty_Metropolis(int);
extern void cameraSetModeTargetRates_Metropolis(int, float, float);
extern void cameraSetModeBlendRates_Metropolis(int, float, float);
extern void cameraRequestForwardProjection_Metropolis(int, float *, float, float);
extern int vaFastDecTimeShort_Metropolis(short *);

static inline float magnitude(float v)
{
    __asm__("abs.s %0,%1" : "+f"(v));
    return v;
}

int cameraApplyHighestPriorityModifier_Metropolis(int player)
{
    int best = -1, priority = -1, i;
    Modifier *m;

    for (i = 0; i < 32; i++) {
        if (D_00255D10[player][i].active) {
            m = &D_00255D10[player][i];
            if (m->life && !--m->life) {
                cameraModifierExpireSlot_Metropolis(player, m);
                continue;
            }
            if (m->priority > priority) {
                priority = m->priority;
                best = i;
            }
        }
    }

    /* Projection checks add the slot offset before the player stride. */
    if (best >= 0 && D_00248000[player] >= 0 && best != D_00248000[player] &&
        ((Modifier *)((unsigned)D_00255D10 + D_00248000[player] * sizeof(Modifier) +
                      player * sizeof(D_00255D10[0])))->projection >= 0.f &&
        ((Modifier *)((unsigned)D_00255D10 + best * sizeof(Modifier) +
                      player * sizeof(D_00255D10[0])))->projection < 0.f)
        cameraRequestProjectionScaleTransition_Metropolis(player, 1.11002934f, .005f, .2f, 0, 3, 0.f);

    D_00248000[player] = best;
    if (best >= 0) {
        m = &D_00255D10[player][best];
        if (m->distance >= 0.f) {
            cameraRequestDistanceSpring_Metropolis(player, m->distance, .001f, 0);
            if (m->distance < 4.64f || m->distance > 6.f)
                cameraRequestCollisionDistanceReset_Metropolis(player);
        }
        if (m->offset >= 0.f)
            cameraRequestDistanceOffset_Metropolis(player, m->offset, .001f);
        if (magnitude(m->collision + 1.f) > .001f)
            cameraSetCollisionDistanceTarget_Metropolis(player, m->collision);
        if (m->height >= 0.f)
            cameraRequestHeightOffset_Metropolis(player, m->height, .005f, 0);
        if (m->scale >= 0.f)
            cameraSetDistanceScalePlayerIndex_Metropolis(player, m->scale);

        if (m->flags) {
            if (m->flags == 1)
                cameraOrDistanceRequestFlags_Metropolis(player, -1);
            else if (m->flags == 2)
                cameraOrDistanceRequestFlags_Metropolis(player, 1);
            else if (m->flags == 3)
                cameraOrDistanceRequestFlags_Metropolis(player, 2);
        }
        if (m->override)
            cameraMarkPlayerOverrideReady_Metropolis(player);

        if (m->reset) {
            cameraRequestCollisionDistanceReset_Metropolis(player);
            cameraSetFollowModeShort_Metropolis(player, 0);
            cameraMarkSmoothingRequestDirty_Metropolis(player);
            cameraSetModeTargetRates_Metropolis(player, .01f, .2f);
            cameraSetModeBlendRates_Metropolis(player, .03f, .2f);
        }
        if (m->smooth) {
            cameraMarkSmoothingRequestDirty_Metropolis(player);
            cameraSetModeBlendRates_Metropolis(player, .03f, .2f);
            cameraSetModeTargetRates_Metropolis(player, .0075f, .2f);
        }

        if (m->projection >= 0.f)
            cameraRequestProjectionScaleTransition_Metropolis(player, m->projection, .005f, .2f, 0, 3, 0.f);
        if ((float)m->forward > 0.f)
            cameraRequestForwardProjection_Metropolis(player, m->direction, m->degrees * .017453292f, 0.f);
        if ((float)m->timed > 0.f) {
            if (vaFastDecTimeShort_Metropolis(&m->timer))
                cameraRequestForwardProjection_Metropolis(player, m->direction, m->degrees * .017453292f, 0.f);
            if (magnitude(D_002412E4[64]) > .01f || magnitude(D_002412E4[65]) > .01f)
                m->timer = m->duration;
        }
        return best;
    }
    return -1;
}
