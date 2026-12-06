/* shelf-compile-profile: opt_stack */

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

typedef struct {
    Vec4 unk0;
    float unk10;
    short unk14;
    short unk16;
    unsigned char unk18;
    char pad19[3];
    int unk1C;
} PartSub2a;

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
    PartSub2a unk20;
} PartObj2a;

extern unsigned char *D_00293008;

PartObj2a *vaAllocPart_Metropolis(int);
int packColorRgba8_Metropolis(float, float, float, float);
float randomFloatRange_Metropolis(float, float);
int func_0019D650(void);

PartObj2a *vaPartType2aSpawnTextureFrameDamped_Metropolis(Vec4 *a0, Vec4 *a1, unsigned char a2, int a3) {
    PartObj2a *s0 = vaAllocPart_Metropolis(0x2A);
    if (s0 != 0) {
        PartSub2a *s1 = &s0->unk20;
        float f;
        s0->unk10 = *a0;
        s1->unk0 = *a1;
        s0->unk4 = packColorRgba8_Metropolis(0.7f, 0.7f, 0.7f, 0.08f);
        s0->unk1 = 0;
        s0->unk9 = 0x44;
        s0->unk3 = 0x44;
        f = randomFloatRange_Metropolis(0.0f, 1.0f);
        s1->unk10 = f;
        s0->unk8 = (int)(f * 256.0f);
        s0->unk2 = D_00293008[func_0019D650() & 7];
        s1->unk18 = a2;
        s1->unk14 = 0;
        s1->unk16 = 0;
        if (a2 < 5) {
            s0->unkC = randomFloatRange_Metropolis(7000.0f, 10000.0f);
            s0->unkA = 0x12 - (func_0019D650() % 0xF);
        } else {
            s0->unkA = 0x12;
            s0->unkC = 10000.0f;
        }
        s1->unk1C = a3;
    }
    return s0;
}
