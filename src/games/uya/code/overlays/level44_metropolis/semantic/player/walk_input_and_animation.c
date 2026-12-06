/* Walk gait phase machine and animation rate (Task 13, semantic reconstruction --
 * not linked). */
#include "uya_overlay_types.h"

extern int playerTransitionAnim_Metropolis(unsigned char *p, int seq, int frame,
                                           int flag, float blend);
extern int vaPadRingBitsOn_Metropolis(int a, int b, int c, void *pad);
extern int playerGetEquippedWeaponSlot_Metropolis(unsigned char *p);

extern unsigned char g_obfStoreA[];   /* 0x3b6fe0 -- stride 255, mod 510 */
extern unsigned int g_obfClock;       /* 0x248048 */
extern const float g_gaitDownTable[]; /* %gp_rel -8136, 16-byte entries */
extern const float g_gaitUpTable[];   /* 0x2460fc, 16-byte entries */
extern const int g_gaitFrameBias[];   /* 0x2461d8, [oldPhase][newPhase] */

#define P_ANIM_SCALE    0x0610
#define P_WALK_TIMER    0x02F8
#define P_QUAD_BLOCK    0x03E4
#define P_QUAD_HOT      0x03E6
#define P_THRUST_RATE   0x0FB4
#define P_GAIT_BLOCK    0x142E
#define P_SPACE_KIND    0x1310
#define P_MARKER_A      0x19E4
#define P_GAIT_PHASE    0x19E5   /* store A, stride 255, step 5 -- clamped to {0,1} */
#define P_MOBY          0x2524
#define P_PAD_BLOCK     0x2534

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

static void encodeA5(unsigned char *field, unsigned int value)
{
    unsigned char buf[8];
    unsigned int address = (unsigned int)(field - (unsigned char *)0);
    unsigned int marker;
    unsigned int key;
    unsigned int row;
    int i;
    int step;

    if (*field == 0) {
        *field = ++g_obfStoreA[0];
    } else {
        unsigned char old = *field;
        *field = g_obfStoreA[1];
        g_obfStoreA[1] = old;
    }
    marker = *field;
    key = *(unsigned int *)&g_obfStoreA[((address * g_obfClock) % 510) * 4];
    *(unsigned int *)&buf[0] = address ^ key;
    *(unsigned int *)&buf[4] = value ^ key;

    row = (address - marker) & 7;
    for (i = 0, step = 0; step < 40; i++, step += 5) {
        g_obfStoreA[((row + step) & 7) * 255 + marker + 1] = buf[i];
    }
}

/* playerUpdateWalkInputAndAnimation  943 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * A two-state gait machine. The phase lives in an obfuscated byte, is stepped up or down
 * against two speed tables, clamped, and then drives an animation transition and the
 * animation rate.
 *
 * ## TWENTY-ONE DECODES AND FOUR ENCODES OF ONE FIELD
 *
 * `+0x19e5` is gathered twenty-one times and scattered four times -- roughly **870 of the
 * function's 943 instructions**. The real logic is two comparison loops, two clamps, one
 * division and one call.
 *
 * The highest obfuscation-to-logic ratio in the cluster, and worth stating plainly: this
 * function is a `while` loop over a counter that happens to be encrypted.
 *
 * ## The phase is clamped to {0, 1}, so both tables have two live rows
 *
 * `phase < 0 -> 0` and `phase > 1 -> 1`, each written as a full decode-then-encode. The
 * final rate selector then dispatches on exactly 0 and 1 and *returns without acting* on
 * anything else -- so the clamps are what make the tail total.
 *
 * ## Two tables, two directions, and the loops read their own current phase
 *
 * Down: `while (rate < g_gaitDownTable[phase] / 60) phase--`.
 * Up:   `while (g_gaitUpTable[phase] / 60 < rate) phase++`.
 * Each iteration re-decodes the phase it just encoded rather than keeping it in a
 * register, so a two-step change costs four full gathers and two scatters.
 *
 * The `1/60` is `0x3c888889` multiplied in, not a divide -- the tables hold per-second
 * speeds and the rate is per-frame.
 *
 * ## Only a *changed* phase triggers the transition
 *
 * The saved entry phase is compared against the final one and an equal result skips
 * straight to the rate tail. So the animation is retimed only on a gait change.
 *
 * ## The frame is retimed across sequences, then biased, then wrapped
 *
 *     frame = moby->+0x41 * newSeq->+0x10 / oldSeq->+0x10
 *     frame = (frame + g_gaitFrameBias[old][new]) % newSeq->+0x10
 *
 * Three separate decodes supply `new` to the three steps -- the same value re-derived
 * each time. The multiply-then-divide keeps the *proportional* position in the cycle, so
 * a longer sequence starts further in; dropping it restarts the gait.
 *
 * ## The rate tail is three multipliers with three different clamps
 *
 * | entry | multiplier | floor | ceiling |
 * |---|---|---|---|
 * | state 0x10 with `+0x3e6` set | 25.0 | 0.7 | 2.2 |
 * | phase 0 | 157.0 | 0.6 | 4.0 |
 * | phase 1 | 13.0 | 0.6 | 2.2 |
 *
 * The ceilings are applied by a *shared* tail whose constant is loaded on the way in, so
 * 4.0 and 2.2 reach the same `c.lt.s`. Reading the clamp once and assuming one ceiling
 * gets the phase-0 case wrong by nearly a factor of two.
 *
 * ## The 0x10 entry skips the whole machine
 *
 * The assist gauntlet plus `+0x3e6` transitions to sequence 20 (unless already there) and
 * jumps **directly** into the rate tail with multiplier 25.0 -- no phase update at all.
 */
