/* Moby attitude ground contact (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int vaCollLineFix_Metropolis(float *from, float *to, int mask, Moby *self,
                                    int flags);
extern int vaCollHotspot_Metropolis(void);
extern int mobyGetLinkedStateObjectValue_Metropolis(Moby *m);
extern void vecNormalizeToLength_Metropolis(float *v, const float *fallback,
                                            float length);

/* Collision result block: the probe writes its hit here. */
extern unsigned char g_collResult[];    /* 0x25ba00, normal at +0x18, height at +0x28 */
extern float g_collFallbackNormal[4];   /* 0x25ba40 */

#define CTL_NORMAL   0x88   /* two words copied from the collision result */
#define CTL_HEIGHT   0x90
#define CTL_SURFACE  0xD8
#define CTL_UPVEC    0x50

#define PROBE_BIAS   0.1f    /* 0x3DCCCCCD */
#define REJECT_DROP  0.3f    /* 0x3E99999A */

/* mobyAttitudeRefreshGroundContact  ~130 instructions
 * contract : (Moby *m, void *ctl, float depth) -> void
 * confidence: high on structure; the second probe's mask constant is reproduced bare
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Casts a vertical probe to find the ground under a moby and records the surface,
 * its normal and its height on the controller.
 *
 * ## The probe's lower endpoint depends on whether a depth was supplied
 *
 * With `depth == 0` the bottom is taken from controller +0x0c plus the same 0.1
 * bias the top uses; otherwise the caller's depth is subtracted directly. So a zero
 * depth is not "no depth" -- it selects a **stored** depth, which is why callers
 * pass 0.0f rather than the controller's own value.
 *
 * Both endpoints start as copies of the moby's position quadword, with only the
 * vertical component adjusted. That is why the position is stored twice before
 * either is touched.
 *
 * ## A hit can be rejected after the fact, and then re-probed
 *
 * When the surface's colour-pulse mask says the hit is excluded -- the same
 * +0x49/+0x4a mask `mobyColorPulseMaskAllowsCurrentBit` reads, indexed by the
 * surface id -- and the moby is more than 0.3 above the hit, the result is thrown
 * away: surface set to -1 and height zeroed.
 *
 * Otherwise, if the linked state value is 0 or exactly 3, it probes **again** with
 * a different mask (0x22 rather than 2). So the first probe is a cheap pass and the
 * second a wider one, and the wider one only runs for two specific states.
 *
 * A second failure clears the up-vector as well as the height, which the first
 * failure path does not -- the two are not interchangeable.
 *
 * ## The up-vector is normalised against a fallback
 *
 * Every path that reaches the end normalises controller +0x50 to unit length,
 * passing a global as the value to use when the vector is degenerate. So the
 * controller always ends with a usable up-vector even when nothing was hit.
 */
void mobyAttitudeRefreshGroundContact_Metropolis(Moby *m, void *ctl, float depth)
{
    unsigned char *c = (unsigned char *)ctl;
    float from[4];
    float to[4];
    int i;
    int surface;

    for (i = 0; i < 4; i++) {
        from[i] = m->position[i];
        to[i] = m->position[i];
    }

    from[2] += *(float *)(c + 0x08) + PROBE_BIAS;
    if (depth == 0.0f) {
        to[2] -= *(float *)(c + 0x0C) + PROBE_BIAS;
    } else {
        to[2] -= depth;
    }

    if (vaCollLineFix_Metropolis(from, to, 2, m, 0) == 0) {
        return;
    }

    *(float *)(c + CTL_HEIGHT) = *(float *)(g_collResult + 0x28);
    *(int *)(c + CTL_NORMAL + 0) = *(int *)(g_collResult + 0x18);
    *(int *)(c + CTL_NORMAL + 4) = *(int *)(g_collResult + 0x1C);

    surface = vaCollHotspot_Metropolis();
    *(int *)(c + CTL_SURFACE) = surface;

    if (surface != -1) {
        unsigned char *state =
            (unsigned char *)mobyGetLinkedStateObjectValue_Metropolis(m);
        int excluded = 0;

        if (state != 0 && state[0x49] != 0) {
            unsigned short mask = *(unsigned short *)(state + 0x4A);

            if (mask != 0 && ((mask >> surface) & 1)) {
                excluded = 1;
            }
        }

        if (excluded
            && *(float *)((char *)m + 0x18) - *(float *)(c + CTL_HEIGHT)
               > REJECT_DROP) {
            *(int *)(c + CTL_SURFACE) = -1;
            *(float *)(c + CTL_HEIGHT) = 0.0f;
            *(int *)(c + CTL_NORMAL + 0) = 0;
            *(int *)(c + CTL_NORMAL + 4) = 0;
        } else if ((int)(long)state == 0 || (int)(long)state == 3) {
            if (vaCollLineFix_Metropolis(from, to, 0x22, m, 0) != 0) {
                *(float *)(c + CTL_HEIGHT) = *(float *)(g_collResult + 0x28);
                *(int *)(c + CTL_NORMAL + 0) = *(int *)(g_collResult + 0x18);
                *(int *)(c + CTL_NORMAL + 4) = *(int *)(g_collResult + 0x1C);
                *(int *)(c + CTL_SURFACE) = vaCollHotspot_Metropolis();
            } else {
                *(float *)(c + CTL_HEIGHT) = 0.0f;
                *(int *)(c + CTL_SURFACE) = -1;
                for (i = 0; i < 4; i++) {
                    *(int *)(c + CTL_UPVEC + i * 4) = 0;
                }
                *(int *)(c + CTL_NORMAL + 0) = 0;
                *(int *)(c + CTL_NORMAL + 4) = 0;
            }
        }
    }

    vecNormalizeToLength_Metropolis((float *)(c + CTL_UPVEC),
                                    g_collFallbackNormal, 1.0f);
}
