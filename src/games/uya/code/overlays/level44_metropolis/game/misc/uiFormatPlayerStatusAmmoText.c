// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D7F40 D_1D7F48 D_001D7F18 D_001D7F20 D_001D7F30
extern unsigned char D_001D7F40[4];
extern int D_1D7F48[2];
extern unsigned char D_001D7F18[4];
extern int D_001D7F20[2];
extern int D_001D7F30[2];
extern char D_002B1F40[][0x18];
extern char D_00243878[];
extern char D_00243880[];
extern void func_120048(char *, char *, ...);

void uiFormatPlayerStatusAmmoText_Metropolis(int ammo, int maxAmmo, int slot)
{
    if (D_001D7F40[slot] != 0)
    {
        D_1D7F48[slot] = 0;
    }
    D_001D7F40[slot] = 0;
    if (D_001D7F18[slot] != 0)
    {
        D_001D7F20[slot] = ammo;
        D_001D7F30[slot] = maxAmmo;
    }
    if (ammo == 0 && maxAmmo == 0)
    {
        func_120048(D_002B1F40[slot], D_00243878);
    }
    else
    {
        func_120048(D_002B1F40[slot], D_00243880, ammo, maxAmmo);
    }
}
