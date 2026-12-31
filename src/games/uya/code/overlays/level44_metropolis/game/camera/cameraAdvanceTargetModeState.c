#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));
typedef struct { u8 bytes[1120]; } View;

typedef struct {
    u8 pad[32];
    int time;
    short mode, reset;
    float angle, pitch, yaw;
    int unused;
    float distance, offset, height, delta;
} State;

typedef struct {
    float pos[3], pad[2], pitch, yaw;
    State *state;
} Target;

extern View D_0024A040[];
extern Target *D_00247ED0;
extern int *D_002412E4;
extern int D_002481C4;
extern int cameraTargetModeHasAdvanceTrigger_Metropolis(u8 *);
extern int func_0042ECD0(u8 *);
extern int padMapMaskForControlScheme_Metropolis(int, int);
extern void func_0042EC80(u8 *);
extern float vaFastArcTan_Metropolis(float, float);
extern float angleAbsDelta_Metropolis(float, float);
extern float angleSubWrapPi_Metropolis(float, float);
extern float vecDot3_Metropolis(float *, float *);
extern void vecScale_Metropolis(float *, float *, float);
extern float vecLength_Metropolis(float *);
extern float vaFastSinf_Metropolis(float);
extern float vaFastCosf_Metropolis(float);
extern void cameraRequestDistanceSpring_Metropolis(int, int, float, float);
extern void cameraRequestCollisionDistanceReset_Metropolis(int);
extern void cameraRequestDistanceOffset_Metropolis(int, float, float);
extern void cameraRequestHeightOffset_Metropolis(int, int, float, float);
extern void cameraSetCollisionDistanceTarget_Metropolis(int, float);
extern void cameraSetFollowModeShort_Metropolis(int, int);
extern void func_0042EE88(int, float, float, float);

