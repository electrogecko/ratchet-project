/* Jump behaviour per-frame update (Task 13, semantic reconstruction --
 * not linked). */
#include "uya_overlay_types.h"

extern int playerAnimTimePassedWindow_Metropolis(unsigned char *p, float t);
extern void vaSoundHeroPlayFunc_Metropolis(unsigned char *p, int sound, int flag);
extern void playerRefreshIdealThrustFromPad_Metropolis(unsigned char *p,
                                                       int applyDeadzone,
                                                       float scale);
extern int playerTurnTowardIdealThrust_Metropolis(unsigned char *p, int mode,
                                                  float snap, float rate,
                                                  float step);
extern void playerConvertThrustToMotion_Metropolis(unsigned char *p, float limit);
extern void playerDampMovementAssistScalar_Metropolis(unsigned char *p, float a,
                                                      float b);
extern void playerApplyTaper_Metropolis(unsigned char *p, float t);
extern void playerMovementBehaviorHookNoop_Metropolis(unsigned char *p, float a,
                                                      float b);
extern void playerAddMovementSpaceVerticalOffsetWrapper_Metropolis(
    unsigned char *p, float *dst, const float *src, float offset);
extern void playerAddMovementSpaceVerticalOffset_Metropolis(unsigned char *p,
                                                            float *dst,
                                                            const float *src,
                                                            float offset);
extern float playerGetMovementSpaceZ_Metropolis(unsigned char *p,
                                                const float *v);
extern void playerUpdateMovementSteeringByState_Metropolis(unsigned char *p);
extern void playerRefreshMovementTweakerTargets_Metropolis(unsigned char *p);
extern void mobyVisualCloneCleanupIfParentGone_Metropolis(void *layer, int mode);
extern void playerBuildMovementSpaceVector_Metropolis(unsigned char *p, float *dst,
                                                      int mode, float a, float b,
                                                      float c);
extern int vaCollMobysSphereFix_Metropolis(const float *centre, int a, void *moby,
                                           int b, float radius);
extern void vecScale_Metropolis(float *dst, const float *src, float s);
extern int mobyIsDynamicClassTag9_Metropolis(const void *moby);
extern void mobyColorPulseQueuePush_Metropolis(void *moby, void *self, int mask,
                                               const float *pos, void *out,
                                               float scale);
extern void playerJumpThrustGravity_Metropolis(unsigned char *p);
extern void playerJumpBehaviorTailNoop_Metropolis(unsigned char *p);
extern int vaCollLineFix_Metropolis(const float *a, const float *b, int mask,
                                    void *ignore, int flags);
extern int vaPadRingBitsOn_Metropolis(int a, int b, int c, void *pad);
extern int playerGetEquippedWeaponSlot_Metropolis(unsigned char *p);

extern unsigned char g_obfStoreA[];      /* 0x3b6fe0 */
extern void *g_jumpImpactMobys[];        /* 0x25fa80 */

#define P_POSITION      0x00A0
#define P_POS_Y         0x00A8
#define P_SPACE_VEC     0x0120   /* p + 288 */
#define P_LOOK_VEC      0x0140   /* p + 320 */
#define P_ANIM_TIME     0x0628
#define P_GROUND_A      0x02A8
#define P_JUMP_BLOCK_2DA 0x02DA
#define P_STATE_TIMER   0x02F0
#define P_QUAD_BLOCK    0x03E4
#define P_SAVED_YAW     0x03E8
#define P_JUMP_FLAG_A   0x0372
#define P_LAND_MODE     0x0568
#define P_SPACE_KIND    0x1310
#define P_THRUST_LEN    0x0FB0
#define P_THRUST_RATE   0x0FB4
#define P_ANIM_LAYER    0x1630
#define P_HOVER_ACC     0x1444
#define P_HOVER_VAL     0x1468
#define P_SAVED_POS     0x1470
#define P_CEILING_Y     0x14A0
#define P_JUMP_KIND     0x14AC
#define P_JUMP_KIND_2   0x14AD
#define P_JUMP_LATCH    0x14AE
#define P_PAD_SCALE     0x14B4
#define P_JUMP_WINDOW   0x14BC
#define P_ASSIST_A      0x1510
#define P_ASSIST_B      0x1514
#define P_HOVER_SAVE    0x1530
#define P_CLIP_LATCH    0x1534
#define P_JUMP_HEIGHT   0x1538
#define P_MARKER_A      0x19E4
#define P_IS_LOCAL      0x1A14
#define P_THRUST_MUL    0x2468
#define P_LAND_BLOCK    0x2480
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

