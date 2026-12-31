// shelf-compile-profile: g8_opt_stack_fpu2_ps2eeas_g8
// shelf-hoist-only: D_001DBF88 D_001DBFFC D_001DBFF8 D_001DBFF4

#include "metropolis_quadword.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));

typedef struct {
    u8 pad[62], release, gap[497];
    float height;
    u8 gap1[92];
    int group;
    u8 gap2[24];
    int sound;
    u8 gap3[32];
    Vector aim;
    u8 gap4[20];
    float x1, y1, z1, extra, x2, y2, z2;
    u8 gap5[56];
    float phase;
    u8 gap6[260];
    int index, path;
    float spring;
    int extra2, timer;
} Actor;

typedef struct { int uid; u8 pad[20]; int group; } Owner;

typedef struct {
    u8 pad[16];
    Vector pos;
    u8 state, gap[19];
    unsigned short flags;
    u8 gap1[13], anim, gap2[36];
    Actor *actor;
    u8 gap3[36];
    Owner *owner;
    int extra;
    void *vars;
    u8 gap4[84];
    Vector rotation;
} Moby;

typedef struct { int count; Vector points[1]; } PathData;

extern PathData *D_0028FE00[];
extern u8 D_001FE1A0[];
extern struct { char pad[136]; int groups[0]; } *D_0034F4EC[];
extern int D_001DBF88, D_001DBFFC;
extern float D_001DBFF8, D_001DBFF4;
extern void family2ObjectQueueReleasePacket_Metropolis(int);
extern void family2ObjectReleaseForMobyAndQueuePacket_Metropolis(Moby *);
extern void soundStopHandlesForOwner_Metropolis(Moby *, int);
extern void effect1a91InitOrUpdatePathMotion_Metropolis(Moby *, Actor *);
extern int mobyConsumeStateEntryLatch_Metropolis(Moby *);
extern void mobyGetJointWorldPosition_Metropolis(Moby *, int, float *);
extern void effect1a91SpawnOClass1c5eChild_Metropolis(Moby *, float *, float *, float *, float *, float *, int, int, int);
extern void mobyAnimBlendToSequence_Metropolis(Moby *, int, int, int);
extern float vaFastArcTan_Metropolis(float, float);
extern void mobyAngleSpringDamperWithState_Metropolis(Moby *, float *, float, float, float, float);
extern float randomAngleRadians_Metropolis(void);
extern float vaFastSinf_Metropolis(float);
extern float vaFastCosf_Metropolis(float);
extern void mobySetStateAndRememberPrevious_Metropolis(Moby *, int, int);
extern int vaSoundMobyPlayFunc_Metropolis(int, int, Moby *);
extern void mobyAttitudeUpdateTowardPoint_Metropolis(Moby *, float *);
extern int mobyUpdateEffectMotionAndDamagePulse_Metropolis(Moby *, u8 *);

void effect1a91Update_Metropolis(Moby *obj)
{
    Actor *p = obj->actor;
    Owner *owner = obj->owner;
    register int uid __asm__("$6") = owner->uid;
    Vector pos, offset;
    int handle;
    u8 *slot;
    float angle, scale, wave;
    /* Match the live phase and vertical offset registers across the wrap check. */
    register float height __asm__("$f1");
    register float step __asm__("$f3");
    register float bob __asm__("$f4");

    owner->group = D_0034F4EC[0]->groups[p->group];
    if (p->release == 2) {
        __asm__ ("" : : "r"(uid));
        family2ObjectQueueReleasePacket_Metropolis(uid);
        family2ObjectReleaseForMobyAndQueuePacket_Metropolis(obj);
        obj->vars = 0;
        obj->flags = (obj->flags | 0x41) & 0xefff;
        soundStopHandlesForOwner_Metropolis(obj, 1);
        mobySetStateAndRememberPrevious_Metropolis(obj, 37, -1);
        return;
    }

    effect1a91InitOrUpdatePathMotion_Metropolis(obj, p);
    switch (obj->state) {
    case 2:
        if (mobyConsumeStateEntryLatch_Metropolis(obj)) {
            mobyGetJointWorldPosition_Metropolis(obj, D_001DBF88, pos);
            clearQuadword(offset);
            effect1a91SpawnOClass1c5eChild_Metropolis(obj, pos, offset, p->aim,
                    offset, obj->rotation, D_001DBFFC, 0, 0);
        }
        if (obj->anim != 2)
            mobyAnimBlendToSequence_Metropolis(obj, 2, 0, 10);

        angle = vaFastArcTan_Metropolis(p->aim[0] - obj->pos[0], p->aim[1] - obj->pos[1]);
        mobyAngleSpringDamperWithState_Metropolis(obj, &p->spring, angle,
                .00174532935f, .00174532935f, .104719765f);

        scale = p->timer / 100.f;
        p->z1 = scale / 3.f;
        p->z2 = (scale + scale) / 3.f;
        angle = randomAngleRadians_Metropolis();
        p->x1 = vaFastSinf_Metropolis(angle) * .25f * scale;
        p->y1 = vaFastCosf_Metropolis(angle) * .25f * scale;
        p->x2 = vaFastSinf_Metropolis(angle) * .25f * scale;
        p->y2 = vaFastCosf_Metropolis(angle) * .25f * scale;
        if (p->timer++ > 100)
            mobySetStateAndRememberPrevious_Metropolis(obj, 1, -1);
        break;

    case 1:
        mobyConsumeStateEntryLatch_Metropolis(obj);
        handle = p->sound;
        if (handle != -1) {
            slot = D_001FE1A0 + handle * 128;
            if (*(Moby **)(slot + 220) == obj && slot[208])
                goto soundActive;
        }
        p->sound = vaSoundMobyPlayFunc_Metropolis(3, 4, obj);
soundActive:
        if (obj->anim != 1)
            mobyAnimBlendToSequence_Metropolis(obj, 1, 0, 10);

        mobyAttitudeUpdateTowardPoint_Metropolis(obj, D_0028FE00[p->path]->points[p->index]);

        wave = vaFastSinf_Metropolis(p->phase * .017453292f);
        step = D_001DBFF8;
        p->phase += step;
        bob = D_001DBFF4 * wave;
        height = p->height;
        height += .6f;
        height += bob;
        if (p->phase >= 360.f)
            p->phase = 0.f;
        obj->pos[2] = height;
        p->timer = 0;
        break;

    case 3:
        mobyConsumeStateEntryLatch_Metropolis(obj);
        if (mobyUpdateEffectMotionAndDamagePulse_Metropolis(obj, (u8 *)p + 224) & 2)
            mobySetStateAndRememberPrevious_Metropolis(obj, 1, -1);
        break;
    }
}
