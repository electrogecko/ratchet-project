/* Player transient clone, weapon effect layers, strafe tolerance and tweaker
 * seeding (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern float vaFastSinf_Metropolis(float x);
extern float vaFastCosf_Metropolis(float x);
extern float angleAddWrapPi_Metropolis(float angle, float delta);
extern void quatSineHalfAngle_Metropolis(float *out, const float *axis, float half);
extern void vecRotateByQuatVector_Metropolis(float *dst, const float *src,
                                             const float *quat);
extern void metropolisRecoveredDirectCall_0046b0a0(void *moby, void *src,
                                                   void *dst, int bytes);
extern void mobyAnimLayerAdvanceAndBuildPose_Metropolis(void *owner, void *layer);
extern int vaPadRingBitsOn_Metropolis(int mask, int a, int b, void *pad);
extern int playerGetEquippedWeaponSlot_Metropolis(const unsigned char *p);
extern float playerMeasureTransformedVectorYaw_Metropolis(const unsigned char *p,
                                                          const float *v,
                                                          void *ctx);
extern float angleAbsDelta_Metropolis(float a, float b);
extern void *vaMobyCreateFunc_Metropolis(int oClass, int priority);
extern void mobyRefreshTransformBoundsAndGrid_Metropolis(void *moby);
extern void vaSoundMobyPlayFunc_Metropolis(int soundId, int arg1, void *moby);
extern float vecLength3_Metropolis(const float *v);
extern void vecLimit3Length_Metropolis(float *dst, const float *src, float limit);
extern void playerUpdateSurfBob_Metropolis(unsigned char *p);

extern void *g_weaponLayerClassTable[];   /* 0x246268, one word per slot */
extern unsigned char g_weaponLayerJointMap[]; /* 0x2462c8, one byte per slot */
extern void *g_weaponLayerSeqTable[];     /* 0x26de00 */
extern unsigned char g_weaponLayerBase[]; /* 0x270890 */

#define P_MOVEMENT_MODE   0x1A06
#define P_ASSIST_TIMER    0x03E4
#define P_MOBY            0x2524
#define P_SUBSTRUCT_B     0x2534
#define P_MARKER_A        0x19E4
#define P_CLONE_MOBY      0x13F4
#define P_CLONE_VEC       0x0120
#define P_POSITION        0x00A0
#define P_ROTATION        0x00B0
#define P_LAYER_SLOTS     0x0740
#define P_LAYER_POSE      0x2580
#define P_TWEAKERS        0x0800

extern unsigned char g_obfStoreA[];       /* 0x3b6fe0 */

#define CLONE_OCLASS      1322
#define CLONE_PRIORITY    128
#define STRAFE_STATE      0x10

/* playerUpdateSineMotionBasis3  76 instructions
 * contract : (unsigned char *out, float *phaseA, float *phaseB, float amplitude,
 *             float stepA, float stepB) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The third and largest of the sine-motion family, after the scalar and the
 * two-axis forms. This one rotates two basis vectors rather than writing scalars.
 *
 * ## It builds a rotation, it does not scale
 *
 * `amplitude * sin(phaseA) * sin(phaseB)` becomes the half-angle argument to
 * `quatSineHalfAngle`, and the resulting quaternion rotates the pair at `+0xd0` and
 * `+0xe0` about the axis at `+0xc0`. Then the same again with `cos(phaseB)` about
 * `+0xd0`, rotating `+0xc0` and `+0xe0`.
 *
 * So the two sine terms are **angles**, not displacements, and the function is a
 * two-axis wobble applied to an orthonormal frame. The scalar and vector2 siblings
 * write their sines straight into fields; this one never does.
 *
 * ## The second rotation reuses the first's output as its axis
 *
 * `+0xd0` is rotated by rotation one and then serves as rotation two's axis. So the
 * two are composed, not independent -- swapping them gives a different frame.
 *
 * ## `sin(phaseA)` is computed twice here too
 *
 * Same as in the vector2 form: four trig calls where three would do, because
 * `vaFastSinf` is opaque to the compiler. Reproduced.
 *
 * Both phases advance last, so the frame reflects the incoming angles.
 */
