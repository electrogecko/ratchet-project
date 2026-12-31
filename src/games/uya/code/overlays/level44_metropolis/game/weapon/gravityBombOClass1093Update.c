// shelf-compile-profile: g8_opt_stack_vu0_noczd_ps2eeas
// shelf-hoist-only: D_001DBA8C D_001DBA90 D_001DBA94

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));

typedef struct {
    u8 pad[32];
    Vector delta;
    u8 pad1[8];
    int life;
    u8 pad2[20];
    Vector offset;
} Bomb;

typedef struct {
    u8 pad[16];
    Vector pos;
    u8 state, pad1[71];
    Bomb *bomb;
} Moby;

extern float D_001DBA8C, D_001DBA90, D_001DBA94;
extern float D_00242AB0;
extern u8 *D_002930AC[];
extern void gravityBombOClass1093Draw_Metropolis(Moby *);
extern void effectMotionGetMovementAxisVector_Metropolis(float *, float *, int);
extern int vaFastDecTimeInt_Metropolis(int *);
extern void vaMobyDeleteFunc_Metropolis(Moby *);
extern int playerProbeNearestActiveCollisionVolume_Metropolis(float *, float *, float);
extern int randomIntMod_Metropolis(int);
/* The EE ABI assigns floating-point arguments separately from the integers. */
extern u8 *spawnBombBurst(const float *, const float *, int, unsigned, int, int, int, float, float, float, int)
    __asm__("vaPartType55SpawnRepeatedOffsetBurst_Metropolis");
extern void vaRegisterDrawFunction_Metropolis(void (*)(Moby *), Moby *);

void gravityBombOClass1093Update_Metropolis(Moby *obj)
{
    Bomb *p = obj->bomb;
    Vector prev, axis, current, probe;
    float distance;
    u8 *part;
    int spin;

    /* Retail takes snapshots on both sides of the movement helper. */
    *(UyaQuadword *)prev = *(UyaQuadword *)obj->pos;
    effectMotionGetMovementAxisVector_Metropolis(obj->pos, axis, 1);
    *(UyaQuadword *)current = *(UyaQuadword *)obj->pos;

    if (obj->state == 0) {
        storeLoadedSumXYZ(p->offset, p->offset, p->delta);
        if (vaFastDecTimeInt_Metropolis(&p->life)) {
            vaMobyDeleteFunc_Metropolis(obj);
            return;
        }

        *(UyaQuadword *)probe = *(UyaQuadword *)obj->pos;
        probe[3] = 0.5f;
        if (playerProbeNearestActiveCollisionVolume_Metropolis(probe, &distance, D_001DBA94) > 0) {
            if (distance < D_001DBA8C * D_001DBA8C) {
                spin = randomIntMod_Metropolis(255);
                part = spawnBombBurst(obj->pos, &D_00242AB0, 2, 0x202080, spin, 64, 16,
                                      420000.0f, 420000.0f, 0.0f, 0);
                if (part)
                    part[2] = D_002930AC[0][0];
                spin = (spin + 128) % 255;
                part = spawnBombBurst(obj->pos, &D_00242AB0, 2, 0x202080, spin, 64, 16,
                                      420000.0f, 420000.0f, 0.0f, 0);
                if (part)
                    part[2] = D_002930AC[0][0];
            } else if (distance < D_001DBA90 * D_001DBA90) {
                spin = randomIntMod_Metropolis(255);
                part = spawnBombBurst(obj->pos, &D_00242AB0, 2, 0x202080, spin, 64, 16,
                                      420000.0f, 420000.0f, 0.0f, 0);
                if (part)
                    part[2] = D_002930AC[0][0];
            }
            vaRegisterDrawFunction_Metropolis(gravityBombOClass1093Draw_Metropolis, obj);
        }
    }

    if (obj->pos[0] < 2.0f || obj->pos[0] > 1021.0f ||
        obj->pos[1] < 2.0f || obj->pos[1] > 1021.0f ||
        obj->pos[2] < 2.0f || obj->pos[2] > 1021.0f)
        vaMobyDeleteFunc_Metropolis(obj);
}