void cameraAdvanceTargetModeState_Metropolis(u8 *camera)
{
    u8 *view = D_0024A040[*(int *)(camera + 148)].bytes;
    State *s = D_00247ED0[*(short *)(camera + 132)].state;
    u8 *player = view + 336;

    if (!cameraTargetModeHasAdvanceTrigger_Metropolis(camera))
        goto reset;
    if (func_0042ECD0(camera) <= 0) {
        if (s->time)
            s->reset = 1;
        s->time = 0;
        return;
    }
    if ((D_002412E4[104] & padMapMaskForControlScheme_Metropolis(4, 0)) && D_002481C4 > 10) {
reset:
        if (s->time)
            s->reset = 1;
        s->time = 0;
        func_0042EC80(camera);
        return;
    }

    if (s->time < 2) {
        Vector pos, diff, projected, lateral;
        float *axis, *volatile saved;
        float yaw, dot, pitch, angle;
        u8 *current, *p, *spring, *request, *follow, *settings;
        Target *target;
        register float *up __asm__("$5");

        if (s->pitch == 0.f && s->yaw == 0.f) {
            s->pitch = D_00247ED0[*(short *)(camera + 132)].pitch;
            s->yaw = D_00247ED0[*(short *)(camera + 132)].yaw;
        }

        target = (Target *)(*(short *)(camera + 132) * 32 + (unsigned)D_00247ED0);
        yaw = vaFastArcTan_Metropolis(*(float *)(player + 64) - target->pos[0],
            *(float *)(player + 68) - target->pos[1]);
        if (angleAbsDelta_Metropolis(s->yaw, yaw) > .034906585f)
            s->delta = angleSubWrapPi_Metropolis(s->yaw, yaw);

        target = (Target *)(*(short *)(camera + 132) * 32 + (unsigned)D_00247ED0);
        /* Keep a stack copy of the up axis for the two offset requests. */
        saved = axis = (float *)(player + 128);
        pos[0] = target->pos[0];
        pos[1] = target->pos[1];
        pos[2] = target->pos[2];
        pos[3] = 0.f;
        storeLoadedDifferenceXYZ(diff, pos, (float *)(player + 64));
        dot = vecDot3_Metropolis(diff, axis);
        vecScale_Metropolis(projected, axis, dot);
        storeLoadedDifferenceXYZ(lateral, diff, projected);
        s->distance = vecLength_Metropolis(lateral);
        s->offset = -dot;
        pitch = s->pitch;
        __asm__("abs.s %0,%1" : "=f"(angle) : "f"(pitch));
        if (angle == 1.5707964f)
            s->height = 0.f;
        else {
            float slope = vaFastSinf_Metropolis(pitch) / vaFastCosf_Metropolis(pitch);
            s->height = s->offset - s->distance * slope;
        }

        current = *(u8 **)(view + 80);
        up = saved;
        *(UyaQuadword *)(current + 48) = *(UyaQuadword *)pos;
        p = *(u8 **)(current + 112);
        spring = p + 384;
        request = p + 32;
        follow = p + 96;
        settings = p + 528;
        {
            register float distance __asm__("$f1") = s->distance;

            *(float *)(spring + 44) = distance;
        }
        *(float *)(spring + 48) = s->offset;
        *(float *)(request + 40) = s->delta;
        *(float *)(follow + 208) = s->height;

        vecScale_Metropolis(projected, up, -*(float *)(spring + 48));
        storeLoadedSumXYZ((float *)(p + 176), (float *)(player + 64), projected);
        {
            register UyaQuadword base __asm__("vf2") = loadVector((float *)(p + 176));
            UyaQuadword point;

            __asm__("lqc2 %0,%1" : "=j"(point) : "m"(*(UyaQuadword *)pos), "j"(base));
            __asm__("vsub.xyz %0,%0,%1" : "+j"(point) : "j"(base) : "memory");
            up = saved;
            storeVector((float *)(p + 384), point);
        }
        *(UyaQuadword *)(p + 400) = *(UyaQuadword *)(p + 384);

        vecScale_Metropolis(projected, up, -*(float *)(follow + 208));
        storeLoadedSumXYZ((float *)(p + 160), (float *)(player + 64), projected);
        *(UyaQuadword *)(p + 272) = *(UyaQuadword *)(p + 160);
        *(UyaQuadword *)(p + 96) = *(UyaQuadword *)(player + 64);
        *(UyaQuadword *)(p + 192) = *(UyaQuadword *)(p + 96);
        *(UyaQuadword *)p = *(UyaQuadword *)(current + 48);
        *(UyaQuadword *)(p + 560) = *(UyaQuadword *)(current + 48);
        *(int *)(settings + 48) = 0;
        *(float *)(request + 20) = 0.f;
        *(float *)(request + 4) = *(float *)(follow + 208);
        *(float *)(request + 8) = *(float *)(spring + 48);
        *(short *)(request + 2) = 0;
        *(float *)(request + 24) = *(float *)(request + 20);
        *(float *)(request + 16) = *(float *)(request + 20);
        *(float *)(request + 12) = *(float *)(request + 20);
    }

    if (++s->time > 200)
        s->time = 200;
    if (s->distance != 0.f) {
        cameraRequestDistanceSpring_Metropolis(*(int *)(camera + 148), 0, s->distance, .003f);
        cameraRequestCollisionDistanceReset_Metropolis(*(int *)(camera + 148));
    }
    if (s->offset != 0.f)
        cameraRequestDistanceOffset_Metropolis(*(int *)(camera + 148), s->offset, .003f);
    if (s->height != 0.f)
        cameraRequestHeightOffset_Metropolis(*(int *)(camera + 148), 0, s->height, .005f);
    if (s->angle != 0.f)
        cameraSetCollisionDistanceTarget_Metropolis(*(int *)(camera + 148), s->angle * .017453292f);
    if (!s->mode)
        cameraSetFollowModeShort_Metropolis(*(int *)(camera + 148), 0);
    if (s->delta != 0.f)
        func_0042EE88(*(int *)(camera + 148), s->delta, 60.f, 60.f);
}
