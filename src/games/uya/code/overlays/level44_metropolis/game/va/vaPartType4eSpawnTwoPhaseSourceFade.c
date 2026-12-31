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
    void *source;
    float sourceValue;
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

extern unsigned char *D_00293110[];
extern TwoPhaseParticle *vaAllocPart_Metropolis(int type);
extern float *mobyGetPVarStateObject_Metropolis(void *moby);
extern int randomIntMod_Metropolis(int range);

TwoPhaseParticle *vaPartType4eSpawnTwoPhaseSourceFade_Metropolis(
    const Vec4 *position, int lifetime, int color, int rotation, int fade,
    const float *velocity, void *source, float start, float end)
{
    TwoPhaseParticle *part = vaAllocPart_Metropolis(0x4e);
    if (part) {
        TwoPhaseState *state;
        float *out;

        part->position = *position;
        part->flags = 0x48;
        part->color = color;
        part->drawMode = 0x24;
        part->mode = 0;
        part->texture = D_00293110[0][0];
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
        state->source = source;
        state->sourceValue = 0.0f;
        if (source) {
            float *data = mobyGetPVarStateObject_Metropolis(source);
            if (data)
                state->sourceValue = data[4];
        }

        out = state->velocity;
        out[0] = velocity[0];
        out[1] = velocity[1];
        out[2] = velocity[2];
    }
    return part;
}
