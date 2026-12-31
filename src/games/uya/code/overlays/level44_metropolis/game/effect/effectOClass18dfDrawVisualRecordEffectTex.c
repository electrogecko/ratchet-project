// shelf-compile-profile: g8_opt_stack_vu0_pathribbon_ps2eeas

#include "metropolis_vector.h"
#include "metropolis_effect_quad.h"

typedef float Vector[4] __attribute__((aligned(16)));

typedef struct { // 0x23b0
    /* 0x00 */ char pad[9120];
    /* 0x23a0 */ Vector eye;
} View;


typedef struct { // 0x28
    /* 0x00 */ char pad[36];
    /* 0x24 */ View *view;
} Record;


typedef struct { // 0x6c
    /* 0x00 */ char pad[104];
    /* 0x68 */ Record *record;
} Moby;

extern unsigned long vaGetEffectTex_Metropolis(int);
extern void func_003CC370(Vector *, int);
extern void func_003CC120(Quad *);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern void vecCross_Metropolis(float *, float *, float *);
extern void vecScale_Metropolis(float *, float *, float);
extern void vecTransformByMatrix4_Metropolis(float *, float *, Vector *);

void effectOClass18dfDrawVisualRecordEffectTex_Metropolis(Moby *obj, int opacity, Vector *points, int count)
{
    Quad inner __attribute__((aligned(16)));
    Quad outer __attribute__((aligned(16)));
    Vector matrix[4];
    Vector small;
    Vector big;
    View *view;
    int i;

    if (!obj || !obj->record)
        return;
    view = obj->record->view;

    inner.texture = vaGetEffectTex_Metropolis(43);
    inner.state = 0xff9000000260UL;
    inner.blend = ((unsigned long)opacity << 32) | 104;
    inner.color[0] = inner.color[1] = 0x7fffffff;
    inner.flags = 0;
    outer.texture = vaGetEffectTex_Metropolis(43);
    outer.state = 0xff9000000260UL;
    outer.blend = ((unsigned long)(opacity / 3) << 32) | 104;
    outer.flags = 0;
    inner.color[1] = outer.color[0] = 0x8000ff00;
    *(UyaQuadword *)small = *(UyaQuadword *)big = 0;
    small[2] = 0.05f;
    big[2] = 0.2f;
    small[3] = big[3] = 1.0f;
    func_003CC370(points, count);
    func_003CC120(&inner);
    func_003CC120(&outer);

    inner.uv[0][0] = 0;
    inner.uv[0][1] = 0;
    inner.uv[1][0] = 0;
    inner.uv[1][1] = 1;
    inner.uv[2][0] = 1;
    inner.uv[2][1] = 0;
    inner.uv[3][0] = 1;
    inner.uv[3][1] = 1;
    outer.uv[0][0] = 0;
    outer.uv[0][1] = 0;
    outer.uv[1][0] = 0;
    outer.uv[1][1] = 1;
    outer.uv[2][0] = 0.33f;
    outer.uv[2][1] = 0;
    outer.uv[3][0] = 0.33f;
    outer.uv[3][1] = 1;

    /* The cross product sets the ribbon width perpendicular to the view. */
    subtractOffset(matrix[0], points[1], points[0]);
    vecNormalizeToLength_Metropolis(matrix[0], matrix[0], 1.0f);
    subtractOffset(matrix[1], view->eye, points[0]);
    vecCross_Metropolis(matrix[2], matrix[1], matrix[0]);
    vecNormalizeToLength_Metropolis(matrix[2], matrix[2], 1.0f);
    vecCross_Metropolis(matrix[1], matrix[0], matrix[2]);
    *(UyaQuadword *)matrix[3] = *(UyaQuadword *)points[0];
    *(UyaQuadword *)inner.pos[0] = *(UyaQuadword *)small;
    vecScale_Metropolis(inner.pos[1], inner.pos[0], -1.0f);
    vecTransformByMatrix4_Metropolis(inner.pos[0], inner.pos[0], matrix);
    vecTransformByMatrix4_Metropolis(inner.pos[1], inner.pos[1], matrix);
    *(UyaQuadword *)outer.pos[0] = *(UyaQuadword *)big;
    vecScale_Metropolis(outer.pos[1], outer.pos[0], -1.0f);
    vecTransformByMatrix4_Metropolis(outer.pos[0], outer.pos[0], matrix);
    vecTransformByMatrix4_Metropolis(outer.pos[1], outer.pos[1], matrix);

    for (i = 1; i < count - 1; ++i) {
        float u, end;

        *(UyaQuadword *)inner.pos[2] = *(UyaQuadword *)small;
        vecScale_Metropolis(inner.pos[3], inner.pos[2], -1.0f);
        *(UyaQuadword *)outer.pos[2] = *(UyaQuadword *)big;
        vecScale_Metropolis(outer.pos[3], outer.pos[2], -1.0f);
        subtractOffset(matrix[0], points[i + 1], points[i]);
        vecNormalizeToLength_Metropolis(matrix[0], matrix[0], 1.0f);
        subtractOffset(matrix[1], view->eye, points[i]);
        vecCross_Metropolis(matrix[2], matrix[1], matrix[0]);
        vecNormalizeToLength_Metropolis(matrix[2], matrix[2], 1.0f);
        vecCross_Metropolis(matrix[1], matrix[0], matrix[2]);
        *(UyaQuadword *)matrix[3] = *(UyaQuadword *)points[i];
        vecTransformByMatrix4_Metropolis(inner.pos[2], inner.pos[2], matrix);
        vecTransformByMatrix4_Metropolis(inner.pos[3], inner.pos[3], matrix);
        vecTransformByMatrix4_Metropolis(outer.pos[2], outer.pos[2], matrix);
        vecTransformByMatrix4_Metropolis(outer.pos[3], outer.pos[3], matrix);
        inner.color[2] = inner.color[3] = 0x7f7f7f7f;
        outer.color[2] = outer.color[3] = 0x8000ff00;
        vaFastDrawQuadReal_Metropolis(&inner, 0, 0);
        vaFastDrawQuadReal_Metropolis(&outer, 0, 0);

        /* Advance the outer layer UVs and reuse the previous edge. */
        u = i * 0.33f;
        end = u + 0.33f;
        if (u >= 1.0f) {
            u -= 1.0f;
            end -= 1.0f;
        }
        outer.uv[1][0] = outer.uv[0][0] = u;
        outer.uv[3][0] = outer.uv[2][0] = end;
        *(UyaQuadword *)inner.pos[0] = *(UyaQuadword *)inner.pos[2];
        *(UyaQuadword *)inner.pos[1] = *(UyaQuadword *)inner.pos[3];
        *(UyaQuadword *)outer.pos[0] = *(UyaQuadword *)outer.pos[2];
        *(UyaQuadword *)outer.pos[1] = *(UyaQuadword *)outer.pos[3];
    }
}
