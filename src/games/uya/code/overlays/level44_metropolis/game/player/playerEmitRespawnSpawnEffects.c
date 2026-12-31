// shelf-compile-profile: g8_opt_stack_vu0_fpu2_ps2eeas
// shelf-hoist-only: D_001DA958 D_001DA95C D_001DA960 D_001DA964 D_001DA968 D_001DA96C D_001DA970 D_001DA974 D_001DA978

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    char pad[6676];
    unsigned char local;
    char pad1[2843];
    float *view;
} Player;

extern int D_001DA958, D_001DA95C, D_001DA970;
extern float D_001DA960, D_001DA964, D_001DA968, D_001DA96C, D_001DA974, D_001DA978;
extern int playerCanUseControlAssist_Metropolis(void);
extern void vecScale_Metropolis(float *, float *, float);
extern void randomScatterVectorWide_Metropolis(float *, float, float);
extern float randomFloatRange_Metropolis(float, float);
extern int randomIntMod_Metropolis(int);
/* Use the EE argument order that loads the float between the two color words. */
extern unsigned char *spawnRespawnParticle(const float *, const float *, unsigned, float,
    int, unsigned char, int, int, unsigned char *)
    __asm__("vaPartType3cSpawnCollisionColorFade_Metropolis");
extern float randomAngleRadians_Metropolis(void);
extern float vaFastCosf_Metropolis(float);
extern float vaFastSinf_Metropolis(float);

void playerEmitRespawnSpawnEffects_Metropolis(Player *player, float *origin)
{
    Vector pos, velocity, temp, offset;
    int i;

    if (player->local && playerCanUseControlAssist_Metropolis() == 2) {
        register int remaining __asm__("$17");

        vecScale_Metropolis(offset, player->view + 224, 1.5f);
        storeLoadedSumXYZ(velocity, offset, player->view);
        /* Finish the camera center before clearing the drift vector. */
        __asm__ ("sq $0,%0" : "=m"(*(UyaQuadword *)temp) : "m"(*(UyaQuadword *)velocity));

        for (remaining = 49; remaining >= 0;) {
            --remaining;
            randomScatterVectorWide_Metropolis(pos, 0.0f, 0.75f);
            {
                register UyaQuadword center __asm__("vf2");
                register UyaQuadword scatter __asm__("vf1");
                __asm__ volatile("lqc2 %0,%1" : "=j"(center) : "m"(*(UyaQuadword *)velocity));
                __asm__ volatile("lqc2 %0,%1" : "=j"(scatter) : "m"(*(UyaQuadword *)pos));
                __asm__ ("vadd.xyz %0,%0,%1" : "+j"(center) : "j"(scatter));
                storeVector(pos, center);
            }
            pos[2] -= 0.4f;
            temp[2] = randomFloatRange_Metropolis(D_001DA964, D_001DA968) * (1.0f / 60.0f);
            spawnRespawnParticle(pos, temp, D_001DA958, D_001DA960, D_001DA95C, randomIntMod_Metropolis(255), 0, 64, 0);
        }
    }

    for (i = 0; i < D_001DA970; ++i) {
        int flip = randomIntMod_Metropolis(2);
        float radius = randomFloatRange_Metropolis(0.0f, 0.4f);
        float angle = randomAngleRadians_Metropolis();

        pos[0] = vaFastCosf_Metropolis(angle) * radius;
        pos[1] = vaFastSinf_Metropolis(angle) * radius;
        pos[2] = 0;
        pos[2] += randomFloatRange_Metropolis(D_001DA974, D_001DA978);
        {
            register UyaQuadword base __asm__("vf2") = loadVector(origin);
            register UyaQuadword value __asm__("vf1") = loadVector(pos);
            __asm__ ("vadd.xyz %0,%0,%1" : "+j"(value) : "j"(base));
            /* Clobber temp here to keep its reset after the position store. */
            __asm__ ("sqc2 %2,%0" : "=m"(*(UyaQuadword *)pos), "=m"(*(UyaQuadword *)temp) : "j"(value));
        }

        *(UyaQuadword *)temp = 0;
        temp[2] = randomFloatRange_Metropolis(D_001DA964, D_001DA968) * (1.0f / 60.0f);
        *(UyaQuadword *)velocity = *(UyaQuadword *)temp;
        velocity[2] += D_001DA96C * (1.0f / 60.0f) * (0.4f - radius) / 0.4f;

        if (flip) {
            pos[2] += 2.0f;
            vecScale_Metropolis(velocity, velocity, -1.0f);
        }
        spawnRespawnParticle(pos, velocity, D_001DA958, D_001DA960, D_001DA95C, randomIntMod_Metropolis(255), 0, 64, 0);
    }
}
