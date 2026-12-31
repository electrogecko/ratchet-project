// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_quadword.h"

typedef unsigned char u8;
typedef union {
    UyaQuadword q;
    float v[4];
} Vector;

extern int *g_34f4ec[];
extern float vaGAME_CAMERA_Metropolis[];
extern void family2ObjectRegisterActiveActorTarget_Metropolis(int, int);
extern float collSampleRaisedPointLineHit_Metropolis(Vector *, int, int, float);
extern void mobySetStateAndRememberPrevious_Metropolis(u8 *, int, int);
extern int family2ActorUpdateDamagePulseState_Metropolis(u8 *, u8 *, int);
extern int family2MobyGetLocalStateLatch_Metropolis(u8 *);
extern void family2ObjectQueueReleasePacket_Metropolis(int);
extern void effect19f6ProcessActorEvents_Metropolis(int, u8 *);
extern float vecDistanceSquared_Metropolis(float *, float *);
extern void mobyRefreshEffectFacingVector_Metropolis(u8 *);

void effect19f6InitOrUpdateCore_Metropolis(u8 *obj, u8 *data, int uid)
{
    Vector position;

    if (!obj[32]) {
        register int index __asm__("$5") = *(int *)(data + 416);

        family2ObjectRegisterActiveActorTarget_Metropolis(uid,
            *(int *)((u8 *)g_34f4ec[0] + (index << 2) + 136));
        *(unsigned short *)(data + 280) &= ~3;
        data[240] = 3;
        data[296] = 255;
        data[241] = 3;
        data[242] = 3;
        *(float *)(data + 316) = 0.0005f;
        *(float *)(data + 312) = 0.0001f;
        *(float *)(data + 48) = *(float *)(data + 452);
        *(int *)(data + 424) = 0;
        data[62] = 1;

        position.q = *(UyaQuadword *)(obj + 16);
        position.v[2] += 1.0f;
        *(float *)(obj + 24) = collSampleRaisedPointLineHit_Metropolis(&position, 0, 0, 0.5f);
        mobySetStateAndRememberPrevious_Metropolis(obj, 1, -1);
    }

    if (((family2ActorUpdateDamagePulseState_Metropolis(obj, data + 224, 0) == 4 || *(float *)(data + 48) <= 0.0f) &&
        family2MobyGetLocalStateLatch_Metropolis(obj)) ||
         *(float *)(data + 48) < 0.0f)
        family2ObjectQueueReleasePacket_Metropolis(uid);

    effect19f6ProcessActorEvents_Metropolis(uid, obj);
    if (obj[49] && vecDistanceSquared_Metropolis(vaGAME_CAMERA_Metropolis, (float *)(obj + 16)) < 256.0f) {
        mobyRefreshEffectFacingVector_Metropolis(obj);
        obj[111] = 15;
    }
}
