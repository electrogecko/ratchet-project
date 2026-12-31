// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
typedef int qword __attribute__((mode(TI)));
struct RotOut
{
    qword f0;
    qword f10;
    qword f20;
    char pad30[0xC];
    int flags;
};
extern void matrixFromEuler4x4_Metropolis(float *, qword *);
extern void matrixTranspose3x3To4x4_Metropolis(float *, float *);
extern void matrixMultiply4x4_Metropolis(float *, float *, float *);
extern void matrixExtractEulerLikeRotation_Metropolis(float *, struct RotOut *);

void rotationDeltaFromEulerFrames_Metropolis(struct RotOut *out, qword *a1, qword *a2, qword *a3)
{
    float m0[16];
    float m1[16];
    float m2[16];
    float m3[16];
    matrixFromEuler4x4_Metropolis(m0, a2);
    matrixTranspose3x3To4x4_Metropolis(m1, m0);
    matrixFromEuler4x4_Metropolis(m2, a3);
    matrixMultiply4x4_Metropolis(m3, m1, m2);
    matrixExtractEulerLikeRotation_Metropolis(m3, out);
    if ((out->flags & 2) != 0)
    {
        out->f20 = *a2;
    }
    out->f10 = *a1;
}
