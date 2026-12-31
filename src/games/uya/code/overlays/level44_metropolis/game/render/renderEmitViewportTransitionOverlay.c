// shelf-compile-profile: g8_opt_stack_vu0_viewportquad_ps2eeas
// shelf-hoist-only: D_001D6E88 D_001D6E98 D_001D6EF0 D_001D6EF4 D_001D6EF8 D_001D6EFC

#include "metropolis_quadword.h"
#include "metropolis_effect_quad.h"

/* Keep distinct VU loads for each endpoint and each application of the normal. */
static inline void storeVector(float *out, UyaQuadword value)
{
    __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)out) : "j"(value));
}

static inline UyaQuadword loadVector(const float *src)
{
    UyaQuadword value;
    __asm__ volatile ("lqc2 %0,%1" : "=j"(value) : "m"(*(const UyaQuadword *)src));
    return value;
}

static inline void storeLoadedDifferenceXYZ(float *out, const float *vector, const float *offset)
{
    UyaQuadword result = loadVector(vector);
    __asm__ ("vsub.xyz %0,%0,%1" : "+j"(result) : "j"(loadVector(offset)));
    storeVector(out, result);
}

static inline void storeLoadedSumXYZ(float *out, const float *vector, const float *offset)
{
    UyaQuadword result = loadVector(vector);
    __asm__ ("vadd.xyz %0,%0,%1" : "+j"(result) : "j"(loadVector(offset)));
    storeVector(out, result);
}

typedef float Vector[4] __attribute__((aligned(16)));

typedef struct { // 0x40
    /* 0x00 */ char pad[36];
    /* 0x24 */ float u;
    /* 0x28 */ float v;
    /* 0x2c */ char gap[8];
    /* 0x34 */ float step;
    /* 0x38 */ float phase;
    /* 0x3c */ int time;
} State;

extern float D_001D6E88, D_001D6E98, D_001D6EF0, D_001D6EF4, D_001D6EFC;
extern unsigned D_001D6EF8;
extern float D_0024271C, D_00242720, D_00242724, D_0024272C, D_00242730, D_00242734;
extern Vector D_0024A040;
extern int vaFastDecTimeInt_Metropolis(int *);
extern void func_00477BE8(float *, float *, float *, float);
extern void vecCross_Metropolis(float *, float *, float *);
extern float vecDot3_Metropolis(float *, float *);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern float lerpFloat_Metropolis(float, float, float);
extern int randomIntRangeInclusive_Metropolis(int, int);

void renderEmitViewportTransitionOverlay_Metropolis(State *state, Vector *points, unsigned long texture)
{
    Quad q __attribute__((aligned(16)));
    Vector a;
    Vector b;
    Vector normal;
    Vector eye;
    Vector edge;
    Vector x;
    Vector y;
    float dist;

    if (!vaFastDecTimeInt_Metropolis(&state->time))
        return;

    q.texture = texture;
    q.state = 0xff9000000260UL;
    q.flags = 5;
    q.blend = 0x8000000044UL;
    q.color[0] = q.color[1] = q.color[2] = q.color[3] = D_001D6EF8;

    *(UyaQuadword *)a = *(UyaQuadword *)points[0];
    *(UyaQuadword *)b = *(UyaQuadword *)points[1];
    func_00477BE8(q.pos[0], a, b, state->phase - D_001D6EF0);

    *(UyaQuadword *)a = *(UyaQuadword *)points[0];
    *(UyaQuadword *)b = *(UyaQuadword *)points[1];
    func_00477BE8(q.pos[1], a, b, state->phase + D_001D6EF0);

    *(UyaQuadword *)a = *(UyaQuadword *)points[2];
    *(UyaQuadword *)b = *(UyaQuadword *)points[3];
    func_00477BE8(q.pos[2], a, b, state->phase - D_001D6EF0);

    *(UyaQuadword *)a = *(UyaQuadword *)points[2];
    *(UyaQuadword *)b = *(UyaQuadword *)points[3];
    func_00477BE8(q.pos[3], a, b, state->phase + D_001D6EF0);

    /* Project the quad away from its surface on the camera-facing side. */
    storeVector(edge, loadVector(points[1]));
    storeVector(y, loadVector(points[2]));
    storeLoadedDifferenceXYZ(x, edge, points[0]);
    storeLoadedDifferenceXYZ(y, y, points[0]);
    storeVector(a, loadVector(x));
    storeVector(b, loadVector(y));
    vecCross_Metropolis(normal, a, b);
    storeLoadedDifferenceXYZ(eye, D_0024A040, points[0]);
    dist = vecDot3_Metropolis(normal, eye);
    vecNormalizeToLength_Metropolis(normal, normal, dist > 0.f ? D_001D6EFC : -D_001D6EFC);

    storeLoadedSumXYZ(q.pos[0], q.pos[0], normal);
    storeLoadedSumXYZ(q.pos[1], q.pos[1], normal);
    storeLoadedSumXYZ(q.pos[2], q.pos[2], normal);
    storeLoadedSumXYZ(q.pos[3], q.pos[3], normal);

    q.uv[0][0] = state->u * D_001D6E88 + .5f + D_001D6EF4;
    q.uv[1][0] = state->u * D_0024271C + .5f + D_001D6EF4;
    q.uv[2][0] = state->u * D_00242720 + .5f - D_001D6EF4;
    q.uv[3][0] = state->u * D_00242724 + .5f - D_001D6EF4;
    q.uv[0][1] = state->v *
        lerpFloat_Metropolis(D_001D6E98, D_0024272C, state->phase - D_001D6EF0) + .5f;
    q.uv[1][1] = state->v *
        lerpFloat_Metropolis(D_0024272C, D_001D6E98, state->phase - D_001D6EF0) + .5f;
    q.uv[2][1] = state->v *
        lerpFloat_Metropolis(D_00242730, D_00242734, state->phase - D_001D6EF0) + .5f;
    q.uv[3][1] = state->v *
        lerpFloat_Metropolis(D_00242734, D_00242730, state->phase - D_001D6EF0) + .5f;
    vaFastDrawQuadReal_Metropolis(&q, 0, 0);

    state->phase += state->step;
    if (state->step > 0.f) {
        if (state->phase >= 1.f - D_001D6EF0) {
            state->phase -= 1.f;
            state->time = randomIntRangeInclusive_Metropolis(30, 120);
        }
        if (state->phase < D_001D6EF0)
            state->phase = D_001D6EF0;
    } else {
        if (state->phase <= D_001D6EF0) {
            state->phase += 1.f;
            state->time = randomIntRangeInclusive_Metropolis(30, 120);
        }
        if (state->phase >= 1.f - D_001D6EF0)
            state->phase = 1.f - D_001D6EF0;
    }
}