void playerUpdateSineMotionBasis3_Metropolis(unsigned char *out, float *phaseA,
                                             float *phaseB, float amplitude,
                                             float stepA, float stepB)
{
    float quat[4];
    float *axisX = (float *)(out + 0xC0);
    float *axisY = (float *)(out + 0xD0);
    float *axisZ = (float *)(out + 0xE0);
    float a;

    a = vaFastSinf_Metropolis(*phaseA);
    quatSineHalfAngle_Metropolis(quat, axisX,
                                 amplitude * a * vaFastSinf_Metropolis(*phaseB));
    vecRotateByQuatVector_Metropolis(axisY, axisY, quat);
    vecRotateByQuatVector_Metropolis(axisZ, axisZ, quat);

    a = vaFastSinf_Metropolis(*phaseA);
    quatSineHalfAngle_Metropolis(quat, axisY,
                                 amplitude * a * vaFastCosf_Metropolis(*phaseB));
    vecRotateByQuatVector_Metropolis(axisX, axisX, quat);
    vecRotateByQuatVector_Metropolis(axisZ, axisZ, quat);

    *phaseA = angleAddWrapPi_Metropolis(*phaseA, stepA);
    *phaseB = angleAddWrapPi_Metropolis(*phaseB, stepB);
}

/* playerEnsureWeaponEffectAnimLayer  78 instructions
 * contract : (unsigned char *p, int slot, int enable, int a, int b) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the three global tables are named from this use alone
 *
 * Creates a weapon effect animation layer for a slot if it does not already have
 * one, and does nothing at all if it does. Sixteen stores of initialisation, all of
 * them inside the "did not exist" branch.
 *
 * ## The layer is the same struct the moby animation code drives
 *
 * The last call is `mobyAnimLayerAdvanceAndBuildPose(playerMoby, layer)` -- the
 * function reconstructed in the moby cluster, whose layer layout is documented in
 * `semantic/moby/anim_layer_advance.c`. The fields written here line up with it:
 * `+0x38`/`+0x3c` the two pose buffers, `+0x06`/`+0x07` the retarget flags,
 * `+0x20`..`+0x23` the frame/sequence pair, `+0x24` progress.
 *
 * That is a clean confirmation across clusters -- the layer struct was derived
 * entirely from the moby side and this player-side constructor writes exactly those
 * offsets and no others.
 *
 * ## The two pose buffers are 2 KiB apart in the player
 *
 * `slot << 11` plus 11520 and 12544 -- so each slot owns two 1 KiB buffers at
 * `p + 0x2d00 + slot*0x800` and `p + 0x3100 + slot*0x800`. The stride comes from the
 * shift, the offsets from the two `addiu`s, and neither is a round number in the
 * struct.
 *
 * ## The retarget flags are both set from the same argument
 *
 * `+0x06` and `+0x07` both take `enable`. The moby side reads `+0x07` for the current
 * frame's buffer and `+0x06` for the previous one, and seeds `+0x06` from `+0x07`
 * lazily -- so writing both here means the first tick sees them already agreeing and
 * skips that seeding.
 *
 * ## A zero `enable` skips the sequence lookup and the first tick
 *
 * The class-record hop through `g_weaponLayerJointMap` and the tick call are both
 * inside `if (enable)`. So a disabled layer is fully constructed and never advanced,
 * which is what lets it be enabled later without re-running this.
 */
