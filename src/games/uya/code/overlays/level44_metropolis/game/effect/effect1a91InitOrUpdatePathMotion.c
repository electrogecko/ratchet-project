// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DCD88

#include "metropolis_quadword.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    char pad[16];
    int field;
    char gap[48];
    unsigned short flags;
} Class;
typedef struct {
    char pad[16];
    Vector pos;
    u8 state, gap[3];
    Class *cls;
    char pad1[9];
    u8 draw;
    short distance;
    unsigned short flags;
    char pad2[57];
    u8 timer;
    char pad3[40];
    int field;
    char pad4[100];
} Moby;
typedef struct {
    char pad[48];
    float health;
    char pad1[10];
    u8 enabled;
    char pad2[177];
    u8 mode, alpha, value;
    char pad3[37];
    unsigned short flags;
    char pad4[14];
    u8 field;
    char pad5[15];
    float speed, step;
    char pad6[336];
    int target, unused, timer;
    char pad7[24];
    float initial;
    char pad8[88];
    Moby *children[6];
    int timers[6];
    char pad9[292];
    int group;
} State;
extern int *D_0034F4EC[];
extern short *D_0028EAA0[];
extern int D_001DCD88;
extern Moby *D_002485DC;
extern Vector D_0024A040;
extern void family2ObjectRegisterActiveActorTarget_Metropolis(void *, int);
extern float collSampleRaisedPointLineHit_Metropolis(float *, int, int, float);
extern void mobySetStateAndRememberPrevious_Metropolis(Moby *, int, int);
extern int family2ActorUpdateDamagePulseState_Metropolis(Moby *, void *, int);
extern void vaSoundMobyPlayFunc_Metropolis(int, int, Moby *);
extern int family2MobyGetLocalStateLatch_Metropolis(Moby *);
extern void family2ObjectQueueReleasePacket_Metropolis(void *);
extern void effect1a91ProcessActorEvents_Metropolis(void *, Moby *);
extern void effect1a91EmitPathParticles_Metropolis(Moby *, State *);
extern float vecDistanceSquared_Metropolis(float *, float *);
extern void mobyRefreshEffectFacingVector_Metropolis(Moby *);

void effect1a91InitOrUpdatePathMotion_Metropolis(Moby *moby, State *p, void *actor)
{
    float before;
    int result;

    if (!moby->state) {
        Vector pos;
        short *node;
        int i;

        {
            register int offset __asm__("$5") = p->target;
            int *base = D_0034F4EC[0];
            family2ObjectRegisterActiveActorTarget_Metropolis(actor,
                *(int *)((char *)base + (offset << 2) + 136));
        }
        {
            register int alpha __asm__("$2") = 255;
            register float step __asm__("$f1") = 0.0005f;
            float speed = 0.0001f;
            p->flags &= ~3;
            p->mode = 3;
            p->step = step;
            p->enabled = 1;
            p->field = alpha;
            p->alpha = alpha;
            p->value = alpha;
            p->speed = speed;
            p->health = p->initial;
            p->timer = 0;
        }

        *(UyaQuadword *)pos = *(UyaQuadword *)moby->pos;
        pos[2] += 1.f;
        moby->pos[2] = collSampleRaisedPointLineHit_Metropolis(pos, 0, 0, 0.5f);

        /* Cache at most six children, but refresh the entire group. */
        i = 0;
        node = D_0028EAA0[p->group];
        while ((p->group & 255) != 255 && p->group <= D_001DCD88 && node &&
               (node[-1] >= 0 || node == D_0028EAA0[p->group])) {
            Moby *child = D_002485DC + (*node & 0x7fff);
            if (!child)
                break;
            if (i < 6) {
                p->children[i] = child;
                p->timers[i] = 0;
                i++;
            }
            child->flags &= ~0x41;
            child->flags |= child->cls->flags & 0x1000;
            child->field = child->cls->field;
            node++;
        }
        mobySetStateAndRememberPrevious_Metropolis(moby, 1, -1);
    }

    moby->flags |= 0x1000;
    before = p->health;
    result = family2ActorUpdateDamagePulseState_Metropolis(moby, (char *)p + 224, 0);
    if (before != p->health)
        vaSoundMobyPlayFunc_Metropolis(1, 0, moby);
    if ((result == 4 || p->health < 0) &&
        (family2MobyGetLocalStateLatch_Metropolis(moby) || p->health < 0))
        family2ObjectQueueReleasePacket_Metropolis(actor);

    effect1a91ProcessActorEvents_Metropolis(actor, moby);
    effect1a91EmitPathParticles_Metropolis(moby, p);
    if (moby->draw && vecDistanceSquared_Metropolis(D_0024A040, moby->pos) < 256.f) {
        mobyRefreshEffectFacingVector_Metropolis(moby);
        moby->timer = 15;
    }
}
