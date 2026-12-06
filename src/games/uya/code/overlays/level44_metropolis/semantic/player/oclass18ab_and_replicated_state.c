/* Player 0x18ab target activation and replicated guber state application
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void playerClearCarriedFlagReferenceAndMarkRosterDirty_Metropolis(
    unsigned char *p, int mode);
extern int playerTryUpdateAimAnglesFromCollision_Metropolis(unsigned char *p);
extern float angleAddWrapPi_Metropolis(float a, float b);
extern int mobyHasOClass18ab_Metropolis(unsigned char *p, void *moby);
extern void playerAddMovementSpaceHeadingOffset_Metropolis(unsigned char *p,
                                                           float *dst,
                                                           const float *src,
                                                           float scale);
extern void vecFromSphericalAngles_Metropolis(float *dst, float radius, float a,
                                              float b);
extern void matrixFromEuler3x3_Metropolis(float *dst, const float *euler);
extern void matrixMultiply3x3_Metropolis(float *dst, const float *a,
                                         const float *b);
extern void matrixExtractEulerLikeRotation_Metropolis(const float *m, float *out);
extern void metropolisRecoveredDirectCall_0047c6c8(void *moby, void *layer);
extern void mobyVisualCloneSpawnSlot_Metropolis(void *layer, int slot, int count,
                                                float weight);
extern void mobyAnimBlendToSequence_Metropolis(void *moby, int seq, int mode,
                                               int frames);

extern void vaPlayerRespawnFunc_Metropolis(unsigned char *p);
extern void vehicleChildDetachPilot_Metropolis(void *vehicle, unsigned char *p,
                                               int flag);
extern void vehicleChildDetachPassenger_Metropolis(void *vehicle, unsigned char *p,
                                                   int flag);
extern void vaPlayerSetPosRotFunc_Metropolis(unsigned char *p, const float *pos,
                                             const float *rot, int id, int a,
                                             int b, int c);
extern void vaSoundHeroPlayFunc_Metropolis(unsigned char *p, int sound, int flag);

extern unsigned char g_obfStoreA[];       /* 0x3b6fe0 */
extern int g_replSlotA[3][8];             /* 0x1a5a50 */
extern int g_replSlotB[3][8];             /* 0x1a5ab0 */
extern int g_replSlotC[3][8];             /* 0x1a5b10 */
extern int g_netNow;                      /* 0x1a5f78 */
extern int g_replStallDeadline;           /* 0x34f2a4 */

#define P_ACTIVATED     0x046A
#define P_CARRIED_FLAG  0x251C
#define P_SPACE_MODE    0x1310
#define P_MARKER_A      0x19E4
#define P_STATE_TIMER   0x02F0
#define P_TARGET_ENABLE 0x24FE
#define P_ROSTER_SLOT   0x24A0
#define P_AIM_PITCH     0x23B4
#define P_AIM_ROLL      0x23B8
#define P_AIM_YAW       0x23B0
#define P_AIM_SCRATCH_A 0x1084
#define P_AIM_SCRATCH_B 0x1088
#define P_MOBY_PRIMARY  0x0450
#define P_MOBY          0x2524
#define P_ANIM_LAYER    0x1780
#define P_SPEED_A       0x0208
#define P_SPEED_B       0x0210
#define P_SPEED_BLOCK   0x0214
#define P_BLEND_WEIGHT  0x01B4

#define STATE_ACT_1  0x01
#define STATE_ACT_1D 0x1D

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

