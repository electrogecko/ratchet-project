/* Idle / non-moving behaviour per-frame update (Task 13, semantic reconstruction --
 * not linked). */
#include "uya_overlay_types.h"

extern void playerScaleMovementVectorIfAllowed_Metropolis(unsigned char *p,
                                                          float a, float b,
                                                          float c);
extern void playerRefreshIdealThrustFromPad_Metropolis(unsigned char *p,
                                                       int applyDeadzone,
                                                       float scale);
extern int playerTryPendingWeaponSwitchAnim_Metropolis(unsigned char *p);
extern int playerTurnTowardIdealThrust_Metropolis(unsigned char *p, int mode,
                                                  float snap, float rate,
                                                  float step);
extern int playerTransitionAnim_Metropolis(unsigned char *p, int seq, int mode,
                                           int flag, float blend);
extern void playerScaleAnimRateTowardFrame_Metropolis(unsigned char *p,
                                                      float frame, float ratio,
                                                      float a, float b);
extern void playerDampMovementAssistScalar_Metropolis(unsigned char *p, float a,
                                                      float b);
extern void playerApplyTaper_Metropolis(unsigned char *p, float t);
extern void playerSubtractMovementSpaceVerticalOffset_Metropolis(
    unsigned char *p, const float *src, float *dst, float scale);
extern void playerClipVelocityAgainstForwardContact_Metropolis(unsigned char *p,
                                                               int mode);
extern void playerApplyEdgeMotionNudge_Metropolis(unsigned char *p);

extern unsigned char g_obfStoreA[];   /* 0x3b6fe0 */
extern unsigned char g_obfStoreB[];   /* 0x3a1200 */
extern unsigned char g_matchRoster[]; /* 0x1a5990 */
extern int g_idleAnimVariant;         /* 0x246198 */

#define P_POSITION      0x00A0
#define P_SPACE_VEC     0x0120   /* p + 288 */
#define P_EDGE_VEC      0x0150   /* p + 336 */
#define P_NUDGE_VEC     0x0160   /* p + 352 */
#define P_STEP_SCALAR   0x01A4
#define P_ANIM_PHASE    0x01AC
#define P_TARGET_POS    0x0260   /* p + 608 */
#define P_GROUND_DELTA  0x02AC
#define P_GROUND_FLAG   0x02CC
#define P_STANCE_LIMIT  0x02DE
#define P_JUMP_BLOCK    0x0320
#define P_LATCH_377     0x0377
#define P_QUAD_BLOCK    0x03E4
#define P_ANIM_SCALE    0x0610
#define P_ANIM_TIME     0x0628
#define P_TURN_RATE     0x0FD4
#define P_THRUST_LEN    0x0FB0
#define P_THRUST_DIR    0x0FC0
#define P_THRUST_ANGLE  0x0FD0
#define P_HIST_DIR      0x11A0   /* p + 4512 */
#define P_HIST_ANGLE    0x11E0   /* p + 4576 */
#define P_JUMP_KIND     0x14AC
#define P_MARKER_A      0x19E4
#define P_PREV_A        0x19E7
#define P_PREV2_A       0x1A0A
#define P_PREV2_B       0x1A0B
#define P_EVENT_LATCH   0x1A0A
#define P_SWITCH_PEND   0x1A07
#define P_IS_LOCAL      0x1A14
#define P_REWARD_MASK   0x1A40   /* store B */
#define P_AIM_ROLL      0x23B8
#define P_AIM_BASIS     0x23C0
#define P_IDLE_RATE     0x2484
#define P_STATE_FLOAT   0x2476   /* obfuscated FLOAT */
#define P_SWITCH_BLOCK  0x24FD
#define P_TARGET_ENABLE 0x24FE
#define P_IDLE_BLOCK    0x2500
#define P_MOBY          0x2524
#define P_PLAYER_INDEX  0x2544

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

static float decodeA5Float(const unsigned char *field)
{
    unsigned int raw = decodeA5(field);
    return *(float *)&raw;
}

static unsigned int decodeB3Div(const unsigned char *field)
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
        buf[i] = g_obfStoreB[((row + step) & 7) * 209 + marker + 1];
    }
    key = *(unsigned int *)&buf[0]
          ^ (unsigned int)(field - (const unsigned char *)0);
    value = *(unsigned int *)&buf[4] ^ key;
    hi = value >> 16;
    return hi / (((value ^ hi) << 16) + 1);
}

