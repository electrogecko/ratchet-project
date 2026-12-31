// shelf-compile-profile: g64_opt_stack_vu0_fpu2_ps2eeas_g8
// shelf-hoist-only: D_001DC1D8 D_001DC1DC D_001DC1E0 D_001DC1E4 D_001DC1E8 D_001DC1EC

#include "metropolis_vector.h"

static inline UyaQuadword addValues(UyaQuadword v, UyaQuadword w)
{
    __asm__ ("vadd.xyz %0,%0,%1" : "+j"(v) : "j"(w));
    return v;
}

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));

extern Vector D_00395A80[4][20], D_00249940[4];
extern int D_00249980[4];
extern u8 *D_00292FD8[];
extern float D_001DC1D8, D_001DC1E8, D_001DC1EC;
extern int D_001DC1DC, D_001DC1E0, D_001DC1E4;
extern void quatSineHalfAngle_Metropolis(float *, float *, float);
extern void vecRotateByQuatVector_Metropolis(float *, float *, float *);
extern void func_0047B998(float *, float);
extern float vecLength_Metropolis(float *);
extern void vecScale_Metropolis(float *, float *, float);

typedef struct {
    u8 pad[2], tex, pad3;
    int color, pad8;
    float size;
} Part;

extern Part *vaPartType3eSpawnFollowOffsetFade_Metropolis(float *, int, int, int);
extern void shieldEffectEmitParticleStrip_Metropolis(Vector *, int, int, int, int, int, int, int, float, float, float, int, int, int);

void shieldEffectEmitLoopParticles_Metropolis(u8 *obj)
{
    Vector points[20], origin, quat;
    u8 *p = *(u8 **)(obj + 104);
    int i;

    *(UyaQuadword *)origin = *(UyaQuadword *)(p + 48);
    for (i = 0; i < 4; i++) {
        int j, n;
        int last;
        float *head, *pos;
        float length;
        Part *part;

        if (++D_00249980[i] >= 20)
            D_00249980[i] = 20;

        /* Shift history backward and emit the oldest point first. */
        n = D_00249980[i] - 1;
        for (j = n; j > 0; --j) {
            *(UyaQuadword *)D_00395A80[i][j] = *(UyaQuadword *)D_00395A80[i][j - 1];
            storeVector(points[n - j], addValues(loadVector(origin), loadVector(D_00395A80[i][j])));
            points[n - j][3] = 0.05f;
        }

        head = D_00395A80[i][0];
        quatSineHalfAngle_Metropolis(quat, D_00249940[i], 0.104719758f);
        vecRotateByQuatVector_Metropolis(head, head, quat);
        func_0047B998(head, 0.025f);
        length = vecLength_Metropolis(head);
        if (length > D_001DC1D8 * 1.1f)
            vecScale_Metropolis(head, head, D_001DC1D8 * 1.1f / length);
        else if (length < D_001DC1D8 * 0.9f)
            vecScale_Metropolis(head, head, D_001DC1D8 * 0.9f / length);

        storeVector(points[n], addValues(loadVector(origin), loadVector(D_00395A80[i][0])));
        points[n][3] = 0.05f;

        last = D_00249980[i] - 1;
        pos = points[last];
        part = vaPartType3eSpawnFollowOffsetFade_Metropolis(pos, 2, 0, 1);
        if (part) {
            part->color = D_001DC1DC | *(int *)(p + 8);
            part->size = D_001DC1E8 * 210000.f;
            part->tex = D_00292FD8[62][1];
        }
        part = vaPartType3eSpawnFollowOffsetFade_Metropolis(pos, 2, 0, 1);
        if (part) {
            part->color = 0x407f7f7f;
            part->size = D_001DC1E8 * 0.15f * 210000.f;
        }

        shieldEffectEmitParticleStrip_Metropolis(
            points, 20, 14, 14, D_001DC1E0, D_001DC1E0 & 0xffffff,
            D_001DC1E4 | *(int *)(p + 8), D_001DC1E4,
            0.02f, 0.07f, D_001DC1EC, 0, D_00249980[i] - 1, D_00249980[i]);
    }
}
