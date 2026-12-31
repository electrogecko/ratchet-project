// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_quadword.h"

extern int vaCollLineFix_Metropolis(float *start, float *end, int mask, void *ignore, int flags);
extern int vaCollHotspot_Metropolis(void);
extern unsigned char *mobyGetLinkedStateObjectValue_Metropolis(void *moby);
extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);

typedef struct {
    unsigned char pad[24];
    void *object;
    int flags;
    float point[4];
    float center[4];
    float normal[4];
} GroundContact;
extern GroundContact D_0025BA00;

typedef struct {
    unsigned char pad[8];
    float above, below;
    unsigned char pad10[64];
    float normal[4];
    unsigned char pad60[40];
    void *object;
    int flags;
    float height;
    unsigned char pad94[68];
    int hotspot;
} GroundState;

static inline void clearGround(GroundState *s)
{
    s->height = 0.0f;
    s->hotspot = -1;
    __asm__ ("sq $0,%0" : "=m"(*(UyaQuadword *)s->normal) : : "memory");
    s->flags = 0;
    s->object = 0;
}

static inline void saveGround(GroundState *s)
{
    s->height = D_0025BA00.point[2];
    s->object = D_0025BA00.object;
    s->flags = D_0025BA00.flags;
    s->hotspot = vaCollHotspot_Metropolis();
}

void mobyAttitudeRefreshGroundContact_Metropolis(unsigned char *moby, GroundState *state, float distance)
{
    float start[4] __attribute__((aligned(16)));
    float end[4] __attribute__((aligned(16)));
    int initialMask = 0;

    *(UyaQuadword *)start = *(UyaQuadword *)(moby + 16);
    start[2] += state->above + 0.1f;
    if (distance != 0.0f) {
        *(UyaQuadword *)end = *(UyaQuadword *)(moby + 16);
        end[2] -= distance;
    } else {
        *(UyaQuadword *)end = *(UyaQuadword *)(moby + 16);
        end[2] -= state->below + 0.1f;
    }

    if (vaCollLineFix_Metropolis(start, end, initialMask | 2, moby, 0)) {
        saveGround(state);
        if (state->hotspot != -1) {
            unsigned char *obj = mobyGetLinkedStateObjectValue_Metropolis(moby);
            if (obj && obj[73] && *(unsigned short *)(obj + 74) &&
                ((*(unsigned short *)(obj + 74) >> state->hotspot) & 1)) {
                if (*(float *)(moby + 24) - state->height > 0.3f) {
                    state->hotspot = -1;
                    state->height = 0.0f;
                    /* Skip the normal clear on a rejected hotspot. */
                    goto clearHit;
                }
            } else if (state->hotspot == 0 || state->hotspot == 3) {
                register int query __asm__("$6");
                register int mask __asm__("$2") = 32;

                /* Form the retry mask in a2 before setting up the other arguments. */
                __asm__ ("" : "+r"(mask));
                query = mask | 2;
                __asm__ ("" : "+r"(query) : : "$4", "$7", "$8");
                if (vaCollLineFix_Metropolis(start, end, query, moby, 0))
                    saveGround(state);
                else {
                    state->height = 0.0f;
                    state->hotspot = -1;
                    __asm__ ("sq $0,%0" : "=m"(*(UyaQuadword *)state->normal) : : "memory");
clearHit:
                    state->object = 0;
                    state->flags = 0;
                }
            }
        }
        /* A successful initial query always reaches this normal update. */
        vecNormalizeToLength_Metropolis(state->normal, D_0025BA00.normal, 1.0f);
    } else {
        clearGround(state);
    }
}
