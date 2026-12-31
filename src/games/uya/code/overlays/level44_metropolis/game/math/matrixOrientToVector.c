// shelf-compile-profile: g8_opt_stack_fpu2_eeas_loop6_g0

extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern float vecLength_Metropolis(const float *vector);
extern void vecScale_Metropolis(float *out, const float *src, float scale);
extern void vecCross_Metropolis(float *out, const float *a, const float *b);
extern void matrixBuildRotation3x3FromVector_Metropolis(const float *rotation, float *matrix);
extern void matrixMultiply3x3_Metropolis(float *out, const float *a, const float *b);
extern void memCopy_Metropolis(void *out, const void *in, int size);

void matrixOrientToVector_Metropolis(float *matrix, const float *direction, float *rotationOut)
{
    /* Rows 0-2 hold the rotation matrix, followed by the quaternion and unit direction. */
    float temp[5][4] __attribute__((aligned(16)));
    float *unit = temp[4];
    float length;
    float w;

    vecNormalizeToLength_Metropolis(unit, direction, 1.0f);
    vecCross_Metropolis(temp[3], unit, matrix + 8);
    vecScale_Metropolis(temp[3], temp[3], 0.5f);
    length = vecLength_Metropolis(temp[3]);
    w = 1.0f - length * length;
    __asm__ ("sqrt.s %0,%1" : "=f"(w) : "f"(w));
    temp[3][3] = -w;
    matrixBuildRotation3x3FromVector_Metropolis(temp[3], temp[0]);
    matrixMultiply3x3_Metropolis(matrix, temp[0], matrix);
    if (rotationOut)
        memCopy_Metropolis(rotationOut, temp[0], 0x30);
}
