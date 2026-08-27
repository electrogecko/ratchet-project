/* Network state snapshot and behaviour combo attack (Task 13, semantic
 * reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void memCopy_Metropolis(void *dst, const void *src, int bytes);
extern int playerCanUseControlAssist_Metropolis(unsigned char *p);
extern float vecDistance3_Metropolis(const float *a, const float *b);
extern float vecDistance_Metropolis(const float *a, const float *b);
extern float angleSubWrapPi_Metropolis(float a, float b);
extern float playerMeasureTransformedVectorYaw_Metropolis(unsigned char *p,
                                                          const float *v, int mode);
extern int playerTurnTowardIdealThrust_Metropolis(unsigned char *p, int mode,
                                                  float snap, float rate,
                                                  float step);
extern void playerUpdateStateObjectAssistTarget_Metropolis(unsigned char *p,
                                                           float range, float yaw,
                                                           float pitch);
extern void playerDampMovementAssistScalar_Metropolis(unsigned char *p, float a,
                                                      float b);
extern void playerNormalizeMotionToThrustScalar_Metropolis(unsigned char *p,
                                                           const float *v);
extern void playerConvertThrustToMotion_Metropolis(unsigned char *p, float limit);
extern void playerSubtractMovementSpaceVerticalOffset_Metropolis(
    unsigned char *p, const float *src, float *dst, float scale);
extern void playerScaleMovementVectorIfAllowed_Metropolis(unsigned char *p,
                                                          float a, float b,
                                                          float c);
extern void dampFloatTowardTarget_Metropolis(float *cur, float target, float rate);

extern unsigned char g_obfStoreA[];   /* 0x3b6fe0 */
extern int g_comboAssistEnable;       /* 0x242b3c */
extern const unsigned char g_comboTable[]; /* 0x39d818, 44 bytes per entry */

#define P_MARKER_A      0x19E4
#define P_MARKER_B      0x19E6
#define P_MARKER_G      0x19E7   /* new -- store A, stride 255, step 5 */
#define P_LINK          0x2530
#define P_MOBY          0x2524

#define P_ANIM_SCALE    0x0610
#define P_ANIM_CHANGED  0x061C
#define P_ANIM_TIME     0x0628
#define P_COMBO_LATCH   0x0469
#define P_STATE_TIMER   0x02F0
#define P_STANCE_LIMIT  0x02DE
#define P_SPACE_MODE    0x1A06
#define P_COMBO_INDEX   0x107C
#define P_COMBO_TARGET  0x1064
#define P_COMBO_MODE    0x1068
#define P_COMBO_VEC     0x1040
#define P_COMBO_YAW     0x106C
#define P_COMBO_SCALE   0x1074
#define P_THRUST_LEN    0x0FB0
#define P_THRUST_DIR    0x0FC0
#define P_THRUST_ANGLE  0x0FD0
#define P_FACING_YAW    0x00B8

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

/* playerSnapshotNetworkState  333 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Copies the replicable half of the player into the link record at `+0x150`, ready for
 * the next outgoing packet.
 *
 * ## A SEVENTH marker byte: `+0x19e7`
 *
 * Store A, stride 255, step 5 -- so the block at `+0x19e4` is **four consecutive
 * obfuscated bytes**: `+0x19e4`, `+0x19e5`, `+0x19e6`, `+0x19e7`. This function decodes
 * three of the four and ships each as its own word at `+0x100`, `+0x104` and `+0x108` of
 * the record.
 *
 * ## The state word has an override that reads like a separate field
 *
 * `+0x100` is normally `decodeA5(+0x19e4)`, but when the primary decodes to 0x90 *and*
 * `+0x19e7` decodes to 0x76, the literal **118** is stored instead. Two decodes to
 * choose between a computed value and a constant, and 118 is 0x76 -- the same number the
 * guard tested, written in decimal by the compiler.
 *
 * ## Twelve quadword copies whose sources are out of order
 *
 * Destinations run 336, 352, ... 496, then 560, in order. Sources are
 * 0x20, 0x30, 0x40, 0x50, 0xa0, 0xb0, 0xe0, 0x180, 0x250, 0x1530, **0xd0**, 0x11d0 --
 * with `+0xd0` arriving after `+0x1530`. The 48 bytes at 512..556 come from a `memCopy`
 * whose `sq` of the *next* destination sits in its delay slot.
 *
 * ## `$v0` holds two values across the `playerCanUseControlAssist` delay slot
 *
 * `sb $2, 307($17)` in the delay stores `p->+0x1a11`; `sb $2, 301($17)` immediately
 * after stores the call's **return**. Fifth sighting of that hazard, and the first on an
 * integer register rather than `$f0`.
 *
 * ## `+0x12b` of the record is cleared only for non-vehicle states
 *
 * The `bnezl` targets its own fall-through, so the `sb $0` runs only when `+0x19e4` does
 * *not* decode to 0x31. A vehicle player therefore ships whatever was there last frame.
 * Not an obvious bug to "fix" -- it is what the wire format does.
 *
 * ## Three fields are written only for secondary state 0x0e
 *
 * `+0x138`, `+0x13c`, `+0x140` of the record. Every other state leaves that hole
 * untouched, so the receiver must not read them unconditionally.
 */
