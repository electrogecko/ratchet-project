// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D71AC
extern float D_001D71AC;
extern float D_00249FE0[];
extern void vecNormalizeToLengthWrapper_Metropolis(float *, float *, float);
extern void matrixBuildRotation3x3FromVector_Metropolis(float *, float *);
extern void matrixMultiply3x3_Metropolis(float *, float *, float *);

void modeOverlayApplyPlayerYawToViewMatrix_Metropolis(float *yaw)
{
    float vec[4];
    float mat[12];
    float rad = (*yaw) * ((D_001D71AC * 0.01745329238474369f) * 0.01666666753590107f);
    vecNormalizeToLengthWrapper_Metropolis(vec, D_00249FE0, rad);
    matrixBuildRotation3x3FromVector_Metropolis(vec, mat);
    matrixMultiply3x3_Metropolis(D_00249FE0, mat, D_00249FE0);
}
