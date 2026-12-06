/* shelf-compile-profile: opt_stack */

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

typedef struct {
    char pad[0x43];
    char unk43;
} Sub68;

typedef struct Moby {
    char pad0[0x10];
    Vec4 unk10;
    signed char unk20;
    char pad21[0xF];
    unsigned char unk30;
    char pad31[3];
    unsigned short unk34;
    char pad36[0x32];
    Sub68 *unk68;
    char pad6C[0x2C];
    int unk98;
    char pad9C[0x1C];
    struct Moby *unkB8;
} Moby;

Moby *vaMobyCreateFunc_Metropolis(int, int);

Moby *weaponPickupCreateLinkedOClass1af3Visual_Metropolis(Moby *a0, int a1) {
    Moby *v0;
    if (a0->unk20 < 0) {
        return 0;
    }
    v0 = vaMobyCreateFunc_Metropolis(0x1AF3, 0x80);
    if (v0 != 0) {
        v0->unk30 = 0x40;
        v0->unk20 = 0;
        v0->unkB8 = a0;
        v0->unk68->unk43 = a1;
        v0->unk98 = 0;
        v0->unk34 |= 0x41;
        v0->unk10 = a0->unk10;
    }
    return v0;
}
