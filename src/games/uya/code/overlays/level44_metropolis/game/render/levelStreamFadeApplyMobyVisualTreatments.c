// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D7500

typedef unsigned char u8;
typedef struct { u8 pad[68]; short count; u8 rest[346]; u8 *objects[0]; } Stream;

extern Stream D_00259180;
extern float D_001D7500, D_00242D94, D_00242D98;
extern void func_0045ED10(u8 *);
extern void levelStreamFadeVisualPreHookNoop_Metropolis(void);
extern void mobySetPulsedBlendColor_Metropolis(u8 *, float *, unsigned, unsigned, float);
extern void queueDeferredCallback_Metropolis(void (*)(u8 *), u8 *);

void levelStreamFadeApplyMobyVisualTreatments_Metropolis(void)
{
    int i;

    levelStreamFadeVisualPreHookNoop_Metropolis();
    for (i = 0; i < D_00259180.count; i++) {
        u8 *obj = D_00259180.objects[i];

        if (!obj)
            continue;
        if (*(short *)(obj + 170) == 3625)
            *(unsigned short *)(obj + 52) |= 0x800;

        if (*(short *)(obj + 170) == 4000) {
            float *data = *(float **)(obj + 104);
            if (data)
                mobySetPulsedBlendColor_Metropolis(obj, data + 3, 0x80aaaad2, 0x80396464, 0.061086528f);
        } else if (*(short *)(obj + 170) == 7662 || *(short *)(obj + 170) == 6588)
            mobySetPulsedBlendColor_Metropolis(obj, &D_001D7500, 0x80505080, 0x80404038, 0.031997703f);
        else if (*(short *)(obj + 170) == 6519)
            mobySetPulsedBlendColor_Metropolis(obj, &D_00242D94, 0x8080aaaa, 0x80464646, 0.0378154702f);
        else if (*(short *)(obj + 170) == 5990)
            mobySetPulsedBlendColor_Metropolis(obj, &D_00242D98, 0x80aaaaff, 0x80646496, 0.110537529f);
        else if (*(short *)(obj + 170) == 6491 || *(short *)(obj + 170) == 7000 ||
                 *(short *)(obj + 170) == 6492 || *(short *)(obj + 170) == 5978)
            queueDeferredCallback_Metropolis(func_0045ED10, obj);
    }
}
