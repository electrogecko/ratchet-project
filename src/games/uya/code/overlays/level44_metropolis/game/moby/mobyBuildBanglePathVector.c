// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef unsigned int Point __attribute__((mode(DI)));
extern void vecScale3_Metropolis(float *, const float *, float);
extern void vecTransformByMatrix3_Metropolis(float *, const float *, const void *);
extern void vecFromPackedShorts_Metropolis(float *, Point);
extern void vecScale_Metropolis(float *, const float *, float);

int mobyBuildBanglePathVector_Metropolis(u8 *obj, float *center, float *out, int part)
{
    register u8 *model __asm__("$4") = *(u8 **)(obj + 36);
    register int offset __asm__("$2") = *(short *)(model + 46);
    register u8 *table __asm__("$5");
    int index, count;
    register float *dst __asm__("$4");
    Point *points;

    if (!offset)
        return 0;
    table = model + offset * 16;
    part += (unsigned int)table;
    index = *(u8 *)(part + 1);
    dst = center;
    if (index == 255)
        return 0;

    {
        register float scale __asm__("$f12");

        /* Load the object scale and 1/1024 before computing the path address. */
        scale = *(float *)(obj + 44);
        __asm__("" : "+r"(index) : "f"(1.f / 1024), "f"(scale));
        points = (Point *)(table + index * 16);
        __asm__("" : "+f"(scale));
        scale *= (1.f / 1024);
        __asm__("" : "+f"(scale));
        vecScale3_Metropolis(dst, (float *)points, scale);
    }
    vecTransformByMatrix3_Metropolis(center, center, obj + 192);
    storeLoadedSumXYZ(center, center, (float *)(obj + 16));

    /* The first packed record also holds the count in its last halfword. */
    points += 2;
    count = ((short *)points)[3];
    if (out) {
        int i;

        center = out;
        if (count > 0) {
            i = count;
            do {
                i--;
                vecFromPackedShorts_Metropolis(center, *points++);
                vecScale_Metropolis(center, center, *(float *)(obj + 44) * (1.0f / 1024));
                center[3] = 1;
                center += 4;
            } while (i);
        }
    }
    return count;
}
