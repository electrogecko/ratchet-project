// shelf-compile-profile: g32_opt_stack_vu0_nogcse_fpu2_ps2eeas_g0

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef struct {
    float velocity[4], hit[4];
    float distance;
    int timer;
    float step, pad;
    int collided;
    float scale;
    int a, b, player, flags;
} Child;
extern u8 *D_002494A0[8], g_playerTable[];
extern float D_0025BA20[], D_00242AB0[4];
extern void weaponRewardChildEffect1b35DrawCallback_Metropolis(u8 *);
extern int mobyConsumeStateEntryLatch_Metropolis(u8 *);
extern int vaFastDecTimeInt_Metropolis(int *);
extern void vaMobyDeleteFunc_Metropolis(u8 *);
extern float vecLength_Metropolis(float *);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern void effectSpawnLinkedStateObject_Metropolis(u8 *, u8 *, int, float *, float);
extern void mode8RestoreTeamMobyTargets_Metropolis(int);
extern int vaCollLineFix_Metropolis(float *, float *, int, u8 *, u8 *);
extern void mode8ClearTeamMobyTargets_Metropolis(void);
extern float vecDistance_Metropolis(float *, float *);
extern void func_0041F980(u8 *);
extern void weaponRewardChild1b35EmitImpactParticles_Metropolis(float *, u8 *);
extern void vaRegisterDrawFunction_Metropolis(void (*)(u8 *), u8 *);

void weaponRewardChildEffect1b35Update_Metropolis(u8 *obj)
{
    Child *p = *(Child **)(obj + 104);
    float previous[4] __attribute__((aligned(16)));
    float end[4] __attribute__((aligned(16)));
    u8 probe[48] __attribute__((aligned(16)));

    *(UyaQuadword *)previous = *(UyaQuadword *)(obj + 16);
    if (!obj[32]) {
        if (!mobyConsumeStateEntryLatch_Metropolis(obj))
            storeLoadedSumXYZ((float *)(obj + 16), (float *)(obj + 16), p->velocity);
        if (vaFastDecTimeInt_Metropolis(&p->timer)) {
            vaMobyDeleteFunc_Metropolis(obj);
            return;
        }

        if (!p->collided) {
            u8 *owner, *player;
            register int index __asm__("$4");
            int hit;
            float *pos;
            register int team __asm__("$4");

            if (vecLength_Metropolis(p->velocity) > p->distance)
                storeLoadedSumXYZ(end, (float *)(obj + 16), p->velocity);
            else {
                vecNormalizeToLength_Metropolis(end, p->velocity, p->distance);
                storeLoadedSumXYZ(end, end, (float *)(obj + 16));
            }

            pos = (float *)(obj + 16);
            effectSpawnLinkedStateObject_Metropolis(probe, obj, 0x10001, D_00242AB0, p->scale);
            *(int *)(probe + 40) = p->flags;
            owner = *(u8 **)(obj + 184);
            index = p->player;
            player = D_002494A0[index];
            team = player ? *(int *)(player + 9544) : -1;
            mode8RestoreTeamMobyTargets_Metropolis(team);
            hit = vaCollLineFix_Metropolis(pos, end, 16, owner, probe);
            mode8ClearTeamMobyTargets_Metropolis();

            if (hit) {
                float distance;

                p->collided = 1;
                *(UyaQuadword *)p->hit = *(UyaQuadword *)D_0025BA20;
                distance = vecDistance_Metropolis(pos, p->hit);
                p->timer = distance / vecLength_Metropolis(p->velocity);
                p->step = 1.f / p->timer;

                /* The collision owner precedes the contact position by eight bytes. */
                if (!*(int *)((unsigned)D_0025BA20 - 8))
                    func_0041F980(obj);
                else
                    weaponRewardChild1b35EmitImpactParticles_Metropolis(p->hit, g_playerTable);
            }
        }
        vaRegisterDrawFunction_Metropolis(weaponRewardChildEffect1b35DrawCallback_Metropolis, obj);
    }

    if (*(float *)(obj + 16) < 2.f || *(float *)(obj + 16) > 1021.f ||
        *(float *)(obj + 20) < 2.f || *(float *)(obj + 20) > 1021.f ||
        *(float *)(obj + 24) < 2.f || *(float *)(obj + 24) > 1021.f)
        vaMobyDeleteFunc_Metropolis(obj);
}
