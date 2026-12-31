// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
struct MemLayout
{
    int f00;
    int f04;
    int f08;
    int f0c;
    int f10;
    int f14;
    int f18;
    char pad1c[0x4C];
    int f68;
    int f6c;
    int f70;
    int f74;
    int f78;
    int f7c;
    int f80;
    int f84;
    int f88;
    int f8c;
    int f90;
    int f94;
    int f98;
    int f9c;
};
extern struct MemLayout D_0025B940;
extern char D_00550A7F[];
extern int g_gfxFrameDmaBufferSize_Metropolis;
extern char D_01F38000[];
extern char D_01FFC000[];
extern void func_11D534(void *, int, int);

void levelInitMemoryLayout_Metropolis(void)
{
    unsigned int base;
    unsigned int t6, a2, t5;
    unsigned int t0, a3, v1;
    func_11D534(&D_0025B940, 0, 0xA0);
    D_0025B940.f00 = 0;
    base = ((unsigned int)D_00550A7F) & 0xFFFFF000U;
    D_0025B940.f04 = 0x100000;
    D_0025B940.f08 = base;
    D_0025B940.f0c = base;
    t6 = base + g_gfxFrameDmaBufferSize_Metropolis;
    D_0025B940.f10 = t6;
    a2 = t6 + g_gfxFrameDmaBufferSize_Metropolis;
    D_0025B940.f14 = a2;
    t5 = a2 + 0x100000;
    D_0025B940.f18 = t5;
    D_0025B940.f68 = t5;
    t0 = (unsigned int)D_01F38000;
    D_0025B940.f88 = t0;
    a3 = t0 - 0x40000;
    D_0025B940.f84 = a3;
    D_0025B940.f8c = (unsigned int)D_01FFC000;
    v1 = a3 - 0x64000;
    D_0025B940.f80 = v1;
    D_0025B940.f7c = v1;
    D_0025B940.f6c = v1;
    D_0025B940.f90 = 0x7000000;
    D_0025B940.f94 = 0x7100000;
    D_0025B940.f98 = 0x7180000;
    D_0025B940.f9c = 0x7200000;
}