void playerEnsureWeaponEffectAnimLayer_Metropolis(unsigned char *p, int slot,
                                                  int enable, int a, int b)
{
    unsigned char **holder = (unsigned char **)(p + P_LAYER_SLOTS + slot * 4);
    unsigned char *layer;

    if (*holder != 0) {
        return;
    }

    metropolisRecoveredDirectCall_0046b0a0(*(void **)(p + P_MOBY),
                                           g_weaponLayerClassTable[slot],
                                           p + slot * 960 + 9600, 960);
    layer = (unsigned char *)g_weaponLayerClassTable[slot];
    *holder = layer;

    layer[0x23] = (unsigned char)a;
    layer[0x21] = (unsigned char)b;
    *(unsigned char **)(layer + 0x38) = p + (slot << 11) + 11520;
    *(unsigned char **)(layer + 0x3C) = p + (slot << 11) + 12544;
    *(int *)(layer + 0x08) = 0;
    layer[0x32] = 0;
    layer[0x22] = (unsigned char)a;
    layer[0x20] = (unsigned char)b;
    layer[0x06] = (unsigned char)enable;
    layer[0x07] = (unsigned char)enable;
    *(int *)(layer + 0x24) = 0;
    *(int *)(layer + 0x28) = 0;
    *(int *)(layer + 0x2C) = 0;

    if (enable == 0) {
        return;
    }
    *(void **)(layer + 0x18) =
        g_weaponLayerSeqTable[g_weaponLayerBase[
            (int)(long)g_weaponLayerJointMap[slot * 4]]];

    mobyAnimLayerAdvanceAndBuildPose_Metropolis(*(void **)(p + P_MOBY), layer);
}

/* playerOutsideStrafeDirectionTolerance  79 instructions
 * contract : (const unsigned char *p, float tolerance) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * True when the player's facing has drifted further than `tolerance` from the strafe
 * direction. Five gates first, and every one of them returns **0** -- so "cannot
 * tell" and "within tolerance" are the same answer.
 *
 * The gates: a running assist timer at `+0x3e4`, a mode word at `+0x1310` that is not
 * 1, pad ring bits 2 **off**, an equipped weapon of 10, and a decoded primary state
 * marker that is not 0x10.
 *
 * ## The marker is compared against a value, not tested for zero
 *
 * `xori $2, $3, 0x10` then `beqz` -- so only state 0x10 continues. That is the third
 * distinct way this codebase uses the same decoded field: as a value
 * (`playerSetPosRotAndSnapHistory`), as a boolean
 * (`playerResolvePendingWeaponSwitch`), and now as an equality against a specific
 * state.
 *
 * ## The angle is measured two different ways depending on movement-space mode
 *
 * Mode non-zero: `|playerMeasureTransformedVectorYaw(p, p + 0x23c0, 0)|`, an absolute
 * value taken with `abs.s` after the call.
 * Mode zero: `angleAbsDelta(p->+0xb8, p->+0x23b8)`, which does its own wrapping.
 *
 * The two are not interchangeable -- `abs.s` on a yaw does not handle the wrap at
 * pi, so the transformed path can report a large angle for two directions that are
 * nearly the same. Reproduced; nothing here establishes whether the yaw can exceed
 * pi in practice.
 */
int playerOutsideStrafeDirectionTolerance_Metropolis(const unsigned char *p,
                                                     float tolerance)
{
    unsigned char gathered[8];
    const unsigned char *field = p + P_MARKER_A;
    unsigned int marker;
    unsigned int row;
    unsigned int key;
    unsigned int value;
    float angle;
    int i;
    int step;

    if (*(const short *)(p + P_ASSIST_TIMER) != 0) {
        return 0;
    }
    if (*(const int *)(p + 0x1310) != 1) {
        return 0;
    }
    if (vaPadRingBitsOn_Metropolis(40, 2, 0,
                                   *(void *const *)(p + P_SUBSTRUCT_B)) == 0) {
        return 0;
    }
    if (playerGetEquippedWeaponSlot_Metropolis(p) == 10) {
        return 0;
    }

    value = 0;
    marker = *field;
    if (marker != 0) {
        row = ((unsigned int)(field - (const unsigned char *)0) - marker) & 7;
        for (i = 0, step = 0; step < 40; i++, step += 5) {
            gathered[i] = g_obfStoreA[((row + step) & 7) * 255 + marker + 1];
        }
        key = *(unsigned int *)&gathered[0]
              ^ (unsigned int)(field - (const unsigned char *)0);
        value = *(unsigned int *)&gathered[4] ^ key;
    }
    if (value != STRAFE_STATE) {
        return 0;
    }

    if (p[P_MOVEMENT_MODE] != 0) {
        angle = playerMeasureTransformedVectorYaw_Metropolis(
            p, (const float *)(p + 0x23C0), 0);
        angle = (angle < 0.0f) ? -angle : angle;
    } else {
        angle = angleAbsDelta_Metropolis(*(const float *)(p + 0x00B8),
                                         *(const float *)(p + 0x23B8));
    }

    if (angle < tolerance) {
        return 0;
    }
    return 1;
}

