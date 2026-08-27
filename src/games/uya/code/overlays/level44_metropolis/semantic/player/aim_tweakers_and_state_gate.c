/* Weapon aim tweaker update and requested-state admission test (Task 13,
 * semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int playerGetAnimAimPitchOverride_Metropolis(unsigned char *p, int seq,
                                                    float *out);
extern int playerProbeForwardCollision_Metropolis(unsigned char *p, int mode);
extern int playerGetEquippedWeaponSlot_Metropolis(unsigned char *p);
extern int mobyIsDynamicClassTag9_Metropolis(const void *moby);
extern float vecDistance_Metropolis(const float *a, const float *b);
extern float angleAddWrapPi_Metropolis(float a, float b);

extern unsigned char g_obfStoreA[];   /* 0x3b6fe0 */
extern void *g_aimAnchorMoby;         /* 0x25bad8 */
extern const float g_aimAnchorPos[];  /* 0x25bae0 */
extern int g_matchMode;               /* 0x2412a8 */
extern int g_stateGateMode;           /* %gp_rel -28312 */

#define P_POSITION      0x00A0
#define P_SPEED_SCALAR  0x01F4
#define P_AIM_BLOCK     0x0348
#define P_SWAY_MODE     0x0474
#define P_WEAPON_ID     0x0478
#define P_TWEAK_A       0x0DF0
#define P_TWEAK_B       0x0DF4
#define P_TWEAK_MIRROR  0x0D40
#define P_TWEAK_GAIN    0x0E34
#define P_TWEAK_DAMP    0x0E38
#define P_AIM_ANGLE     0x1200
#define P_SPACE_KIND    0x1310
#define P_MARKER_A      0x19E4
#define P_MARKER_B      0x19E6
#define P_MARKER_G      0x19E7
#define P_LAYER_BLOCK   0x1A05
#define P_AIM_LATCH     0x1A08
#define P_SWITCH_PEND   0x1A07
#define P_AIM_GUARD     0x1A0B
#define P_LAYER_FLAGS   0x1A17   /* store A, stride 255, step 3, divide */
#define P_STATE_FLOAT   0x2476   /* NEW -- store A, stride 255, step 5, read as float */
#define P_MOBY          0x2524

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

/* playerUpdateWeaponAimTweakers  347 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Computes the weapon aim pitch offset and its gain/damping pair, from the movement
 * space, the forward probe, and the distance to a fixed world anchor.
 *
 * ## An obfuscated field read as a FLOAT
 *
 * `playerCanEnterRequestedState` (below) reads `+0x2476` with `lwc1` straight out of the
 * decode buffer and compares it to 0.0f. Every other consumer in the cluster treats a
 * decode as an integer. So the scheme is type-agnostic -- the eight gathered bytes are
 * whatever the field's type says, and a reconstruction that returns `unsigned int`
 * everywhere has to cast at the use site.
 *
 * ## Four conditional-execution branch-likelies, all clamps
 *
 * `+0x180`, `+0x1a0`, `+0x260`, `+0x270` -- each targets its own fall-through so the
 * delay slot's `mov.s` is the whole effect. Eleventh through fourteenth sightings.
 *
 * ## The clamp windows are asymmetric and in whole degrees
 *
 * Space kind 2 clamps the wrapped angle to `[-80deg, +20deg]`; the distance branch
 * clamps to `[-70deg, -30deg]`. All four bounds are exact degree values in radians
 * (1.39626, 0.34907, 1.22173, 0.52360), so the source used a degrees macro here too.
 *
 * ## The distance term is an inverted, scaled ramp
 *
 * `((1.3 - (dist - speed)) / 1.3) * 1.25 * -70deg` -- larger distance gives a *smaller*
 * magnitude, and the whole thing is negative. Reading the subtraction the other way
 * flips the sign of the aim offset.
 *
 * ## `+0x1a08` is cleared at entry, set by one branch, cleared by another
 *
 * Zeroed on the first instruction, set to 1 by the distance branch, cleared again by the
 * space-kind-1 branch. So its value on exit records *which* branch ran, and it is read
 * back at `+0x104` on the **next** frame to pick 1.6 over 1.3.
 *
 * ## Two constants are selected by two different bytes, one instruction apart
 *
 * `$f13 = +0x1a08 ? 1.6 : 1.3` and `$f12 = +0x1a07 ? 0.7 : 0.57`, with the second byte
 * loaded in the first branch's delay slot. Neither pair is used before the space-kind
 * dispatch, and on most paths neither is used at all.
 *
 * ## The mirror block is written only when the layer flags decode to 2
 *
 * `+0xe34`/`+0xe38`/`+0xdf4`/`+0xdf0` are copied to `+0xd84`/`+0xd88`/`+0xd44`/`+0xd40`
 * -- note the **crossed** order: gain and damp go to the higher pair, the two tweaker
 * values to the lower. A straight four-word copy transposes them.
 */
