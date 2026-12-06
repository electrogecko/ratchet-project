/* shelf-compile-profile: g8_opt_stack */
typedef unsigned char u8;

struct D2257E0 {
    u8 pad0[0x3C];
    short unk3C;
    short unk3E;
    u8 pad40[0x48 - 0x40];
    short unk48;
    u8 pad4A[0x4E - 0x4A];
    short unk4E;
    u8 pad50[0xC6 - 0x50];
    short unkC6;
};

extern struct D2257E0 D_2257E0[];

void trackSetPendingSelection_Metropolis(int a0, int a1) {
    if (D_2257E0[0].unk48 == a0 && D_2257E0[0].unk3C == -1) {
        return;
    }
    if (a0 != -1) {
        a0 &= 0xFF;
    }
    if (a1 != -1) {
        a0 &= 0xFF;
    }
    if (D_2257E0[0].unk4E == 0 && D_2257E0[0].unkC6 == 0) {
        D_2257E0[0].unk48 = a0;
        return;
    }
    D_2257E0[0].unk3C = a0;
    D_2257E0[0].unk3E = a1;
}
