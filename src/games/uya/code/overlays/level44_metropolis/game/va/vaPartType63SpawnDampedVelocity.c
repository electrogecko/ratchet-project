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
} PartSub63;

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
    PartSub63 unk20;
} PartObj63;

extern unsigned char *D_00293164;

PartObj63 *vaAllocPart_Metropolis(int);
float randomFloatRange_Metropolis(float, float);
int randomIntMod_Metropolis(int);
int randomIntRangeInclusive_Metropolis(int, int);
float randomAngleRadians_Metropolis(void);

PartObj63 *vaPartType63SpawnDampedVelocity_Metropolis(Vec4 *a0, Vec4 *a1, int a2) {
    PartObj63 *s1 = vaAllocPart_Metropolis(0x63);
    if (s1 != 0) {
        PartSub63 *s0 = &s1->unk20;
        s1->unk9 = 0x42;
        s1->unk3 = 0x44;
        s1->unk1 = 0;
        s1->unk2 = D_00293164[0];
        s1->unkC = randomFloatRange_Metropolis(0.05f, 0.2f) * 210000.0f;
        s1->unk8 = randomIntMod_Metropolis(0xFF);
        s1->unkA = a2;
        s1->unk10 = *a0;
        s1->unk20.unk0 = *a1;
        s0->unk0.w = randomFloatRange_Metropolis(0.6f, 2.6f) * 0.00027777778450399637f;
        s0->unk18 = s1->unkC + s1->unkC;
        s0->unk16 = randomIntRangeInclusive_Metropolis(0, 3);
        s0->unk14 = a2 / 2;
        s0->unk1C = randomAngleRadians_Metropolis();
    }
    return s1;
}
