// shelf-compile-profile: g8_opt_stack_fpu2_ps2eeas_g8

typedef unsigned char u8;

typedef struct {
    u8 pad[48];
    union {
        unsigned long all;
        struct { unsigned low; unsigned short high; } halves;
    } flags;
    u8 gap[114];
    short cls;
    u8 rest[84];
} Moby;

extern float D_00248050;
extern u8 *D_00247ED0;
extern Moby *D_002485DC, *D_002485E4;
extern float angleAddWrapPi_Metropolis(float, float);
extern void requestCinematicScale(int, int, int, float, float, float, float)
    __asm__("cameraRequestProjectionScaleTransition_Metropolis");
extern void matrixFromEuler4x4_Metropolis(float *, float *);
extern void memCopy_Metropolis(u8 *, float *, int);

void cameraUpdateCinematicFadeAndHideMobys_Metropolis(u8 *arg)
{
    register u8 *camera __asm__("$17") = arg;
    float matrix[16] __attribute__((aligned(16)));
    float *angles;
    register u8 *state __asm__("$16");
    register Moby *m __asm__("$5");
    register Moby *end __asm__("$4");
    __asm__ ("" : "+r"(camera));

    if (*(int *)(camera + 148) > 0)
        return;
    angles = (float *)(camera + 64);
    state = *(u8 **)(D_00247ED0 + *(short *)(camera + 132) * 32 + 28);
    m = D_002485DC;
    end = D_002485E4;

    /* Retail keeps a contiguous group of class IDs in registers across the scan. */
    if (m < end) {
        int c7800 = 7800;
        register int c7421 __asm__("$23") = 7421;
        register int c7422 __asm__("$22") = 7422;
        register int c7756 __asm__("$21") = 7756;
        register int c7781 __asm__("$20") = 7781;
        register int c7757 __asm__("$19") = 7757;
        register int c7785 __asm__("$18") = 7785;
        register int c7769 __asm__("$25") = 7769;
        register int c7802 __asm__("$24") = 7802;
        register int c7811 __asm__("$15") = 7811;
        register int c4253 __asm__("$14") = 4253;
        register int c4250 __asm__("$13") = 4250;
        register int c4254 __asm__("$12") = 4254;
        register int c4255 __asm__("$11") = 4255;
        register int c6683 __asm__("$10") = 6683;
        register int c6801 __asm__("$9") = 6801;
        register int c4244 __asm__("$8") = 4244;
        register int c4231 __asm__("$7") = 4231;
        register int c4246 __asm__("$6") = 4246;
        __asm__ ("" : "+r"(c7800));

        do {
            register int id __asm__("$3") = m->cls;
            if (id == 5916 || id == 6347 || id == 6348 || id == 6351 || id == 6349 ||
                id == 6876 || id == 5851 || id == 7420 || id == 7784 || id == 7687 ||
                id == 7419 || id == 7799 || id == c7800 || id == c7421 || id == c7422 ||
                id == c7756 || id == c7781 || id == c7757 || id == c7785 || id == c7769 ||
                id == c7802 || id == c7811 || id == c4253 || id == c4250 || id == c4254 ||
                id == c4255 || id == c6683 || id == c6801 || id == c4244 || id == c4231 ||
                id == c4246 || id == 4233 || id == 4234 || id == 6315 || id == 6367 ||
                id == 4248 || id == 4249 || id == 4260 || id == 4261 || id == 4263 ||
                id == 7133 || id == 7134)
                m->flags.halves.high |= 1;
        } while (++m < end);
    }

    *(float *)(camera + 72) = angleAddWrapPi_Metropolis(*(float *)(camera + 72), 0.004363323562f);
    (*(short *)(state + 72))++;

    requestCinematicScale(0, 0, 0, 1.221730471f, 0.005f, 0.2f, 0.f);

    if (*(short *)(state + 68) >= 0) {
        float fade = *(short *)(state + 68) / 30.f;
        if (fade > 1.f)
            fade = 1.f;
        if (fade < 0.f)
            fade = 0.f;
        D_00248050 = fade;
        (*(short *)(state + 68))--;
    }

    if (*(short *)(state + 70) >= 0) {
        float fade = *(short *)(state + 70) / 30.f;
        if (fade > 1.f)
            fade = 1.f;
        if (fade < 0.f)
            fade = 0.f;
        D_00248050 = 1.f - fade;
        (*(short *)(state + 70))--;
    }

    matrixFromEuler4x4_Metropolis(matrix, angles);
    memCopy_Metropolis(camera, matrix, 48);
}