/* playerInitTweakers  80 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Seeds eleven tweaker records of 0xb0 bytes from `+0x800` with an id and four
 * fields each. No loop, no table -- eighty straight stores.
 *
 * ## The ids are not in slot order
 *
 * 9, 10, 11, 4, 22, 23, 7, 8, 13, 12, 6 across the eleven slots. So the slot index
 * is not the tweaker kind and a table walk would need the id list anyway.
 *
 * ## Three of the eleven get different defaults
 *
 * Slots 4, 5 and 6 (ids 22, 23, 7) take 0.1 and 0.3 where the others take zero, with
 * every slot's fourth field set to 1.0. The three constants are materialised once at
 * the top and reused throughout, which is why the stores appear in an order unrelated
 * to the offsets.
 *
 * ## One store lands outside the pattern
 *
 * `swc1 $f0, 3996($4)` sits among the slot-6 stores but 3996 belongs to the last
 * record's tail, not to slot 6. The scheduler hoisted it; grouping it with its
 * neighbours by address would move it into a different record.
 */
void playerInitTweakers_Metropolis(unsigned char *p)
{
    static const short ids[11] = { 9, 10, 11, 4, 22, 23, 7, 8, 13, 12, 6 };
    int i;

    for (i = 0; i < 11; i++) {
        unsigned char *t = p + P_TWEAKERS + i * 0xB0;

        *(short *)(t + 0x00) = ids[i];
        *(short *)(t + 0x02) = 0;
        if (i >= 4 && i <= 6) {
            *(float *)(t + 0x04) = 0.1f;
            *(float *)(t + 0x08) = 0.3f;
        } else {
            *(int *)(t + 0x04) = 0;
            *(int *)(t + 0x08) = 0;
        }
        *(float *)(t + 0x0C) = 1.0f;
    }

    *(short *)(p + 0x0F90) = 0;
    *(short *)(p + 0x0F92) = 0;
    *(int *)(p + 0x0F94) = 0;
    *(int *)(p + 0x0F98) = 0;
    *(float *)(p + 0x0F9C) = 1.0f;
}

/* playerUpdateTransientLocalMobyClone  81 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Maintains a ghost copy of the player's moby -- creates it on first call, fades it
 * on every call after.
 *
 * ## The clone pointer is re-read after every single store
 *
 * `+0x13f4` is loaded eleven times in the creation branch, once per field written.
 * Nothing writes it in between. This is the strongest instance of the
 * reload-through-a-pointer pattern in the cluster; the compiler will not cache it at
 * all.
 *
 * ## Creation seeds visibility off and flag 0x800 on
 *
 * `+0x31 = 1`, `+0x30 = 0`, `+0x23 = 0`, `+0x32 = 64`, and bit 11 of `+0x34`.
 * Position and rotation are copied as quadwords from the player, then the transform
 * is refreshed and a sound is played with a **null moby** -- `vaSoundMobyPlayFunc(0,
 * 0, clone)` with both leading arguments zero.
 *
 * ## The fade is an add-and-clamp on a byte, and the clamp is inverted
 *
 * `+0x23 += 5`, then `if ((unsigned)value <= 128) skip; else value = 128`. So the
 * byte rises by five per frame and pins at 128 -- but the test is `sltiu ... 129`
 * against the **unsigned** byte, so a value that has wrapped past 255 would pass the
 * test and keep rising from zero. It cannot wrap here because 128 is reached first;
 * the guard is correct by arithmetic rather than by construction.
 *
 * ## The refresh path copies from the live moby every frame
 *
 * Position at `+0x10` and the quadword at `+0xf0` are re-copied from
 * `p->+0x2524` -- so the clone tracks the player rather than being a snapshot, and
 * the "transient" part is only the fading byte.
 *
 * ## The tail limits a vector to 0.92 of its length
 *
 * `vecLength3(p + 0x120)` multiplied by 0x3f6b851f (0.92) and handed to
 * `vecLimit3Length` on the same vector -- so the limit is relative to the vector's
 * own current length, shrinking it by 8% each frame rather than clamping to a
 * constant.
 */
