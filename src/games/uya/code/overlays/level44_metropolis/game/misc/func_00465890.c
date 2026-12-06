/* shelf-compile-profile: g8_opt_stack */

extern int D_001D4CE8;
struct S4560 { int f0[4]; int f10; unsigned char pad[0x15C - 0x14]; int f15c; int f160; int f164; int f168; int f16c; };
extern struct S4560 D_1A4560;
void func_00465890(void) {
    D_1A4560.f10 = 0;
    if (D_1A4560.f164 < 0) {
        D_1A4560.f168 = 0;
        D_1A4560.f164 = 3;
    }
    D_001D4CE8 = 0xA;
}
