/* shelf-compile-profile: g8_opt_stack */

extern int D_001D4CEC;
struct S4560 {
    int f0; int f4; int f8; int fc;
    int f10; int f14; unsigned char pad18[0x15C - 0x18];
    int f15c; int f160; int f164; int f168; int f16c;
};
extern struct S4560 D_1A4560;
void func_00465A50(void) {
    if (D_1A4560.f15c == 2 && D_1A4560.f164 < 0) {
        D_1A4560.f164 = 7;
        D_1A4560.f10 = 0;
        D_1A4560.f168 = 0;
        *(int *)0x240578 = 0x20;
        *(int *)0x24057C = D_001D4CEC & ~0x800;
    }
}
