// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
struct BarObj
{
    char pad0[0x24];
    void (**vtable)(struct BarObj *);
    char pad28[0x14];
};
extern float *func_004C5598(struct BarObj *);
extern void func_004C5C98(struct BarObj *, int, int);
extern void func_004C5CD8(struct BarObj *, int, int);
extern void guiProgressBarBehaviorSetColor_Metropolis(struct BarObj *, int);

void func_004CB5A0(char *base, int a1, int a2, int x, int y, int alpha)
{
    struct BarObj *bar = (struct BarObj *)(base + a1 * 0x618 + a2 * 0x3C);
    func_004C5598(bar)[0] = (float)x;
    func_004C5598(bar)[1] = (float)y;
    func_004C5C98(bar, alpha, alpha);
    func_004C5CD8(bar, alpha, alpha);
    guiProgressBarBehaviorSetColor_Metropolis(bar, alpha << 24);
    bar->vtable[2](bar);
}
