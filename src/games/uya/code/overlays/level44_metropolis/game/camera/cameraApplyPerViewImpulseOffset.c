// shelf-compile-profile: g8_opt_stack_vu0_fpu2_cvtsrc_ps2eeas
// shelf-hoist-only: D_001D6C98

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef struct {
    float strength, value;
    int timer, duration;
} Impulse;
extern u8 D_0024A040[][1120];
extern float D_001D6C98;
extern int vaFastDecTimeInt_Metropolis(int *);
extern float angleWrapPi_Metropolis(float);
extern float vaFastCosf_Metropolis(float);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern float vaFastSinf_Metropolis(float);
extern void vecNormalizeToLengthWrapper_Metropolis(float *, float *, float);
extern void matrixBuildRotation3x3FromVector_Metropolis(float *, float *);
extern void matrixMultiply3x3_Metropolis(float *, float *, float *);

void cameraApplyPerViewImpulseOffset_Metropolis(int player, Impulse *p, int mode)
{
    u8 *slot = D_0024A040[player];
    float v[4] __attribute__((aligned(16)));
    float matrix[12] __attribute__((aligned(16)));
    float weight;
    u8 *ctx = *(u8 **)(slot + 80);

    if (ctx && *(short *)(ctx + 134) == 6) {
        p->timer = 0;
        p->duration = 0;
        return;
    }

    if (p->timer) {
        if (p->timer > p->duration)
            p->duration = p->timer;
        vaFastDecTimeInt_Metropolis(&p->timer);
        weight = (float)p->timer / p->duration;

        switch (mode) {
            case 0:
                p->value = p->strength *
                    vaFastCosf_Metropolis(angleWrapPi_Metropolis(p->timer * 2.0f)) * weight * weight;
                vecNormalizeToLength_Metropolis(v, (float *)(slot + 928), p->value);
                storeLoadedSumXYZ((float *)slot, (float *)slot, v);
                break;
            case 1:
                p->value = p->strength *
                    vaFastCosf_Metropolis(angleWrapPi_Metropolis(p->timer * 2.0f)) * weight * weight;
                vecNormalizeToLength_Metropolis(v, (float *)(slot + 896), p->value);
                storeLoadedSumXYZ((float *)slot, (float *)slot, v);
                break;
            case 2: {
                float elapsed = (p->duration - p->timer) / 60.0f;
                float rate = D_001D6C98 * 0.01745329252f;
                float fade = weight * weight * weight;
                float attack = elapsed * 6.0f;
                if (attack > 1.0f)
                    attack = 1.0f;
                p->value = p->strength *
                    vaFastSinf_Metropolis(angleWrapPi_Metropolis(elapsed * rate - rate * 10.0f)) *
                    fade * attack;
                vecNormalizeToLengthWrapper_Metropolis(v, (float *)(slot + 896), p->value);
                matrixBuildRotation3x3FromVector_Metropolis(v, matrix);
                matrixMultiply3x3_Metropolis((float *)(slot + 896), matrix, (float *)(slot + 896));
                break;
            }
        }
    } else {
        p->duration = 0;
    }
}
