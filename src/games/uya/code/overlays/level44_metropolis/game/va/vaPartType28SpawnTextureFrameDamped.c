// shelf-compile-profile: g8_opt_stack_noczd_ps2eeas_g8

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

typedef struct {
    Vec4 unk0;
    float unk10;
    short unk14;
    short unk16;
    unsigned char unk18;
    unsigned char scale;
    char pad1A[2];
    int unk1C;
} PartSub28;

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
    PartSub28 unk20;
} PartObj28;

extern unsigned char *D_00293008[];

PartObj28 *vaAllocPart_Metropolis(int);
int packColorRgba8_Metropolis(float, float, float, float);
float randomAngleRadians_Metropolis(void);
float randomFloatRange_Metropolis(float, float);
int func_0019D650(void);

PartObj28 *vaPartType28SpawnTextureFrameDamped_Metropolis(
    Vec4 *position, Vec4 *velocity, unsigned char frame, int data, unsigned char size, int mode) {
    PartObj28 *part = vaAllocPart_Metropolis(0x28);
    if (part != 0) {
        PartSub28 *state = &part->unk20;
        float angle;
        part->unk10 = *position;
        state->unk0 = *velocity;
        part->unk4 = packColorRgba8_Metropolis(0.7f, 0.7f, 0.7f, 0.08f);
        part->unk1 = 0;
        part->unk9 = (mode >> 5) * 16 + 4;
        part->unk3 = 0x44;
        angle = randomAngleRadians_Metropolis();
        state->unk10 = angle;
        part->unk8 = (int)(angle * 256.0f);
        part->unk2 = D_00293008[0][func_0019D650() & 7];
        state->scale = size;
        state->unk18 = frame;
        state->unk14 = 0;
        state->unk16 = 0;
        if (frame < 5) {
            float scale = state->scale * 0.03125f;
            part->unkC = randomFloatRange_Metropolis(scale * 21000.0f, scale * 30000.0f);
            part->unkA = 0x12 - (func_0019D650() % 0xF);
        } else {
            part->unkC = (state->scale * 0.03125f) * 30000.0f;
            part->unkA = 0x12;
        }
        state->unk1C = data;
    }
    return part;
}