/* The walk-assist gauntlet again -- see the cluster note. Here it appears once, and its
 * `+0x3e4` test has the *opposite* polarity to `playerDoBehaviorWalk`'s: a non-zero
 * quadrant block branches straight into the decode rather than skipping it. */
static int jumpAssistGauntlet(unsigned char *p)
{
    if (*(short *)(p + P_QUAD_BLOCK) != 0) {
        return decodeA5(p + P_MARKER_A) == 0x10;
    }
    return *(int *)(p + P_SPACE_KIND) == 1
           && vaPadRingBitsOn_Metropolis(40, 2, 0, *(void **)(p + P_PAD_BLOCK))
           && playerGetEquippedWeaponSlot_Metropolis(p) != 10
           && decodeA5(p + P_MARKER_A) == 0x10;
}

/* playerDoBehaviorJump  818 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the state-dispatch nesting between +0x17c and +0x3fc is reconstructed
 *            structurally -- five decodes with one shared target
 *
 * The jump state's per-frame body: landing sound, pad refresh, turn, taper, ceiling
 * clamp, hover latch, animation layer cleanup, and the impact pulse.
 *
 * ## FIFTEEN full decodes of one field, ~600 of 818 instructions
 *
 * `+0x19e4` is gathered fifteen times: against 0x1b (twice), 0x0b, 0x10 (three times),
 * 0x0c, 0x11, 0x09, 0x0a, 0x0e, 0x0d, 0x83 and once inside the assist gauntlet. Five of
 * them share a single target -- the five-way "is this a jump-like state" test at
 * `+0x17c..+0x3f8` -- and are written out in full rather than as a switch.
 *
 * ## The assist gauntlet's first test is inverted relative to the walk version
 *
 * `playerDoBehaviorWalk` skips the gauntlet when `+0x3e4` is non-zero; here a non-zero
 * `+0x3e4` branches *into* the decode, so the remaining three tests are skipped and only
 * the state comparison runs. Same five components, different wiring -- the shared helper
 * a reconstruction wants would be wrong for one of the two.
 *
 * ## The pad refresh scale comes from a field or a literal
 *
 * `+0x14ac` non-zero uses 0.1208; zero uses `+0x14b4`. Two calls to the same function
 * with the same `applyDeadzone = 0`, differing only in one float.
 *
 * ## `+0xfb4` is multiplied, then restored from the pre-multiply value
 *
 * `+0x14ac >= 2` scales it by 0.4. Roughly 280 instructions later, `+0x14ac == 1`
 * *writes back* the value saved before that multiply -- so the two conditions are
 * mutually exclusive by construction and the save exists only for the `== 1` path.
 *
 * ## The ceiling clamp is a three-way with a 0.1 margin
 *
 * If `+0x14a0 < +0x2a8`: raise `+0x14a0` to `min(+0xa8, +0x14a0 + 0.1)`. Then
 * unconditionally clamp it down to `+0xa8` if it exceeds it. The margin is added *before*
 * the comparison, so the clamp tracks the head position with a lag.
 *
 * ## The impact pulse walks a fixed moby list with a live count
 *
 * `vaCollMobysSphereFix` returns a count, `vecScale` scales the hit point by 7.0, then
 * the loop reads `0x25fa80[i]` and pushes a colour pulse for each that passes
 * `mobyIsDynamicClassTag9`. The count guards the loop but the array is global -- so the
 * two must agree, and nothing in this function enforces that.
 *
 * ## Two vertical offsets scaled by the timer itself
 *
 * State 9 within four frames of `+0x14bc` adds `timer * 0.004438`; state 0x0a below
 * timer 34 adds `timer * 0.014723`. Both convert the integer timer with `cvt.s.w` and
 * multiply -- a ramp whose slope is the only difference.
 */
