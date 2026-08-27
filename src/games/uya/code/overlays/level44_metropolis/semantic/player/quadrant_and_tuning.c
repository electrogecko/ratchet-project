/* Player movement quadrant, gun-turn tuning and respawn reset (Task 13, semantic
 * reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void vaMobyDeleteFunc_Metropolis(void *moby);
extern int vaPadRingBitsOn_Metropolis(int mask, int a, int b, void *pad);
extern int playerGetEquippedWeaponSlot_Metropolis(const unsigned char *p);
extern void playerRefreshIdealThrustFromPad_Metropolis(unsigned char *p, int arg,
                                                       float scale);
extern float playerMeasureTransformedVectorYaw_Metropolis(const unsigned char *p,
                                                          const float *v,
                                                          void *ctx);
extern float angleSubWrapPi_Metropolis(float a, float b);
extern float angleAbsDelta_Metropolis(float a, float b);
extern void playerTurnTowardIdealThrust_Metropolis(unsigned char *p, int arg,
                                                   float a, float b, float c);

extern unsigned char g_obfStoreA[];   /* 0x3b6fe0 */
extern int g_obfSalt;                 /* 0x248048 */

#define OBF_MODULUS 510

#define P_ASSIST_TIMER   0x03E4
#define P_QUADRANT_MODE  0x03E7
#define P_FACING         0x00B8
#define P_THRUST_MUL     0x2468
#define P_THRUST_VEC     0x0FC0
#define P_THRUST_YAW     0x0FD0
#define P_MOVEMENT_MODE  0x1A06
#define P_SWITCH_PENDING 0x1A07
#define P_GUN_TURN_FLAG  0x142F
#define P_MARKER_A       0x19E4
#define P_RESPAWN_MARKER 0x0313
#define P_CLONE_MOBY     0x13F4
#define P_FP_MODE        0x1310
#define P_SUBSTRUCT_B    0x2534
#define P_SLOT_KIND      0x0474
#define P_SLOT_WEAPON_ID 0x0478

#define STATE_STRAFE 0x10

#define QUADRANT_FORWARD 2
#define QUADRANT_BACK    3
#define QUADRANT_LEFT    1
#define QUADRANT_RIGHT   0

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

/* playerResolveMovementInputQuadrant  128 instructions
 * contract : (unsigned char *p) -> int, 0..3
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Classifies the movement input into four quadrants. Five gates return the default
 * before anything is measured.
 *
 * ## The default is 2, and 2 is also a real answer
 *
 * `$s1` is seeded to 2 at entry and every early exit returns it. It is also what the
 * measured path returns when none of the three angle tests fires. So a caller cannot
 * distinguish "forward" from "not classified", and the value 2 covers both -- which
 * is coherent, because the fourth quadrant is exactly the one the three tests do not
 * name.
 *
 * ## `+0x3e7` short-circuits the whole measurement
 *
 * Non-zero values map straight to an answer: 3 gives 3, 2 gives 2, anything else
 * gives 1. Only zero reaches the trigonometry. So the field is a forced-quadrant
 * override, and the `xori`/`movz` pair that distinguishes 2 from "anything else"
 * makes the default 1 rather than 2 -- the opposite of the function's own default.
 *
 * ## Three tests against pi, -pi/2 and +pi/2, in that order
 *
 * Each is `angleAbsDelta(yaw, target) < pi/2`. Near pi is 3, near -pi/2 is 1, near
 * +pi/2 is **0**, and the fall-through is 2. Note the third test's polarity is
 * inverted relative to the first two: `bc1f` skips to the epilogue returning 2 while
 * the taken side sets 0. Reading all three as the same shape gives +pi/2 the value 2
 * and loses quadrant 0 entirely.
 *
 * ## The yaw is measured two ways by movement-space mode
 *
 * Non-zero mode transforms the thrust vector at `+0xfc0`; zero mode takes
 * `angleSubWrapPi(+0xfd0, +0xb8)` -- the ideal-thrust yaw minus the facing. The
 * transformed path's `abs.s` versus the other's wrapping subtraction is the same
 * asymmetry `playerOutsideStrafeDirectionTolerance` shows.
 */
