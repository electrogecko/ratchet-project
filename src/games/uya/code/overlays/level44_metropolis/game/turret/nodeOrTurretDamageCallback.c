#include "metropolis_quadword.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));
typedef struct Moby Moby;

typedef struct { unsigned uid; int inactive; } Target;
typedef struct {
    char pad[48];
    float health;
    char gap[60];
    u8 pulse[8];
    char gap2[392];
    Target target;
    char gap3[28];
    int retry, unused, team, node;
    char gap4[28];
    float radius, unused2[2], range;
} State;

struct Moby {
    char pad[16];
    Vector pos;
    char gap[16];
    u8 alpha;
    char gap2[55];
    State *ctrl;
    char gap3[60];
    u8 flags;
};

typedef struct Guber Guber;
struct Guber {
    char pad[20];
    struct {
        int gap[4];
        Moby *(*get)(Guber *);
        int gap2[2];
        int (*sameTeam)(Guber *, int);
    } *methods;
};

typedef struct { char pad[32]; Moby *source; } Damage;
typedef struct { char pad[504]; float scale[2]; } Game;
extern Game D_0034F2E0[];
extern int D_00242AB0;
extern int D_002412AC;
extern int randomIntMod_Metropolis(int);
extern int nodeOrTurretHasQueuedTargetEvent_Metropolis(Moby *);
extern unsigned nodeOrTurretValidateOrFindTargetUid_Metropolis(Moby *);
extern void nodeOrTurretQueueTargetEvent_Metropolis(Moby *, unsigned);
extern unsigned nodeOrTurretFindTargetUid_Metropolis(Moby *, int);
extern void mobyUpdateColorPulse_Metropolis(Moby *, u8 *);
extern Damage *vaMobyGetDamageFunc_Metropolis(Moby *, int, int);
extern float mobyEffectQueryStateValue_Metropolis(Moby *, Damage *);
extern Guber *vaGetDamager_Metropolis(Moby *);
extern float vecDistanceSquared_Metropolis(float *, float *);
extern void mobyStartColorPulse_Metropolis(Moby *, u8 *);
extern int playerProbeNearestActiveCollisionVolume_Metropolis(float *, int, float);
extern void sharedEffectBurstCreate_Metropolis(float *, int, int, int, int, int, int, int,
        int, int, int, int, int, int, int, int, int, int, int, int,
        int, int, int, int, int, int, float, float, float, float);
extern void effectEmitImpactBurst_Metropolis(
    float, float, Moby *, int, int *, float, float, float, int, float, float, int, int, int, int, float, int, int);
extern int vaSoundMobyPlayFunc_Metropolis(int, int, Moby *);
extern void soundMarkHandleFlag40_Metropolis(int, float *);
extern void mobySetStateAndRememberPrevious_Metropolis(Moby *, int, int);
extern int nodeOrTurretHasQueuedClearTargetEvent_Metropolis(Moby *);
extern void nodeOrTurretQueueClearTargetEvent_Metropolis(Moby *);

int nodeOrTurretDamageCallback_Metropolis(Moby *m, int phase)
{
    State *s = m->ctrl;
    Target *t = &s->target;
    Vector center, sound;
    Damage *hit;
    float amount, reduction;
    u8 *pulse;
    int now;
    register u8 *arg __asm__("$5");

    if (phase || t->inactive)
        return 0;

    /* Spread target checks over eight frames. */
    now = D_002412AC;
    if (s->retry < now && (now & 7) == (((int)m >> 8) & 7)) {
        register int delay __asm__("$2") = randomIntMod_Metropolis(15) + 30;
        s->retry = D_002412AC + delay;
        if (!nodeOrTurretHasQueuedTargetEvent_Metropolis(m)) {
            unsigned uid;
            if (s->target.uid != 0xffffffffU) {
                uid = nodeOrTurretValidateOrFindTargetUid_Metropolis(m);
                if (uid != s->target.uid)
                    nodeOrTurretQueueTargetEvent_Metropolis(m, uid);
            } else {
                uid = nodeOrTurretFindTargetUid_Metropolis(m, 0);
                if (uid != s->target.uid)
                    nodeOrTurretQueueTargetEvent_Metropolis(m, uid);
            }
        }
    }

    arg = s->pulse;
    mobyUpdateColorPulse_Metropolis(m, pulse = arg);
    hit = vaMobyGetDamageFunc_Metropolis(m, 0x10000, 0);
    amount = mobyEffectQueryStateValue_Metropolis(m, hit);
    if (hit) {
        reduction = s->team >= 0 ? D_0034F2E0->scale[s->team] * 0.7f : 0.f;
        amount -= amount * reduction;

        if (hit->source) {
            if (s->health != 0.f) {
                Guber *g = vaGetDamager_Metropolis(hit->source);
                if (g && !g->methods->sameTeam(g, s->team)) {
                    Moby *attacker = g->methods->get(g);
                    int valid = 1;
                    if (s->node && attacker) {
                        float radius = s->range < s->radius ? s->radius : s->range;
                        if (radius * radius < vecDistanceSquared_Metropolis(attacker->pos, m->pos))
                            valid = 0;
                    }
                    if (valid) {
                        float left = s->health - amount;
                        register float result __asm__("$f2") = left > 0.f ? left : 0.f;
                        s->health = result;
                        s->pulse[7] = 200;
                        mobyStartColorPulse_Metropolis(m, pulse);
                    }
                }
            }

            if (hit->source && s->health == 0.f) {
                float *pos = m->pos;
                *(UyaQuadword *)center = *(UyaQuadword *)pos;
                center[3] = 3.5f;
                if (playerProbeNearestActiveCollisionVolume_Metropolis(center, 0, m->alpha) != -1) {
                    int handle;

                    sharedEffectBurstCreate_Metropolis(pos, 0, 5, 5, 5, 5, 5, 0,
                        0, 1, 1, 0, 1, 1, 0x1010000, 0, 0x388ef7, 25591,
                        0x407fff, 8447, 0x8fff, 0x3064ff, 0x7f60a0ff, 0x280000ff, 0x3064ff, 0,
                        0.75f, 0.f, 0.f, 2.f);
                    effectEmitImpactBurst_Metropolis(
                        3.f, 6.f, m, 31, &D_00242AB0, 3.f, 6.f, -1.f, 255,
                        -1.f, 1.f, 180, 0, 0, 35, 1.f, 0, 3);
                    if (s->node)
                        handle = vaSoundMobyPlayFunc_Metropolis(1, 0, m);
                    else
                        handle = vaSoundMobyPlayFunc_Metropolis(5, 0, m);
                    *(UyaQuadword *)sound = 0;
                    sound[2] = 1.f;
                    soundMarkHandleFlag40_Metropolis(handle, sound);
                }
                mobySetStateAndRememberPrevious_Metropolis(m, 7, -1);
                if (!nodeOrTurretHasQueuedClearTargetEvent_Metropolis(m))
                    nodeOrTurretQueueClearTargetEvent_Metropolis(m);
            }
        }
        m->flags = 255;
    }
    return 0;
}
