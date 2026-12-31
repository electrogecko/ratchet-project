// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_quadword.h"

typedef float Vector[4] __attribute__((aligned(16)));

typedef struct Moby Moby;
typedef struct {
    char pad[728];
    short mode;
    char gap[8778];
    Moby *body;
} Player;

typedef struct {
    Vector direction;
    float angle, age, width, height;
    int unknown, target;
    float power;
    Player *player;
    int timer;
    char pad[44];
    Vector relative;
    unsigned char active;
} Shield;

typedef struct {
    char pad[36];
    float radius;
} Config;

struct Moby {
    char pad[16];
    Vector pos;
    unsigned char mode, gap[2], time;
    Config *config;
    int unused;
    float radius;
    unsigned char alpha, extra;
    short count;
    unsigned short flags;
    char rest[50];
    Shield *shield;
    char pad1[44];
    int value;
    char pad2[28];
    void *owner;
    char pad3[4];
    Vector matrix[3];
};

extern Moby *vaMobyCreateFunc_Metropolis(int, int);
extern float randomAngleRadians_Metropolis(void);
extern void vecNormalizeToLength_Metropolis(float *, const float *, float);
extern void guiResolvePlayerRelativeVector_Metropolis(Player *, const float *, float *);

Moby *holoshieldCreate_Metropolis(void *owner, Player *player, const UyaQuadword *pos,
    const UyaQuadword *dir, int mode, float power)
{
    Moby *moby = vaMobyCreateFunc_Metropolis(0x10a9, 128);

    if (moby) {
        Shield *shield = moby->shield;

        {
            register int alpha __asm__("$2") = 255;
            moby->count = alpha;
            moby->alpha = alpha;
        }
        if (mode)
        moby->mode = 1;
        else
        moby->mode = 0;

        {
            float *point = moby->pos;
            float *axis = moby->matrix[2];
            *(UyaQuadword *)point = *pos;
            *(UyaQuadword *)shield->direction = *dir;
            shield->angle = randomAngleRadians_Metropolis();
            shield->width = 0.005f;
            shield->height = 0.01f;
            shield->target = -1;
            shield->power = power;
            shield->timer = 30;
            shield->age = 0;
            shield->player = player;

            moby->radius = moby->config->radius * 3.25f;
            moby->time = 20;
            moby->flags |= 0x100;
            moby->owner = owner;
            *(UyaQuadword *)moby->matrix[0] = *(UyaQuadword *)player->body->matrix[0];
            *(UyaQuadword *)moby->matrix[1] = *(UyaQuadword *)player->body->matrix[1];
            *(UyaQuadword *)moby->matrix[2] = *(UyaQuadword *)player->body->matrix[2];
            vecNormalizeToLength_Metropolis(moby->matrix[1], moby->matrix[1], shield->width);
            vecNormalizeToLength_Metropolis(axis, axis, shield->height);
            moby->value = 0;
            moby->flags |= 4;
            shield->active = player && player->mode;
            guiResolvePlayerRelativeVector_Metropolis(player, point, shield->relative);
            vecNormalizeToLength_Metropolis(shield->relative, shield->relative, 0.0033333334f);
        }
    }
    return moby;
}
