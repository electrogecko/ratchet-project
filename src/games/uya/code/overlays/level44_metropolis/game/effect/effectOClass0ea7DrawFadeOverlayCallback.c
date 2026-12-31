// shelf-compile-profile: g8_opt_stack_fpu2_ps2eeas_g8

typedef struct {
    short frame, end, enabled, pad;
    float from, to;
    char gap[8];
    int texture, background;
} Fade;

typedef struct {
    char pad[16];
    float pos[4];
    char gap[72];
    Fade *fade;
} Moby;

extern struct {
    char pad[336];
    short width, height;
} D_00228700;
extern void vaVU0_addGSRegister_Metropolis(int, unsigned long);
extern void renderDrawSolidRect_Metropolis(int, int, int, int, unsigned long);
extern void effectOClass0ea7DrawEffectTexVariant_Metropolis(float *, int, float, float, float, float, float, int);

void effectOClass0ea7DrawFadeOverlayCallback_Metropolis(Moby *moby)
{
    Fade *fade = moby->fade;

    if (fade->end - fade->frame < 2 && fade->enabled && fade->background) {
        vaVU0_addGSRegister_Metropolis(66, 72);
        renderDrawSolidRect_Metropolis(0, D_00228700.height, 0, D_00228700.width, (int)0x80808080);
    }

    if (fade->texture) {
        if (fade->end - fade->frame < 10) {
            float t = (fade->end - fade->frame) / 10.0f;
            effectOClass0ea7DrawEffectTexVariant_Metropolis(moby->pos, 59, fade->from + (fade->to - fade->from) * t, 0.5f, 0.0f, 0.0f, 0.0f, 0);
        } else if (fade->frame > 45 && fade->frame < 50) {
            float t = (fade->frame - 45) / 10.0f;
            effectOClass0ea7DrawEffectTexVariant_Metropolis(moby->pos, 59, fade->from + (fade->to - fade->from) * t, 0.5f, 0.0f, 0.0f, 0.0f, 0);
        }
    }
}
