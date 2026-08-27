/* Recovered GUI tween-track per-frame update (Task 18, gui/hud/matchHud cluster --
 * not linked). Brief: .agents/tasks/18_gui_hud_cluster.md */
#include "uya_overlay_types.h"

#define TT_SCALAR_A   0x00
#define TT_SCALAR_B   0x0c
#define TT_PARAM      0x18
#define TT_DIRECTION  0x1c
#define TT_LOOPMODE   0x20
#define TT_RATE       0x24
#define TT_STARTED    0x28
#define TT_CALLBACK   0x2c
#define TT_KEYFRAME   0x30
#define TT_KEYTIME    0x70
#define TT_VTABLE_OBJ 0x80
#define TT_KEYCOUNT   0x84

extern float guiHermiteInterpolate_Metropolis(float t, float p0, float m0, float m1,
                                              float p1);                  /* 0x4cbda0 */
extern void guiTweenTrackSetDirection_Metropolis(void *track, int direction);

/* guiTweenTrackUpdate_Metropolis  0x4c85e0  688 bytes / 172 instructions
 * name     : TSV name retained.
 * contract : (void *track, int advance) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the virtual call's four arguments are named from what they are computed
 *            from. `+0x80`'s object and its vtable slot 3 are outside this cluster.
 *
 * ## THE HERMITE CALL CONFIRMS THE ARGUMENT ORDER FOUND IN BATCH 15
 *
 *     mtc1  $0,$f13            ; p0 = 0.0f
 *     lwc1  $f14,0($16)        ; m0 = scalarA[0]
 *     lwc1  $f15,12($16)       ; m1 = scalarB[0]
 *     lui   $1,0x3f80 / mtc1 $1,$f16   ; p1 = 1.0f
 *
 * `$f13` and `$f16` get the literal 0 and 1 -- the endpoints -- while `$f14`/`$f15`
 * carry the track's two scalars. That is only consistent with the (t, p0, m0, m1, p1)
 * order read out of `guiHermiteInterpolate` itself, and it is what the whole track is
 * for: an ease curve from 0 to 1 whose tangents are the pair
 * `guiTweenTrackSetScalarPair(track, 0, ...)` writes.
 *
 * Two independent functions agreeing is the reason to trust the swap.
 *
 * ## THE STARTED FLAG IS BOTH THE GUARD AND THE RESULT
 *
 *     lbu  $2,40($16) / beqz $2,return          ; guard
 *     ...
 *     sb   $2,40($16)                            ; cleared when the param runs past 1
 *     ...
 *     lbu  $2,40($16) / bnezl $2,return          ; re-read to decide whether to loop
 *
 * The same byte is read, written and re-read within one call. The loop handling at the
 * bottom runs **only** when the clamp cleared it, so a track that is still mid-tween
 * never reaches the direction logic.
 *
 * ## THE UNCLAMPED PARAMETER IS STORED BEFORE THE CLAMP IS DECIDED
 *
 *     c.lt.s $f0,$f1           ; 1.0 < param
 *     bc1f   join
 *     swc1   $f1,24($16)       ; delay slot: stores the OUT-OF-RANGE value
 *     daddu  $2,$0,$0
 *     c.lt.s $f0,$f1           ; the SAME comparison, recomputed
 *   join: sb $2,40($16)
 *     bc1t  ...
 *     mov.s $f2,$f0            ; delay slot: 1.0
 *     mov.s $f2,$f1
 *     ... swc1 $f2,24($16)     ; and then the clamped value
 *
 * The float condition is evaluated twice because the `sb` between the two branches
 * would otherwise not have a slot. Both `c.lt.s` must be emitted. And `+0x18` is
 * written twice -- once out of range, once clamped -- exactly the pattern
 * `hudNotifyRenderSlotsAndFade`'s fade clamps use.
 *
 * The descending path is the mirror image, with `sub.s`, `c.lt.s $f1,$f0` against
 * `0.0f`, and the same double store.
 *
 * ## TWO KEYFRAME SEARCHES, NEITHER SHARING CODE WITH THE OTHER
 *
 * Ascending walks `+0x70` forward while `keytime[i] <= param`; descending walks it
 * backward while `param <= keytime[i]`. Both maintain a `(lo, hi)` pair, both bound
 * themselves by `+0x84`, and both are written out in full -- roughly 30 instructions
 * each, with different register roles. The `c.le.s` operand order is reversed between
 * them, which is the only place the two differ semantically.
 *
 * Both loops have **two exits**, `0x4c879c` and `0x4c87a0`, differing only in whether
 * `$18 << 2` has already been computed in a delay slot. The joins are two instructions
 * apart and fall into each other.
 *
 * ## THE VIRTUAL CALL TAKES BOTH BRACKETING KEYFRAMES AS POINTERS
 *
 *     sll $6,$18,0x4 / addiu $6,$6,48 / addu $6,$16,$6     ; &keyframe[lo]
 *     sll $7,$17,0x4 / addiu $7,$7,48 / addu $7,$16,$7     ; &keyframe[hi]
 *     lw  $4,128($16) / lw $2,0($4) / lw $3,12($2)
 *     jalr $3
 *     mov.s $f12,$f0
 *
 * `+0x30 + i*16` is the keyframe vector array `guiTweenTrackSetKeyframeVector` fills,
 * so the callee interpolates between two 16-byte vectors using the eased parameter in
 * `$f12`. The call is skipped entirely when `+0x2c` is null -- but `+0x2c` is passed as
 * the *second* argument, not used as the receiver; the receiver is `+0x80`.
 *
 * ## THE LOOP MODE IS A THREE-WAY SPLIT WHERE ONLY MODE 2 FLIPS
 *
 *   | `+0x20` | action |
 *   |---|---|
 *   | 1 | `SetDirection(track, current)` -- restart, same direction |
 *   | 2 | `SetDirection(track, current == 1 ? -1 : 1)` -- ping-pong |
 *   | 0, negative, >= 3 | nothing; the track stays stopped |
 *
 *     addiu $3,$0,-1
 *     xori  $2,$2,0x1          ; direction ^ 1
 *     movn  $3,$5,$2           ; $5 == 1; WRITES WHEN direction != 1
 *
 * so the flip is `-1` when the direction was 1 and `1` otherwise. `movn` here, not
 * `movz` -- the third polarity switch in this cluster. And the new direction is stored
 * to `+0x1c` in the `jal`'s delay slot, *before* `SetDirection` runs and stores it
 * again.
 *
 * Mode 1 passes `lw $5,28($4)` in its own delay slot -- the direction it just read --
 * so `SetDirection` re-stores an unchanged value and, because the started flag is now
 * 0, resets the parameter to the correct end.
 */
