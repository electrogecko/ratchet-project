// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef unsigned char u8;
typedef struct { u8 bytes[1120]; } Camera;

extern Camera D_0024A040[];
extern volatile int D_00242B3C;
extern float vecDot3_Metropolis(float *, float *);
extern void vecScale_Metropolis(float *, float *, float);

/* Modes 11 and 12 correct the lateral motion separately. Keep the VU0
 * load order and the destination w lane for each xyz operation. */
static inline void removeProjection(u8 *c, float *motion, float *side, float *priorPosition)
{
    register UyaQuadword a __asm__("vf1"), b __asm__("vf2");

    __asm__ volatile ("lqc2 %0,%1" : "=j"(a) : "m"(*(UyaQuadword *)(side)));
    __asm__ volatile ("lqc2 %0,%1" : "=j"(b) : "m"(*(UyaQuadword *)(motion)));
    __asm__ volatile ("vsub.xyz %0,%0,%1" : "+j"(b) : "j"(a));
    __asm__ volatile ("lqc2 %0,%1" : "=j"(a) : "m"(*(UyaQuadword *)(c + 48)));
    __asm__ volatile ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)(priorPosition)) : "j"(a));
    __asm__ volatile ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)(side)) : "j"(b));
}

static inline void subtractLateral(float *side, float *shift)
{
    register UyaQuadword a __asm__("vf1"), b __asm__("vf2");

    __asm__ volatile ("lqc2 %0,%1" : "=j"(b) : "m"(*(UyaQuadword *)(side)));
    __asm__ volatile ("lqc2 %0,%1" : "=j"(a) : "m"(*(UyaQuadword *)(shift)));
    __asm__ volatile ("vsub.xyz %0,%0,%1" : "+j"(a) : "j"(b));
    __asm__ volatile ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)(shift)) : "j"(a));
}

static inline void shiftCamera(u8 *c, float *shift, float *priorPosition, float *shiftCopy)
{
    register UyaQuadword a __asm__("vf1"), b __asm__("vf2");

    __asm__ volatile ("lqc2 %0,%1" : "=j"(a) : "m"(*(UyaQuadword *)(shift)));
    __asm__ volatile ("lqc2 %0,%1" : "=j"(b) : "m"(*(UyaQuadword *)(shift)));
    __asm__ volatile ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)(shiftCopy)) : "j"(a));
    __asm__ volatile ("lqc2 %0,%1" : "=j"(a) : "m"(*(UyaQuadword *)(priorPosition)));
    __asm__ volatile ("vadd.xyz %0,%0,%1" : "+j"(b) : "j"(a));
    __asm__ volatile ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)(c + 48)) : "j"(b));
}

static inline void shiftTrackedPosition(u8 *track, float *shiftCopy)
{
    register UyaQuadword a __asm__("vf1"), b __asm__("vf2");

    __asm__ volatile ("lqc2 %0,%1" : "=j"(b) : "m"(*(UyaQuadword *)(shiftCopy)));
    __asm__ volatile ("lqc2 %0,%1" : "=j"(a) : "m"(*(UyaQuadword *)(track + 96)));
    __asm__ volatile ("vadd.xyz %0,%1,%0" : "+j"(a) : "j"(b));
    __asm__ volatile ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)(track + 96)) : "j"(a));
}

static inline void shiftOrigin(u8 *track, float *shift)
{
    register UyaQuadword a __asm__("vf1"), b __asm__("vf2");

    __asm__ volatile ("lqc2 %0,%1" : "=j"(b) : "m"(*(UyaQuadword *)(track)));
    __asm__ volatile ("lqc2 %0,%1" : "=j"(a) : "m"(*(UyaQuadword *)(shift)));
    __asm__ volatile ("vadd.xyz %0,%0,%1" : "+j"(a) : "j"(b));
    __asm__ volatile ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)(track)) : "j"(a));
}

static inline void shiftEnd(u8 *track, float *shift)
{
    register UyaQuadword a __asm__("vf1"), b __asm__("vf2");

    __asm__ volatile ("lqc2 %0,%1" : "=j"(a) : "m"(*(UyaQuadword *)(track + 176)));
    __asm__ volatile ("lqc2 %0,%1" : "=j"(b) : "m"(*(UyaQuadword *)(shift)));
    __asm__ volatile ("vadd.xyz %0,%0,%1" : "+j"(b) : "j"(a));
    __asm__ volatile ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)(track + 176)) : "j"(b));
}

static inline void shiftBase(u8 *root, float *shift)
{
    register UyaQuadword a __asm__("vf1"), b __asm__("vf2");

    __asm__ volatile ("lqc2 %0,%1" : "=j"(a) : "m"(*(UyaQuadword *)(shift)));
    __asm__ volatile ("lqc2 %0,%1" : "=j"(b) : "m"(*(UyaQuadword *)(root)));
    __asm__ volatile ("vadd.xyz %0,%0,%1" : "+j"(a) : "j"(b));
    __asm__ volatile ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)(root)) : "j"(a));
}

