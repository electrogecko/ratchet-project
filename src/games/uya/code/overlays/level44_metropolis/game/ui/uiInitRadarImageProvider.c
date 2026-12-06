/* shelf-compile-profile: opt_stack_nosplit */
typedef struct {
    int f0;
    void *f4;
    int f8;
    int fc;
    int f10;
} RadarImageProvider;

extern void *D_002439A8;

void *uiInitRadarImageProvider_Metropolis(RadarImageProvider *a0) {
    a0->f0 = 1;
    a0->f4 = &D_002439A8;
    a0->f8 = 0;
    a0->fc = 0;
    a0->f10 = 0;
    return a0;
}
