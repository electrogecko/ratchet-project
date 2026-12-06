/* shelf-compile-profile: g8_opt_stack */

extern int D_001D4CE8;
extern int D_001D4CEC;
extern int D_1A4568[4];
void func_00465BE8(void) {
    if (D_1A4568[0] != 2) {
        D_001D4CE8 = 4;
        return;
    }
    if (D_001D4CEC & 0x20) {
        D_001D4CEC ^= 0x20;
        if (*(unsigned char *)0x242B2C != 0) {
            D_001D4CE8 = 0x1B;
            return;
        }
        D_001D4CE8 = 0xE;
        return;
    }
    if (D_001D4CEC & 0x2000) {
        *(int *)0x240578 = 0x10;
    }
}
