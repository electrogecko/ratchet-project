/* shelf-compile-profile: opt_stack */

typedef unsigned int u128 __attribute__((mode(TI)));

struct PlayerMoveSpaceSetZ {
    unsigned char pad0[32];
    float mat2[16];
    float mat6[16];
    unsigned char pad1[6502];
    unsigned char mode;
};

extern void vecTransformByMatrix4_Metropolis(float *, float *, float *);

void playerSetMovementSpaceZ_Metropolis(struct PlayerMoveSpaceSetZ *p, float *out, float *in, float z)
{
    switch (p->mode)
    {
        case 0:
            *(u128 *)out = *(u128 *)in;
            out[2] = z;
            break;
        case 1:
        case 2:
            vecTransformByMatrix4_Metropolis(out, in, p->mat6);
            out[2] = z;
            vecTransformByMatrix4_Metropolis(out, out, p->mat2);
            break;
    }
}
