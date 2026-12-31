// shelf-compile-profile: g32_strict_ps2eeas_g32

extern char *volatile D_002494C0[8];
extern char *volatile D_002494E0[8];
extern char *D_00249500[8];
extern int D_00246060[8];
extern volatile int D_00246080[8];
extern char D_0033FCC8[];
extern int D_002464E8[1];

void guberObjectPoolInitFamily7_Metropolis(unsigned slot)
{
    int i;
    D_002494C0[slot] = 0;
    D_00249500[slot] = D_0033FCC8;
    D_002494E0[slot] = D_0033FCC8;
    for (i = 0; i < D_00246060[slot]; ++i) {
        char *o = D_00249500[slot] + i * D_00246080[slot];
        *(char **)(o + 20) = (char *)D_002464E8;
        if (!i) *(char **)(o + 16) = 0;
        else *(char **)(o + 16) = D_00249500[slot] + (i - 1) * D_00246080[slot];
        if (i == D_00246060[slot] - 1) *(char **)(o + 12) = 0;
        else *(char **)(o + 12) = D_00249500[slot] + (i + 1) * D_00246080[slot];
    }
}
