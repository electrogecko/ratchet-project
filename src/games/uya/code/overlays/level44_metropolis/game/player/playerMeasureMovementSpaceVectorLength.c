/* shelf-compile-profile: opt_stack */

struct PlayerMoveSpaceMeasLen {
    unsigned char pad0[6662];
    unsigned char mode;
    unsigned char pad1[2845];
    unsigned char *moby;
};

extern float vecLength3_Metropolis(float *);
extern void matrixFromEuler4x4_Metropolis(float *, unsigned char *);
extern void matrixTranspose3x3To4x4_Metropolis(float *, float *);
extern void vecTransformByMatrix4_Metropolis(float *, float *, float *);

float playerMeasureMovementSpaceVectorLength_Metropolis(struct PlayerMoveSpaceMeasLen *p, float *vec)
{
    float m1[16];
    float m2[16];
    float v[4];

    switch (p->mode)
    {
        case 0:
            return vecLength3_Metropolis(vec);
        case 1:
        case 2:
            matrixFromEuler4x4_Metropolis(m1, p->moby + 240);
            matrixTranspose3x3To4x4_Metropolis(m2, m1);
            vecTransformByMatrix4_Metropolis(v, vec, m2);
            return vecLength3_Metropolis(v);
    }
    return 0.0f;
}
