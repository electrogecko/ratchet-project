// shelf-compile-profile: g32_strict_ps2eeas_g32

extern char *volatile D_00249520[8];
extern char *volatile D_00249540[8];
extern char *D_00249560[8];
extern int D_00246130[8];
extern volatile int D_00246150[8];
extern char D_0034A4F8[];
extern int D_002460A0[1];

void guberMasterPoolInitFamily6_Metropolis(unsigned slot)
{
    int i;
    D_00249520[slot] = 0;
    D_00249560[slot] = D_0034A4F8;
    D_00249540[slot] = D_0034A4F8;
    for (i = 0; i < D_00246130[slot]; ++i) {
        char *o = D_00249560[slot] + i * D_00246150[slot];
        *(char **)(o + 12) = (char *)D_002460A0;
        if (!i) *(char **)(o + 8) = 0;
        else *(char **)(o + 8) = D_00249560[slot] + (i - 1) * D_00246150[slot];
        if (i == D_00246130[slot] - 1) *(char **)(o + 4) = 0;
        else *(char **)(o + 4) = D_00249560[slot] + (i + 1) * D_00246150[slot];
    }
}
