// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas
// shelf-hoist-only: D_001D5A10

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    char pad[12];
    float radius;
    Vector pos;
    char pad1[17];
    unsigned char hidden, pad2[2];
    unsigned short flags;
    char pad3[12];
    unsigned char anim, previous;
    char pad4[102];
    short oClass;
    char pad5[20];
    Vector matrix[3];
} Moby;
typedef struct {
    char pad[32];
    Vector matrix[4], inverse[4], pos;
    char pad1[64];
    Vector scale;
    char pad2[848];
    Moby *primary;
    char pad3[32];
    int mode, weapon;
    char pad4[3780];
    Vector first[4], third[4];
    char pad5[4296];
    short active;
    char pad6[154];
    Moby *body;
} Player;

extern int *D_001D5A10;
extern void playerUpdateOClass18abAttachedVisibility_Metropolis(Player *, Moby *);
extern void matrixCopy3x3_Metropolis(Vector *, Vector *);
extern void matrixInitIdentity3x3_Metropolis(Vector *);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern void matrixMultiply3x3_Metropolis(Vector *, Vector *, Vector *);
extern void vecTransformByMatrix3_Metropolis(float *, float *, Vector *);
extern void mobyRefreshTransformBoundsOnly_Metropolis(Moby *);

static inline int isAimed(int weapon)
{
    if (weapon == 6 || weapon == 12)
        return 1;
    return 0;
}

void playerRefreshPrimaryWeaponMobyViewMode_Metropolis(Player *p, int first)
{
    Moby *m = p->primary;
    Vector *view;
    Vector scaleMatrix[3], scale, transform[3], delta;

    if (!m)
        return;
    if (isAimed(p->mode == 2 ? p->weapon : -1))
        return;
    if (m->oClass == 0x18ab) {
        if (first) {
            playerUpdateOClass18abAttachedVisibility_Metropolis(p, m);
            if (m->anim == m->previous && m->anim == 6)
                return;
            if (*D_001D5A10 < 2)
                m->pos[2] += 0.6f;
            else
                m->pos[2] += 0.2f;
        } else {
            m->hidden = 1;
            m->flags &= ~1;
        }
        return;
    }

    view = first ? p->first : p->third;
    matrixCopy3x3_Metropolis(m->matrix, view);
    *(UyaQuadword *)m->pos = *(UyaQuadword *)view[3];
    if (p->active && !first) {
        matrixInitIdentity3x3_Metropolis(scaleMatrix);
        *(UyaQuadword *)scale = *(UyaQuadword *)p->scale;
        if (scale[0] < 0.0f)
            scale[0] = 0.0f;
        if (scale[1] < 0.0f)
            scale[1] = 0.0f;
        if (scale[2] < 0.0f)
            scale[2] = 0.0f;
        vecNormalizeToLength_Metropolis(scaleMatrix[0], scaleMatrix[0], scale[0]);
        vecNormalizeToLength_Metropolis(scaleMatrix[1], scaleMatrix[1], scale[1]);
        vecNormalizeToLength_Metropolis(scaleMatrix[2], scaleMatrix[2], scale[2]);
        matrixMultiply3x3_Metropolis(transform, scaleMatrix, p->inverse);
        matrixMultiply3x3_Metropolis(transform, p->matrix, transform);
        matrixMultiply3x3_Metropolis(m->matrix, transform, m->matrix);
        storeLoadedDifferenceXYZ(delta, m->pos, p->pos);
        vecTransformByMatrix3_Metropolis(delta, delta, transform);
        storeLoadedSumXYZ(m->pos, delta, p->pos);
        if (p->scale[0] < 0.1f)
            m->flags |= 0x41;
    }
    mobyRefreshTransformBoundsOnly_Metropolis(m);
    if ((unsigned)(p->body->anim - 64) < 2)
        m->radius += 1800.0f;
}
