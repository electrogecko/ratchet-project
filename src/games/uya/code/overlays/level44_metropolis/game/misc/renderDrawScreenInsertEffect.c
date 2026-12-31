// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
struct GsCtx
{
    int f0, f4, f8;
};

struct DispInfo
{
    char pad0[0x150];
    short w;
    short h;
};

extern struct GsCtx D_001FC5D0;
extern struct DispInfo D_00228700;
extern void vaVU0_addGSRegister_Metropolis(int, unsigned long);
extern void renderDrawSolidRect_Metropolis(int, int, int, int, unsigned long);

void renderDrawScreenInsertEffect_Metropolis(char *eff)
{
    if (*(unsigned long *)(eff + 8) != 0)
    {
        vaVU0_addGSRegister_Metropolis(0x42, *(unsigned long *)(eff + 8) & 0xFF000000FFUL);
    }
    if (*(unsigned int *)(eff + 4) & 0xFF000000U)
    {
        vaVU0_addGSRegister_Metropolis(0x4E, ((unsigned long)(D_001FC5D0.f8 >> 13)) | 0x01000000UL | 0x100000000UL);
        renderDrawSolidRect_Metropolis(0, D_00228700.h, 0, D_00228700.w, *(unsigned int *)(eff + 4));
        vaVU0_addGSRegister_Metropolis(0x4E, ((unsigned long)(D_001FC5D0.f8 >> 13)) | 0x01000000UL);
    }
    if (*(unsigned long *)(eff + 8) != 0)
    {
        vaVU0_addGSRegister_Metropolis(0x42, 0x8000000044UL);
    }
}
