// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    char pad[32];
    Vector matrix[4], inverse[4], pos;
    char pad1[384];
    Vector normal, pad2, axis;
    char pad3[76];
    float depth;
    char pad4[46];
    short timer;
    char pad5[94];
    short adjust;
    char pad6[3920];
    Vector direction;
    char pad7[112];
    int mode;
    char pad8[1778];
    unsigned char state;
} Player;

extern void vecTransformByMatrix4_Metropolis(float *, float *, Vector *);
extern void vecScale_Metropolis(float *, float *, float);
extern void vecTransformByMatrix3_Metropolis(float *, float *, Vector *);
extern void playerRecomposeTransformForMovementContactFrame_Metropolis(Player *, float *, Vector *, int, float, float, float);

void playerAlignTransformToMovementContactFrame_Metropolis(Player *p)
{
    Vector matrix[4], normal, before, after, temp;
    float spring = 0.035f;
    float damping = 0.3f;

    *(UyaQuadword *)normal = 0;
    *(UyaQuadword *)before = 0;
    *(UyaQuadword *)after = 0;
    normal[2] = 1.0f;
    before[2] = 0.8f;
    after[2] = 0.8f;
    vecTransformByMatrix4_Metropolis(before, before, p->matrix);
    *(UyaQuadword *)normal = *(UyaQuadword *)p->normal;
    if (p->state == 2)
        vecScale_Metropolis(normal, p->axis, -1.0f);
    if (p->state == 1 && (p->timer < 10 || p->depth < 1.0f))
        *(UyaQuadword *)normal = *(UyaQuadword *)p->normal;

    if (p->timer && p->adjust)
        spring = damping = 0.001f;
    if (p->mode)
        vecTransformByMatrix3_Metropolis(p->direction, p->direction, p->inverse);
    playerRecomposeTransformForMovementContactFrame_Metropolis(p, normal, matrix, 0, spring, damping, 0.0f);
    if (p->mode)
        vecTransformByMatrix3_Metropolis(p->direction, p->direction, matrix);

    if (p->state == 1 && p->timer) {
        vecTransformByMatrix4_Metropolis(after, after, matrix);
        {
            register UyaQuadword right __asm__("vf1");
            register UyaQuadword left __asm__("vf2");
            __asm__ volatile("lqc2 %0,%1" : "=j"(right) : "m"(*(UyaQuadword *)after));
            __asm__ volatile("lqc2 %0,%1" : "=j"(left) : "m"(*(UyaQuadword *)p->pos));
            __asm__ volatile("vsub.xyz %0,%0,%1" : "+j"(left) : "j"(right));
            __asm__ volatile("lqc2 %0,%1" : "=j"(right) : "m"(*(UyaQuadword *)before));
            __asm__ volatile("sqc2 %1,%0" : "=m"(*(UyaQuadword *)temp) : "j"(right));
            __asm__ volatile("sqc2 %1,%0" : "=m"(*(UyaQuadword *)p->pos) : "j"(left));
        }
        __asm__ volatile("" : : : "memory");
        addOffset(p->pos, p->pos, temp);
    }
}
