/* Attached-moby target selection and look tweakers (Task 13, semantic
 * reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char *mobyGetPVarStateObject_Metropolis(void *moby);
extern float vecDistance3_Metropolis(const float *a, const float *b);
extern float vaFastArcTan_Metropolis(float y, float x);
extern float angleAbsDelta_Metropolis(float a, float b);
extern float angleSubWrapPi_Metropolis(float a, float b);
extern void playerBuildMovementSpaceVector_Metropolis(unsigned char *p, float *dst,
                                                      int mode, float a, float b,
                                                      float c);
extern void playerAddMovementSpaceVerticalOffsetWrapper_Metropolis(
    unsigned char *p, float *dst, const float *src, float offset);
extern int vaCollLineFix_Metropolis(const float *a, const float *b, int mask,
                                    void *ignore, int flags);
extern void playerSetTweaker1GainDamp_Metropolis(unsigned char *p, float gain,
                                                 float damp);
extern void playerSetTweaker2GainDamp_Metropolis(unsigned char *p, float gain,
                                                 float damp);
extern void playerSetTweaker3GainDamp_Metropolis(unsigned char *p, float gain,
                                                 float damp);

extern unsigned char g_obfStoreA[];   /* 0x3b6fe0 */
extern void *g_attachedMobyList[];    /* 0x28eee0 */
extern int g_frameCounter;            /* 0x2412ac */

#define P_POSITION      0x00A0
#define P_POS_Y         0x00A8
#define P_FACING_YAW    0x00B8
#define P_TARGET_MARK   0x0311   /* store A, stride 255, step 3, divide */
#define P_ATTACH_BLOCK  0x03E0
#define P_OUT_PITCH     0x0874
#define P_OUT_YAW       0x0928
#define P_OUT_PITCH_2   0x09D4
#define P_OUT_YAW_2     0x09D8
#define P_ATTACH_ENABLE 0x1078
#define P_MARKER_B      0x19E6
#define P_TARGET_MOBY   0x2454
#define P_PLAYER_INDEX  0x2544
#define P_HIT_FILTER    0x2548

static unsigned int decodeA5(const unsigned char *field)
{
    unsigned char buf[8];
    unsigned int marker = *field;
    unsigned int row;
    unsigned int key;
    int i;
    int step;

    if (marker == 0) {
        return 0;
    }
    row = ((unsigned int)(field - (const unsigned char *)0) - marker) & 7;
    for (i = 0, step = 0; step < 40; i++, step += 5) {
        buf[i] = g_obfStoreA[((row + step) & 7) * 255 + marker + 1];
    }
    key = *(unsigned int *)&buf[0]
          ^ (unsigned int)(field - (const unsigned char *)0);
    return *(unsigned int *)&buf[4] ^ key;
}

static unsigned int decodeA3Div(const unsigned char *field)
{
    unsigned char buf[8];
    unsigned int marker = *field;
    unsigned int row;
    unsigned int key;
    unsigned int value;
    unsigned int hi;
    int i;
    int step;

    if (marker == 0) {
        return 0;
    }
    row = ((unsigned int)(field - (const unsigned char *)0) - marker) & 7;
    for (i = 0, step = 0; step < 24; i++, step += 3) {
        buf[i] = g_obfStoreA[((row + step) & 7) * 255 + marker + 1];
    }
    key = *(unsigned int *)&buf[0]
          ^ (unsigned int)(field - (const unsigned char *)0);
    value = *(unsigned int *)&buf[4] ^ key;
    hi = value >> 16;
    return hi / (((value ^ hi) << 16) + 1);
}

