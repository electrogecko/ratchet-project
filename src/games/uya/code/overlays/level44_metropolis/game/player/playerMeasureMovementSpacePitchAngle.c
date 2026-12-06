/* shelf-compile-profile: opt_stack */

typedef unsigned int u128 __attribute__((mode(TI)));

struct PlayerMoveSpacePitch {
    unsigned char pad0[96];
    float mat6[16];
    unsigned char pad1[6502];
    unsigned char mode;
};

extern float vecLength3_Metropolis(float *);
extern void vecTransformByMatrix4_Metropolis(float *, float *, float *);
extern float vaFastArcTan_Metropolis(float, float);

float playerMeasureMovementSpacePitchAngle_Metropolis(struct PlayerMoveSpacePitch *p, float *v)
{
    float tmp[4];

    switch (p->mode)
    {
        case 0:
            return vaFastArcTan_Metropolis(v[2], vecLength3_Metropolis(v));
        case 1:
        case 2:
            *(u128 *)tmp = *(u128 *)v;
            vecTransformByMatrix4_Metropolis(tmp, tmp, p->mat6);
            return vaFastArcTan_Metropolis(tmp[2], vecLength3_Metropolis(tmp));
    }
    return 0.0f;
}
