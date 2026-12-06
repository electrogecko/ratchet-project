/* shelf-compile-profile: opt_stack */

struct PlayerMoveSpaceScaleXY {
    unsigned char pad0[32];
    float mat2[16];
    float mat6[16];
    unsigned char pad1[6502];
    unsigned char mode;
};

extern void vecTransformByMatrix4_Metropolis(float *, float *, float *);

void playerScaleMovementSpaceXY_Metropolis(struct PlayerMoveSpaceScaleXY *p, float *out, float *in, float scale)
{
    switch (p->mode)
    {
        case 0:
            out[0] *= scale;
            out[1] *= scale;
            break;
        case 1:
        case 2:
            vecTransformByMatrix4_Metropolis(out, in, p->mat6);
            out[0] *= scale;
            out[1] *= scale;
            vecTransformByMatrix4_Metropolis(out, out, p->mat2);
            break;
    }
}