int playerResolveMovementInputQuadrant_Metropolis(unsigned char *p)
{
    float yaw;
    int forced;

    if (*(short *)(p + P_ASSIST_TIMER) != 0) {
        return QUADRANT_FORWARD;
    }
    if (*(int *)(p + P_FP_MODE) != 1) {
        return QUADRANT_FORWARD;
    }
    if (vaPadRingBitsOn_Metropolis(40, 2, 0,
                                   *(void **)(p + P_SUBSTRUCT_B)) == 0) {
        return QUADRANT_FORWARD;
    }
    if (playerGetEquippedWeaponSlot_Metropolis(p) == 10) {
        return QUADRANT_FORWARD;
    }
    if (decodeA5(p + P_MARKER_A) != STATE_STRAFE) {
        return QUADRANT_FORWARD;
    }

    forced = p[P_QUADRANT_MODE];
    if (forced != 0) {
        if (forced == 3) {
            return QUADRANT_BACK;
        }
        return (forced == 2) ? QUADRANT_FORWARD : QUADRANT_LEFT;
    }

    playerRefreshIdealThrustFromPad_Metropolis(p, 0, 1.0f);

    if (p[P_MOVEMENT_MODE] != 0) {
        yaw = playerMeasureTransformedVectorYaw_Metropolis(
            p, (const float *)(p + P_THRUST_VEC), 0);
    } else {
        yaw = angleSubWrapPi_Metropolis(*(float *)(p + P_THRUST_YAW),
                                        *(float *)(p + P_FACING));
    }

    if (angleAbsDelta_Metropolis(yaw, 3.14159274f) < 1.57079637f) {
        return QUADRANT_BACK;
    }
    if (angleAbsDelta_Metropolis(yaw, -1.57079637f) < 1.57079637f) {
        return QUADRANT_LEFT;
    }
    if (angleAbsDelta_Metropolis(yaw, 1.57079637f) < 1.57079637f) {
        return QUADRANT_RIGHT;
    }
    return QUADRANT_FORWARD;
}

/* playerGunTurnWalk  126 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Chooses three spring parameters and hands them to `playerTurnTowardIdealThrust`.
 * The whole function is parameter selection; there is exactly one call.
 *
 * ## `+0x2468 == 1.0` is a fast path, not a special case
 *
 * When the thrust multiplier is exactly 1.0 the first two parameters take their
 * upper limits directly (0.022 and 0.0932) rather than being computed and clamped.
 * Two `c.eq.s` against 1.0, one for each parameter, testing the same field -- so the
 * compiler evaluated the condition twice rather than sharing it.
 *
 * ## Both computed parameters are clamped at both ends
 *
 * `mul * 0.02` clamped to [0.00999, 0.022]; `mul * 0.064` clamped to [0.032,
 * 0.0932]. The upper bounds are exactly what the fast path uses, so the 1.0 case is
 * the top of both ranges and the arithmetic would have produced them anyway. The
 * fast path saves two multiplies and four comparisons, not a different answer.
 *
 * ## Four parameter sets, selected by a chain that is mostly one weapon
 *
 * | condition | parameters |
 * |---|---|
 * | `+0x142f` set | 0.035, 0.27, 0.195 |
 * | weapon 1 or 9, switch pending, `+0x142f` clear, `mul > 0.95` | 0.017, 0.18, 0.145 |
 * | same but `mul <= 0.95` | `mul*0.00899`, 0.15, `mul*0.0785` |
 * | otherwise | the clamped pair above, with 0.27 |
 *
 * The `+0x142f` test appears **twice** -- once to pick the first row and again inside
 * the weapon chain, where it cannot fail because the first test already sent that
 * case elsewhere. Reproduced; it is a redundant guard, not a different condition.
 *
 * ## The middle parameter is 0.27 unless a special path replaces it
 *
 * `$f13` is set once early and only the two weapon rows change it. So of the three
 * springs, the middle one is nearly constant and the outer two carry the tuning.
 */
void playerGunTurnWalk_Metropolis(unsigned char *p)
{
    float mul = *(float *)(p + P_THRUST_MUL);
    float a;
    float b = 0.27f;
    float c;
    int flag;
    int weapon;

    if (mul == 1.0f) {
        a = 0.022f;
    } else {
        a = mul * 0.02f;
        if (0.022f < a) {
            a = 0.022f;
        }
        if (a < 0.00999f) {
            a = 0.00999f;
        }
    }

    if (mul == 1.0f) {
        c = 0.0932f;
    } else {
        c = mul * 0.064f;
        if (0.0932f < c) {
            c = 0.0932f;
        }
        if (c < 0.032f) {
            c = 0.032f;
        }
    }

    flag = p[P_GUN_TURN_FLAG];
    if (flag != 0) {
        a = 0.035f;
        c = 0.195f;
        playerTurnTowardIdealThrust_Metropolis(p, 0, a, b, c);
        return;
    }

    weapon = -1;
    if (*(int *)(p + P_SLOT_KIND) == 2) {
        weapon = *(int *)(p + P_SLOT_WEAPON_ID);
    }
    if ((weapon == 1 || weapon == 9)
        && p[P_SWITCH_PENDING] != 0 && flag == 0) {
        if (0.95f < mul) {
            a = 0.017f;
            b = 0.18f;
            c = 0.145f;
        } else {
            a = mul * 0.00899f;
            b = 0.15f;
            c = mul * 0.0785f;
        }
    }

    playerTurnTowardIdealThrust_Metropolis(p, 0, a, b, c);
}