void playerDoBehaviorJump_Metropolis(unsigned char *p)
{
    float scratch[8];
    float saved;
    int count;
    int i;

    if (decodeA5(p + P_MARKER_A) == 0x1B
        && *(short *)(p + P_LAND_BLOCK) == 0
        && *(int *)(p + P_LAND_MODE) == 3
        && playerAnimTimePassedWindow_Metropolis(p, 10.0f)) {
        vaSoundHeroPlayFunc_Metropolis(p, 4, 0);
    }

    if (*(short *)(p + P_JUMP_HEIGHT) != 0 && p[P_JUMP_FLAG_A] != 0) {
        *(float *)(p + P_THRUST_LEN) = *(float *)(p + P_THRUST_RATE);
    } else if (p[P_JUMP_KIND] != 0) {
        playerRefreshIdealThrustFromPad_Metropolis(p, 0, 0.12082000f);
    } else {
        playerRefreshIdealThrustFromPad_Metropolis(p, 0,
                                                   *(float *)(p + P_PAD_SCALE));
    }

    if (*(int *)(p + P_STATE_TIMER) == *(short *)(p + P_JUMP_WINDOW)) {
        *(long long *)(p + P_SAVED_POS) = *(long long *)(p + P_POSITION);
        *(long long *)(p + P_SAVED_POS + 8) =
            *(long long *)(p + P_POSITION + 8);
    }

    if (p[P_JUMP_KIND] == 0
        && *(int *)(p + P_STATE_TIMER) < *(short *)(p + P_JUMP_WINDOW)
        && decodeA5(p + P_MARKER_A) != 0x0B
        && decodeA5(p + P_MARKER_A) != 0x10
        && decodeA5(p + P_MARKER_A) != 0x0C
        && decodeA5(p + P_MARKER_A) != 0x11
        && decodeA5(p + P_MARKER_A) != 0x1B) {
        goto steering;
    }

    playerTurnTowardIdealThrust_Metropolis(p, 0, 0.015000001f, 0.2f,
                                           0.25016001f);

    saved = *(float *)(p + P_THRUST_RATE);
    if (p[P_JUMP_KIND] >= 2) {
        *(float *)(p + P_THRUST_RATE) = saved * 0.40000001f;
    }

    if (jumpAssistGauntlet(p)) {
        playerConvertThrustToMotion_Metropolis(p, 100000.0f);
    } else {
        playerConvertThrustToMotion_Metropolis(p, *(float *)(p + P_SAVED_YAW));
    }

    if (p[P_JUMP_KIND] == 1) {
        *(float *)(p + P_THRUST_RATE) = saved;
    } else {
        playerDampMovementAssistScalar_Metropolis(p,
                                                  *(float *)(p + P_ASSIST_A),
                                                  *(float *)(p + P_ASSIST_B));
    }

    if (p[P_JUMP_KIND] != 0) {
        if (*(int *)(*(unsigned char **)(p + P_PAD_BLOCK) + 468) != 0
            && *(short *)(p + P_JUMP_BLOCK_2DA) != 0) {
            *(int *)(p + P_THRUST_RATE) = 0;
        }
        if (p[P_JUMP_KIND] != 0) {
            playerApplyTaper_Metropolis(p, *(float *)(p + P_ASSIST_B));
        }
    }

    playerMovementBehaviorHookNoop_Metropolis(p, 0.5f, 0.033333335f);

    if (decodeA5(p + P_MARKER_A) == 9
        && *(int *)(p + P_STATE_TIMER) < *(short *)(p + P_JUMP_WINDOW) + 4) {
        playerAddMovementSpaceVerticalOffsetWrapper_Metropolis(
            p, (float *)(p + P_SPACE_VEC), (const float *)(p + P_SPACE_VEC),
            (float)*(int *)(p + P_STATE_TIMER) * 0.0044380002f);
    }

    if (decodeA5(p + P_MARKER_A) == 0x0A
        && *(int *)(p + P_STATE_TIMER) < 34) {
        playerAddMovementSpaceVerticalOffsetWrapper_Metropolis(
            p, (float *)(p + P_SPACE_VEC), (const float *)(p + P_SPACE_VEC),
            (float)*(int *)(p + P_STATE_TIMER) * 0.014723000f);
    }

    if (*(int *)(p + P_STATE_TIMER) < 10
        && *(float *)(p + P_THRUST_MUL) > 0.2f) {
        *(long long *)&scratch[0] = *(long long *)(p + P_POSITION);
        *(long long *)&scratch[2] = *(long long *)(p + P_POSITION + 8);
        playerAddMovementSpaceVerticalOffset_Metropolis(p, scratch, scratch,
                                                        0.5f);
        playerAddMovementSpaceVerticalOffsetWrapper_Metropolis(
            p, &scratch[4], scratch, 0.94999999f);
        if (vaCollLineFix_Metropolis(scratch, &scratch[4], 4,
                                     *(void **)(p + P_MOBY), 0)) {
            *(short *)(p + P_CLIP_LATCH) = 1;
        }
    }

steering:
    playerUpdateMovementSteeringByState_Metropolis(p);

    if (*(float *)(p + P_CEILING_Y) < *(float *)(p + P_GROUND_A)) {
        float lifted = *(float *)(p + P_CEILING_Y) + 0.10000000f;

        *(float *)(p + P_CEILING_Y) =
            (*(float *)(p + P_POS_Y) < lifted) ? *(float *)(p + P_POS_Y)
                                               : lifted;
    }
    if (*(float *)(p + P_POS_Y) < *(float *)(p + P_CEILING_Y)) {
        *(float *)(p + P_CEILING_Y) = *(float *)(p + P_POS_Y);
    }

    if (*(int *)(p + P_STATE_TIMER) > *(short *)(p + P_JUMP_WINDOW)
        && playerGetMovementSpaceZ_Metropolis(
               p, (const float *)(p + P_SPACE_VEC)) < 0.0010000000f
        && (p[P_JUMP_KIND_2] == 0
            || *(int *)(p + P_HOVER_ACC) < *(int *)(p + P_STATE_TIMER))
        && decodeA5(p + P_MARKER_A) == 0x0E
        && *(int *)(p + P_STATE_TIMER) >= 18
        && *(float *)(p + P_HOVER_VAL) != 0.0f) {
        p[P_JUMP_LATCH] = 1;
        *(float *)(p + P_HOVER_SAVE) = *(float *)(p + P_HOVER_VAL);
    }

    playerRefreshMovementTweakerTargets_Metropolis(p);

    if (p[P_IS_LOCAL] != 0 && *(int *)(p + P_SPACE_KIND) != 2
        && (decodeA5(p + P_MARKER_A) == 0x10
            || decodeA5(p + P_MARKER_A) == 0x0D)) {
        mobyVisualCloneCleanupIfParentGone_Metropolis(
            (void *)(p + P_ANIM_LAYER),
            (*(int *)(p + P_STATE_TIMER) < 13) ? 0 : 2);
    }

    if (p[P_IS_LOCAL] != 0 && *(int *)(p + P_SPACE_KIND) != 2
        && decodeA5(p + P_MARKER_A) == 0x83) {
        mobyVisualCloneCleanupIfParentGone_Metropolis(
            (void *)(p + P_ANIM_LAYER),
            (*(int *)(p + P_STATE_TIMER) < 14) ? 0 : 2);
    }

    if (decodeA5(p + P_MARKER_A) == 0x10
        && *(int *)(p + P_STATE_TIMER) >= 9
        && *(float *)(p + P_ANIM_TIME) < 28.0f) {

        playerBuildMovementSpaceVector_Metropolis(p, scratch, 1, 0.80000001f,
                                                  0.0f, 0.30000001f);
        count = vaCollMobysSphereFix_Metropolis(scratch, 0,
                                                *(void **)(p + P_MOBY), 0,
                                                0.89999998f);
        if (count > 0) {
            vecScale_Metropolis(&scratch[4], (const float *)(p + P_LOOK_VEC),
                                7.0f);
            for (i = 0; i < count; i++) {
                if (mobyIsDynamicClassTag9_Metropolis(g_jumpImpactMobys[i])) {
                    mobyColorPulseQueuePush_Metropolis(
                        g_jumpImpactMobys[i], *(void **)(p + P_MOBY), 0x10000,
                        (const float *)(p + P_POSITION), &scratch[4], 1.0f);
                }
            }
        }
    }

    playerJumpThrustGravity_Metropolis(p);
    playerJumpBehaviorTailNoop_Metropolis(p);
}
