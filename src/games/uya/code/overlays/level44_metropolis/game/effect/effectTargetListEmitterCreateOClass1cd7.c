// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_quadword.h"

typedef unsigned char u8;
typedef struct {
    u8 *targets[15];
    short count;
    short pad;
    float size;
    float duration;
    u8 kind, mode, timer, flags;
} Emitter;

extern u8 *vaMobyCreateFunc_Metropolis(int, int);
extern int randomIntMod_Metropolis(int);
extern void mobySetStateAndRememberPrevious_Metropolis(void *, int, int);

u8 *effectTargetListEmitterCreateOClass1cd7_Metropolis(
    int input, u8 **list, int chance, int kind, int mode, float size, float duration)
{
    register int count __asm__("$18") = input;
    u8 *obj = vaMobyCreateFunc_Metropolis(0x1cd7, 80);
    register Emitter *p __asm__("$17");

    if (!obj || !count || !list || !*list)
        return 0;

    {
        int mask = 255;
        p = *(Emitter **)(obj + 104);
        *(volatile u8 *)(obj + 48) = mask;
        *(volatile short *)(obj + 50) = mask;
    }
    *(UyaQuadword *)(obj + 16) = *(UyaQuadword *)(*list + 16);
    p->size = size;
    p->kind = kind;
    p->mode = mode;
    p->duration = duration;
    p->timer = 0;
    p->flags = 0;

    if (count > 0) do {
        if (*list && randomIntMod_Metropolis(100) < chance) {
            register u8 **slot __asm__("$2") = p->targets + p->count;
            register u8 *target __asm__("$4") = *list;
            register unsigned short next __asm__("$3");

            count--;
            __asm__ ("" : : "r"(slot));
            *slot = target;
            next = p->count;
            p->count = next + 1;
        } else {
            count--;
        }
        list++;
    } while (count);

    mobySetStateAndRememberPrevious_Metropolis(obj, 0, -1);
    return obj;
}
