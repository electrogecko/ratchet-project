// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

typedef struct {
    float initialSize, finalSize;
    short lifetime;
    unsigned char fade;
    unsigned char alpha;
    float velocity[3];
    float rate;
} TwoPhaseState;

typedef struct {
    unsigned char type, mode, texture, flags;
    int color;
    unsigned char rotation, drawMode;
    short timer;
    float size;
    Vec4 position;
    TwoPhaseState state;
} TwoPhaseParticle;

extern unsigned char *D_002930AC[];
extern TwoPhaseParticle *vaAllocPart_Metropolis(int type);
extern int randomIntMod_Metropolis(int range);

TwoPhaseParticle *vaPartType35SpawnTwoPhaseScaleFade_Metropolis(
    const Vec4 *position, int lifetime, int color, int rotation, int fade,
    const float *velocity, int initialW, float start, float end, float rate)
{
    TwoPhaseParticle *part = vaAllocPart_Metropolis(0x35);
    if (part) {
        TwoPhaseState *state;
        float *out;

        part->position = *position;
        part->position.w = initialW;
        part->position.z += 0.05f;
        part->flags = 0x48;
        part->color = color;
        part->drawMode = 0x20;
        part->mode = 0;
        part->texture = D_002930AC[0][0];
        part->timer = lifetime;
        part->size = start * 210000.0f;
        state = &part->state;
        if (rotation == 0)
            part->rotation = 0;
        else if (rotation == 1)
            part->rotation = 32;
        else
            part->rotation = randomIntMod_Metropolis(255);

        state->initialSize = part->size;
        state->finalSize = end * 210000.0f;
        state->lifetime = lifetime;
        state->fade = fade;
        state->alpha = color >> 24;
        state->rate = rate;

        out = state->velocity;
        out[0] = velocity[0];
        out[1] = velocity[1];
        out[2] = velocity[2];
    }
    return part;
}
