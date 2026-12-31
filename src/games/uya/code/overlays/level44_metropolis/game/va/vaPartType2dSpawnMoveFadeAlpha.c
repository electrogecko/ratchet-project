// shelf-compile-profile: opt_stack

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

typedef struct {
    float unk0;
    float unk4;
    int unk8;
    float unkC;
    float unk10;
    int unk14;
} PartSub2d;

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
    PartSub2d unk20;
} PartObj2d;

extern unsigned char *D_0029308C[];

PartObj2d *vaAllocPart_Metropolis(int);
int randomIntMod_Metropolis(int);
int func_0019D650(void);
float randomAngleRadians_Metropolis(void);
float randomFloatRange_Metropolis(float, float);
float vaFastCosf_Metropolis(float);
float vaFastSinf_Metropolis(float);

PartObj2d *vaPartType2dSpawnMoveFadeAlpha_Metropolis(Vec4 *position, int extra, int color, float size, float rate) {
    PartObj2d *part = vaAllocPart_Metropolis(0x2d);
    if (part != 0) {
        PartSub2d *state;
        float angle, speed;
        int packedColor;
        part->unk10 = *position;
        if (color == -1) {
            packedColor = ((randomIntMod_Metropolis(6) + 0x14) << 24) | 0x808080;
        } else {
            packedColor = color;
        }
        part->unk4 = packedColor;
        part->unk9 = 0x21;
        part->unk3 = 0x48;
        part->unk1 = 1;
        part->unk2 = D_0029308C[0][0];
        state = &part->unk20;
        part->unk8 = func_0019D650();
        part->unkC = size * 210000.0f;
        part->unkA = 4;
        angle = randomAngleRadians_Metropolis();
        speed = randomFloatRange_Metropolis(0.001500000013038516f, 0.0024999999441206455f);
        state->unk0 = vaFastCosf_Metropolis(angle) * speed;
        state->unk4 = vaFastSinf_Metropolis(angle) * speed;
        state->unk10 = rate;
        state->unk8 = 0;
        state->unk14 = extra;
    }
    return part;
}
