// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DC95C
extern int D_00242A98;
extern int D_002481E8;
extern char *D_001DC95C;
extern char D_001FE1A0[];
extern int vaSoundPlayFunc_Metropolis(char *, int, int, int, int);

int soundPlayIndexedGlobalVariant_Metropolis(unsigned int a0, int a1, int a2, int a3, int t0, int t1)
{
    int idx;
    int h;
    if (a0 == 0xFFFFFFFFU)
    {
        return -1;
    }
    idx = (a0 * 4 + a1 * 2 + a2) + D_00242A98;
    if (idx >= D_002481E8)
    {
        return -1;
    }
    h = vaSoundPlayFunc_Metropolis(D_001DC95C + idx * 32, a3, t0, 0, t1);
    if (h >= 0)
    {
        char *slot = D_001FE1A0 + (h << 7);
        *(int *)(slot + 0xDC) = t0;
        *(short *)(slot + 0xCA) = idx;
    }
    return h;
}
