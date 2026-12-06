/* shelf-compile-profile: g8_opt_stack */

struct PromptFlags {
    unsigned int b0 : 1;
    unsigned int b1 : 1;
    unsigned int b2 : 1;
    unsigned int b3 : 1;
    unsigned int b4 : 1;
    unsigned int b5 : 1;
    unsigned int b6 : 1;
    unsigned int b7_10 : 4;
    unsigned int b11 : 1;
    unsigned int b12 : 1;
    unsigned int b13 : 1;
    unsigned int rest : 18;
};
extern struct PromptFlags D_001D4CEC;
extern int D_001D4CE8;
extern int D_1A4568[4];
struct S4560 {
    int f0; int f4; int f8; int fc;
    int f10; int f14; short f18; short f1a;
    unsigned char pad1c[0x148 - 0x1C];
    int f148; unsigned char pad14c[0x15C - 0x14C];
    int f15c; int f160; int f164; int f168; int f16c;
};
extern struct S4560 D_1A4560;

extern void modeOverlayClearAcceptCancelFlags_Metropolis(void);
void modeOverlayResolveState4OrOnline_Metropolis(void) {
    int temp_v1;
    if (D_1A4568[0] != 2) {
        D_001D4CE8 = 4;
        return;
    }
    temp_v1 = *(int *)0x24057C;
    if (temp_v1 & 0x20) {
        modeOverlayClearAcceptCancelFlags_Metropolis();
        if (*(unsigned char *)0x242B2C != 0) {
            D_001D4CE8 = 0x1A;
            return;
        }
        D_001D4CE8 = 7;
        return;
    }
    if (temp_v1 & 8) {
        *(int *)0x24057C = temp_v1 ^ 8;
        *(int *)0x240578 = 9;
    }
}
