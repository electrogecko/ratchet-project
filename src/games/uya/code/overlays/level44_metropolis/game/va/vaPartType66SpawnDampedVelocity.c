// shelf-compile-profile: opt_stack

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
} PartSub66;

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
    PartSub66 unk20;
} PartObj66;

extern unsigned char *D_00293170;

PartObj66 *vaAllocPart_Metropolis(int);
float randomFloatRange_Metropolis(float, float);
int randomIntMod_Metropolis(int);
int randomIntRangeInclusive_Metropolis(int, int);
float randomAngleRadians_Metropolis(void);
float collSampleRaisedPointLineHit_Metropolis(Vec4 *pos, int flags, int mode, float height);

PartObj66 *vaPartType66SpawnDampedVelocity_Metropolis(Vec4 *position, Vec4 *velocity, int duration) {
    PartObj66 *part = vaAllocPart_Metropolis(0x66);
    if (part != 0) {
        PartSub66 *state = &part->unk20;
        Vec4 *point = &part->unk10;
        part->unk9 = 0x42;
        part->unk3 = 0x44;
        part->unk1 = 0;
        part->unk2 = D_00293170[0];
        part->unkC = randomFloatRange_Metropolis(0.03f, 0.175f) * 210000.0f;
        part->unk8 = randomIntMod_Metropolis(0xFF);
        part->unkA = duration;
        part->unk10 = *position;
        part->unk20.unk0 = *velocity;
        state->unk0.w = randomFloatRange_Metropolis(4.6f, 8.6f) * 0.00027777778450399637f;
        state->unk18 = part->unkC + part->unkC;
        state->unk16 = randomIntRangeInclusive_Metropolis(0, 3);
        state->unk14 = duration / 2;
        state->unk1C = randomAngleRadians_Metropolis();
        state->unk10 = collSampleRaisedPointLineHit_Metropolis(point, 0, 0, 0.5f);
    }
    return part;
}
