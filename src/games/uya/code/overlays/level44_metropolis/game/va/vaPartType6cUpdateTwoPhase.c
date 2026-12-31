// shelf-compile-profile: g8_opt_stack_vu0_phasepart_ps2eeas

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef unsigned char u8;

typedef struct { // 0x20
    /* 0x00 */ float dir[3];
    /* 0x0c */ u8 color;
    /* 0x0d */ u8 phase;
    /* 0x0e */ u8 lifetime;
    /* 0x0f */ u8 drift;
    /* 0x10 */ float force[3];
    /* 0x1c */ u8 start;
    /* 0x1d */ u8 end;
    /* 0x1e */ u8 small;
    /* 0x1f */ u8 large;
} Data;

typedef struct { // 0x40
    /* 0x00 */ int pad;
    /* 0x04 */ int color;
    /* 0x08 */ u8 angle;
    /* 0x09 */ u8 pad1;
    /* 0x0a */ short time;
    /* 0x0c */ float scale;
    /* 0x10 */ Vector pos;
    /* 0x20 */ Data data;
} Particle;

extern void vecCopy4_Metropolis(float *, float *);
extern int vaColorLerpFunc_Metropolis(int, int, float);
extern float easeSquare_Metropolis(float);
extern void vecScale_Metropolis(float *, float *, float);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern int vaFastDecTimeShort_Metropolis(short *);
extern void vaDeletePart_Metropolis(u8 *);

void func_00498118(unsigned char *part)
{
    Particle *p = (Particle *)part;
    register float *force __asm__("$8") = (float *)(part + 48);
    Data *d = &p->data;
    register float *out __asm__("$4") = p->pos;
    register float *in __asm__("$5") = out;
    Vector delta, dir, accel, step;
    int color, alpha, phase, spin;
    float start, end, small, large, drift, speed, t;

    register float unit __asm__("$f0");
    register float raw0 __asm__("$f1"), raw1 __asm__("$f2"), raw2 __asm__("$f3");
    register float raw3 __asm__("$f5"), raw4 __asm__("$f4");
    register float dx __asm__("$f1"), dy __asm__("$f3"), dz __asm__("$f2"), ax __asm__("$f0");
    register unsigned int byteColor __asm__("$7");
    register float ay __asm__("$f3"), az __asm__("$f6");
    register int x __asm__("$2"), y __asm__("$3"), z __asm__("$6");

    dx = d->dir[0];
    dy = d->dir[1];
    dz = d->dir[2];
    ax = force[0];
    dir[0] = dx;
    dir[2] = dz;
    accel[0] = ax;
    dir[1] = dy;
    dir[3] = 0.f;
    __asm__ ("" : "+r"(force), "+r"(in), "+r"(out) : "r"(d) : "memory");

    /* Unpack speeds, sizes and drift in units of 1/128. The upper nibble
     * of the phase byte gives the spin increment. */
    unit = 1.0f / 128.0f;
    x = d->small;
    raw3 = x;
    y = d->large;
    raw4 = y;
    ay = force[1];
    byteColor = d->color;
    color = byteColor & 15;
    y = d->start;
    raw0 = y;
    z = d->end;
    accel[1] = ay;
    raw2 = d->drift;
    y = color << 8;
    raw4 *= unit;
    drift = raw2 * unit;
    raw1 = z;
    start = raw0 * unit;
    end = raw1 * unit;
    az = force[2];
    z = d->phase;
    spin = (unsigned)z >> 4;
    phase = z & 15;
    x = color << 16;
    color |= x | y;
    raw3 *= unit;
    alpha = (byteColor >> 4) | 0x70;
    unit = 210000.0f;
    small = raw3 * unit;
    large = raw4 * unit;
    accel[2] = az;
    accel[3] = 0.f;

    vecCopy4_Metropolis(out, in);
    t = 1.0f - (float)p->time / d->lifetime;
    if (!phase) {
        p->color = vaColorLerpFunc_Metropolis(0x103080, color, t) | (alpha << 24);
        p->scale = small + (large - small) * t;
        speed = start + (end - start) * t;
        vecScale_Metropolis(delta, accel, drift * easeSquare_Metropolis(t));
    } else {
        float fade = easeSquare_Metropolis(t);
        speed = end;
        p->color = color | ((unsigned)(int)(alpha - alpha * fade) << 24);
        vecScale_Metropolis(delta, accel, drift);
    }

    vecNormalizeToLength_Metropolis(step, dir, speed);
    {
        UyaQuadword x = loadVector(p->pos);
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(x) : "j"(loadVector(step)));
        __asm__ ("sqc2 %1,%0" : "=m"(p->pos) : "j"(x));
    }
    {
        UyaQuadword x = loadVector(delta);
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(x) : "j"(loadVector(p->pos)));
        __asm__ ("sqc2 %1,%0" : "=m"(p->pos) : "j"(x));
    }

    /* At first expiry switch to a 20-tick fade. */
    p->angle += spin;
    if (vaFastDecTimeShort_Metropolis(&p->time)) {
        if (!phase) {
            d->phase |= 1;
            d->lifetime = 20;
            p->time = 20;
        } else
            vaDeletePart_Metropolis(part);
    }
}