void playerSnapshotNetworkState_Metropolis(unsigned char *p)
{
    unsigned char *link = *(unsigned char **)(p + P_LINK);
    unsigned char *rec = link + 336;

    *(long long *)(link + 336) = *(long long *)(p + 32);
    *(long long *)(link + 344) = *(long long *)(p + 40);
    *(long long *)(link + 352) = *(long long *)(p + 48);
    *(long long *)(link + 360) = *(long long *)(p + 56);
    *(long long *)(link + 368) = *(long long *)(p + 64);
    *(long long *)(link + 376) = *(long long *)(p + 72);
    *(long long *)(link + 384) = *(long long *)(p + 80);
    *(long long *)(link + 392) = *(long long *)(p + 88);
    *(long long *)(link + 400) = *(long long *)(p + 160);
    *(long long *)(link + 408) = *(long long *)(p + 168);
    *(long long *)(link + 416) = *(long long *)(p + 176);
    *(long long *)(link + 424) = *(long long *)(p + 184);
    *(long long *)(link + 432) = *(long long *)(p + 224);
    *(long long *)(link + 440) = *(long long *)(p + 232);
    *(long long *)(link + 448) = *(long long *)(p + 384);
    *(long long *)(link + 456) = *(long long *)(p + 392);
    *(long long *)(link + 464) = *(long long *)(p + 592);
    *(long long *)(link + 472) = *(long long *)(p + 600);
    *(long long *)(link + 480) = *(long long *)(p + 5424);
    *(long long *)(link + 488) = *(long long *)(p + 5432);
    *(long long *)(link + 496) = *(long long *)(p + 208);
    *(long long *)(link + 504) = *(long long *)(p + 216);
    *(long long *)(link + 560) = *(long long *)(p + 4560);
    *(long long *)(link + 568) = *(long long *)(p + 4568);
    memCopy_Metropolis(link + 512, p + 4512, 48);

    *(void **)(rec + 240) = *(void **)(p + P_MOBY);
    *(int *)(rec + 244) =
        (*(int (**)(unsigned char *))(*(unsigned char **)(p + 0x14) + 64))(p);
    *(int *)(rec + 248) = *(int *)(p + 716);
    *(int *)(rec + 252) = *(int *)(p + 9296);

    if (decodeA5(p + P_MARKER_A) == 0x90
        && decodeA5(p + P_MARKER_G) == 0x76) {
        *(int *)(rec + 256) = 118;
    } else {
        *(int *)(rec + 256) = decodeA5(p + P_MARKER_A);
    }
    *(int *)(rec + 260) = decodeA5(p + P_MARKER_B);
    *(int *)(rec + 264) = decodeA5(p + P_MARKER_G);

    *(float *)(rec + 268) = *(float *)(p + 416);
    *(float *)(rec + 272) = *(float *)(p + 420);
    *(float *)(rec + 276) = *(float *)(p + 684);
    *(float *)(rec + 280) = *(float *)(p + 704);
    *(int *)(rec + 284) = *(int *)(p + 720);
    *(short *)(rec + 288) = *(short *)(p + 732);
    *(short *)(rec + 290) = *(short *)(p + 734);
    *(short *)(rec + 292) = *(short *)(p + 728);
    *(short *)(rec + 294) = *(short *)(p + 996);
    *(short *)(rec + 296) = *(short *)(p + 5310);
    rec[298] = p[5294];

    if (decodeA5(p + P_MARKER_A) != 0x31) {
        rec[299] = 0;
    }
    rec[300] = 1;

    rec[307] = p[6673];
    rec[301] = (unsigned char)playerCanUseControlAssist_Metropolis(p);
    rec[302] = p[885];
    rec[303] = p[889];
    rec[304] = p[886];
    rec[305] = p[890];
    rec[306] = p[884];
    *(int *)(rec + 308) = *(int *)(p + 9524);
    *(int *)(rec + 324) = *(short *)(p + 832);
    *(float *)(rec + 328) = *(float *)(p + 5476);

    if (decodeA5(p + P_MARKER_B) == 0x0E) {
        *(int *)(rec + 312) = *(int *)(p + 5604);
        *(float *)(rec + 316) = *(float *)(p + 5628);
        *(float *)(rec + 320) = *(float *)(p + 5616);
    }
}

