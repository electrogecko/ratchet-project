// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DC7C0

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

extern int D_002412A8, D_00242A94, D_001DC7C0;
extern u8 *D_00247ED0;
typedef struct { u8 pad[1112]; int mode, tail; } View;
extern View D_0024A040[];
extern Moby *D_002485DC, *D_002485E4;
extern void requestCinematicScale(int, int, int, float, float, float, float)
    __asm__("cameraRequestProjectionScaleTransition_Metropolis");

void cameraBeginCinematicFadeAndRevealMobys_Metropolis(u8 *camera)
{
    u8 *state;
    register View *views __asm__("$3");
    register int index __asm__("$2");
    Moby *m, *end;

    if (*(int *)(camera + 148) > 0 || D_002412A8)
        return;
    state = *(u8 **)(D_00247ED0 + *(short *)(camera + 132) * 32 + 28);
    if (D_00242A94)
        D_001DC7C0 = 0;
    else
        *(short *)(state + 68) = 30;

    requestCinematicScale(0, 0, 0, 1.11002934f, 0.005f, 0.2f, 0.f);
    end = D_002485E4;
    m = D_002485DC;
    views = D_0024A040;
    index = *(int *)(camera + 148);
    *(short *)(camera + 126) = 4;
    ((View *)(index * 1120 + (unsigned)views))->mode = 3;

    /* Retail keeps a contiguous group of class IDs in registers across the scan. */
    if (m < end) {
        register Moby *bound __asm__("$5") = end;
        int c7784 = 7784;
        register int c7687 __asm__("$23") = 7687;
        register int c7419 __asm__("$22") = 7419;
        register int c7799 __asm__("$21") = 7799;
        register int c7800 __asm__("$20") = 7800;
        register int c7421 __asm__("$19") = 7421;
        register int c7422 __asm__("$18") = 7422;
        register int c7756 __asm__("$17") = 7756;
        register int c7781 __asm__("$25") = 7781;
        register int c7757 __asm__("$24") = 7757;
        register int c7785 __asm__("$16") = 7785;
        register int c7769 __asm__("$15") = 7769;
        register int c7802 __asm__("$14") = 7802;
        register int c7811 __asm__("$13") = 7811;
        register int c4253 __asm__("$12") = 4253;
        register int c4250 __asm__("$11") = 4250;
        register int c4254 __asm__("$10") = 4254;
        register int c4255 __asm__("$9") = 4255;
        register int c6683 __asm__("$8") = 6683;
        register int c6801 __asm__("$7") = 6801;
        __asm__ ("" : "+r"(c7784), "+r"(bound));

        do {
            register int id __asm__("$3") = m->cls;
            if (id == 5916 || id == 6347 || id == 6348 || id == 6351 || id == 6349 ||
                id == 6876 || id == 5851 || id == 7420 || id == c7784 || id == c7687 ||
                id == c7419 || id == c7799 || id == c7800 || id == c7421 || id == c7422 ||
                id == c7756 || id == c7781 || id == c7757 || id == c7785 || id == c7769 ||
                id == c7802 || id == c7811 || id == c4253 || id == c4250 || id == c4254 ||
                id == c4255 || id == c6683 || id == c6801 || id == 4244 || id == 4231 ||
                id == 4246 || id == 4233 || id == 4234 || id == 6315 || id == 6367 ||
                id == 4248 || id == 4249 || id == 4260 || id == 4261 || id == 4263 ||
                id == 7133 || id == 7134) {
                register unsigned long keepHidden __asm__("$4") = 0x40UL << 32;
                if ((m->flags.all & (0x1040UL << 32)) != keepHidden)
                    m->flags.halves.high &= ~1;
            }
        } while (++m < bound);
    }
}