/* playerTryActivateOClass18abTargetMoby  231 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Latches onto an 0x18ab-class moby, orients toward it, and starts the grab
 * animation. Runs once -- `+0x46a` is both the guard and the latch.
 *
 * ## One register carries two unrelated predicates
 *
 * `$s0` is set to `p->+0x1310 == 2` in a delay slot that always executes, then
 * **overwritten** with `p->+0x2f0 >= 21` on the path through the timer test. Which
 * value survives depends on whether `+0x24fe` is zero. Every later use -- three of
 * them, choosing the orientation source and the matrix source -- reads whichever one
 * got there.
 *
 * So this is not "a flag with two writers": it is one variable whose *meaning*
 * depends on the path. A reconstruction has to keep the assignment order, not just
 * the conditions.
 *
 * ## `$f0` holds two different values across one delay slot
 *
 * `swc1 $f0, 0x1084` sits in the delay slot of `jal angleAddWrapPi` and therefore
 * stores the **pre-call** `$f0` (the raw `+0x23b8`); `swc1 $f0, 0x1088` immediately
 * after stores the call's **return**. Two stores of the same register, four bytes
 * apart, holding unrelated values.
 *
 * Reading them as a pair -- as if both stored the result -- puts the wrapped angle in
 * both slots, and the two are consumed separately by `vecFromSphericalAngles`.
 *
 * ## The pitch is negated but the roll is not
 *
 * `neg.s $f12` on `+0x23b4` before the wrap; `+0x23b8` goes in unmodified. The 7-degree
 * constant (0x3dfa35dd = 0.12217305) is added to the negated value only.
 *
 * ## Three floats gate one halfword store
 *
 * `+0x208 < 1.2`, `+0x210 > 0.66299`, and `+0x214 == 0` together set `moby->+0x68`'s
 * `+0x76` to 1. All three, and the quadword clear at `+0x40` happens **regardless** --
 * it is after the merge point, not inside the branch.
 *
 * ## The animation block is gated on a *lower* blend weight
 *
 * `+0x1b4 < 0.33333` runs the clone/blend sequence. A `c.lt.s` against a constant in
 * `$f1` with `bc1f` -- the branch skips when the weight is high, so a heavily blended
 * player does not get the visual clone.
 *
 * ## The two `mobyVisualCloneSpawnSlot` calls differ in every argument
 *
 * (48, 3) and (23, 5), both with weight 0.0 held in `$f20` across the calls. `$f20` is
 * saved and restored by the prologue for exactly this -- the only callee-saved float
 * register in the function, used to carry a zero.
 */
void playerTryActivateOClass18abTargetMoby_Metropolis(unsigned char *p)
{
    unsigned char *moby;
    unsigned char *sub;
    unsigned char *layer;
    float basis[12];
    float euler[4];
    int aimDriven;

    if (p[P_ACTIVATED] != 0) {
        return;
    }

    *(short *)(p + P_ROSTER_SLOT) = 0;
    if (*(int *)(p + P_CARRIED_FLAG) != 0) {
        playerClearCarriedFlagReferenceAndMarkRosterDirty_Metropolis(p, 0);
        return;
    }

    aimDriven = (*(int *)(p + P_SPACE_MODE) == 2);

    if (decodeA5(p + P_MARKER_A) != STATE_ACT_1
        && decodeA5(p + P_MARKER_A) != STATE_ACT_1D
        && p[P_TARGET_ENABLE] == 0) {
        /* keeps aimDriven == (space mode 2) */
    } else {
        aimDriven = (*(int *)(p + P_STATE_TIMER) >= 21);
    }

    if (aimDriven) {
        if (playerTryUpdateAimAnglesFromCollision_Metropolis(p)) {
            /* angles already refreshed by the callee */
        } else {
            *(float *)(p + P_AIM_SCRATCH_A) = *(float *)(p + P_AIM_ROLL);
            *(float *)(p + P_AIM_SCRATCH_B) =
                angleAddWrapPi_Metropolis(-*(float *)(p + P_AIM_PITCH),
                                          0.12217305f);
        }
    }

    moby = *(unsigned char **)(p + P_MOBY_PRIMARY);
    if (!mobyHasOClass18ab_Metropolis(p, moby)) {
        return;
    }

    p[P_ACTIVATED] = 1;
    moby[0x20] = 10;
    *(short *)(moby + 0x96) = 0;

    sub = *(unsigned char **)(moby + 0x68);
    if (*(float *)(p + P_SPEED_A) < 1.2f
        && *(float *)(p + P_SPEED_B) > 0.66299999f
        && p[P_SPEED_BLOCK] == 0) {
        *(short *)(sub + 0x76) = 1;
    }
    *(long long *)(sub + 0x40) = 0;
    *(long long *)(sub + 0x48) = 0;

    if (aimDriven) {
        vecFromSphericalAngles_Metropolis((float *)(sub + 0x40), 1.0f,
                                          *(float *)(p + P_AIM_SCRATCH_A),
                                          *(float *)(p + P_AIM_SCRATCH_B));
    } else {
        playerAddMovementSpaceHeadingOffset_Metropolis(
            p, (float *)(sub + 0x40), (const float *)(sub + 0x40), 1.0f);
    }

    euler[0] = 0.0f;
    euler[1] = 0.0f;
    euler[2] = 0.0f;
    euler[3] = 0.0f;
    matrixFromEuler3x3_Metropolis(&basis[0], euler);

    if (aimDriven) {
        euler[0] = *(float *)(p + P_AIM_YAW);
        euler[1] = *(float *)(p + P_AIM_PITCH);
        euler[2] = *(float *)(p + P_AIM_ROLL);
        matrixFromEuler3x3_Metropolis(&basis[4], euler);
        matrixMultiply3x3_Metropolis(&basis[0], &basis[4], &basis[0]);
    } else {
        matrixMultiply3x3_Metropolis(
            &basis[0], (const float *)(*(unsigned char **)(p + P_MOBY) + 192),
            &basis[0]);
    }

    matrixExtractEulerLikeRotation_Metropolis(&basis[0], (float *)(moby + 240));

    *(unsigned short *)(moby + 52) &= 0xFEFF;
    *(float *)(sub + 0x60) = 0.38333333f;
    *(int *)(sub + 0x64) = 0;

    if (*(float *)(p + P_BLEND_WEIGHT) < 0.33333334f) {
        layer = p + P_ANIM_LAYER;
        metropolisRecoveredDirectCall_0047c6c8(moby, layer);
        mobyVisualCloneSpawnSlot_Metropolis(layer, 48, 3, 0.0f);
        mobyVisualCloneSpawnSlot_Metropolis(layer, 23, 5, 0.0f);
    }

    mobyAnimBlendToSequence_Metropolis(moby, 6, 0, 5);
}