void playerUpdateTransientLocalMobyClone_Metropolis(unsigned char *p)
{
    unsigned char *clone = *(unsigned char **)(p + P_CLONE_MOBY);
    unsigned char *moby;
    float length;

    if (clone == 0) {
        clone = (unsigned char *)vaMobyCreateFunc_Metropolis(CLONE_OCLASS,
                                                             CLONE_PRIORITY);
        *(unsigned char **)(p + P_CLONE_MOBY) = clone;
        if (clone == 0) {
            return;
        }

        *(long long *)(clone + 0x10) = *(long long *)(p + P_POSITION);
        *(long long *)(clone + 0x18) = *(long long *)(p + P_POSITION + 8);
        clone = *(unsigned char **)(p + P_CLONE_MOBY);
        *(long long *)(clone + 0xF0) = *(long long *)(p + P_ROTATION);
        *(long long *)(clone + 0xF8) = *(long long *)(p + P_ROTATION + 8);
        clone = *(unsigned char **)(p + P_CLONE_MOBY);
        *(short *)(clone + 0x32) = 64;
        clone = *(unsigned char **)(p + P_CLONE_MOBY);
        clone[0x31] = 1;
        clone = *(unsigned char **)(p + P_CLONE_MOBY);
        clone[0x30] = 0;
        clone = *(unsigned char **)(p + P_CLONE_MOBY);
        clone[0x23] = 0;
        clone = *(unsigned char **)(p + P_CLONE_MOBY);
        *(unsigned short *)(clone + 0x34) |= 0x800;

        mobyRefreshTransformBoundsAndGrid_Metropolis(
            *(void **)(p + P_CLONE_MOBY));
        vaSoundMobyPlayFunc_Metropolis(0, 0, *(void **)(p + P_CLONE_MOBY));

        if (*(void **)(p + P_CLONE_MOBY) == 0) {
            return;
        }
    }

    clone = *(unsigned char **)(p + P_CLONE_MOBY);
    clone[0x23] = (unsigned char)(clone[0x23] + 5);
    clone = *(unsigned char **)(p + P_CLONE_MOBY);
    if (clone[0x23] > 128) {
        clone[0x23] = 128;
    }

    moby = *(unsigned char **)(p + P_MOBY);
    clone = *(unsigned char **)(p + P_CLONE_MOBY);
    *(long long *)(clone + 0x10) = *(long long *)(moby + 0x10);
    *(long long *)(clone + 0x18) = *(long long *)(moby + 0x18);
    moby = *(unsigned char **)(p + P_MOBY);
    clone = *(unsigned char **)(p + P_CLONE_MOBY);
    *(long long *)(clone + 0xF0) = *(long long *)(moby + 0xF0);
    *(long long *)(clone + 0xF8) = *(long long *)(moby + 0xF8);

    mobyRefreshTransformBoundsAndGrid_Metropolis(*(void **)(p + P_CLONE_MOBY));

    *(int *)(p + P_CLONE_VEC + 8) = 0;
    length = vecLength3_Metropolis((const float *)(p + P_CLONE_VEC));
    vecLimit3Length_Metropolis((float *)(p + P_CLONE_VEC),
                               (const float *)(p + P_CLONE_VEC),
                               length * 0.92f);

    playerUpdateSurfBob_Metropolis(p);
}
