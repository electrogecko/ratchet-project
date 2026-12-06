/* shelf-compile-profile: g8_opt_stack */
typedef unsigned char u8;
typedef unsigned short u16;
struct Pulse {
    u8 pad0[0x3A];
    short bit;
    u8 pad3C[0x49 - 0x3C];
    u8 active;
    u16 mask;
};
int mobyColorPulseMaskAllowsCurrentBit_Metropolis(int a0, struct Pulse *p) {
    if (p->active != 0 && p->mask != 0 && p->bit != -1) {
        if ((p->mask >> p->bit) & 1) {
            return 1;
        }
    }
    return 0;
}
