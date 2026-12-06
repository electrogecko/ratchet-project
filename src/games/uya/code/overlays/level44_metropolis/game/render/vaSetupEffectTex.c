/* shelf-compile-profile: opt_stack */
extern int D_003A1060[];
extern unsigned long vaGetEffectTex_Metropolis(int a1);

void vaSetupEffectTex_Metropolis(unsigned char *a0, int a1, int a2, unsigned long a3) {
    unsigned long *tex = (unsigned long *)a0;
    int *tbl;
    unsigned long v0 = vaGetEffectTex_Metropolis(a1);
    tex[15] = v0;
    tex[16] = 0xff9000000260UL;
    tex[14] = 0;
    tbl = D_003A1060 + a2 * 5;
    tex[17] = (unsigned long)tbl[0]
           | ((unsigned long)tbl[1] << 2)
           | ((unsigned long)tbl[2] << 4)
           | ((unsigned long)tbl[3] << 6)
           | (a3 << 32);
}