/* playerDoBehaviorComboAttack  338 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Drives one step of a melee combo: measures the distance to the target, scales a lunge,
 * turns toward it, and hands the result to the movement pipeline.
 *
 * ## Two conditional-execution branch-likelies in one clamp pair
 *
 * The high clamp (`bc1tl` at `+0x1a0`) and the store of the scaled lunge (`bc1tl` at
 * `+0x1bc`) both target their own fall-through. So `+0x1074` is written **only when the
 * scaled value exceeds 1.0** -- a smaller lunge leaves the previous frame's value in
 * place. Ninth and tenth sightings of the idiom.
 *
 * ## Three combo indices, three distance envelopes, and only two share a shape
 *
 * | index | min | range | cap |
 * |---|---|---|---|
 * | 0 | 0.75 | 0.8 | 4.0 |
 * | 1 | 0.6 | 1.7 | 4.0 |
 * | 2+ | 1.3 | 1.7 | 1.9 |
 *
 * The envelope test is `|d - min| < range + 3.0` and the scale is `(d - min) / 0.9`
 * capped at `cap`. Index 2 differs in *all three* constants; 0 and 1 share only the cap.
 *
 * ## The time-band factor runs backwards
 *
 * Index 1 uses 0.05 above 8.0, 0.075 above 7.0 and 0.095 otherwise -- the **earlier** the
 * animation time, the **larger** the factor. Index 0 is a flat 0.0734 below 18.0, index 2
 * a flat 0.0616 below 12.0. Reading the chain as "later means stronger" inverts it.
 *
 * ## A transition in progress skips the time check but not the factor
 *
 * Index 2 with `+0x61c` set jumps past the `animTime < 12` test straight to the
 * multiply, through a branch-likely whose delay slot loads the operand. Index 1 does the
 * same for its `< 9` test. So the field that means "sequence transition in progress"
 * (established last batch) acts here as "assume the window is open".
 *
 * ## The distance is measured twice, by two different functions
 *
 * `vecDistance3` always, then `vecDistance` again when `0x242b3c` is set -- overwriting
 * the first result. So the global selects 2D versus 3D measurement and the 3D call is
 * wasted whenever it is on.
 *
 * ## The turn scalar is `1 / (1 + |yaw error|)`
 *
 * Written into `+0x610`, the same field `playerUpdateLocalMobyAnimation` multiplies the
 * frame rate by. Only for index 1, and only when the error is positive -- a negative
 * error leaves the damped 1.0 from twenty instructions earlier.
 *
 * ## The vertical-offset scale depends on a halfword, not a state
 *
 * `+0x2de` non-zero uses 0.00694 with `p+0x160` as the destination; zero uses 0.015 with
 * `p+0x120` as **both** source and destination. Two arguments change, not one.
 */
