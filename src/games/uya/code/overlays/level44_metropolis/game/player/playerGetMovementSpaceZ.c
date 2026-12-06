/* shelf-compile-profile: shared */

struct PlayerMoveSpaceGetZ {
    unsigned char pad0[96];
    float mat6[16];
    unsigned char pad1[6502];
    unsigned char mode;
};

extern void vecTransformByMatrix3_Metropolis(float *, float *, float *);

float playerGetMovementSpaceZ_Metropolis(struct PlayerMoveSpaceGetZ *p, float *pos)
{
    float tmp[4];

    switch (p->mode)
    {
        case 0:
            return pos[2];
        case 1:
        case 2:
            vecTransformByMatrix3_Metropolis(tmp, pos, p->mat6);
            return tmp[2];
    }
    return 0.0f;
}
