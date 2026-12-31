// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DAF74 D_001DAF78 D_001DAF7C D_001DAF80
extern int D_00240480, D_00240484;
extern float D_001DAF74, D_001DAF78, D_001DAF7C, D_001DAF80;
extern char D_0034FC20[];
extern int func_120884(char *);
extern void func_00456210(int, int, int, int, unsigned long, char *, int);

void func_0053E5F0(void)
{
    int x0 = (int)(D_001DAF74 * (float)D_00240480);
    int y0 = (int)(D_001DAF78 * (float)D_00240484);
    int x1 = (int)(D_001DAF7C * (float)D_00240480);
    int y1 = (int)(D_001DAF80 * (float)D_00240484);
    int len = func_120884(D_0034FC20);
    func_00456210(x0, y0, x1, y1, 0x8066CCFFUL, D_0034FC20, len);
}
