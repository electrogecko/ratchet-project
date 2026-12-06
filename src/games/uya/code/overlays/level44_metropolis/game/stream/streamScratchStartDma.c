/* shelf-compile-profile: opt_stack_nosplit */
typedef struct {
    int f0;
    int f4;
    int pad8[3];
    int f14;
    int f18;
    int pad1c[11];
    int f48;
    int f4c;
    int pad50[3];
    int f5c;
} Scratch;

void func_194E58(int, int, int, int, int);

void streamScratchStartDma_Metropolis(Scratch* a0) {
    if (a0->f4 != 3) {
        func_194E58(a0->f48, (a0->f4c / 1024) * 1024, a0->f48 + a0->f5c, 0, 0);
    } else {
        func_194E58(a0->f48, (a0->f4c / 1024) * 1024, a0->f5c, a0->f14, a0->f18);
    }
    a0->f0 = 2;
}
