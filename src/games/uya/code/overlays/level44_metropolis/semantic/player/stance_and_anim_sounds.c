/* Player movement stance resolution and timed animation sounds (Task 13, semantic
 * reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int playerAnimTimePassedWindow_Metropolis(const unsigned char *p, float t);
extern void playerPlayIndexedAnimVariantSound_Metropolis(unsigned char *p, int index,
                                                         int variant, int enable,
                                                         int scale);

extern unsigned char g_obfStoreA[];   /* 0x3b6fe0 */
extern unsigned char g_obfStoreB[];   /* 0x3a1200 */
extern int g_stanceOverrideEnable;    /* 0x242b3c */
extern int g_stanceOverrideMode;      /* %gp_rel -0x5600 -> 0x1d72b0 */

#define P_STANCE_DEFAULT 0x02D8   /* halfword */
#define P_STANCE_LIMIT   0x02DE   /* halfword */
#define P_STANCE_BLOCK   0x033E   /* halfword */
#define P_STANCE_GATE_A  0x0377
#define P_STANCE_GATE_B  0x0378
#define P_SOUND_VARIANT  0x037B
#define P_STATE_TIMER    0x02F0
#define P_ANIM_MODE      0x061C
#define P_MARKER_A       0x19E4
#define P_MARKER_B       0x19E6
#define P_REWARD_MASK    0x1A40   /* store B */
#define P_MOBY           0x2524

#define STATE_STANCE_3B 0x3B
#define STATE_STANCE_70 0x70
#define STATE_STANCE_6F 0x6F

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

/* playerResolveMovementStanceMode  207 instructions
 * contract : (const unsigned char *p) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Produces the byte `playerUpdatePostAnimationMovement` writes into `+0x1a06` -- the
 * movement-space mode every vector helper in this cluster branches on. So this is
 * where that mode is actually decided, and it is nine gates deep.
 *
 * ## The "return 1" paths are not returns
 *
 * Every gate that fires sets the result to 1 and **falls through to a shared tail**,
 * where a set `+0x378` turns that 1 into **0**. Six branch-likely delay slots write
 * the 1; none of them jumps to the epilogue.
 *
 * Reading them as early returns gives mode 1 wherever the original gives mode 0, and
 * mode 0 is world space -- so the error would disable every transform in the cluster
 * for exactly the states that reach those gates.
 *
 * ## The default is a halfword field, not a constant
 *
 * `+0x2d8` seeds the result. The override at the top replaces it with **2** when a
 * global enable is set and a second global is zero, and returns 1 immediately when
 * that second global is non-zero -- the only genuine early exit in the function, and
 * it skips the `+0x378` tail.
 *
 * ## Mode 2 is reachable only from the override
 *
 * No gate produces 2; the tail can only produce 0 or pass the default through. That
 * explains why `playerPredictForwardLandingClearance` singles out mode 2 while every
 * other consumer groups 1 and 2 together: mode 2 means "forced by the global", not
 * "a kind of transform".
 *
 * ## One gate reads bit 14 of a store-B field
 *
 * `+0x1a40` decoded with the 209/3/divide parameters, then `>> 14 & 1`. Every other
 * consumer of that field takes a halfword or a low byte. So the same field carries a
 * packed flag at bit 14 and a mask elsewhere.
 *
 * ## The final gate is an inequality on a halfword
 *
 * `+0x2de < 4` continues; 4 or more sets 1. Combined with the tail, a player with
 * `+0x2de >= 4` and `+0x378` set resolves to mode 0.
 */
int playerResolveMovementStanceMode_Metropolis(const unsigned char *p)
{
    int mode = *(const short *)(p + P_STANCE_DEFAULT);

    if (g_stanceOverrideEnable != 0) {
        if (g_stanceOverrideMode != 0) {
            return 1;
        }
        mode = 2;
    }

    if (decodeA5(p + P_MARKER_A) == STATE_STANCE_3B) {
        mode = 1;
    } else if (decodeA5(p + P_MARKER_A) == STATE_STANCE_70
               && p[P_STANCE_GATE_B] == 0) {
        mode = 1;
    } else if (decodeA5(p + P_MARKER_A) == STATE_STANCE_6F) {
        mode = 1;
    } else if (*(const short *)(p + P_STANCE_BLOCK) != 0) {
        mode = 1;
    } else if (p[P_STANCE_GATE_A] == 0) {
        /* falls to the shared tail with the default still in place */
    } else if (((decodeB3Div(p + P_REWARD_MASK) >> 14) & 1) == 0) {
        /* likewise */
    } else if (decodeA5(p + P_MARKER_A) != 0) {
        /* likewise */
    } else if (*(const short *)(p + P_STANCE_LIMIT) < 4) {
        mode = 1;
    }

    if (mode == 1 && p[P_STANCE_GATE_B] != 0) {
        mode = 0;
    }
    return mode;
}

