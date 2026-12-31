/* The overlay GP alias and two FPU idle slots are selected in the build profile. */
typedef unsigned char u8;
extern u8 *g_cameraTargetModeTable;
extern int g_splitScreenLast;
extern int D_002412A8;
extern float D_248050;

int func_00434A28(u8 *camera)
{
    u8 *entry;
    float alpha;

    if (*(int *)(camera + 148) > 0)
        return -1;

    entry = *(u8 **)(g_cameraTargetModeTable + *(short *)(camera + 132) * 32 + 28);
    if (!g_splitScreenLast && *(short *)(entry + 68) > 0) {
        alpha = *(short *)(entry + 68) / 30.f;
        if (alpha > 1.f)
            alpha = 1.f;
        if (alpha < 0.f)
            alpha = 0.f;
        D_248050 = alpha;
        (*(short *)(entry + 68))--;
    }
    return D_002412A8 ? 1 : -1;
}