void guiTweenTrackUpdate_Metropolis(void *track, int advance)
{
    char *t = (char *)track;
    float *keytime = (float *)(t + TT_KEYTIME);
    float param;
    int count, lo = 0, hi = 0;
    int mode, direction;
    float eased;

    if (*(unsigned char *)(t + TT_STARTED) == 0) {
        return;
    }
    direction = *(int *)(t + TT_DIRECTION);
    count = *(int *)(t + TT_KEYCOUNT);

    if (direction == 1) {
        param = *(float *)(t + TT_PARAM);
        if (advance) {
            param = param + *(float *)(t + TT_RATE);
        }
        *(float *)(t + TT_PARAM) = param;             /* stored unclamped first */
        *(unsigned char *)(t + TT_STARTED) = (1.0f < param) ? 0 : 1;
        if (1.0f < param) {
            param = 1.0f;
        }
        *(float *)(t + TT_PARAM) = param;

        if (count > 0 && 1 < count && keytime[0] <= param) {
            int guard = 0;

            lo = 0;
            hi = 1;
            while (++guard < count && hi + 1 < count && keytime[hi] <= param) {
                lo = hi;
                hi = hi + 1;
            }
        }
    } else {
        param = *(float *)(t + TT_PARAM);
        if (advance) {
            param = param - *(float *)(t + TT_RATE);
        }
        *(float *)(t + TT_PARAM) = param;             /* stored unclamped first */
        *(unsigned char *)(t + TT_STARTED) = (param < 0.0f) ? 0 : 1;
        if (param < 0.0f) {
            param = 0.0f;
        }
        *(float *)(t + TT_PARAM) = param;

        hi = count - 1;
        lo = hi;
        if (hi > 0 && count - 2 >= 0 && param <= keytime[hi]) {
            int guard = hi;

            lo = count - 2;
            while (--guard > 0 && lo - 1 >= 0 && param <= keytime[lo]) {
                hi = lo;
                lo = lo - 1;
            }
        }
    }

    eased = guiHermiteInterpolate_Metropolis(
        (*(float *)(t + TT_PARAM) - keytime[lo]) / (keytime[hi] - keytime[lo]),
        0.0f,
        *(float *)(t + TT_SCALAR_A),
        *(float *)(t + TT_SCALAR_B),
        1.0f);

    if (*(void **)(t + TT_CALLBACK) != 0) {
        void *recv = *(void **)(t + TT_VTABLE_OBJ);
        void (*fn)(void *, void *, void *, void *, float) =
            *(void (**)(void *, void *, void *, void *, float))
                (*(char **)recv + 12);

        fn(recv, *(void **)(t + TT_CALLBACK),
           t + TT_KEYFRAME + lo * 16, t + TT_KEYFRAME + hi * 16, eased);
    }

    if (*(unsigned char *)(t + TT_STARTED) != 0) {
        return;
    }
    mode = *(int *)(t + TT_LOOPMODE);
    if (mode == 1) {
        guiTweenTrackSetDirection_Metropolis(track, *(int *)(t + TT_DIRECTION));
    } else if (mode == 2) {
        int cur = *(int *)(t + TT_DIRECTION);
        int next = (cur != 1) ? 1 : -1;               /* movn */

        *(int *)(t + TT_DIRECTION) = next;            /* delay slot, before the call */
        guiTweenTrackSetDirection_Metropolis(track, next);
    }
}