/* playerUpdateTimedAnimationSounds  210 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Fires animation-timed sounds for three specific sequences, each at two moments.
 *
 * ## Two entry gates, and the second is conditional on the first's failure
 *
 * The secondary marker must decode to 1. Then, **only if** the primary marker decodes
 * to 2, the state timer must have reached 15 -- otherwise that check is skipped
 * entirely. So a player not in state 2 bypasses the timer requirement, which is the
 * opposite of how the two branches read in sequence.
 *
 * ## A one-shot at timer exactly 22
 *
 * State 2 and `+0x2f0 == 22` plays the variant sound once. An equality on a
 * per-frame counter, so a frame skipped at 22 loses the sound -- no catch-up.
 *
 * ## Three sequences, each with two windows, and two of them share a call site
 *
 * | sequence | first window | second window |
 * |---|---|---|
 * | 3 | 49.5 | 17.0 |
 * | 4 | 12.5 | 1.0 |
 * | 20 | 8.0 | 21.0 |
 *
 * Sequences 3 and 4 branch into the **same** second-window block, differing only in
 * the float already loaded into `$f12`. So the 17.0 and 1.0 thresholds are two
 * arrivals at one `jal`, and a per-sequence reconstruction would duplicate code the
 * original shares.
 *
 * ## The second window always passes variant 1, the first always 0
 *
 * Six calls to `playerPlayIndexedAnimVariantSound`, all with scale 30 and enable 1,
 * differing only in that flag. So each sequence has an "early" and a "late" sound and
 * the distinction is carried in one argument.
 *
 * ## `+0x61c` non-zero suppresses all six
 *
 * Checked once per sequence arm, after the switch has already dispatched. Three
 * copies of one test, which is what a `switch` with a shared guard compiles to when
 * the guard is inside each case.
 */
void playerUpdateTimedAnimationSounds_Metropolis(unsigned char *p)
{
    const unsigned char *moby;
    int variant;
    int seq;

    if (decodeA5(p + P_MARKER_B) != 1) {
        return;
    }
    if (decodeA5(p + P_MARKER_A) == 2
        && *(int *)(p + P_STATE_TIMER) < 15) {
        return;
    }

    variant = p[P_SOUND_VARIANT];

    if (decodeA5(p + P_MARKER_A) == 2
        && *(int *)(p + P_STATE_TIMER) == 22) {
        playerPlayIndexedAnimVariantSound_Metropolis(p, variant, 0, 1, 30);
    }

    moby = *(const unsigned char *const *)(p + P_MOBY);
    seq = moby[0x43];

    if (seq == 3) {
        if (*(int *)(p + P_ANIM_MODE) != 0) {
            return;
        }
        if (playerAnimTimePassedWindow_Metropolis(p, 49.5f)) {
            playerPlayIndexedAnimVariantSound_Metropolis(p, variant, 0, 1, 30);
        }
        if (playerAnimTimePassedWindow_Metropolis(p, 17.0f)) {
            playerPlayIndexedAnimVariantSound_Metropolis(p, variant, 1, 1, 30);
        }
        return;
    }

    if (seq == 4) {
        if (*(int *)(p + P_ANIM_MODE) != 0) {
            return;
        }
        if (playerAnimTimePassedWindow_Metropolis(p, 12.5f)) {
            playerPlayIndexedAnimVariantSound_Metropolis(p, variant, 0, 1, 30);
        }
        if (playerAnimTimePassedWindow_Metropolis(p, 1.0f)) {
            playerPlayIndexedAnimVariantSound_Metropolis(p, variant, 1, 1, 30);
        }
        return;
    }

    if (seq == 20) {
        if (*(int *)(p + P_ANIM_MODE) != 0) {
            return;
        }
        if (playerAnimTimePassedWindow_Metropolis(p, 8.0f)) {
            playerPlayIndexedAnimVariantSound_Metropolis(p, variant, 0, 1, 30);
        }
        if (playerAnimTimePassedWindow_Metropolis(p, 21.0f)) {
            playerPlayIndexedAnimVariantSound_Metropolis(p, variant, 1, 1, 30);
        }
    }
}
