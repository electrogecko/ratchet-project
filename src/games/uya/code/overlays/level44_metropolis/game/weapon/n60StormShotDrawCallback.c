// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DB594

#include "metropolis_quadword.h"

typedef union { UyaQuadword q; float f[4]; } Vector;

typedef struct {
    Vector velocity;
    float angle;
    char gap[12];
    int active;
    float traveled;
} Shot;

typedef struct {
    char pad[16];
    Vector pos;
    unsigned char state, gap[71];
    Shot *shot;
} Moby;

extern int *D_002412A0;
extern float D_001DB594;
extern float angleAddWrapPi_Metropolis(float, float);
extern int playerProbeNearestActiveCollisionVolume_Metropolis(float *, int, float);
extern void vaDrawBillboardQuad_Metropolis(float *, int, int, int, float, float, float);
extern float randomAngleRadians_Metropolis(void);
extern float vecLength_Metropolis(float *);
extern void n60StormShotDrawCameraFacingFlash_Metropolis(Moby *);

void n60StormShotDrawCallback_Metropolis(Moby *obj)
{
    Vector point;
    Shot *shot;
    float *pos;

    if (!obj || obj->state == 254 || obj->state == 253)
        return;

    pos = obj->pos.f;
    shot = obj->shot;
    shot->angle = angleAddWrapPi_Metropolis(shot->angle, .017453292f);
    point.q = obj->pos.q;
    point.f[3] = .5f;

    if (*D_002412A0 == 1 && playerProbeNearestActiveCollisionVolume_Metropolis(point.f, 0, 12.f) != -1) {
        vaDrawBillboardQuad_Metropolis(pos, 57, 0x207f7f7f, 1, .75f, .08f,
            angleAddWrapPi_Metropolis(-shot->angle * 1.5f, 0.f));
        vaDrawBillboardQuad_Metropolis(pos, 57, 0x207f7f7f, 1, .75f, .08f, shot->angle * .5f);
        vaDrawBillboardQuad_Metropolis(pos, 57, 0x207f7f7f, 1, .75f, .08f,
            angleAddWrapPi_Metropolis(shot->angle * 2.5f, 0.f));
        vaDrawBillboardQuad_Metropolis(pos, 49, 0x10007fff, 1, .5f, .08f, shot->angle * .5f);
        vaDrawBillboardQuad_Metropolis(pos, 49, 0x10007fff, 1, .5f, .08f, shot->angle * -.5f);
        vaDrawBillboardQuad_Metropolis(pos, 47, 0x507f7f7f, 1, .2f, .08f, randomAngleRadians_Metropolis());

        if (shot->active) {
            shot->traveled += vecLength_Metropolis(shot->velocity.f);
            if (shot->traveled > D_001DB594)
                n60StormShotDrawCameraFacingFlash_Metropolis(obj);
        }
    } else {
        vaDrawBillboardQuad_Metropolis(pos, 57, 0x207f7f7f, 1, .75f, .08f,
            angleAddWrapPi_Metropolis(-shot->angle * 1.5f, 0.f));
        vaDrawBillboardQuad_Metropolis(pos, 57, 0x207f7f7f, 1, .75f, .08f, shot->angle * .5f);

        if (shot->active) {
            shot->traveled += vecLength_Metropolis(shot->velocity.f);
            if (shot->traveled > D_001DB594)
                n60StormShotDrawCameraFacingFlash_Metropolis(obj);
        }
    }
}