/* playerUpdateAttachedMobyTargetTweakers  555 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Picks the attached-moby the player is looking at, checks line of sight, and turns the
 * result into two clamped look angles fed to three tweaker channels.
 *
 * ## THE SEARCH IS ROUND-ROBIN ACROSS PLAYERS, ONE FRAME IN EIGHT
 *
 * `((g_frameCounter + 4) & 7) != p->+0x2544` skips the entire candidate scan. So each
 * player re-targets on its own frame of an eight-frame cycle, and the seven frames in
 * between reuse `+0x2454` unchanged.
 *
 * That is invisible from any single frame's behaviour and it is the reason the target
 * appears sticky. A reconstruction that runs the scan every frame is functionally
 * different even though every individual comparison matches.
 *
 * ## Selection is priority-first, score-second
 *
 * `state->+0x29` is a priority byte: a strictly higher priority wins **regardless of
 * score**, and only equal-or-lower priority falls through to the score compare. The
 * priority update itself is a conditional-execution branch-likely, so the best-priority
 * register only rises.
 *
 * ## The incumbent target gets a 1.5 bonus, floored at zero
 *
 * `score = yawErr * dist + dist`, and if the candidate *is* `+0x2454` the score has 1.5
 * subtracted and is clamped at 0. So hysteresis is a score discount on the current pick,
 * not a separate stickiness flag -- and it stacks with the round-robin above.
 *
 * ## Three rejection gates, in whole degrees
 *
 * `state->+0x28` as a distance limit, yaw error above **110deg**, and pitch magnitude
 * above **60.3deg**. The second distance call has its arguments **swapped** relative to
 * the first (`(moby, player)` rather than `(player, moby)`), which does not matter for a
 * distance but is four bytes that must be reproduced.
 *
 * ## The vertical offset has two completely different sources
 *
 * With `+0x1078` set and `+0x3e0` clear, the scratch Z gains `state->+0x10` (a float).
 * Otherwise it gains `state->+0x2a * 0.125` (a byte scaled). Two unrelated fields of the
 * same struct feeding one addition.
 *
 * ## Two movement-space builds differing in all three constants
 *
 * `(0.5, 0, 0.55)` versus `(0.3, 0, 0.85)`, chosen by the same flag. Neither shares a
 * value with the other, so the flag selects a whole parameter set rather than scaling
 * one.
 *
 * ## The clamp ladder is four separate windows
 *
 * Yaw to +/-59deg, pitch to [-25deg, +35deg], and then -- only when `+0x311` decodes
 * above -3 -- yaw again to +/-17deg **and the pitch forced to zero**. The second yaw
 * clamp is tighter than the first, so the first is dead whenever the third gate fires.
 *
 * ## The output goes to two different pairs of fields
 *
 * `+0x928`/`+0x874` on one path, `+0x9d4`/`+0x9d8` on the other -- and the second path
 * additionally scales the yaw by 0.7, stores it, reloads it, scales by 0.55 and stores
 * that into `+0x928`. Three stores of two derived values, with a reload between the last
 * two because the tweaker call clobbers the register.
 */