/* playerDoBehaviorNonMoving  1128 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the eight-way idle-blend selection is reconstructed structurally -- the
 *            decodes and their constants are exact, the `if`/`else` chaining is inferred
 *
 * The idle state's per-frame body: choose an idle animation and blend, scale the
 * animation rate from the turn rate, and settle the movement vector.
 *
 * ## THE IDLE BLEND IS AN EIGHT-WAY SELECTION ACROSS THREE HISTORY FIELDS
 *
 * `$t6` starts at 8, becomes 12 when `+0x2476` decodes to **1.0f**, and is then
 * overwritten by whichever of these matches:
 *
 * | field | value | blend |
 * |---|---|---|
 * | `+0x1a0a` | 0x22 | 15 |
 * | `+0x19e7` | 0x22 | 15 |
 * | `+0x1a0a` | 0x85 | 15 |
 * | `+0x19e7` | 0x85 | 15 |
 * | `+0x19e7` | 0x13 | 13 |
 * | `+0x1a0a` | 0x06 | 18 |
 * | `+0x1a0a` | 0x2c | 18 |
 * | `+0x1a0b` | 0x04 | `+0x14ac >= 6 ? 13 : 3` |
 *
 * Those are the *history* fields `playerRollStateHistoryBeforeTransition` (batch 54)
 * maintains -- so the idle pose depends on the **two previous states**, not the current
 * one. That is the cross-function payoff of having read the history roll first.
 *
 * ## `+0x2476` is compared against 1.0f as a float
 *
 * Third consumer of the obfuscated float field, and the first to test a value other than
 * zero. `playerCanEnterRequestedState` tests `!= 0.0f`;
 * `playerCreateRemoteForSession` writes it from a record float. All consistent.
 *
 * ## The animation rate is a division clamped to [0.55, 2.5]
 *
 * `|+0xfd4| / 0.0552` -- the reciprocal of the turn rate's own scale, so the idle
 * animation speeds up with residual turn. A second path forces exactly 1.0 when the
 * moby's frame exceeds 6.5, and a third clamps to 1.1.
 *
 * ## Three separate "restore the direction" sources
 *
 * `+0x11a0`/`+0x11e0` (the history pair), `+0x23c0`/`+0x23b8` (the aim basis), or a fresh
 * `playerRefreshIdealThrustFromPad(p, 0, 1.0)`. Chosen by `+0x3e4`, the roster byte at
 * `0x1a5990 + index*1 + 164`, and four state tests. All three write `+0xfc0`/`+0xfd0`.
 *
 * ## The roster byte gates the entire input section
 *
 * `g_matchRoster[+0x2544 + 164]` non-zero skips straight past the pad refresh to the
 * history restore -- so a flagged player never reads its own stick in this state.
 *
 * ## The tail's vertical offset has three destinations
 *
 * `+0x377` set and the reward mask's bit 14 set and `+0x2ac > 0.2`: offset 0.0061 into
 * `p + 0x150`. Otherwise 0.015 into `p + 0x120`, and if `+0x2cc` is set the position is
 * additionally reset from `+0x260` with `+0x2de` and `+0x2ac` zeroed. The `+0x377`-clear
 * path instead clips the velocity and picks between `p + 0x160` (0.00694, plus an edge
 * nudge) and `p + 0x120` (0.015).
 */
