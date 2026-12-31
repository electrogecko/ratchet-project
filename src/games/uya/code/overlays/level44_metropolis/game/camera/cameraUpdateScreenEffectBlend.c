// shelf-compile-profile: g8_opt_stack_volumeblend_ps2eeas_g8

typedef struct { // 0x80
    /* 0x00 */ char pad[80];
    /* 0x50 */ int flags;
    /* 0x54 */ int colorA;
    /* 0x58 */ int colorB;
    /* 0x5c */ float start[4];
    /* 0x6c */ float end[4];
    /* 0x7c */ int pad1;
} Volume;

typedef struct { // 0x08
    /* 0x00 */ float blend;
    /* 0x04 */ int index;
} Hit;

extern Volume D_00261680[];
extern unsigned char D_002480E4, D_002480E5, D_002480E6;
extern float D_002480E8, D_002480EC, D_002480F0, D_002480F4;
extern int screenEffectFindActiveVolumeEntry_Metropolis(int, float *, int *);

void cameraUpdateScreenEffectBlend_Metropolis(int slot)
{
    Hit hit;
    register Volume *v __asm__("$3");
    register int a __asm__("$5");
    register int b __asm__("$4");
    int weight, other;
    float t, u;
    int red, green, blue;

    if (!screenEffectFindActiveVolumeEntry_Metropolis(slot, &hit.blend, &hit.index))
        return;
    v = &D_00261680[hit.index];
    if (!(v->flags & 2))
        return;

    t = hit.blend;
    u = 1.0f - t;

    /* The weights sum to 255, but the final shift divides by 256. */
    weight = (int)(t * 255.0f);
    other = 255 - weight;
    b = v->colorB;
    a = v->colorA;
    red = (((b >> 0) & 255) * weight + ((a >> 0) & 255) * other) >> 8;
    green = (((b >> 8) & 255) * weight + ((a >> 8) & 255) * other) >> 8;
    blue = (((b >> 16) & 255) * weight + ((a >> 16) & 255) * other) >> 8;
    D_002480E6 = blue;
    D_002480E4 = red;
    D_002480E5 = green;

    D_002480E8 = (v->end[0] * t + v->start[0] * u) * 1024.0f;
    D_002480EC = (v->end[2] * t + v->start[2] * u) * 1024.0f;
    D_002480F0 = 255.0f - (v->end[1] * t + v->start[1] * u) * 255.0f;
    D_002480F4 = 255.0f - (v->end[3] * t + v->start[3] * u) * 255.0f;
}
