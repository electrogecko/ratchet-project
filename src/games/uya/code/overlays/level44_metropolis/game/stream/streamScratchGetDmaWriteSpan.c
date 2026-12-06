/* shelf-compile-profile: opt_stack */
typedef struct {
    int pad0[18];
    int f48;
    int f4c;
    int f50;
    int f54;
    int f58;
} Scratch;
void streamScratchGetDmaWriteSpan_Metropolis(int* a0, int* a1, int* a2, int* a3, Scratch* t0, int t1) {
    int cap = t0->f4c;
    int wr = t0->f58;
    int span = ((t1 + cap - wr - 1024) % cap);
    if ((unsigned int)(t1 - wr) < 1024U) {
        *a0 = t0->f48;
        *a1 = 0;
        *a2 = t0->f48;
        *a3 = 0;
        return;
    }
    span = (span / 1024) * 1024;
    if (cap - wr >= span) {
        *a0 = t0->f48 + wr;
        *a1 = span;
        *a2 = 0;
        *a3 = 0;
    } else {
        *a0 = t0->f48 + wr;
        *a1 = t0->f4c - t0->f58;
        *a2 = t0->f48;
        *a3 = span - (t0->f4c - t0->f58);
    }
}