/* playerApplyReplicatedGuberState  238 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Copies a replicated guber record onto the player -- position, rotation, vehicle
 * detach, sound -- and then rotates a small history ring.
 *
 * ## Three parallel global tables, indexed [row][player]
 *
 * `0x1a5a50`, `0x1a5ab0`, `0x1a5b10`, row stride 32, element 4, three rows, indexed by
 * `p->+0x2544`. Sources are `record+88+4i`, `record+100+4i`, `record+112+4i` -- three
 * strided reads feeding three strided writes in one unrolled-by-hand loop.
 *
 * So these are `int[3][8]` and the player index is the *column*. A per-player array of
 * three would have the opposite stride, and the copy loop makes the distinction
 * visible.
 *
 * ## The stall check compares a word against an unsigned byte
 *
 * `record->+0xc34` (word) against `record->+0x1d3` (`lbu`). Proceed when
 * `word >= byte`, *or* when `word + 100 < byte` -- so the skip is a **dead band**
 * `[byte-100, byte)`, not a threshold. Two `slt`s with opposite senses and a
 * hundred-unit gap between them; reading either alone inverts the other's case.
 *
 * ## The stall bit is set on one path and cleared on the other
 *
 * `+0x4d84` bit 0. Set (and return) when the deadline has passed and the record is
 * stale; cleared unconditionally when it has not. So the bit is edge-triggered by this
 * function alone and the early return happens *only* if it was already set -- the
 * first stale frame still falls through to the set-and-return.
 *
 * ## The rotation payload carries a hard 1.0 and a hard 0
 *
 * Two three-float vectors are copied into a 32-byte stack struct at offsets 0 and 16;
 * `+12` is set to 1.0 and `+28` to 0. Those two words are not read from the record --
 * they are the w-components, and they differ.
 *
 * ## Vehicle detach splits four ways into two functions
 *
 * `p->+0x254c`: 5 and 3 -> `vehicleChildDetachPilot`; 6 and 4 -> `...DetachPassenger`.
 * Not a range test -- four equality comparisons in a chain, so the pairing of 5-with-3
 * and 6-with-4 is deliberate and not an artifact of ordering.
 *
 * ## Event 49 is gated by three independent things
 *
 * `record->+0x1ec == 49`, the link's `+0x27b` byte, and a decode of `+0x19e4` also
 * equal to **49**. The same number appears as a record field and as a player state, and
 * only when all three agree does the position apply set `+0x1a0a`. Every other path
 * calls `vaPlayerSetPosRotFunc` with identical arguments and skips that byte.
 *
 * ## The history rotate stores the same quadword twice
 *
 * `lq 384 -> sq 400` appears **twice**, with a word copy between them and a reload of
 * the record pointer in between. The second is redundant. Preserving it matters for a
 * byte-exact match; "simplifying" it removes four instructions.
 *
 * ## The rewind constant is 245
 *
 * `+0x16c = record->+0x16c - 245`, then `+0x16c = -1`. The field is read, offset, and
 * invalidated in three separate loads of the same record pointer.
 */
