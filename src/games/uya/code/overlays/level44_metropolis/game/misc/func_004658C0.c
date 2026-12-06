/* shelf-compile-profile: g8_opt_stack */

extern int D_001D4CEC;
struct S4560 { unsigned char pad[0x15C]; int f15c; int f160; int f164; int f168; int f16c; };
extern struct S4560 D_1A4560;
void func_004658C0(void) {
    if (D_1A4560.f15c == 2 && D_1A4560.f164 < 0) {
        if (D_1A4560.f16c != 0) {
            *(int *)0x240578 = 0x13;
            D_001D4CEC = *(int *)0x24057C | 0x40;
            return;
        }
        *(int *)0x240578 = 0x10;
    }
}
