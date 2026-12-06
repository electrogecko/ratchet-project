/* shelf-compile-profile: opt_stack */
typedef struct {
    unsigned char pad0[80];
    void *f50;
    unsigned char pad54[1120 - 84];
} CamSrc;

typedef struct {
    unsigned char pad0[112];
    void *f70;
    unsigned char pad74[176 - 116];
} CamDst;

extern CamSrc D_0024A040[];
extern CamDst D_002536D0[];
extern unsigned char D_00254350[];
extern void memCopyBlock16_Metropolis(void *dst, void *src, int size);

void cameraRefreshPlayerViewMatrices_Metropolis(int a0) {
    CamDst *s2 = &D_002536D0[a0];
    unsigned char *s0;
    CamSrc *src = (CamSrc *)(a0 * 1120 + (unsigned int)D_0024A040);
    memCopyBlock16_Metropolis(s2, src->f50, 176);
    s0 = D_00254350 + a0 * 1920;
    memCopyBlock16_Metropolis(s0, D_00254350 - 1280 + a0 * 1920, 640);
    s2->f70 = s0;
}
