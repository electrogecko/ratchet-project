/* shelf-compile-profile: g8_opt_stack */
extern void mobyGetColorRgb_Metropolis(void *m, int *r, int *g, int *b);
int func_0047CB88(void *m) {
    int r, g, b;
    int col;
    mobyGetColorRgb_Metropolis(m, &r, &g, &b);
    col = (g << 8) | 0x80000000;
    return ((b << 16) | col) | r;
}