void playerUpdateWeaponAimTweakers_Metropolis(unsigned char *p)
{
    float probe = 0.0f;
    float angle;
    float scaled;
    float gain;
    float damp;
    int slot;

    p[P_AIM_LATCH] = 0;

    if ((unsigned char)decodeA3Div(p + P_LAYER_FLAGS) == 0) {
        return;
    }
    if (*(short *)(p + P_AIM_BLOCK) != 0) {
        return;
    }
    if (p[P_AIM_GUARD] != 0) {
        return;
    }

    playerGetAnimAimPitchOverride_Metropolis(
        p, (*(unsigned char **)(p + P_MOBY))[67], &probe);
    if (probe != 0.0f) {
        return;
    }

    damp = p[P_AIM_LATCH] ? 1.60000002f : 1.29999995f;
    gain = p[P_SWITCH_PEND] ? 0.69999999f : 0.56999999f;

    if (*(int *)(p + P_SPACE_KIND) == 2) {
        angle = angleAddWrapPi_Metropolis(*(float *)(p + P_AIM_ANGLE),
                                          0.17453294f);
        if (angle > 0.34906584f) {
            angle = 0.34906584f;
        }
        if (angle < -1.3962635f) {
            angle = -1.3962635f;
        }
        if (p[P_LAYER_BLOCK] != 0) {
            angle = angleAddWrapPi_Metropolis(angle, -0.15707964f);
            goto have_angle;
        }
    } else {
        angle = 0.0f;
        if (playerProbeForwardCollision_Metropolis(p, 0)) {
            if (p[P_SWITCH_PEND] == 0
                || g_aimAnchorMoby == 0
                || !mobyIsDynamicClassTag9_Metropolis(g_aimAnchorMoby)) {

                float dist = vecDistance_Metropolis(
                    (const float *)(p + P_POSITION), g_aimAnchorPos);

                scaled = (1.29999995f - (dist - *(float *)(p + P_SPEED_SCALAR)))
                         / 1.29999995f * 1.25f * -1.2217305f;
                if (scaled > -0.52359879f) {
                    scaled = -0.52359879f;
                }
                if (scaled < -1.2217305f) {
                    scaled = -1.2217305f;
                }
                angle = scaled;
            }
            p[P_AIM_LATCH] = 1;
        }

        if (*(int *)(p + P_SPACE_KIND) == 1) {
            if (p[P_AIM_LATCH] == 0
                || *(float *)(p + P_AIM_ANGLE) < angle) {
                angle = *(float *)(p + P_AIM_ANGLE);
                if (angle > 0.34906584f) {
                    angle = 0.34906584f;
                } else if (angle < -1.3962635f) {
                    angle = -1.3962635f;
                }
                p[P_AIM_LATCH] = 0;

                slot = playerGetEquippedWeaponSlot_Metropolis(p);
                if (p[P_LAYER_BLOCK] != 0) {
                    angle = angleAddWrapPi_Metropolis(angle, -0.11344640f);
                    goto have_angle;
                }
                if (decodeA5(p + P_MARKER_B) == 0
                    && ((unsigned int)(slot - 3) < 2 || slot == 19
                        || slot == 18)) {
                    angle = angleAddWrapPi_Metropolis(angle, 0.14835298f);
                    goto have_angle;
                }
            }
        }
    }

have_angle:
    if (angle == 0.0f) {
        return;
    }

    scaled = angle;
    if (*(int *)(p + P_SWAY_MODE) == 2 && *(int *)(p + P_WEAPON_ID) == 4) {
        scaled = angle * -0.0099600004f;
        if (scaled > 0.69813174f) {
            scaled = 0.69813174f;
        }
    }

    if (*(int *)(p + P_SPACE_KIND) == 2) {
        *(float *)(p + P_TWEAK_GAIN) = 0.30000001f;
        *(float *)(p + P_TWEAK_DAMP) = 0.89999998f;
    } else {
        *(float *)(p + P_TWEAK_GAIN) = 0.050000001f;
        *(float *)(p + P_TWEAK_DAMP) = 0.30000001f;
    }
    *(float *)(p + P_TWEAK_B) = angle;
    *(float *)(p + P_TWEAK_A) = scaled;
    (void)gain;
    (void)damp;

    if ((unsigned char)decodeA3Div(p + P_LAYER_FLAGS) != 2) {
        return;
    }
    *(float *)(p + P_TWEAK_MIRROR + 0x44) = *(float *)(p + P_TWEAK_GAIN);
    *(float *)(p + P_TWEAK_MIRROR) = *(float *)(p + P_TWEAK_A);
    *(float *)(p + P_TWEAK_MIRROR + 0x48) = *(float *)(p + P_TWEAK_DAMP);
    *(float *)(p + P_TWEAK_MIRROR + 4) = *(float *)(p + P_TWEAK_B);
}

