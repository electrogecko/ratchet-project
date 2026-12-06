/* shelf-compile-profile: opt_stack */

struct PlayerMoveSpaceLen {
    unsigned char pad0[32];
    float mat2[16];
    float mat6[16];
    unsigned char pad1[6502];
    unsigned char mode;
};

extern void vecTransformByMatrix4_Metropolis(float *, float *, float *);
extern void vecNormalize3ToLength_Metropolis(float *, float *, float);

void playerSetMovementSpaceVectorLength_Metropolis(struct PlayerMoveSpaceLen *p, float *out, float *in, float len)
{
    switch (p->mode)
    {
        case 0:
            vecNormalize3ToLength_Metropolis(out, in, len);
            break;
        case 1:
        case 2:
            vecTransformByMatrix4_Metropolis(out, in, p->mat6);
            vecNormalize3ToLength_Metropolis(out, out, len);
            vecTransformByMatrix4_Metropolis(out, out, p->mat2);
            break;
    }
}
