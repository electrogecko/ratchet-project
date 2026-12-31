// shelf-compile-profile: g8_opt_stack_fpu2_burstcursor_ps2eeas_g8

typedef float Vector[4] __attribute__((aligned(16)));

typedef struct { // 0x30
    /* 0x00 */ char pad[16];
    /* 0x10 */ Vector pos;
    /* 0x20 */ unsigned char state;
} Moby;

typedef struct { // 0x110
    /* 0x000 */ Moby *moby;
    /* 0x004 */ int active;
    /* 0x008 */ float latch;
    /* 0x00c */ int unused;
    /* 0x010 */ short alpha[16];
    /* 0x030 */ short texture[16];
    /* 0x050 */ int color[16];
    /* 0x090 */ float offset[16];
    /* 0x0d0 */ float size[16];
} Burst;

extern Burst D_0024B1C0;
extern Vector D_0024A040;
extern int D_00240488, D_0024048C, D_00240490, D_00240494;
extern float vecDistance_Metropolis(float *, float *);
extern void vaWorldSpaceToScreenSpace_Metropolis(float *, float *);
extern unsigned long vaGetEffectTex_Metropolis(int);
extern void renderDrawEffectQuad_Metropolis(int, int, int, int, int, int, int, int, long, unsigned long);

void effectDrawLatchedWorldScreenBurst_Metropolis(void)
{
    Vector pos, center, delta, scaled, screen;
    float distance;
    int i;
    float *sizes;

    if (D_0024B1C0.active != 1 || D_0024B1C0.moby->state & 0x80) {
        D_0024B1C0.active = 0;
        return;
    }
    if (D_0024B1C0.latch <= 0.f)
        return;

    distance = vecDistance_Metropolis(D_0024A040, D_0024B1C0.moby->pos);
    center[0] = D_00240488;
    center[1] = D_0024048C;
    vaWorldSpaceToScreenSpace_Metropolis(pos, D_0024B1C0.moby->pos);
    pos[0] = (pos[0] - D_00240490) * 0.0625f;
    pos[1] = (pos[1] - D_00240494) * 0.0625f;
    delta[0] = center[0] - pos[0];
    delta[1] = center[1] - pos[1];

    for (i = 0, sizes = D_0024B1C0.size; i < 16; i++, sizes++) {
        unsigned long tex = vaGetEffectTex_Metropolis(D_0024B1C0.texture[i] + 6);
        float fade, x, y;
        int width = i ? 32 : 64;
        int size, alpha;

        scaled[0] = delta[0] * D_0024B1C0.offset[i];
        scaled[1] = delta[1] * D_0024B1C0.offset[i];
        screen[0] = center[0] + scaled[0];
        screen[1] = center[1] + scaled[1];

        /* Fade near the camera and along each edge of the display. */
        fade = distance - 5.f;
        if (fade > 1.f)
            fade = 1.f;
        else if (fade < 0.f)
            fade = 0.f;
        x = __builtin_fabsf(delta[0]) / center[0] * -5.f + 5.5f;
        if (x > 1.f)
            x = 1.f;
        else if (x < 0.f)
            x = 0.f;
        y = __builtin_fabsf(delta[1]) / center[1] * -5.f + 5.5f;
        if (y > 1.f)
            y = 1.f;
        else if (y < 0.f)
            y = 0.f;

        size = width * *sizes;
        fade *= x * y;
        alpha = fade * D_0024B1C0.alpha[i];
        renderDrawEffectQuad_Metropolis(screen[0] - (size >> 1), screen[1] - (size >> 1),
                size, size, 0, 0, width, width,
                (int)((unsigned)alpha << 24) | (D_0024B1C0.color[i] & 0xffffff), tex);
    }

    D_0024B1C0.latch = 0;
}
