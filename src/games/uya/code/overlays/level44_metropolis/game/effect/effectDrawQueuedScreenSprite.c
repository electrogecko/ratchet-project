// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef float Vector[4] __attribute__((aligned(16)));

typedef struct {
    char pad[16];
    float scale;
    int color, texture;
    float angle;
    char gap[6];
    short count;
    float step;
    int mode, pad2[2];
    float width, height;
} Sprite;

extern int vaGetEffectTex_Metropolis(int);
extern void vaDrawEffect_Metropolis(float, float, float, float, float, int, int, int, int, int, int, int, float, float);
extern float angleAddWrapPi_Metropolis(float, float);
extern float vaFastSinf_Metropolis(float);
extern float vaFastCosf_Metropolis(float);

void effectDrawQueuedScreenSprite_Metropolis(Sprite *p, float x, float y)
{
    Vector down, right;
    float angle, width, height;
    int texture, i;

    if (!p)
        return;

    width = p->width;
    height = p->height;
    texture = vaGetEffectTex_Metropolis(p->texture);
    angle = p->angle;

    switch (p->mode) {
    case 0:
        for (i = 0; i < p->count; i++) {
            vaDrawEffect_Metropolis(x, y,
                width * p->scale, height * p->scale, angle,
                63, 63, texture, 0xfffff3, p->color, 0, 0, 0.f, 0.f);
            angle = angleAddWrapPi_Metropolis(angle, p->step);
        }
        break;
    case 1:
        down[0] = height * vaFastSinf_Metropolis(angle) * p->scale;
        down[1] = height * vaFastCosf_Metropolis(angle) * p->scale;
        right[0] = width * vaFastCosf_Metropolis(angle) * p->scale;
        right[1] = -width * vaFastSinf_Metropolis(angle) * p->scale;
        vaDrawEffect_Metropolis(x, y,
            width * p->scale, height * p->scale, angle,
            63, 63, texture, 0xfffff3, p->color, 0, 0, 0.f, 0.f);
        vaDrawEffect_Metropolis(x + right[0], y + right[1],
            width * p->scale, height * p->scale, angle,
            63, 63, texture, 0xfffff3, p->color, 1, 0, 0.f, 0.f);
        vaDrawEffect_Metropolis(x - down[0], y - down[1],
            width * p->scale, height * p->scale, angle,
            63, 63, texture, 0xfffff3, p->color, 0, 1, 0.f, 0.f);
        vaDrawEffect_Metropolis(x + right[0] - down[0], y + right[1] - down[1],
            width * p->scale, height * p->scale, angle,
            63, 63, texture, 0xfffff3, p->color, 1, 1, 0.f, 0.f);
        break;
    case 2:
        vaDrawEffect_Metropolis(x, y,
            width * p->scale, height * p->scale, angle,
            63, 63, texture, 0xfffff3, p->color, 0, 0, 0.5f, 0.5f);
        break;
    }
}
