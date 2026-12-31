// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D5F30

#include "metropolis_quadword.h"

typedef unsigned char u8;

typedef struct {
    u8 gap[504];
    float armor[8];
} Match;

typedef struct {
    u8 pad[48];
    float hp;
    u8 gap[492];
    unsigned target;
    int pad1, state, pad2, enabled, timer, link;
    u8 gap2[64];
    int team;
    u8 gap3[32];
    int disabled;
} Turret;

typedef int (*TeamCheck)(u8 *, int);

extern int D_002412AC;
extern Match D_0034F2E0;
extern signed char *D_001D5F30;
extern float D_00242AB0;
extern u8 *D_002485DC;
extern int randomIntMod_Metropolis(int);
extern int gatlingTurretHasQueuedTargetEvent_Metropolis(u8 *);
extern unsigned gatlingTurretValidateCurrentTarget_Metropolis(u8 *);
extern void gatlingTurretQueueTargetEvent_Metropolis(u8 *, unsigned);
extern unsigned gatlingTurretResolveTargetIndex_Metropolis(u8 *, int);
extern u8 *vaMobyGetDamageFunc_Metropolis(u8 *, int, int);
extern float mobyEffectQueryStateValue_Metropolis(u8 *, u8 *);
extern u8 *vaGetDamager_Metropolis(u8 *);
extern void memFill32_Metropolis(void *, int, int);
extern float gatlingTurretReadPendingDamageEvent_Metropolis(u8 *, u8 *);
extern void mobyStartColorPulse_Metropolis(u8 *, u8 *);
extern void mobySetStateAndRememberPrevious_Metropolis(u8 *, int, int);
extern int playerProbeNearestActiveCollisionVolume_Metropolis(void *, int, float);
extern void vaSoundMobyPlayFunc_Metropolis(int, int, u8 *);
extern void sharedEffectBurstCreate_Metropolis(const float *, int, int, int, int, int, int, int,
    float, float, float, float, int, int, int, int, int, int, int, int, int,
    int, int, int, int, int, int, int, int, int);
extern void spawnTurretImpact(u8 *, int, float *, int, int, int,
    float, float, float, float, float, float, float, int, int)
    __asm__("mobySpawnImpactEffectUnlessStateObjectActive_Metropolis");
extern int gatlingTurretHasQueuedDestroyedEvent_Metropolis(u8 *);
extern void gatlingTurretQueueDestroyedEvent_Metropolis(u8 *, u8 *);
extern void gatlingTurretQueueDamageEvent_Metropolis(float, u8 *, u8 *);
extern int gatlingTurretIsLinkedControlMoby_Metropolis(u8 *);

int gatlingTurretDamageCallback_Metropolis(u8 *moby, int action)
{
    Turret *p = *(Turret **)(moby + 104);
    u8 *hit, *source, *player;
    float damage, pending, hp;
    struct { u8 points[8]; } report;
    union { UyaQuadword q; float v[4]; } area;
    u8 *control = (u8 *)p + 544;

    if (action)
        return 0;

    /* The state dispatch uses the subrecord base. Later accesses use the turret base. */
    __asm__ ("" : "+r"(control));
    switch (*(int *)(control + 8)) {
    case 0:
        if (D_002412AC > p->timer && (D_002412AC & 7) == (((int)moby >> 8) & 7)) {
            int delay = randomIntMod_Metropolis(15) + 30;
            __asm__ ("" : "+r"(delay));
            p->timer = D_002412AC + delay;
            if (!gatlingTurretHasQueuedTargetEvent_Metropolis(moby)) {
                if (p->target != 0xffffffffu) {
                    register unsigned next __asm__("$2") =
                        gatlingTurretValidateCurrentTarget_Metropolis(moby);
                    __asm__ ("" : "+r"(next));
                    if (next != p->target)
                        gatlingTurretQueueTargetEvent_Metropolis(moby, next);
                } else {
                    register unsigned next __asm__("$2") =
                        gatlingTurretResolveTargetIndex_Metropolis(moby, 0);
                    __asm__ ("" : "+r"(next));
                    if (next != p->target)
                        gatlingTurretQueueTargetEvent_Metropolis(moby, next);
                }
            }
        }

        hit = vaMobyGetDamageFunc_Metropolis(moby, 65536, 0);
        damage = mobyEffectQueryStateValue_Metropolis(moby, hit);
        damage -= damage * (D_0034F2E0.armor[p->team] * .5f);
        if (hit && *(u8 **)(hit + 32) && !D_001D5F30[398]) {
            register int allow __asm__("$2");

            source = vaGetDamager_Metropolis(*(u8 **)(hit + 32));
            player = 0;
            allow = p->enabled && !p->disabled;
            if (allow && source) {
                int result = (*(TeamCheck **)(source + 20))[7](source, p->team) ^ 1;
                __asm__ ("" : "+r"(result));
                allow = result & 255;
            }
            if (allow) {
                register u8 *counts __asm__("$4") = report.points;

                if (source) {
                    int type = source[3];
                    player = source;
                    __asm__ ("" : "+r"(player) : "r"(type));
                    if (type & 15)
                        player = 0;
                }

                memFill32_Metropolis(counts, 0, 8);
                pending = gatlingTurretReadPendingDamageEvent_Metropolis(moby, report.points);
                mobyStartColorPulse_Metropolis(moby, (u8 *)p + 112);
                /* Credit direct damage before folding in pending event damage. */
                if (player)
                    report.points[*(int *)(player + 9540)] += (int)damage;

                damage += pending;
                hp = p->hp - damage;
                hp = hp > 0.f ? hp : 0.f;
                if (hp == 0.f) {
                    u8 *position;

                    mobySetStateAndRememberPrevious_Metropolis(moby, 5, -1);
                    p->state = 1;
                    position = moby + 16;
                    area.q = *(UyaQuadword *)position;
                    area.v[3] = 3.5f;
                    if (playerProbeNearestActiveCollisionVolume_Metropolis(&area, 0, moby[48]) != -1) {
                        vaSoundMobyPlayFunc_Metropolis(1, 0, moby);
                        sharedEffectBurstCreate_Metropolis((float *)position,
                            1, 25, 20, 20, 20, 45, 2, 2.f, 0.f, 0.f, 2.f,
                            1, 1, 1, 0, 1, 1, 0x1010000, 0, 0x388ef7, 0x63f7, 0x407fff, 0x20ff,
                            0x8fff, 0x3064ff, 0x7f60a0ff, 0x280000ff, 0x3064ff, 0);
                        spawnTurretImpact(moby, 511, &D_00242AB0, 1, 35, 255,
                            -1.f, 3.f, 7.f, 6.f, 12.f, -1.f, -1.f, 180, 0);
                    }

                    if (!gatlingTurretHasQueuedDestroyedEvent_Metropolis(moby))
                        gatlingTurretQueueDestroyedEvent_Metropolis(moby, report.points);
                } else {
                    gatlingTurretQueueDamageEvent_Metropolis(damage, moby, report.points);
                }
            }
        }
        moby[168] = 255;
        break;

    case 1:
        gatlingTurretIsLinkedControlMoby_Metropolis(D_002485DC + (p->link << 8));
        break;
    }
    return 0;
}
