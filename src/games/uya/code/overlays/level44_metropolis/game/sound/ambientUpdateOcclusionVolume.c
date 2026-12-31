// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas
// shelf-hoist-only: D_001DC5B8 D_001D5A8C

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    int sound;
    float offset;
    int handle;
} Ambient;

extern struct { u8 pad[328]; float z; } D_00249E80[];
extern Vector D_00249FC0;
extern float D_001DC5B8, D_001D5A8C;
extern u8 D_001FE1A0[], D_001FE280[];
extern void vecRotateAroundAxis_Metropolis(float *, float *, float *, float);
extern float terrainSampleHeightAtWorldPosition_Metropolis(float *);
extern void soundSetHandleVolume_Metropolis(int, int);
extern int soundPlayAttachedToMoby_Metropolis(int, int, u8 *, int);

void ambientUpdateOcclusionVolume_Metropolis(u8 *obj)
{
    Vector point, radial, axis;
    register u8 *saved __asm__("$19") = obj;
    Ambient *p = *(Ambient **)(saved + 8);
    float angle, coverage = 0.f;
    register u8 *voice __asm__("$3");
    u8 *updated;
    register float one __asm__("$f1") = 1.f;

    /* Keep the radial x store ahead of the unit axis. */
    radial[0] = 4.f;
    __asm__ ("" : "+m"(radial[0]) : "f"(one));
    radial[1] = 0.f;
    radial[2] = 0.f;
    radial[3] = one;
    axis[0] = 0.f;
    axis[1] = 0.f;
    axis[2] = one;

    for (angle = 0.f; angle < 6.2831853f; angle += .31415927f) {
        vecRotateAroundAxis_Metropolis(point, radial, axis, angle);
        {
            UyaQuadword source = loadVector(point);
            UyaQuadword center;
            __asm__ ("lqc2 %0,%1" : "=j"(center) : "m"(*(volatile float *)D_00249FC0));
            __asm__ ("vadd.xyz %0,%0,%1" : "+j"(center) : "j"(source));
            storeVector(point, center);
        }
        if (terrainSampleHeightAtWorldPosition_Metropolis(point) < D_00249E80[0].z)
            coverage += .05f;
    }

    if (D_001DC5B8 < coverage)
        D_001DC5B8 += D_001D5A8C * .2f;
    else
        D_001DC5B8 -= D_001D5A8C * .75f;
    if (D_001DC5B8 > 1.f)
        D_001DC5B8 = 1.f;
    else if (D_001DC5B8 < 0.f)
        D_001DC5B8 = 0.f;

    voice = (D_001FE1A0 + p->handle * 128);
    if (*(u8 **)(voice + 256) == saved && voice[208])
        soundSetHandleVolume_Metropolis(p->handle,
            (int)((p->offset + D_001DC5B8) / (p->offset + 1.f) * 1024.f));

    /* Recheck ownership after the volume call and position write. */
    *(UyaQuadword *)(D_001FE280 + p->handle * 128) = *(UyaQuadword *)D_00249FC0;
    updated = (u8 *)((unsigned)D_001FE280 + p->handle * 128 - 224);
    if (*(u8 **)(updated + 256) != saved || !updated[208])
        p->handle = soundPlayAttachedToMoby_Metropolis(p->sound, 21, saved, 1024);
}
