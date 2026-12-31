// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DD8C0
typedef int qword __attribute__((mode(TI)));

extern unsigned int *D_00249150;
extern qword D_00244640;
extern unsigned int *D_001DD8C0;

void renderDrawPackedVertexQuad_Metropolis(unsigned long *a0, int *a1)
{
    unsigned long *p;
    D_00249150[0] = 0x10000005;
    D_00249150[1] = 0;
    D_00249150[2] = 0;
    D_00249150[3] = 0x50000005;
    D_00249150 += 4;
    *(qword *)D_00249150 = D_00244640;
    D_00249150 += 4;
    p = (unsigned long *)D_00249150;
    p[0] = 0x4C;
    p[1] = a1[0];
    p[2] = a0[0];
    p[3] = a0[2];
    p[4] = a1[1];
    p[5] = a0[1];
    p[6] = a0[3];
    p[7] = 0;
    D_001DD8C0 = D_00249150 + 16;
}