void playerUpdateWalkInputAndAnimation_Metropolis(unsigned char *p)
{
    unsigned char *moby;
    unsigned char *seqNew;
    unsigned char *seqOld;
    float rate;
    float mul;
    float floorVal;
    float ceilVal;
    int phase;
    int entryPhase;
    int frame;
    int stepDown;

    if (*(short *)(p + P_QUAD_BLOCK) == 0
        && *(int *)(p + P_SPACE_KIND) == 1
        && vaPadRingBitsOn_Metropolis(40, 2, 0, *(void **)(p + P_PAD_BLOCK))
        && playerGetEquippedWeaponSlot_Metropolis(p) != 10
        && decodeA5(p + P_MARKER_A) == 0x10
        && p[P_QUAD_HOT] != 0) {

        moby = *(unsigned char **)(p + P_MOBY);
        if (moby[67] != 20) {
            playerTransitionAnim_Metropolis(p, 20, 0, 0, 11.0f);
        }
        mul = 25.0f;
        floorVal = 0.69999999f;
        ceilVal = 2.2000000f;
        goto rate_tail;
    }

    moby = *(unsigned char **)(p + P_MOBY);
    if (moby[67] == 20) {
        playerTransitionAnim_Metropolis(p, (int)decodeA5(p + P_GAIT_PHASE) + 3,
                                        0, 0, 7.0f);
        goto select_rate;
    }

    if (*(int *)(p + P_WALK_TIMER) < 5) {
        goto select_rate;
    }
    if (p[P_GAIT_BLOCK] != 0) {
        goto select_rate;
    }

    rate = *(float *)(p + P_THRUST_RATE);
    phase = (int)decodeA5(p + P_GAIT_PHASE);
    stepDown = (rate < g_gaitDownTable[phase * 4] * 0.016666668f);

    if (!stepDown) {
        phase = (int)decodeA5(p + P_GAIT_PHASE);
        if (!(g_gaitUpTable[phase * 4] * 0.016666668f < rate)) {
            goto select_rate;
        }
    }

    if (*(int *)(p + P_WALK_TIMER) < 5) {
        goto select_rate;
    }
    if (p[P_GAIT_BLOCK] != 0) {
        goto select_rate;
    }

    entryPhase = (int)decodeA5(p + P_GAIT_PHASE);

    if (stepDown) {
        while (*(float *)(p + P_THRUST_RATE)
               < g_gaitDownTable[(int)decodeA5(p + P_GAIT_PHASE) * 4]
                     * 0.016666668f) {
            encodeA5(p + P_GAIT_PHASE, decodeA5(p + P_GAIT_PHASE) - 1);
        }
    } else {
        while (g_gaitUpTable[(int)decodeA5(p + P_GAIT_PHASE) * 4]
                   * 0.016666668f < *(float *)(p + P_THRUST_RATE)) {
            encodeA5(p + P_GAIT_PHASE, decodeA5(p + P_GAIT_PHASE) + 1);
        }
    }

    if ((int)decodeA5(p + P_GAIT_PHASE) < 0) {
        encodeA5(p + P_GAIT_PHASE, 0);
    }
    if ((int)decodeA5(p + P_GAIT_PHASE) > 1) {
        encodeA5(p + P_GAIT_PHASE, 1);
    }

    if (entryPhase == (int)decodeA5(p + P_GAIT_PHASE)) {
        goto select_rate;
    }

    {
        int bias = g_gaitFrameBias[entryPhase * 2
                                   + (int)decodeA5(p + P_GAIT_PHASE)];

        moby = *(unsigned char **)(p + P_MOBY);
        seqNew = *(unsigned char **)(*(unsigned char **)(moby + 36) + 72
                                     + ((int)decodeA5(p + P_GAIT_PHASE) + 3) * 4);
        seqOld = *(unsigned char **)(*(unsigned char **)(moby + 36) + 72
                                     + (entryPhase + 3) * 4);
        frame = moby[65] * seqNew[16] / seqOld[16] + bias;

        seqNew = *(unsigned char **)(
            *(unsigned char **)(*(unsigned char **)(p + P_MOBY) + 36) + 72
            + ((int)decodeA5(p + P_GAIT_PHASE) + 3) * 4);
        playerTransitionAnim_Metropolis(
            p, (int)decodeA5(p + P_GAIT_PHASE) + 3, frame % seqNew[16], 0, 8.0f);
    }

select_rate:
    phase = (int)decodeA5(p + P_GAIT_PHASE);
    if (phase == 0) {
        mul = 157.0f;
        floorVal = 0.60000002f;
        ceilVal = 4.0f;
    } else if (phase == 1) {
        mul = 13.0f;
        floorVal = 0.60000002f;
        ceilVal = 2.2000000f;
    } else {
        return;
    }

rate_tail:
    *(float *)(p + P_ANIM_SCALE) = *(float *)(p + P_THRUST_RATE) * mul;
    if (*(float *)(p + P_ANIM_SCALE) < floorVal) {
        *(float *)(p + P_ANIM_SCALE) = floorVal;
    }
    if (*(float *)(p + P_ANIM_SCALE) > ceilVal) {
        *(float *)(p + P_ANIM_SCALE) = ceilVal;
    }
}