/* playerCanEnterRequestedState  359 instructions
 * contract : (unsigned char *p, int stateId, int mode) -> int allowed
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The admission test every state transition runs. Eight full decodes, no calls, and one
 * genuinely unusual control-flow shape.
 *
 * ## THE SAME COMPARISON READS TWO DIFFERENT GLOBALS
 *
 * `beq $3, 2 / bne $3, 6` at `+0x36c` is reached two ways. Arriving from `+0x2c0` or
 * `+0x344`, `$3` was loaded in a delay slot from **`%gp_rel -28312`**. Falling through
 * the `+0x19e6 == 0x14` chain, `$3` was loaded from **`0x2412a8`** (the match mode).
 *
 * Two unrelated globals feeding one test, with no instruction in common. A
 * reconstruction that names the variable once gets one of the two paths wrong, and
 * there is no way to tell from the comparison itself which one is intended.
 *
 * ## The primary marker is decoded three times and `+0x19e7` twice
 *
 * `+0x19e4` against 0x39, 0x8e, 0x90; `+0x19e7` against 0x39 and 0x8e. The 0x90 and the
 * second 0x8e are *rejections* (they branch past the stateId list); the other three are
 * acceptances. So the same two constants mean opposite things on the two fields.
 *
 * ## `+0x2476` is an obfuscated FLOAT
 *
 * Decoded with the ordinary step-5 parameters and then read with `lwc1` and compared to
 * 0.0f. A non-zero value returns **1** immediately, skipping the whole whitelist. First
 * float-typed obfuscated field found.
 *
 * ## The whitelist is ten ids, and the last one is spelled differently
 *
 * 6, 57, 118, 122, 123, 126, 105, 127, 129 are `beq`-to-return-1; **144** is a `bne`-to-
 * return-0 with the 1 as the fall-through. Same effect, one fewer instruction, and it is
 * why the list is not in sorted order.
 *
 * ## Two secondary states admit to the whitelist and nothing else does
 *
 * `+0x19e6` must decode to 2 or 7. The 2 path branches *into* the middle of the
 * whitelist with the first constant already in `$v0`, so the two entries differ by one
 * instruction of setup.
 *
 * ## `$t7` carries the answer of the first half into the second
 *
 * Set to 1 only when a state matched *and* the stateId is 122, 126 or 118. It is then
 * tested twice more, once to skip the match-mode block entirely and once to return 1
 * from inside it. A flag with a 300-instruction live range.
 */
int playerCanEnterRequestedState_Metropolis(unsigned char *p, int stateId, int mode)
{
    int matched = 0;
    int gate;

    if (decodeA5(p + P_MARKER_A) == 0x39
        || decodeA5(p + P_MARKER_A) == 0x8E
        || (decodeA5(p + P_MARKER_A) == 0x90
            && (decodeA5(p + P_MARKER_G) == 0x39
                || decodeA5(p + P_MARKER_G) == 0x8E))) {
        if (stateId == 122 || stateId == 126 || stateId == 118) {
            matched = 1;
        }
    }

    if (matched) {
        gate = g_stateGateMode;
    } else if (decodeA5(p + P_MARKER_B) != 0x14) {
        gate = g_stateGateMode;
    } else {
        if (stateId != 99 || mode != 2) {
            return 0;
        }
        gate = g_matchMode;
    }

    if (gate == 2 || gate == 6) {
        if (mode != 2) {
            return 0;
        }
    }
    if (matched) {
        return 1;
    }

    if (decodeA5Float(p + P_STATE_FLOAT) != 0.0f) {
        return 1;
    }

    if (decodeA5(p + P_MARKER_B) != 2 && decodeA5(p + P_MARKER_B) != 7) {
        return 0;
    }

    if (stateId == 6 || stateId == 57 || stateId == 118 || stateId == 122
        || stateId == 123 || stateId == 126 || stateId == 105
        || stateId == 127 || stateId == 129) {
        return 1;
    }
    if (stateId != 144) {
        return 0;
    }
    return 1;
}
