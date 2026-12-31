// shelf-compile-profile: g32_opt_stack_ps2eeas_g32
// shelf-hoist-only: D_001D5BCC D_001DB5E8

#include "metropolis_quadword.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    Vector velocity;
    char pad[38];
    short timer;
    float x, y;
    char pad1[17];
    u8 active;
    char gap[10];
    int start;
    float a, b;
    int index;
    float c, d;
    int unknown;
    char gap2[4];
    unsigned short id;
} Data;

typedef struct {
    char pad[16];
    Vector pos;
    u8 state, gap[11];
    float scale;
    u8 alpha, draw;
    short distance;
    unsigned short flags;
    char pad1[50];
    Data *data;
    char pad2[12];
    int color;
    char pad3[20];
    int owner;
    int unused;
    int field;
    char pad4[28];
    void *source;
    u8 dead;
    char pad5[67];
} Moby;

typedef struct {
    int owner;
    char pad[4876];
    int state;
    char pad1[1780];
    unsigned long flags;
    char pad2[4];
    u8 local;
    char pad3[2675];
    short value;
    char pad4[186];
    unsigned short id;
    short unused;
    int team;
} Player;

extern int D_001D5BCC, D_001DB5E8, D_002412AC;
extern int D_00246E80[8];
extern Moby *D_002485DC;
extern short D_002901F8[8][64];
extern Moby *vaMobyCreateFunc_Metropolis(int, int);
extern float randomFloatRange_Metropolis(float, float);
extern int randomIntMod_Metropolis(int);
extern float vecDistanceSquared_Metropolis(float *, float *);
extern void mobyRefreshTransformBoundsAndGrid_Metropolis(Moby *);

Moby *mineShotCreateFromWeapon_Metropolis(void *source, Player *player, float *pos)
{
    Moby *moby = vaMobyCreateFunc_Metropolis(4249, 128);

    if (moby) {
        Data *p = moby->data;

        if (D_001D5BCC == 48)
            D_001DB5E8 = 32;
        moby->scale *= 0.5f;
        moby->alpha = 255;
        moby->distance = 64;
        moby->draw = 1;
        moby->source = source;
        moby->state = 0;

        p->timer = 0;
        clearQuadword(p->velocity);
        p->unknown = 0;
        p->active = 0;
        p->id = player->id;

        /* Load the owner and team in sequence before publishing the color. */
        {
            register int owner __asm__("$2") = player->owner;
            __asm__ ("" : "+m"(moby->flags) : "r"(owner));
            {
                register int value __asm__("$3") = moby->flags | 0x10;
                register int team __asm__("$2");
                moby->owner = owner;
                __asm__ ("" : "+m"(player->team) : "r"(value));
                team = player->team;
                __asm__ ("" : "+r"(value) : "r"(team));
                moby->flags = value;
                moby->color = D_00246E80[team];
            }
        }

        *(UyaQuadword *)moby->pos = *(UyaQuadword *)pos;

        p->x = randomFloatRange_Metropolis(0.017453294f, 0.052359883f);
        {
            float spin = randomFloatRange_Metropolis(0.017453294f, 0.052359883f);
            register float zero __asm__("$f1");
            int stamp = D_002412AC;
            int invalid = -1;

            /* The timestamp and invalid slot are sampled before the reset stores. */
            __asm__ ("" : "+r"(stamp), "+r"(invalid));
            p->index = invalid;
            zero = 0.f;
            p->y = spin;
            p->c = zero;
            __asm__ ("" : : "r"(stamp), "m"(p->c) : "memory");
            p->start = stamp;
            p->b = zero;
            p->a = zero;
            __asm__ ("" : : : "memory");
            p->d = zero;
        }
        moby->field = 0;
        if (player && ((player->flags & 0xffff0000UL) ||
                       player->state == 2 || player->value))
            moby->flags |= 0x41;

        if (player->local) {
            Moby *chosen = 0;
            int count = 0, target = randomIntMod_Metropolis(10);
            int i, j;

            /* Retire one of the first ten only when the nearby pool overflows. */
            for (i = 0; i < 8; i++) {
                for (j = 1; j <= D_002901F8[i][0]; j++) {
                    Moby *other = D_002485DC + D_002901F8[i][j];
                    if (!other || other->state == 254 || other->state == 253 || other->dead)
                        continue;
                    if (other->data->start == -1 || other == moby)
                        continue;
                    if ((*(unsigned long *)&other->state & 0x16) != 6)
                        continue;
                    if (vecDistanceSquared_Metropolis(other->pos, moby->pos) < 900.0f) {
                        if (count == target)
                            chosen = other;
                        count++;
                    }
                }
            }

            if (count > 10 && chosen) {
                chosen->data->start = -2;
                chosen->alpha = 255;
            }
        }

        mobyRefreshTransformBoundsAndGrid_Metropolis(moby);
    }
    return moby;
}
