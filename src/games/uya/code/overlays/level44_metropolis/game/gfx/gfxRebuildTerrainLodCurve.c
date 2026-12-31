// shelf-compile-profile: g8_opt_stack_fpu2_ps2eeas_g8

extern float D_00249030[4], D_00259BB0[], D_003B8170[16];
extern int D_00249040[4];
extern void memClearBlock16_Metropolis(void *, int);

void gfxRebuildTerrainLodCurve_Metropolis(void)
{
    float scale = D_00259BB0[0];
    float far = D_00249030[0] * scale;
    float mid = D_00249030[1] * scale;
    float near = D_00249030[2] * scale;
    float outer = 1.0f / (far - mid);
    float inner = 1.0f / (mid - near);

    D_00249040[0] = (int)(D_00249030[0] * 1024.0f);
    D_00249040[1] = (int)(D_00249030[1] * 1024.0f);
    D_00249040[2] = (int)(D_00249030[2] * 1024.0f);

    memClearBlock16_Metropolis(D_003B8170, 64);
    D_003B8170[7] = mid;
    D_003B8170[13] = mid * inner;
    D_003B8170[0] = outer * 0.5f;
    D_003B8170[8] = mid * outer * -0.5f;
    D_003B8170[4] = inner * 0.5f;
    D_003B8170[1] = -outer;
    D_003B8170[3] = far;
    {
        register float farBias __asm__("$f4") = far * outer;
        D_003B8170[9] = farBias;
    }
    D_003B8170[5] = -inner;
    D_003B8170[12] = near * inner * -0.5f;
}