void playerApplyReplicatedGuberState_Metropolis(unsigned char *p)
{
    unsigned char *record;
    unsigned char *state;
    float payload[8];
    int idx;
    int i;
    int gated;

    record = *(unsigned char **)(*(unsigned char **)(p + 0x2558) + 4);
    if (record == 0) {
        return;
    }

    idx = *(int *)(p + 0x2544);
    for (i = 0; i < 3; i++) {
        g_replSlotA[i][idx] = *(int *)(record + 88 + i * 4);
        g_replSlotB[i][idx] = *(int *)(record + 100 + i * 4);
        g_replSlotC[i][idx] = *(int *)(record + 112 + i * 4);
    }

    if (g_replStallDeadline > 0
        && g_replStallDeadline + 30000 < g_netNow
        && *(int *)(record + 76) < g_netNow - 7200) {
        if ((*(int *)(p + 0x4D84) & 1) != 0) {
            return;
        }
        *(int *)(p + 0x4D84) |= 1;
        return;
    }
    *(int *)(p + 0x4D84) &= ~1;

    state = *(unsigned char **)(p + 0x2558);
    if ((*(int *)(state + 428) & 2) == 0) {
        goto tail;
    }

    if (*(int *)(state + 3124) < (int)state[467]
        && *(int *)(state + 3124) + 100 >= (int)state[467]) {
        goto tail;
    }

    *(int *)(state + 428) &= ~2;
    p[0x1A15] = state[465];

    payload[0] = *(float *)(state + 468);
    payload[1] = *(float *)(state + 472);
    payload[2] = *(float *)(state + 476);
    payload[3] = 1.0f;
    payload[4] = *(float *)(state + 480);
    payload[5] = *(float *)(state + 484);
    payload[6] = *(float *)(state + 488);
    payload[7] = 0.0f;

    if (state[494] != 0) {
        vaPlayerRespawnFunc_Metropolis(p);
    }

    if (*(int *)(p + 0x254C) == 5 || *(int *)(p + 0x254C) == 3) {
        vehicleChildDetachPilot_Metropolis(*(void **)(p + 0x2528), p, 1);
    } else if (*(int *)(p + 0x254C) == 6 || *(int *)(p + 0x254C) == 4) {
        vehicleChildDetachPassenger_Metropolis(*(void **)(p + 0x2528), p, 1);
    }

    gated = 0;
    if (*(short *)(state + 492) == 49) {
        unsigned char *link = *(unsigned char **)(p + 0x2530);

        if (link != 0 && link[635] != 0 && decodeA5(p + P_MARKER_A) == 49) {
            gated = 1;
        }
    }

    if (gated) {
        vaPlayerSetPosRotFunc_Metropolis(p, &payload[0], &payload[4],
                                         *(short *)(state + 492), 0,
                                         state[466], 0);
        p[0x1A0A] = 1;
    } else {
        vaPlayerSetPosRotFunc_Metropolis(p, &payload[0], &payload[4],
                                         *(short *)(state + 492), 0,
                                         state[466], 0);
    }

    if (state[494] != 0) {
        vaSoundHeroPlayFunc_Metropolis(p, 26, 0);
    }

tail:
    record = *(unsigned char **)(p + 0x2558);
    if (*(int *)(record + 364) >= 0 && *(int *)(record + 364) <= g_netNow) {
        *(long long *)(record + 400) = *(long long *)(record + 384);
        *(long long *)(record + 408) = *(long long *)(record + 392);

        record = *(unsigned char **)(p + 0x2558);
        *(int *)(record + 352) = *(int *)(record + 356);

        record = *(unsigned char **)(p + 0x2558);
        *(long long *)(record + 400) = *(long long *)(record + 384);
        *(long long *)(record + 408) = *(long long *)(record + 392);

        record = *(unsigned char **)(p + 0x2558);
        *(long long *)(record + 384) = *(long long *)(record + 368);
        *(long long *)(record + 392) = *(long long *)(record + 376);

        record = *(unsigned char **)(p + 0x2558);
        *(int *)(record + 356) = *(int *)(record + 364) - 245;

        record = *(unsigned char **)(p + 0x2558);
        *(int *)(record + 364) = -1;
    }

    (*(void (**)(unsigned char *))(*(unsigned char **)(p + 0x14) + 12))(p);
}
