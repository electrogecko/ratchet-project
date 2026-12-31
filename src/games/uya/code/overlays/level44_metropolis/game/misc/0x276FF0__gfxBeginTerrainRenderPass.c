// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DD8C0
extern char *D_00249150;
extern char *D_0024904C;
extern int D_00240474;
extern int D_00240470;
extern char *D_001DD8C0;
extern float D_00249FC0[];
extern char D_002B6800[];
extern void matrixInitIdentity4x4_Metropolis(float *);
extern void vecScale_Metropolis(float *, float *, float);
extern void matrixMultiply4x4_Metropolis(float *, float *, float *);
extern void func_004C1498(int, float *, int);
extern void func_1264E0(int);
extern void func_004B8C48(void);
extern void gfxFlushTerrainRenderDma_Metropolis(void);
extern void memOrBlock16_Metropolis(void *, int, int);

void gfxBeginTerrainRenderPass_Metropolis(void)
{
    float mat[16];
    char *p = D_00249150;
    D_0024904C = p;
    p += 0x10;
    D_00240470 = D_00240474;
    D_001DD8C0 = p;
    matrixInitIdentity4x4_Metropolis(mat);
    vecScale_Metropolis(&mat[12], D_00249FC0, -1024.0f);
    mat[15] = 1.0f;
    matrixMultiply4x4_Metropolis(mat, D_00249FC0 - 0x40, mat);
    func_004C1498(5, mat, 4);
    func_004C1498(0x14D, mat, 4);
    func_1264E0(0);
    func_004B8C48();
    gfxFlushTerrainRenderDma_Metropolis();
    memOrBlock16_Metropolis(D_002B6800, 0x3000, 0x40);
}
