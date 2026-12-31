// shelf-compile-profile: g16_opt_stack_vu0_ps2eeas_g16
// shelf-hoist-only: D_001DB810 D_001DB830 D_001DB834

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    Vector velocity;
    void *owner;
    float scale;
    char pad[12];
    int age;
} State;
typedef struct {
    char pad[16];
    Vector pos;
    u8 state;
    char pad1[71];
    State *data;
    char gap[62];
    unsigned short oclass;
    char gap1[20];
    Vector axis[3];
} Moby;
typedef struct { char pad[26]; unsigned short oclass; char gap[20]; } Contact;
extern float D_001DB810;
extern int D_001DB830, D_001DB834;
extern float D_00242AB0[4];
extern Moby *D_0025BA18[];
extern void oClass0cbeVisualDrawCallback_Metropolis(Moby *);
extern void mobyBuildEffectFacingVector_Metropolis(Moby *, float *, float, float, float, int, int, int, int);
extern void mobySetStateAndRememberPrevious_Metropolis(Moby *, int, int);
extern void effectSpawnLinkedStateObject_Metropolis(float, Contact *, Moby *, int, float *);
extern int vaCollLineFix_Metropolis(float *, float *, int, Moby *, Contact *);
extern int vaCollsphereFix_Metropolis(float *, int, Moby *, float);
extern void vecScale_Metropolis(float *, float *, float);
extern float randomFloatRange_Metropolis(float, float);
extern void *vaPartType35SpawnTwoPhaseScaleFade_Metropolis(float *, int, int, int, float, float, int, float *, float, int);
extern void vaMobyDeleteFunc_Metropolis(Moby *);
extern void vecRotateAroundAxis_Metropolis(float *, float *, float *, float);
extern void vaRegisterDrawFunction_Metropolis(void (*)(Moby *), Moby *);

void oClass0cbeVisualUpdate_Metropolis(Moby *moby)
{
    State *p = moby->data;
    Vector next;
    Contact contact;
    Vector offset, zero;

    if (++p->age > 240) {
        mobyBuildEffectFacingVector_Metropolis(moby, moby->pos, 0.6f, p->scale, 0.0f, 0x10001, 0, 1, 0);
        mobySetStateAndRememberPrevious_Metropolis(moby, 1, -1);
    }

    switch (moby->state) {
    case 0:
        {
            UyaQuadword v = loadVector(p->velocity);
            UyaQuadword value = loadVector(moby->pos);
            __asm__ ("vadd.xyz %0,%0,%1" : "+j"(value) : "j"(v));
            storeVector(next, value);
        }
        effectSpawnLinkedStateObject_Metropolis(p->scale, &contact, moby, 1, p->velocity);
        contact.oclass = moby->oclass;
        if ((vaCollLineFix_Metropolis(moby->pos, next, 0, moby, &contact) ||
             vaCollsphereFix_Metropolis(moby->pos, 0, moby, 0.3f)) &&
            (!D_0025BA18[0] || D_0025BA18[0] != p->owner)) {
            mobyBuildEffectFacingVector_Metropolis(moby, moby->pos, 0.6f, p->scale, 0.0f, 0x10001, 0, 1, 0);
            mobySetStateAndRememberPrevious_Metropolis(moby, 1, -1);
            return;
        }
        *(UyaQuadword *)moby->pos = *(UyaQuadword *)next;
        vecScale_Metropolis(offset, p->velocity, -0.5f);
        clearQuadword(zero);
        break;
    case 1: {
        float size = randomFloatRange_Metropolis(8.0f, 10.0f);
        vaPartType35SpawnTwoPhaseScaleFade_Metropolis(
            moby->pos, 15, D_001DB830, 0, size * 0.3f, size, 10, D_00242AB0, 0.0f, 0);
        vaPartType35SpawnTwoPhaseScaleFade_Metropolis(
            moby->pos, 15, D_001DB834, 1, size * 0.04f, size * 0.4f, -10, D_00242AB0, 0.0f, 0);
        vaMobyDeleteFunc_Metropolis(moby);
        return;
    }
    }

    vecRotateAroundAxis_Metropolis(moby->axis[2], moby->axis[2], moby->axis[1], D_001DB810 * 0.017453292f);
    vecRotateAroundAxis_Metropolis(moby->axis[0], moby->axis[0], moby->axis[1], D_001DB810 * 0.017453292f);
    vaRegisterDrawFunction_Metropolis(oClass0cbeVisualDrawCallback_Metropolis, moby);
}
