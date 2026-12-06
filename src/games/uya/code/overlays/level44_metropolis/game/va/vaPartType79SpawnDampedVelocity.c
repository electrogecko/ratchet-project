/* shelf-compile-profile: opt_stack */

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

typedef struct {
    Vec4 unk0;
    float unk10;
    short unk14;
    short unk16;
    float unk18;
    float unk1C;
} PartSub79;

typedef struct {
    unsigned char unk0;
    unsigned char unk1;
    unsigned char unk2;
    unsigned char unk3;
    int unk4;
    unsigned char unk8;
    unsigned char unk9;
    short unkA;
    float unkC;
    Vec4 unk10;
    PartSub79 unk20;
} PartObj79;

extern unsigned char *D_002931BC;
PartObj79 *vaAllocPart_Metropolis(int);
int randomIntMod_Metropolis(int);
int randomIntRangeInclusive_Metropolis(int, int);
float randomFloatRange_Metropolis(float, float);
float randomAngleRadians_Metropolis(void);

PartObj79 *vaPartType79SpawnDampedVelocity_Metropolis(Vec4 *a0, Vec4 *a1, int a2) {
    PartObj79 *s0 = vaAllocPart_Metropolis(0x79);
    if (s0 != 0) {
        PartSub79 *s1;
        s0->unk9 = 0x42;
        s0->unk3 = (randomIntMod_Metropolis(4) != 0) ? 0x48 : 0x44;
        s0->unk1 = 0;
        s0->unk2 = D_002931BC[0];
        s0->unkC = randomFloatRange_Metropolis(0.05f, 0.15f) * 210000.0f;
        s0->unk8 = randomIntMod_Metropolis(0xFF);
        s0->unkA = a2;
        s0->unk10 = *a0;
        s1 = &s0->unk20;
        s1->unk0 = *a1;
        *(float *)((char *)s1 + 0xC) = randomFloatRange_Metropolis(0.6f, 2.6f) * 0.00027777778f;
        s1->unk18 = s0->unkC * 2.0f;
        s1->unk16 = randomIntRangeInclusive_Metropolis(0, 3);
        s1->unk14 = a2 / 2;
        s1->unk1C = randomAngleRadians_Metropolis();
    }
    return s0;
}