void playerDoBehaviorNonMoving_Metropolis(unsigned char *p)
{
    unsigned char *moby;
    float rate;
    float t;
    int seq;
    int blend;
    int restore;

    if (decodeA5(p + P_PREV_A) == 0x76 && decodeA5(p + P_MARKER_A) == 0x90) {
        (*(void (**)(unsigned char *))(*(unsigned char **)(p + 0x14) + 48))(p);
        return;
    }

    playerScaleMovementVectorIfAllowed_Metropolis(p, 3.7000000f, 0.0f,
                                                  0.34999999f);

    restore = 0;
    if (g_matchRoster[*(int *)(p + P_PLAYER_INDEX) + 164] != 0) {
        restore = 1;
    } else {
        int hold = (decodeA5(p + P_MARKER_A) == 1
                    || decodeA5(p + P_MARKER_A) == 0x1D
                    || p[P_TARGET_ENABLE] != 0
                    || p[P_IDLE_BLOCK] != 0);

        if (hold) {
            if (p[P_EVENT_LATCH] != 0) {
                restore = 1;
            } else if (p[P_IS_LOCAL] == 0) {
                restore = 2;
            } else {
                restore = 1;
            }
        } else {
            restore = 2;
        }
    }

    if (restore == 1) {
        *(long long *)(p + P_THRUST_DIR) = *(long long *)(p + P_HIST_DIR);
        *(long long *)(p + P_THRUST_DIR + 8) =
            *(long long *)(p + P_HIST_DIR + 8);
        *(float *)(p + P_THRUST_ANGLE) = *(float *)(p + P_HIST_ANGLE);
    } else if (*(short *)(p + P_QUAD_BLOCK) != 0) {
        *(long long *)(p + P_THRUST_DIR) = *(long long *)(p + P_AIM_BASIS);
        *(long long *)(p + P_THRUST_DIR + 8) =
            *(long long *)(p + P_AIM_BASIS + 8);
        *(float *)(p + P_THRUST_ANGLE) = *(float *)(p + P_AIM_ROLL);
    } else {
        playerRefreshIdealThrustFromPad_Metropolis(p, 0, 1.0f);
    }

    if (decodeA5(p + P_MARKER_A) == 3
        && playerTryPendingWeaponSwitchAnim_Metropolis(p)) {
        return;
    }

    if (p[P_TARGET_ENABLE] != 0) {
        goto settle;
    }
    if (*(short *)(p + P_JUMP_BLOCK) != 0) {
        goto tail;
    }

    if (decodeA5(p + P_MARKER_A) != 4
        && decodeA5(p + P_MARKER_A) != 1
        && decodeA5(p + P_MARKER_A) != 0x1D
        && p[P_SWITCH_BLOCK] == 0) {
        goto tail;
    }

    if (decodeA5(p + P_MARKER_A) == 4) {
        playerTurnTowardIdealThrust_Metropolis(p, 0, 0.0020000001f,
                                               0.070000000f, 0.11635000f);
    } else {
        playerTurnTowardIdealThrust_Metropolis(p, 0, 0.036908001f,
                                               0.13000000f, 0.20363000f);
    }

    if (fabsf(*(float *)(p + P_TURN_RATE)) > 0.0058100000f) {
        seq = (*(float *)(p + P_TURN_RATE) < 0.0f) ? 1 : 0;

        if (decodeA5(p + P_MARKER_A) == 4) {
            seq += 14;
        } else if (p[P_SWITCH_BLOCK] == 0) {
            seq = 3;
        }

        moby = *(unsigned char **)(p + P_MOBY);
        if (moby[67] == seq) {
            goto tail;
        }
        if (moby[67] == 40 && !(*(float *)(p + P_ANIM_TIME) >= 21.0f)) {
            goto tail;
        }

        blend = (decodeA5Float(p + P_STATE_FLOAT) == 1.0f) ? 12 : 8;

        if (decodeA5(p + P_PREV2_A) == 0x22
            || decodeA5(p + P_PREV_A) == 0x22
            || decodeA5(p + P_PREV2_A) == 0x85
            || decodeA5(p + P_PREV_A) == 0x85) {
            blend = 15;
        }
        if (decodeA5(p + P_PREV_A) == 0x13) {
            blend = 13;
        }
        if (decodeA5(p + P_PREV2_A) == 6
            || decodeA5(p + P_PREV2_A) == 0x2C) {
            blend = 18;
        }
        if (decodeA5(p + P_PREV2_B) == 4) {
            blend = (p[P_JUMP_KIND] >= 6) ? 13 : 3;
        }

        if (seq == 3) {
            playerTransitionAnim_Metropolis(p, 3, g_idleAnimVariant, 0,
                                            (float)blend);
        } else {
            playerTransitionAnim_Metropolis(p, seq, 0, 0, (float)blend);
        }

        rate = fabsf(*(float *)(p + P_TURN_RATE)) / 0.055200003f;
        if (rate < 0.55000001f) {
            rate = 0.55000001f;
        }
        *(float *)(p + P_ANIM_SCALE) = rate;
        if (*(float *)(p + P_ANIM_SCALE) > 2.5f) {
            *(float *)(p + P_ANIM_SCALE) = 2.5f;
        }
        goto tail;
    }

    if (*(float *)(p + P_TURN_RATE) != 0.0f) {
        goto tail;
    }
    if (p[P_SWITCH_PEND] != 0) {
        goto tail;
    }

    seq = (decodeA5(p + P_MARKER_A) == 4) ? 13
                                          : (p[P_SWITCH_BLOCK] ? 13 : 0);
    moby = *(unsigned char **)(p + P_MOBY);
    if (moby[67] != seq) {
        playerTransitionAnim_Metropolis(p, seq, 0, 0, 7.0f);
    }

tail:
    *(int *)(p + P_THRUST_LEN) = 0;

    if (decodeA5(p + P_MARKER_A) == 3) {
        t = *(float *)(p + P_ANIM_PHASE) + 1.0f;
        if (t > 1.0f) {
            t = 1.0f;
        }
        *(float *)(p + P_IDLE_RATE) = t * 0.0074999998f;

        moby = *(unsigned char **)(p + P_MOBY);
        if (moby[66] == moby[67]) {
            float ratio = *(float *)(p + P_STEP_SCALAR)
                          / *(float *)(p + P_IDLE_RATE);

            if (ratio > 5.0f && (float)moby[65] < 5.5f) {
                playerScaleAnimRateTowardFrame_Metropolis(p, 13.0f, ratio, 0.5f,
                                                          -1.0f);
                if (*(float *)(p + P_ANIM_SCALE) > 1.1000000f) {
                    *(float *)(p + P_ANIM_SCALE) = 1.1000000f;
                }
            } else {
                moby = *(unsigned char **)(p + P_MOBY);
                if ((float)moby[65] > 6.5f) {
                    *(float *)(p + P_ANIM_SCALE) = 1.0f;
                }
            }
        }
    } else if (decodeA5(p + P_MARKER_A) == 4 || p[P_SWITCH_BLOCK] != 0) {
        *(float *)(p + P_IDLE_RATE) = 0.0074999998f;
    } else {
        *(float *)(p + P_IDLE_RATE) = 0.0049200002f;
    }

    playerDampMovementAssistScalar_Metropolis(p, 0.0f,
                                              *(float *)(p + P_IDLE_RATE));
    *(long long *)(p + P_SPACE_VEC) = 0;
    *(long long *)(p + P_SPACE_VEC + 8) = 0;
    playerApplyTaper_Metropolis(p, *(float *)(p + P_IDLE_RATE));

settle:
    if (p[P_LATCH_377] != 0
        && ((decodeB3Div(p + P_REWARD_MASK) >> 14) & 1) != 0) {

        if (*(float *)(p + P_GROUND_DELTA) > 0.2f) {
            playerSubtractMovementSpaceVerticalOffset_Metropolis(
                p, (const float *)(p + P_SPACE_VEC),
                (float *)(p + P_EDGE_VEC), 0.0061100000f);
            return;
        }
        playerSubtractMovementSpaceVerticalOffset_Metropolis(
            p, (const float *)(p + P_SPACE_VEC), (float *)(p + P_SPACE_VEC),
            0.015000001f);
        if (*(int *)(p + P_GROUND_FLAG) != 0) {
            *(short *)(p + P_STANCE_LIMIT) = 0;
            *(long long *)(p + P_POSITION) = *(long long *)(p + P_TARGET_POS);
            *(long long *)(p + P_POSITION + 8) =
                *(long long *)(p + P_TARGET_POS + 8);
            *(int *)(p + P_GROUND_DELTA) = 0;
        }
        return;
    }

    playerClipVelocityAgainstForwardContact_Metropolis(p, 0);
    if (*(short *)(p + P_STANCE_LIMIT) != 0) {
        playerSubtractMovementSpaceVerticalOffset_Metropolis(
            p, (const float *)(p + P_SPACE_VEC), (float *)(p + P_NUDGE_VEC),
            0.0069444445f);
        playerApplyEdgeMotionNudge_Metropolis(p);
    } else {
        playerSubtractMovementSpaceVerticalOffset_Metropolis(
            p, (const float *)(p + P_SPACE_VEC), (float *)(p + P_SPACE_VEC),
            0.015000001f);
    }
}
