/* shelf-compile-profile: opt_stack */

typedef struct {
    int unk0;
    float unk4;
} PartSub07;

typedef struct {
    unsigned char unk0;
    unsigned char unk1;
    unsigned char unk2;
    unsigned char unk3;
    unsigned int unk4;
    unsigned char unk8;
    unsigned char unk9;
    short unkA;
    float unkC;
    char pad10[0x10];
    PartSub07 unk20;
} PartObj07;

int vaFastDecTimeInt_Metropolis(int *);
void vaDeletePart_Metropolis(PartObj07 *);

void vaPartType07UpdateLifetimeAlphaRise_Metropolis(PartObj07 *s0) {
    PartSub07 *s1 = &s0->unk20;
    if (vaFastDecTimeInt_Metropolis(&s1->unk0) != 0) {
        vaDeletePart_Metropolis(s0);
    } else {
        s0->unkC += s1->unk4;
        if (s0->unk20.unk0 < 6) {
            s0->unk4 = (s0->unk4 & 0xFFFFFF) | (((s0->unk20.unk0 * 0x7F) / 6) << 24);
        }
    }
}
