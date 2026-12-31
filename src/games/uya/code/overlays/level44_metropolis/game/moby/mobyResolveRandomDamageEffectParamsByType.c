// shelf-compile-profile: g8_quadframe_vu0_ps2eeas

typedef unsigned char u8;
typedef struct {
    u8 type, flags;
    short pad;
    float values[7];
} Params;
typedef struct {
    char pad[20];
    Params *params;
} Entry;
typedef struct {
    char pad[12];
    u8 count, pad1[59];
    Entry *entries[256];
} Class;
typedef struct {
    char pad[36];
    Class *cls;
} Moby;

extern int randomIntMod_Metropolis(int);
extern float randomFloatRange_Metropolis(float, float);

int mobyResolveRandomDamageEffectParamsByType_Metropolis(Moby *m, int type, int *index, float *a, float *b, float *c, float *d, float *e,
    float *f, float *g, u8 *flags)
{
    int i, j, count = 0;

    for (j = 0; j < m->cls->count; j++) {
        Params *p = m->cls->entries[j]->params;
        if (p && p->type == type)
            count++;
    }
    if (!count)
        return 0;

    count = randomIntMod_Metropolis(count);
    for (i = 0; i < m->cls->count; i++) {
        Params *p = m->cls->entries[i]->params;
        if (p && p->type == type) {
            if (!count) {
                *a = p->values[1] * (1.0f / 60.0f);
                *b = p->values[2] * (1.0f / 60.0f);
                *c = p->values[3] * (1.0f / 3600.0f);
                *d = p->values[4] * (1.0f / 3600.0f);
                *g = p->values[0] * (1.0f / 3600.0f);
                *e = p->values[5];
                *f = p->values[6];
                if (p->flags)
                    *flags = p->flags;
                *a = randomFloatRange_Metropolis(*a * 0.87f, *a * 1.13f);
                *b = randomFloatRange_Metropolis(*b * 0.85f, *b * 1.15f);
                *c = randomFloatRange_Metropolis(*c * 0.85f, *c * 1.15f);
                *g = randomFloatRange_Metropolis(*g * 0.9f, *g * 1.1f);
                *index = i;
                return 1;
            }
            count--;
        }
    }
    return 0;
}
