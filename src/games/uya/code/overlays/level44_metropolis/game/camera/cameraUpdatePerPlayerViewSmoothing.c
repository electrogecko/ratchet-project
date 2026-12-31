// shelf-compile-profile: g8_opt_stack_vu0_fpu2_ps2eeas
// shelf-hoist-only: D_001D6CA0 D_001D6C9C D_001D6CA8

#include "metropolis_vector.h"

typedef unsigned char u8;
extern u8 D_0024A040[][1120];
extern float D_001D6CA0, D_001D6C9C, D_001D6CA8;
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern float vecDot3_Metropolis(float *, float *);
extern float cameraEaseScalarSpring_Metropolis(float *, float, float, float, float, float);
extern float vecLength_Metropolis(float *);
extern void vecScale_Metropolis(float *, float *, float);

void cameraUpdatePerPlayerViewSmoothing_Metropolis(int player, int reset)
{
    u8 *slot = D_0024A040[player];
    u8 *view = slot + 336;
    float *p = (float *)(slot + 96);
    float dir[4] __attribute__((aligned(16)));
    float projected[4] __attribute__((aligned(16)));

#define VIEW_POSITION ((float *)(view + 64))
    int i;
    int j;

    vecNormalizeToLength_Metropolis(dir, (float *)(slot + 464), -1.0f);
    {
        UyaQuadword prev = *(UyaQuadword *)(slot + 144);
        *(UyaQuadword *)(slot + 144) = *(UyaQuadword *)dir;
        *(UyaQuadword *)(slot + 160) = prev;
    }

    if (reset) {
        *(UyaQuadword *)(slot + 128) = *(UyaQuadword *)dir;
        clearQuadword(slot + 176);
    } else {
        float spring, damping;
        if (vecDot3_Metropolis((float *)(slot + 128), dir) < -0.98f) {
            dir[0] += 0.2f;
            dir[1] += 0.2f;
            dir[2] += 0.2f;
        }
        spring = D_001D6CA0;
        damping = D_001D6C9C;
        if (*(short *)(*(u8 **)(slot + 80) + 134) == 32)
            spring = damping = D_001D6CA8;
        p[8] = cameraEaseScalarSpring_Metropolis((float *)(slot + 176), p[8], dir[0], spring, damping, 0.0f);
        p[9] = cameraEaseScalarSpring_Metropolis((float *)(slot + 180), p[9], dir[1], spring, damping, 0.0f);
        p[10] = cameraEaseScalarSpring_Metropolis((float *)(slot + 184), p[10], dir[2], spring, damping, 0.0f);
        vecNormalizeToLength_Metropolis((float *)(slot + 128), (float *)(slot + 128), 1.0f);
    }

    {
        UyaQuadword origin = loadVector(p + 24);
        UyaQuadword now = loadVector(VIEW_POSITION);
        __asm__ ("vsub.xyz %0,%0,%1" : "+j"(now) : "j"(origin));
        storeVector(p + 28, now);
    }
    p[40] = vecLength_Metropolis(p + 28);
    p[42] = vecDot3_Metropolis(p + 28, dir);
    vecNormalizeToLength_Metropolis(projected, dir, p[42]);
    *(UyaQuadword *)(p + 36) = *(UyaQuadword *)projected;
    {
        UyaQuadword projection = loadVector(projected);
        UyaQuadword displacement;
        /* The projection copy must precede the displacement reload. */
        __asm__ ("lqc2 %0,%1" : "=j"(displacement)
            : "m"(*(UyaQuadword *)(p + 28)), "m"(*(UyaQuadword *)(p + 36)));
        __asm__ ("vsub.xyz %0,%0,%1" : "+j"(displacement) : "j"(projection));
        storeVector(p + 32, displacement);
    }
    p[41] = vecLength_Metropolis(p + 32);
    vecScale_Metropolis(p + 32, p + 32, 1.0f / p[41]);
    *(UyaQuadword *)(p + 24) = *(UyaQuadword *)VIEW_POSITION;

    if (*(int *)(view + 252) != 80 || *(int *)(view + 256) == 17) {
        p[0] = VIEW_POSITION[0];
        p[1] = VIEW_POSITION[1];
        p[2] = cameraEaseScalarSpring_Metropolis(p + 4, p[2], VIEW_POSITION[2], 0.0075f, 0.175f, 0.0f);
        p[3] = VIEW_POSITION[2];
    } else {
        p[0] = VIEW_POSITION[0];
        p[1] = VIEW_POSITION[1];
    }

    {
        float *history = p + 43;
        for (i = 0; i < 4; i = j) {
            j = i + 1;
            history[i] = history[j];
        }
        *(float *)((unsigned)history + (j << 2)) = *(float *)(view + 88);
    }
}

#undef VIEW_POSITION
