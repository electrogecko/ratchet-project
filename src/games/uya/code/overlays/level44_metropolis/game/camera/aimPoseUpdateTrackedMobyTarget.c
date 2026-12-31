// shelf-compile-profile: g8_opt_stack_vu0_aimscan_ps2eeas

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));

typedef struct { // 0xf0
    /* 0x00 */ u8 pad[16];
    /* 0x10 */ Vector pos;
    /* 0x20 */ int unused;
    /* 0x24 */ u8 *classInfo;
    /* 0x28 */ u8 gap[9];
    /* 0x31 */ u8 active;
    /* 0x32 */ u8 gap2[102];
    /* 0x98 */ int data;
    /* 0x9c */ u8 gap3[14];
    /* 0xaa */ short type;
    /* 0xac */ u8 gap4[20];
    /* 0xc0 */ Vector axes[3];
} Moby;

typedef struct Pose { // 0x130
    /* 0x000 */ Vector axes[3];
    /* 0x030 */ Vector pos;
    /* 0x040 */ char pad[60];
    /* 0x07c */ float angle;
    /* 0x080 */ char pad2[12];
    /* 0x08c */ Moby *target;
    /* 0x090 */ Vector last;
    /* 0x0a0 */ Vector delta;
    /* 0x0b0 */ float score;
    /* 0x0b4 */ int more[2];
    /* 0x0bc */ Moby *ignore;
    /* 0x0c0 */ char pad3[36];
    /* 0x0e4 */ void (*callback)(struct Pose *);
    /* 0x0e8 */ char pad4[40];
    /* 0x110 */ Vector point;
    /* 0x120 */ float range;
    /* 0x124 */ int more2[2];
    /* 0x12c */ int index;
} Pose;

typedef struct { // 0x460
    /* 0x000 */ u8 pad[1060];
    /* 0x424 */ float fov;
    /* 0x428 */ u8 more[56];
} Camera;

typedef struct { // 0x20
    /* 0x00 */ int pad[6];
    /* 0x18 */ Moby *object;
    /* 0x1c */ int more;
} Collision;

extern Collision D_0025BA00;
extern Vector D_0025BA20[];
extern Camera D_0024A040[];
extern Moby *D_0028EEE0[];
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern int vaCollLineFix_Metropolis(float *, float *, int, Moby *, int);
extern int mobyIsDynamicClassTag9_Metropolis(Moby *);
extern float vaFastCosf_Metropolis(float);
extern float *mobyGetPVarStateObject_Metropolis(Moby *);
extern void vecTransformByMatrix3_Metropolis(float *, float *, void *);
extern float vecLength_Metropolis(float *);
extern void vecScale_Metropolis(float *, float *, float);
extern float vecDot3_Metropolis(float *, float *);

void aimPoseUpdateTrackedMobyTarget_Metropolis(Pose *p)
{
    Vector end;
    Moby *candidates[16];
    Vector points[16];
    float scores[16];
    Moby *previous;

    if (p->callback) {
        p->callback(p);
        return;
    }

    previous = p->target;
    p->target = 0;
    p->score = 0.f;
    vecNormalizeToLength_Metropolis(end, p->axes[0], p->range);
    storeLoadedSumXYZ(end, end, p->pos);
    if (vaCollLineFix_Metropolis(p->pos, end, 0, p->ignore, 0)) {
        Moby *m = *(Moby **)((unsigned)D_0025BA20 - 8);
        if (m && m->classInfo && m->classInfo[70] == 5 && m->type != 6592 && m->type != 6886) {
            p->target = m;
            p->score = 1.f;
        }
        *(UyaQuadword *)p->point = *(UyaQuadword *)D_0025BA20;
    } else {
        *(UyaQuadword *)p->point = *(UyaQuadword *)end;
    }
    if (p->target && mobyIsDynamicClassTag9_Metropolis(p->target)) {
        p->target = 0;
        *(UyaQuadword *)p->point = *(UyaQuadword *)end;
    }

    if (!p->target) {
        register Camera *camera __asm__("$2") = D_0024A040 + p->index;
        float threshold = vaFastCosf_Metropolis(p->angle * (camera->fov / 1.11002934f));
        int count = 0;
        float best = 37000000.f;
        Moby **it;
        register Moby *m __asm__("$17");
        int i;

        for (it = D_0028EEE0; (m = *it); it++) {
            float *state;
            Vector point, dir, eye, offset;
            float dist, dot, score;

            if (!m->active || !m->classInfo || m->classInfo[70] != 5 || !m->data ||
                m == p->ignore || m->type == 6592 || m->type == 6886)
                continue;
            state = mobyGetPVarStateObject_Metropolis(m);
            if (!state)
                continue;
            *(UyaQuadword *)dir = 0;
            dir[2] = state[4];
            *(UyaQuadword *)point = *(UyaQuadword *)dir;
            vecTransformByMatrix3_Metropolis(point, point, m->axes);
            {
                register UyaQuadword a __asm__("vf1") = loadVector(point);
                register UyaQuadword pos __asm__("vf1");
                register UyaQuadword b __asm__("vf2");
                __asm__("sqc2 %1,%0" : "=m"(*(UyaQuadword *)offset) : "j"(a) : "memory");
                __asm__("lqc2 %0,%2\n\tlqc2 %1,%3" : "=j"(b), "=j"(pos)
                         : "m"(*(UyaQuadword *)p->pos), "m"(*(UyaQuadword *)m->pos));
                __asm__("sqc2 %1,%0" : "=m"(*(UyaQuadword *)eye) : "j"(b) : "memory");
                __asm__("vadd.xyz %0,%1,%0" : "+j"(pos) : "j"(loadVector(offset)));
                __asm__("sqc2 %1,%0" : "=m"(*(UyaQuadword *)point) : "j"(pos) : "memory");
            }
            storeLoadedDifferenceXYZ(dir, point, eye);

            dist = vecLength_Metropolis(dir);
            if (dist > ({ register float range __asm__("$f0") = p->range; range; }))
                continue;
            vecScale_Metropolis(dir, dir, 1.f / dist);
            dot = vecDot3_Metropolis(dir, p->axes[0]);
            if (dot < threshold)
                continue;
            score = (dot - threshold) / (1.f - threshold);
            dist += dist * score;
            if (mobyIsDynamicClassTag9_Metropolis(m))
                continue;
            /* Retail queries the dynamic tag again before applying the penalty. */
            if (mobyIsDynamicClassTag9_Metropolis(m))
                dist += 10.f;
            if (dist < best) {
                best = dist;
                candidates[count] = m;
                *(UyaQuadword *)points[count] = *(UyaQuadword *)point;
                scores[count] = score;
                if (++count >= 16)
                    break;
            }
        }

        /* Test improving candidates in reverse order, best first. */
        for (i = count - 1; i >= 0; i--) {
            if (!vaCollLineFix_Metropolis(p->pos, points[i], 0, p->ignore, 0) ||
                D_0025BA00.object == candidates[i]) {
                p->target = candidates[i];
                p->score = scores[i];
                break;
            }
        }
    }

    if (p->target) {
        if (p->target == previous)
            storeLoadedDifferenceXYZ(p->delta, p->target->pos, p->last);
        *(UyaQuadword *)p->last = *(UyaQuadword *)p->target->pos;
    } else {
        clearQuadword(p->delta);
    }
}
