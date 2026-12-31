// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef unsigned char u8;
typedef struct { u8 bytes[1120]; } View;
extern View D_24A040[];
extern u8 *g_cameraTargetModeTable;
extern u8 *D_00248680;
extern float vecDistance3_Metropolis(float *, float *);
extern int spawnPointTransformLocalVector_Metropolis(float *, int, int);
extern int runtimeTableTransformLocalVectorA_Metropolis(float *, int);
extern int runtimeTableTransformLocalVectorB_Metropolis(float *, int);

int cameraTargetModeHasAdvanceTrigger_Metropolis(u8 *camera)
{
    u8 *view = D_24A040[*(int *)(camera + 148)].bytes;
    u8 *entry = *(u8 **)(g_cameraTargetModeTable + *(short *)(camera + 132) * 32 + 28);
    u8 *player = view + 336;
    u8 *current = *(u8 **)(view + 80);
    u8 *p = *(u8 **)(current + 112);
    u8 *spring = p + 384;
    u8 *request = p + 480;

    if (*(short *)(current + 134))
        return 0;
    if (*(short *)(entry + 74))
        return 0;

    if (*(int *)(entry + 52)) {
        if (__builtin_fabsf(*(float *)(spring + 52)) > .01f)
            return 0;
        if (__builtin_fabsf(*(float *)(request + 8)) > .01f)
            return 0;
    }
    if (*(int *)(player + 256) != 100 && *(int *)(player + 256) != 101 &&
        *(float *)(player + 272) > 1.f / 60)
        return 0;

    if (*(int *)(entry + 12) >= 0) {
        register float *pos __asm__("$16") = (float *)(player + 64);
        if (*(int *)(player + 256) == 100 &&
            vecDistance3_Metropolis(pos, (float *)(D_00248680 + *(int *)(entry + 12) * 128 + 48)) < 3.f)
            return 1;
        if (spawnPointTransformLocalVector_Metropolis(pos, *(int *)(entry + 12), 0))
            return 1;
    }

    if (*(int *)(entry + 16) >= 0) {
        register float *pos __asm__("$16") = (float *)(player + 64);
        if (*(int *)(player + 256) == 100 &&
            vecDistance3_Metropolis(pos, (float *)(D_00248680 + *(int *)(entry + 16) * 128 + 48)) < 3.f)
            return 1;
        if (runtimeTableTransformLocalVectorA_Metropolis(pos, *(int *)(entry + 16)))
            return 1;
    }

    if (*(int *)(entry + 8) >= 0) {
        register float *pos __asm__("$16") = (float *)(player + 64);
        if (*(int *)(player + 256) == 100 &&
            vecDistance3_Metropolis(pos, (float *)(D_00248680 + *(int *)(entry + 8) * 128 + 48)) < 3.f)
            return 1;
        if (runtimeTableTransformLocalVectorB_Metropolis(pos, *(int *)(entry + 8)))
            return 1;
    }

    *(short *)(entry + 38) = 1;
    return 0;
}