/* playerResetRespawnMovementTuning  126 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Deletes the transient clone, clears an obfuscated flag, and restores five movement
 * tuning floats. **The second writer in the obfuscated-field family**, and it writes
 * differently from the first.
 *
 * ## Clearing the flag re-keys the field
 *
 * The flag at `+0x313` is decoded (store A, stride 255, step 3, divide layer) and its
 * **low halfword** tested. If set, the marker is re-issued through the same
 * increment-and-swap `playerInitializeLocalRuntimeState` uses, a fresh key is drawn
 * from `store[((address * salt) % 510) * 4]`, and the field is re-encoded.
 *
 * So clearing is not a store of zero -- it is a full re-encode with a new marker. The
 * scattered bytes move, which is presumably the point: a flag that always cleared to
 * the same eight bytes would be trivially findable.
 *
 * ## The value written is zero, arrived at the long way
 *
 * `(q & 0xffff0000)` is loaded, shifted left 16 (discarding it entirely), ORed with
 * `(q & 0xffff0000) & 0xffff` (also zero) -- so the encoded value is 0. The
 * duplicate-low-into-high shape is the encoder's general form for halfword-valued
 * fields; here both halves come out empty. Reproduced as written, because the
 * arithmetic is what identifies the general encoder.
 *
 * ## The scatter uses step 3, matching this field's decoder
 *
 * The first writer scatters with step 5 for the state marker. This one uses 3,
 * matching the step its own consumers decode with. So the writer is parameterised
 * per field exactly as the readers are -- which was inferred from the readers and is
 * now confirmed from the other side.
 *
 * ## The five tuning floats are the same set `playerInitializeLocalRuntimeState`
 * writes
 *
 * 0.8, 0.7 at `+0x1e0`/`+0x1e4`, 0.8, 0.7 at `+0x1e8`/`+0x1ec`, 0.45 at `+0x1f4` --
 * identical constants and offsets. So respawn restores exactly the initial tuning,
 * and the two functions must stay in step.
 */
void playerResetRespawnMovementTuning_Metropolis(unsigned char *p)
{
    unsigned char *field = p + P_RESPAWN_MARKER;
    unsigned char buf[8];
    unsigned int marker;
    unsigned int row;
    unsigned int key;
    unsigned int value;
    unsigned int hi;
    int i;
    int step;

    if (*(void **)(p + P_CLONE_MOBY) != 0) {
        vaMobyDeleteFunc_Metropolis(*(void **)(p + P_CLONE_MOBY));
        *(int *)(p + P_CLONE_MOBY) = 0;
    }

    value = 0;
    marker = *field;
    if (marker != 0) {
        row = ((unsigned int)(field - (unsigned char *)0) - marker) & 7;
        for (i = 0, step = 0; step < 24; i++, step += 3) {
            buf[i] = g_obfStoreA[((row + step) & 7) * 255 + marker + 1];
        }
        key = *(unsigned int *)&buf[0]
              ^ (unsigned int)(field - (unsigned char *)0);
        value = *(unsigned int *)&buf[4] ^ key;
        hi = value >> 16;
        value = hi / (((value ^ hi) << 16) + 1);
    }

    if ((unsigned short)value != 0) {
        unsigned int encoded;

        if (*field == 0) {
            g_obfStoreA[0] = (unsigned char)(g_obfStoreA[0] + 1);
            *field = g_obfStoreA[0];
        } else {
            unsigned char held = *field;

            *field = g_obfStoreA[1];
            g_obfStoreA[1] = held;
        }

        value &= 0xFFFF0000u;                 /* low halfword cleared */
        encoded = (value & 0xFFFFu) | (value << 16);   /* both halves: zero */

        marker = *field;
        key = *(unsigned int *)(g_obfStoreA
                                + (((unsigned int)(field - (unsigned char *)0)
                                    * (unsigned int)g_obfSalt) % OBF_MODULUS) * 4);
        *(unsigned int *)&buf[4] = encoded ^ key;
        *(unsigned int *)&buf[0] =
            (unsigned int)(field - (unsigned char *)0) ^ key;

        row = ((unsigned int)(field - (unsigned char *)0) - marker) & 7;
        for (i = 0, step = 0; step < 24; i++, step += 3) {
            g_obfStoreA[((row + step) & 7) * 255 + marker + 1] = buf[i];
        }
    }

    *(float *)(p + 0x01EC) = 0.7f;
    *(float *)(p + 0x01F4) = 0.45f;
    *(float *)(p + 0x01E8) = 0.8f;
    *(float *)(p + 0x01E0) = 0.8f;
    *(float *)(p + 0x01E4) = 0.7f;
}
