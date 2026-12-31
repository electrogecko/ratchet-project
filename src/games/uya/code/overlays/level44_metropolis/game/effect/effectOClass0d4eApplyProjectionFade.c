// shelf-compile-profile: g8_opt_stack_fpu2_ps2eeas_g8

typedef struct {
    char pad[72];
    float factor;
    int time;
} Fade;

extern struct {
    char pad[552];
    float start, end;
    char gap[8];
    float near, far;
    char extra[16];
    int red, green, blue;
} D_00259980;
extern unsigned char D_002480E4, D_002480E5, D_002480E6;
extern float D_002480E8, D_002480EC, D_002480F0, D_002480F4;
extern void vaFastDecTimeInt_Metropolis(int *);
extern void renderRefreshProjectionScalars_Metropolis(void);

static inline float mix(float a, float b, float t)
{
    return a + (b - a) * t;
}

void effectOClass0d4eApplyProjectionFade_Metropolis(Fade *fade)
{
    float t;

    if (fade->time <= 0)
        return;

    vaFastDecTimeInt_Metropolis(&fade->time);
    t = fade->time / 30.0f;

    D_00259980.red = (int)mix(D_002480E4, 255.0f, t);
    D_00259980.green = (int)mix(D_002480E5, 255.0f, t);
    D_00259980.blue = (int)mix(D_002480E6, 255.0f, t);
    D_00259980.start = mix(D_002480E8, 0.0f, t);
    D_00259980.end = mix(D_002480EC, fade->factor * 1024.0f * 0.4f, t);
    D_00259980.near = mix(D_002480F0, 255.0f, t);
    D_00259980.far = mix(D_002480F4, 100.0f, t);

    renderRefreshProjectionScalars_Metropolis();
}
