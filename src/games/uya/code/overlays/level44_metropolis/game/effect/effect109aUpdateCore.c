// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_quadword.h"

typedef unsigned char u8;
typedef int (*TestDamage)(u8 *, int);

extern float vaGAME_CAMERA_Metropolis[];
extern int effect109aInitRuntimeState_Metropolis(u8 *);
extern float vecDistanceSquared_Metropolis(float *, float *);
extern void mobyRefreshEffectFacingVector_Metropolis(u8 *);
extern u8 *vaMobyGetDamageFunc_Metropolis(u8 *, int, int);
extern u8 *vaGetDamager_Metropolis(void *);
extern void mobyApplyDamageAndMotionPulse_Metropolis(u8 *, u8 *, int, int, int);
extern void effect109aProcessActorEvents_Metropolis(int, u8 *);

int effect109aUpdateCore_Metropolis(int uid, u8 *obj)
{
    u8 *state = *(u8 **)(obj + 104);
    int apply;
    u8 *damage;
    u8 *damager;

    if (!obj[32]) {
        if (effect109aInitRuntimeState_Metropolis(obj))
            return 1;
        *(UyaQuadword *)(state + 704) = *(UyaQuadword *)(obj + 16);
    }

    if (obj[49] && vecDistanceSquared_Metropolis(vaGAME_CAMERA_Metropolis, (float *)(obj + 16)) < 256.0f) {
        mobyRefreshEffectFacingVector_Metropolis(obj);
        obj[111] = 15;
    }

    apply = 1;
    damage = vaMobyGetDamageFunc_Metropolis(obj, 0x10000, 1);
    if (damage && *(void **)(damage + 32)) {
        damager = vaGetDamager_Metropolis(*(void **)(damage + 32));
        if (damager && (*(TestDamage **)(damager + 20))[7](damager, *(int *)(state + 684))) {
            apply = 0;
            obj[168] = 255;
        }
    }
    if (apply)
        mobyApplyDamageAndMotionPulse_Metropolis(obj, state + 352, 0, 0, 0);

    effect109aProcessActorEvents_Metropolis(uid, obj);
    return 0;
}
