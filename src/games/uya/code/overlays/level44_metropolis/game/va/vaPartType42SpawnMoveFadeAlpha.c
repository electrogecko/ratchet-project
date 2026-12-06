/* shelf-compile-profile: opt_stack */

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

typedef struct {
    float unk0;
    float unk4;
    int unk8;
    float unkC;
    float unk10;
} PartSub42;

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
    PartSub42 unk20;
} PartObj42;

extern unsigned char *D_002930E0;

PartObj42 *vaAllocPart_Metropolis(int);
int randomIntMod_Metropolis(int);
int func_0019D650(void);
float randomAngleRadians_Metropolis(void);
float randomFloatRange_Metropolis(float, float);
float vaFastCosf_Metropolis(float);
float vaFastSinf_Metropolis(float);

PartObj42 *vaPartType42SpawnMoveFadeAlpha_Metropolis(Vec4 *a0, int a1, float f12, float f13) {
    PartObj42 *s1 = vaAllocPart_Metropolis(0x42);
    if (s1 != 0) {
        PartSub42 *s0;
        float ang, spd;
        int col;
        s1->unk10 = *a0;
        if (a1 == -1) {
            col = ((randomIntMod_Metropolis(6) + 0x14) << 24) | 0x808080;
        } else {
            col = a1;
        }
        s1->unk4 = col;
        s1->unk9 = 0x21;
        s1->unk3 = 0x48;
        s1->unk1 = 1;
        if ((randomIntMod_Metropolis(0x100) & 1) != 0) {
            s1->unk2 = D_002930E0[0];
        } else {
            s1->unk2 = D_002930E0[1];
        }
        s0 = &s1->unk20;
        s1->unk8 = func_0019D650();
        s1->unkC = f12 * 210000.0f;
        s1->unkA = 4;
        ang = randomAngleRadians_Metropolis();
        spd = randomFloatRange_Metropolis(0.001500000013038516f, 0.0024999999441206455f);
        s0->unk0 = vaFastCosf_Metropolis(ang) * spd;
        s0->unk4 = vaFastSinf_Metropolis(ang) * spd;
        s0->unk10 = f13;
        s0->unk8 = 0;
    }
    return s1;
}