void playerUpdateAttachedMobyTargetTweakers_Metropolis(unsigned char *p)
{
    unsigned char *moby;
    unsigned char *state;
    unsigned char *best = 0;
    float scratch[8];
    float bestScore = 100000000.0f;
    float bestPriority = 0.0f;
    float dist;
    float yawErr;
    float score;
    float priority;
    float yaw;
    float pitch;
    int direct;
    int i;

    direct = 0;
    if (*(int *)(p + P_ATTACH_ENABLE) != 0) {
        direct = (*(int *)(p + P_ATTACH_BLOCK) == 0);
    }

    if (decodeA5(p + P_MARKER_B) != 1
        && decodeA5(p + P_MARKER_B) != 4
        && decodeA5(p + P_MARKER_B) != 2
        && decodeA5(p + P_MARKER_B) != 7
        && decodeA5(p + P_MARKER_B) != 0) {
        *(int *)(p + P_TARGET_MOBY) = 0;
        *(int *)(p + P_ATTACH_ENABLE) = 0;
        return;
    }

    if (!direct
        && ((g_frameCounter + 4) & 7) == *(int *)(p + P_PLAYER_INDEX)) {

        for (i = 0; (moby = (unsigned char *)g_attachedMobyList[i]) != 0; i++) {
            state = mobyGetPVarStateObject_Metropolis(moby);
            if (state == 0) {
                continue;
            }
            if (state[8] == *(int *)(p + P_HIT_FILTER)) {
                continue;
            }

            dist = vecDistance3_Metropolis((const float *)(p + P_POSITION),
                                           (const float *)(moby + 16));
            if ((float)state[40] < dist) {
                continue;
            }

            yawErr = angleAbsDelta_Metropolis(
                vaFastArcTan_Metropolis(
                    *(float *)(moby + 16) - *(float *)(p + P_POSITION),
                    *(float *)(moby + 20) - *(float *)(p + P_POSITION + 4)),
                *(float *)(p + P_FACING_YAW));
            if (yawErr > 1.9198622f) {
                continue;
            }

            pitch = vaFastArcTan_Metropolis(
                vecDistance3_Metropolis((const float *)(moby + 16),
                                        (const float *)(p + P_POSITION)),
                *(float *)(p + P_POS_Y) - *(float *)(moby + 24));
            if (fabsf(pitch) > 1.0503750f) {
                continue;
            }

            score = yawErr * dist + dist;
            if (moby == *(unsigned char **)(p + P_TARGET_MOBY)) {
                score -= 1.5f;
                if (score < 0.0f) {
                    score = 0.0f;
                }
            }

            priority = (float)state[41];
            if (priority > bestPriority || score < bestScore) {
                if (priority > bestPriority) {
                    bestPriority = priority;
                }
                bestScore = score;
                best = moby;
            }
        }
        *(unsigned char **)(p + P_TARGET_MOBY) = best;
    }

    if (*(unsigned char **)(p + P_TARGET_MOBY) != 0) {
        playerBuildMovementSpaceVector_Metropolis(p, scratch, 1, 0.0f, 0.0f,
                                                  1.2f);
        moby = *(unsigned char **)(p + P_TARGET_MOBY);
        *(long long *)&scratch[4] = *(long long *)(moby + 16);
        *(long long *)&scratch[6] = *(long long *)(moby + 24);
        playerAddMovementSpaceVerticalOffsetWrapper_Metropolis(
            p, &scratch[4], &scratch[4], 0.5f);
        if (vaCollLineFix_Metropolis(scratch, &scratch[4], 2, 0, 0)) {
            *(int *)(p + P_TARGET_MOBY) = 0;
        }
    }

    if (*(unsigned char **)(p + P_TARGET_MOBY) == 0 && !direct) {
        *(int *)(p + P_ATTACH_ENABLE) = 0;
        return;
    }

    moby = direct ? *(unsigned char **)(p + P_ATTACH_ENABLE)
                  : *(unsigned char **)(p + P_TARGET_MOBY);
    *(long long *)&scratch[0] = *(long long *)(moby + 16);
    *(long long *)&scratch[2] = *(long long *)(moby + 24);

    state = mobyGetPVarStateObject_Metropolis(moby);
    if (state != 0) {
        if (direct) {
            scratch[2] += *(const float *)(state + 16);
        } else {
            scratch[2] += (float)state[42] * 0.125f;
        }
    }

    if (direct) {
        playerBuildMovementSpaceVector_Metropolis(p, &scratch[4], 1, 0.5f, 0.0f,
                                                  0.55000001f);
    } else {
        playerBuildMovementSpaceVector_Metropolis(p, &scratch[4], 1,
                                                  0.30000001f, 0.0f,
                                                  0.85000002f);
    }

    yaw = angleSubWrapPi_Metropolis(
        vaFastArcTan_Metropolis(scratch[0] - scratch[4],
                                scratch[1] - scratch[5]),
        *(float *)(p + P_FACING_YAW));
    pitch = vaFastArcTan_Metropolis(
        vecDistance3_Metropolis(scratch, &scratch[4]),
        scratch[6] - scratch[2]);

    if (yaw > 1.0297443f) {
        yaw = 1.0297443f;
    } else if (yaw < -1.0297443f) {
        yaw = -1.0297443f;
    }
    if (pitch > 0.61086524f) {
        pitch = 0.61086524f;
    }
    if (pitch < -0.43633232f) {
        pitch = -0.43633232f;
    }

    if ((short)decodeA3Div(p + P_TARGET_MARK) > -3) {
        if (yaw > 0.29670596f) {
            yaw = 0.29670596f;
        }
        if (yaw < -0.29670596f) {
            yaw = -0.29670596f;
        }
        pitch = 0.0f;
    }

    if (direct) {
        playerSetTweaker2GainDamp_Metropolis(p, 0.036908001f, 0.30000001f);
        *(float *)(p + P_OUT_YAW) = yaw;
        playerSetTweaker1GainDamp_Metropolis(p, 0.036908001f, 0.30000001f);
        *(float *)(p + P_OUT_PITCH) = pitch;
    } else {
        playerSetTweaker3GainDamp_Metropolis(p, 0.021000000f, 0.26999998f);
        *(float *)(p + P_OUT_PITCH_2) = pitch;
        *(float *)(p + P_OUT_YAW_2) = yaw * 0.69999999f;
        playerSetTweaker2GainDamp_Metropolis(p, 0.014000000f, 0.30000001f);
        *(float *)(p + P_OUT_YAW) =
            *(float *)(p + P_OUT_YAW_2) * 0.55000001f;
    }

    *(int *)(p + P_ATTACH_ENABLE) = 0;
}
