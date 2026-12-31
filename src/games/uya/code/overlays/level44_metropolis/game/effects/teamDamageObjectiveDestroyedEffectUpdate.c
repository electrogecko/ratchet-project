// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DC31C D_001DC320 D_001DC324 D_001DC328 D_001DC32C D_001DC330 D_001DC334 D_001DC33C D_001DC340 D_001DC344

typedef unsigned char u8;
extern void mobySetStateAndRememberPrevious_Metropolis(u8 *, int, int);
extern void teamDamageObjectiveDestroyedEffectDrawCallback_Metropolis(u8 *);
extern void queueDeferredCallback_Metropolis(void (*)(u8 *), u8 *);
extern float dampFloatTowardTarget_Metropolis(float *, float, float);
extern void sharedEffectBurstCreate_Metropolis(float, float *, int, int, int, int, int, int, int,
        int, int, int, int, int, int, int, int, int, int, int, int,
        int, int, int, int, int, int, float, float, float);
extern void teamDamageObjectiveDestroyedEffectNoop_Metropolis(u8 *);
extern void vaMobyDeleteFunc_Metropolis(u8 *);
extern float D_001DC31C, D_001DC320;
extern int D_001DC324, D_001DC328, D_001DC32C, D_001DC330;
extern short D_001DC334, D_001DC33C, D_001DC340, D_001DC344;

void teamDamageObjectiveDestroyedEffectUpdate_Metropolis(u8 *obj)
{
    u8 *state = *(u8 **)(obj + 104);

    switch (obj[32]) {
    case 0:
        mobySetStateAndRememberPrevious_Metropolis(obj, 1, -1);
        break;

    case 1:
        queueDeferredCallback_Metropolis(teamDamageObjectiveDestroyedEffectDrawCallback_Metropolis, obj);
        dampFloatTowardTarget_Metropolis((float *)(state + 76), 1.0f, *(float *)(state + 92));
        if (*(float *)(state + 76) >= 1.0f) {
            mobySetStateAndRememberPrevious_Metropolis(obj, 2, -1);
            sharedEffectBurstCreate_Metropolis(
                D_001DC320, (float *)(state + 32), 0,
                D_001DC324, D_001DC328, D_001DC32C, D_001DC330, D_001DC334, 2,
                0, D_001DC33C, D_001DC340, D_001DC344, 1, 0, 0, *(int *)(state + 68),
                0x388ef7, 0x63f7, 0x407fff, 0x20ff, 0x8fff, 0x3064ff,
                0x7f60a0ff, 0x280000ff, 0x3064ff, 0,
                0.0f, 0.0f, 2.0f);
        }
        break;

    case 2:
        if (*(float *)(state + 88) < 1.0f) {
            teamDamageObjectiveDestroyedEffectNoop_Metropolis(obj);
            dampFloatTowardTarget_Metropolis((float *)(state + 88), 1.0f, D_001DC31C * 0.016666667f);
        } else {
            vaMobyDeleteFunc_Metropolis(obj);
        }
        break;
    }
}