void playerDoBehaviorComboAttack_Metropolis(unsigned char *p)
{
    const unsigned char *entry;
    float dist;
    float scaled;
    float min;
    float range;
    float cap;
    float factor;
    float yaw;
    int index;

    entry = g_comboTable + *(short *)(p + P_COMBO_INDEX) * 44;

    if (*(int *)(p + P_ANIM_CHANGED) != 0
        || *(float *)(p + P_ANIM_TIME) < (float)*(const int *)(entry + 32)) {
        p[P_COMBO_LATCH] = 2;
    }
    *(int *)(p + P_THRUST_LEN) = 0;

    entry = g_comboTable + *(short *)(p + P_COMBO_INDEX) * 44;

    if (*(void **)(p + P_COMBO_TARGET) != 0
        && *(int *)(p + P_STATE_TIMER) < 4) {

        dist = vecDistance3_Metropolis(
            (const float *)(*(unsigned char **)(p + P_COMBO_TARGET) + 16),
            (const float *)(p + 160));
        if (g_comboAssistEnable != 0) {
            dist = vecDistance_Metropolis(
                (const float *)(*(unsigned char **)(p + P_COMBO_TARGET) + 16),
                (const float *)(p + 160));
        }
        dist -= 0.5f;
        if (dist < 0.0f) {
            dist = 0.0f;
        }

        index = *(const int *)(entry + 4);
        if (index == 0) {
            min = 0.75f;   range = 0.80000001f; cap = 4.0f;
        } else if (index == 1) {
            min = 0.60000002f; range = 1.70000005f; cap = 4.0f;
        } else {
            min = 1.29999995f; range = 1.70000005f; cap = 1.89999998f;
        }

        if (fabsf(dist - min) < range + 3.0f) {
            scaled = (dist - min) / 0.89999998f;
            if (scaled > cap) {
                scaled = cap;
            }
            if (scaled > 1.0f) {
                *(float *)(p + P_COMBO_SCALE) = scaled;
            }
        }
    }

    index = *(const int *)(entry + 4);
    factor = 0.0f;
    if (index == 0) {
        if (*(float *)(p + P_ANIM_TIME) < 18.0f) {
            factor = 0.073399998f;
        }
    } else if (index == 1) {
        if (*(int *)(p + P_ANIM_CHANGED) != 0
            || *(float *)(p + P_ANIM_TIME) < 9.0f) {
            if (*(float *)(p + P_ANIM_TIME) > 8.0f) {
                factor = 0.050000012f;
            } else if (*(float *)(p + P_ANIM_TIME) > 7.0f) {
                factor = 0.075000003f;
            } else {
                factor = 0.094999999f;
            }
        }
    } else if (index == 2) {
        if (*(int *)(p + P_ANIM_CHANGED) != 0
            || *(float *)(p + P_ANIM_TIME) < 12.0f) {
            factor = 0.061666001f;
        }
    }
    if (factor != 0.0f) {
        *(float *)(p + P_THRUST_LEN) = *(float *)(p + P_COMBO_SCALE) * factor;
    }

    dampFloatTowardTarget_Metropolis((float *)(p + P_ANIM_SCALE), 1.0f, 0.2f);

    if (*(int *)(p + P_COMBO_MODE) == 0
        && *(void **)(p + P_COMBO_TARGET) != 0) {

        if (p[P_SPACE_MODE] != 0) {
            yaw = playerMeasureTransformedVectorYaw_Metropolis(
                p, (const float *)(p + P_COMBO_VEC), 0);
        } else {
            yaw = angleSubWrapPi_Metropolis(*(float *)(p + P_COMBO_YAW),
                                            *(float *)(p + P_FACING_YAW));
        }

        if (*(const int *)(entry + 4) == 1 && yaw > 0.0f) {
            *(float *)(p + P_ANIM_SCALE) = 1.0f / (fabsf(yaw) + 1.0f);
        }

        *(float *)(p + P_THRUST_ANGLE) = *(float *)(p + P_COMBO_YAW);
        *(long long *)(p + P_THRUST_DIR) = *(long long *)(p + P_COMBO_VEC);
        *(long long *)(p + P_THRUST_DIR + 8) =
            *(long long *)(p + P_COMBO_VEC + 8);
        playerTurnTowardIdealThrust_Metropolis(p, 0, 0.050000001f, 0.2f,
                                               0.28216001f);
    } else if (*(const int *)(entry + 4) == 1
               && *(int *)(p + P_ANIM_CHANGED) == 0
               && !(*(float *)(p + P_ANIM_TIME) > 7.0f)) {
        playerUpdateStateObjectAssistTarget_Metropolis(p, 5.0f, 0.78539819f,
                                                       0.78539819f);
    }

    playerDampMovementAssistScalar_Metropolis(p, 0.010256000f, 0.0077700000f);

    if (*(int *)(p + P_COMBO_MODE) != 0) {
        if (p[P_SPACE_MODE] != 0) {
            playerNormalizeMotionToThrustScalar_Metropolis(
                p, (const float *)(p + P_COMBO_VEC));
        } else {
            playerConvertThrustToMotion_Metropolis(p, *(float *)(p + P_COMBO_YAW));
        }
    } else {
        playerConvertThrustToMotion_Metropolis(p, 100000.0f);
    }

    if (*(short *)(p + P_STANCE_LIMIT) != 0) {
        playerSubtractMovementSpaceVerticalOffset_Metropolis(
            p, (const float *)(p + 288), (float *)(p + 352), 0.0069444445f);
    } else {
        playerSubtractMovementSpaceVerticalOffset_Metropolis(
            p, (const float *)(p + 288), (float *)(p + 288), 0.015000001f);
    }

    playerScaleMovementVectorIfAllowed_Metropolis(p, 3.7000000f, 0.0f,
                                                  0.34999999f);
}