void cameraApplyTargetOffset_Metropolis(u8 *c, float *offset)
{
    Vector delta, projection, shift, side, priorPosition, shiftCopy;
    register float *motion __asm__("$18") = delta;
    u8 *base = *(u8 **)(c + 112);
    u8 *track = base + 96;
    u8 *cam = D_0024A040[*(int *)(c + 148)].bytes;
    u8 *state = cam + 336;
    u8 *view;
    u8 *target;
    float *axis;
    register float *savedAxis __asm__("$23");
    float dot;
    register float *dotInput __asm__("$4");
    register float axisDistance __asm__("$f12");

    *(UyaQuadword *)delta = *(UyaQuadword *)offset;
    __asm__ ("" : "+r"(motion));
    __asm__ ("" : "+r"(track));
    __asm__ ("" : "+r"(state), "+r"(cam));

    target = *(u8 **)(state + 248);
    view = cam + 96;
    /* Only a continuing target contributes its change in height. */
    if (target && !D_00242B3C && !*(short *)(state + 292)) {
        if (target == *(u8 **)(track + 280)) {
            float rise = *(float *)(target + 24) - *(float *)(track + 284);

            if (rise > 0.f && rise > delta[2])
                delta[2] = rise;
        } else {
            *(u8 **)(track + 280) = target;
        }
        *(float *)(track + 284) = *(float *)(*(u8 **)(state + 248) + 24);
    } else {
        *(u8 **)(track + 280) = 0;
    }

    axis = (float *)(view + 48);
    savedAxis = axis;
    __asm__ ("" : "+r"(savedAxis));

    /* Move the camera, tracking points and base before projection. The
     * first store also anchors both pending dot product arguments. */
    {
        register UyaQuadword a __asm__("vf1"), b __asm__("vf2");

        dotInput = motion;
        __asm__ ("lqc2 %0,%1" : "=j"(b) : "m"(*(UyaQuadword *)(c + 48)));
        __asm__ ("lqc2 %0,%1" : "=j"(a) : "m"(*(UyaQuadword *)(motion)));
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(a) : "j"(b));
        __asm__ ("lqc2 %0,%1" : "=j"(b) : "m"(*(UyaQuadword *)(motion)));
        __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)(c + 48)) : "j"(a), "r"(dotInput), "r"(axis));
        __asm__ ("lqc2 %0,%1" : "=j"(a) : "m"(*(UyaQuadword *)(track + 96)));
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(b) : "j"(a));
        storeVector((float *)(track + 96), b);

        __asm__ ("lqc2 %0,%1" : "=j"(b) : "m"(*(UyaQuadword *)(track)));
        __asm__ ("lqc2 %0,%1" : "=j"(a) : "m"(*(UyaQuadword *)(motion)), "j"(b));
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(a) : "j"(b));
        storeVector((float *)(track), a);

        __asm__ ("lqc2 %0,%1" : "=j"(a) : "m"(*(UyaQuadword *)(track + 176)));
        __asm__ ("lqc2 %0,%1" : "=j"(b) : "m"(*(UyaQuadword *)(motion)));
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(b) : "j"(a));
        storeVector((float *)(track + 176), b);

        __asm__ ("lqc2 %0,%1" : "=j"(b) : "m"(*(UyaQuadword *)(track + 48)));
        __asm__ ("lqc2 %0,%1" : "=j"(a) : "m"(*(UyaQuadword *)(motion)));
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(a) : "j"(b));
        storeVector((float *)(track + 48), a);

        __asm__ ("lqc2 %0,%1" : "=j"(a) : "m"(*(UyaQuadword *)(base)));
        __asm__ ("lqc2 %0,%1" : "=j"(b) : "m"(*(UyaQuadword *)(motion)));
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(b) : "j"(a));
        storeVector((float *)(base), b);
    }

    axisDistance = vecDot3_Metropolis(dotInput, axis);
    __asm__ ("" : "+f"(axisDistance) : : "$5");
    vecScale_Metropolis(projection, axis, axisDistance);
    storeLoadedSumXYZ((float *)(track + 16), (float *)(track + 16), projection);

    if (!*(short *)(state + 292) &&
        (!*(u8 **)(state + 248) || *(short *)(*(u8 **)(state + 248) + 170) != 557 ||
         *(int *)(cam + 1108) > 30))
        *(float *)(*(u8 **)(c + 112) + 512) = motion[3];

    if ((unsigned)(*(int *)(state + 256) - 11) <= 1) {
        u8 *root = *(u8 **)(c + 112);

        *(short *)(root + 16) = 0;
        vecScale_Metropolis(shift, (float *)(view + 128), *(float *)(view + 164));
        dot = vecDot3_Metropolis(savedAxis, motion);
        vecScale_Metropolis(side, savedAxis, dot);

        removeProjection(c, motion, side, priorPosition);
        subtractLateral(side, shift);
        shiftCamera(c, shift, priorPosition, shiftCopy);
        shiftTrackedPosition(track, shiftCopy);
        shiftOrigin(track, shift);
        shiftEnd(track, shift);
        shiftBase(root, shift);
    }
}
