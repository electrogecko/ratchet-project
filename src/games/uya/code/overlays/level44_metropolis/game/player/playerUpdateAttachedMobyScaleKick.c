// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    char pad[16];
    Vector pos;
    char pad1[160];
    Vector matrix[3];
} Moby;
typedef struct {
    Moby *first, *second;
    char pad[72];
} Slot;
typedef struct {
    char pad[32];
    Vector matrix[4], inverse[4], pos;
    char pad1[64];
    Vector scale;
    char pad2[848];
    Slot slots[6];
    char pad3[7768];
    short active;
    char pad4[154];
    Moby *body;
} Player;

extern void matrixInitIdentity3x3_Metropolis(Vector *);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern void matrixMultiply3x3_Metropolis(Vector *, Vector *, Vector *);
extern void vecTransformByMatrix3_Metropolis(float *, float *, Vector *);
extern void dampFloatTowardTarget_Metropolis(float *, float, float);

void playerUpdateAttachedMobyScaleKick_Metropolis(Player *p)
{
    Vector scaleMatrix[3], scale, transform[3], delta;
    float *x, *y, *z;
    int i;
    register int j __asm__("$19");

    if (!p->active)
        return;
    matrixInitIdentity3x3_Metropolis(scaleMatrix);
    *(UyaQuadword *)scale = *(UyaQuadword *)p->scale;
    if (scale[0] < 0.0f)
        scale[0] = 0.0f;
    if (scale[1] < 0.0f)
        scale[1] = 0.0f;
    if (scale[2] < 0.0f)
        scale[2] = 0.0f;
    x = &p->scale[0];
    y = &p->scale[1];
    z = &p->scale[2];
    vecNormalizeToLength_Metropolis(scaleMatrix[0], scaleMatrix[0], scale[0]);
    vecNormalizeToLength_Metropolis(scaleMatrix[1], scaleMatrix[1], scale[1]);
    vecNormalizeToLength_Metropolis(scaleMatrix[2], scaleMatrix[2], scale[2]);
    matrixMultiply3x3_Metropolis(transform, scaleMatrix, p->inverse);
    matrixMultiply3x3_Metropolis(transform, p->matrix, transform);
    matrixMultiply3x3_Metropolis(p->body->matrix, p->body->matrix, scaleMatrix);

    for (i = 0; i < 6; i++) {
        Player *slot;
        /* Keep the inner counter initialization ahead of the outer increment. */
        j = 0;
        __asm__ ("" : "+r"(j));
        slot = (Player *)(i * sizeof(Slot) + (unsigned)p);
        do {
            Moby *m = slot->slots[0].first;
            if (j == 1)
                m = slot->slots[0].second;
            if (m) {
                matrixMultiply3x3_Metropolis(m->matrix, transform, m->matrix);
                storeLoadedDifferenceXYZ(delta, m->pos, p->pos);
                vecTransformByMatrix3_Metropolis(delta, delta, transform);
                storeLoadedSumXYZ(m->pos, delta, p->pos);
            }
        } while (++j < 2);
    }

    if (p->scale[0] == 1.0f && p->scale[1] == 1.0f && p->scale[2] == 1.0f)
        p->active = 0;
    dampFloatTowardTarget_Metropolis(x, 1.0f, 1.0f / 15.0f);
    dampFloatTowardTarget_Metropolis(y, 1.0f, 1.0f / 15.0f);
    dampFloatTowardTarget_Metropolis(z, 1.0f, 1.0f / 15.0f);
}
