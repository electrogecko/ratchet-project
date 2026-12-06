/* Moby damage application and motion pulse (Task 13, semantic reconstruction --
 * not linked). */
#include "uya_overlay_types.h"

typedef struct Task13QwordCopy {
    unsigned long long lo;
    unsigned long long hi;
} Task13QwordCopy;

extern void mobyUpdateColorPulse_Metropolis(Moby *m, void *ctx);
extern void mobyColorPulseResetMaskState_Metropolis(Moby *m, void *ctx);
extern int mobyColorPulseMaskAllowsCurrentBit_Metropolis(Moby *m, void *ctx);
extern void mobyStartColorPulse_Metropolis(Moby *m, void *ctx);
extern void *vaMobyGetDamageFunc_Metropolis(Moby *m, int mask, int arg);
extern float mobyEffectQueryStateValue_Metropolis(Moby *m, void *dmg);
extern int vaFastDecTimeShort_Metropolis(void *timer);
extern int vaFastDecTimeInt_Metropolis(void *timer);
extern void mobyUpdateTimedThresholdBits_Metropolis(Moby *m, void *a, void *state);
extern void mobyAccumulatePlayerDamageMeter_Metropolis(Moby *m, int meterIndex,
                                                       float amount);
extern void vecScale_Metropolis(float *dst, const float *src, float k);
extern void mobySetStateAndRememberPrevious_Metropolis(Moby *m, int state, int prev);
extern void mobyUpdateEffectMotionAndDamagePulse_Metropolis(Moby *m, void *ctx);
extern int metropolisRecoveredDirectCall_00480568(Moby *m, void *ctx,
                                                  const float *impulse, int code,
                                                  int arg);

extern int g_mobyDamageTickCounter;   /* 0x2412ac */
extern int g_mobyDamageFrameStamp;    /* %gp_rel -0x6e94 -> 0x1d5a1c */
extern unsigned char *g_mobyPoolBase; /* %gp_rel  0x49c   -> 0x1dcd4c */

/* The health record, `m->pVars[0]`:
 *   +0x00 f  remaining health      +0x04 h  maximum health
 *   +0x06 h  a countdown, ticked by vaFastDecTimeShort
 *   +0x17 b  which player damage meter to credit
 *
 * The damage descriptor returned by `vaMobyGetDamageFunc`:
 *   +0x10 q  impulse, valid only when bit 0 of +0x30 is set
 *   +0x20 w  the attacking moby        +0x28 b  kind; 10 is the special case
 *   +0x2c f  scale                     +0x30 w  flags
 *
 * The damage context (second argument):
 *   +0x07 b  written 0xFF on the pulse-only tail
 *   +0x10 b  state to enter on a kill, 0xFF = none
 *   +0x1a b  cleared whenever a hit is accepted
 *   +0x38 h  bits 0..1 suppress the hit entirely
 *   +0x40 f  height below which the raw record value replaces the queried damage
 *   +0x44 w  tick of the last accepted hit
 *   +0x48 b  owner id, 0xFF = any
 *   +0x58 f  minimum-damage fraction   +0x5c f  heavy-damage fraction
 *   +0x70 h  attacker pool index, -1 = none
 *   +0x75 b  suppresses the friendly-fire exemption
 *   +0x77 b  non-zero suppresses the minimum-damage floor
 *   +0xa8 f  multiplier applied when attacker and target share an oClass
 *   +0xac f  extra multiplier, applied when the third argument is set
 *   +0xb4 w  bit 0 enables the identity filter
 *   +0xb8 w  suppresses the 6211 special case
 *   +0xbc w  a countdown, ticked by vaFastDecTimeInt
 */
#define HEALTH_REMAINING 0x00
#define HEALTH_MAX       0x04
#define HEALTH_TIMER     0x06
#define HEALTH_METER     0x17

#define DMG_IMPULSE      0x10
#define DMG_ATTACKER     0x20
#define DMG_KIND         0x28
#define DMG_SCALE        0x2C
#define DMG_FLAGS        0x30
#define DMG_KIND_SPECIAL 10

#define CTX_PULSE_BYTE   0x07
#define CTX_STATE        0x10
#define CTX_HIT_COUNT    0x1A
#define CTX_SUPPRESS     0x38
#define CTX_HEIGHT       0x40
#define CTX_LAST_TICK    0x44
#define CTX_OWNER        0x48
#define CTX_MIN_FRACTION 0x58
#define CTX_BIG_FRACTION 0x5C
#define CTX_ATTACKER_IX  0x70
#define CTX_NO_EXEMPT    0x75
#define CTX_NO_FLOOR     0x77
#define CTX_SAME_CLASS   0xA8
#define CTX_EXTRA_SCALE  0xAC
#define CTX_FILTER       0xB4
#define CTX_NO_6211      0xB8
#define CTX_COOLDOWN     0xBC

/* Result codes. Zero means the hit was rejected before it counted. */
#define HIT_MINOR   1
#define HIT_MEDIUM  2
#define HIT_HEAVY   3
#define HIT_FATAL   4
#define HIT_FATAL_6619 5
#define HIT_FORCED  6

#define OCLASS_TARGET_6969  6969
#define OCLASS_TARGET_6619  6619
#define OCLASS_ATTACKER_71  71
#define OCLASS_ATTACKER_6211 6211

#define GAP_LONG    300
#define GAP_SHORT   90

/* mobyApplyDamageAndMotionPulse  378 instructions
 * contract : (Moby *m, void *ctx, int useExtraScale, int narrowDamageMask,
 *             int requireDead) -> int, one of the HIT_* codes, or 0 when the hit
 *            did not count
 * confidence: medium -- the control flow is read with confidence, but the context
 *            block has twenty-odd fields and only a handful are pinned by a second
 *            consumer. The field names below are descriptions of use, not of
 *            meaning.
 * matchable : no -- hand-written. One instruction gives it away: the absolute value
 *            at 0x4801f0 is a trapping `neg`, and GCC emits `negu` for every
 *            negation it generates. Three hundred and seventy-seven instructions of
 *            ordinary compiler-shaped code and one that cannot have come from C.
 * risks    : `metropolisRecoveredDirectCall_00480568` is 2436 bytes and unnamed; it
 *            is what actually applies the hit, and its rejection is what makes this
 *            function return early without clearing the context.
 *
 * The damage entry point: decides whether a hit lands, how hard, and what state the
 * target ends up in.
 *
 * ## Five arguments, and the fifth arrives in $t0
 *
 * The EE ABI runs integer arguments through `$a0`..`$a3` and then `$t0`..`$t3`. The
 * fifth is spilled to the stack in the prologue and read once, near the end, as an
 * alternative to the context's cooldown. Anything reading only `$a0`..`$a3` would
 * conclude this takes four.
 *
 * ## Three guards before anything happens, and they share an exit
 *
 * Flag 0x20 in the moby's `+0x34`, a null context, and a null health record all jump
 * to the same instruction -- which is also where the friendly-fire exemption lands.
 * One `return 0` reached four ways.
 *
 * ## The damage descriptor is dropped, not the damage
 *
 * `vaFastDecTimeShort` on the health record's `+0x06` returning zero clears the
 * descriptor pointer while leaving everything downstream running. So an expired
 * timer removes the *attacker* from the calculation -- no same-class multiplier, no
 * attacker-oClass special cases, no attacker index recorded -- but the hit still
 * lands. Reading the clear as "cancel the hit" would be the obvious mistake.
 *
 * ## The same-class multiplier needs the attacker to share an oClass
 *
 * `+0xa8` is applied only when the descriptor names an attacker *and* that
 * attacker's `+0xaa` equals the target's. Both are oClass halfwords. A zero in
 * `+0xa8` skips it, which is why the field can be left unset rather than seeded to
 * 1.0.
 *
 * ## Two independent overrides replace the queried damage with the raw record value
 *
 * `mobyEffectQueryStateValue` supplies the damage, but either the colour-pulse mask
 * allowing the current bit, or the target being below `+0x40`, replaces it with the
 * health record's own `+0x00`. Both also clear the descriptor. The two are written
 * as separate tests with the same body because the second is only reached when the
 * first fails -- an `||` would be equivalent here and is not what the branch shape
 * says.
 *
 * ## The minimum-damage floor is gated on elapsed time, and the threshold is picked
 * by sign
 *
 * `maxHealth * +0x58` is a floor on the damage, applied only when `+0x77` is clear
 * and the tick counter has moved more than a threshold since `+0x44`. The threshold
 * is **300 ticks normally and 90 when that product came out non-positive** -- so a
 * target whose floor computes to zero or less gets re-armed more than three times as
 * often. The elapsed time is taken as an absolute value, which is what lets it
 * survive the counter wrapping.
 *
 * ## The classification ladder, in the order it is actually tested
 *
 *   1. descriptor kind 10 (and, for oClass 6969, positive health) -> HIT_HEAVY,
 *      skipping every test below
 *   2. health already at or below zero                            -> HIT_FATAL
 *   3. damage >= maxHealth * +0x5c                                -> HIT_HEAVY
 *   4. damage >= maxHealth * +0x58                                -> HIT_MEDIUM
 *   5. zero damage, `+0x77` clear, attacker oClass 71             -> HIT_MEDIUM
 *   6. otherwise, a non-zero descriptor scale                     -> HIT_MINOR
 *
 * then two amendments: a dead target of oClass 6619 becomes HIT_FATAL_6619, and an
 * attacker of oClass 6211 (with `+0xb8` clear) forces HIT_MEDIUM, or HIT_FATAL if
 * the target is dead.
 *
 * Finally, when the third argument is set, codes 1..3 collapse to HIT_FORCED while
 * 4 and 5 survive and 0 stays 0. The unsigned `sltu` on `code - 1` is what makes
 * zero fall out of the range rather than into it -- `0 - 1` wraps to the top.
 *
 * ## Friendly fire is exempt unless the context says otherwise
 *
 * Matching `m->+0x95` against `ctx->+0x48` with a code below HIT_FATAL returns 0 --
 * unless `+0x75` is set, in which case the hit proceeds, or `+0x1a` has reached 2,
 * in which case it proceeds as well. So the exemption wears off after two
 * accumulated hits, and `+0x1a` is reset on every accepted one.
 *
 * ## The impulse comes from the descriptor or from the target's own facing
 *
 * With bit 0 of the descriptor's `+0x30` set, the quadword at `+0x10` is copied
 * whole. Otherwise the vector at the moby's `+0xc0` is scaled by **-1** into the
 * buffer and the last two words overwritten with 1.0f and 0x45afdf66. So the
 * fallback pushes the target *backwards* along its own facing, and only the first
 * two components of the negation survive -- the third is immediately replaced.
 *
 * ## Rejection by the applier leaves the context untouched
 *
 * When `metropolisRecoveredDirectCall_00480568` returns zero the function returns
 * the code without stamping `+0x44`, without the state change and without the motion
 * pulse. The classification still happened and is still reported, so a non-zero
 * return does **not** mean the hit was applied.
 */
int mobyApplyDamageAndMotionPulse_Metropolis(Moby *m, void *ctx, int useExtraScale,
                                             int narrowDamageMask, int requireDead)
{
    unsigned char *p = (unsigned char *)m;
    unsigned char *c = (unsigned char *)ctx;
    unsigned char *health;
    unsigned char *thresholds;
    unsigned char *dmg;
    float impulse[4];
    float damage;
    float descriptorScale = 0.0f;
    float floorDamage;
    float minFraction;
    float healthAfter;
    int special = 0;
    int code = 0;
    int gapThreshold;
    int noFloor;
    int proceed;

    if (!(*(unsigned short *)(p + 0x34) & 0x20)) {
        return 0;
    }
    thresholds = *(unsigned char **)(*(unsigned char **)(p + 0x68) + 0x20);
    if (c == 0) {
        return 0;
    }
    health = *(unsigned char **)(*(unsigned char **)(p + 0x68) + 0x00);
    if (health == 0) {
        return 0;
    }

    mobyUpdateColorPulse_Metropolis(m, c);
    mobyColorPulseResetMaskState_Metropolis(m, c);

    dmg = (unsigned char *)vaMobyGetDamageFunc_Metropolis(
        m, narrowDamageMask ? 1 : 0x10000, 0);
    if (vaFastDecTimeShort_Metropolis(health + HEALTH_TIMER) == 0) {
        dmg = 0;   /* the attacker drops out; the hit does not */
    }
    vaFastDecTimeInt_Metropolis(c + CTX_COOLDOWN);

    if (dmg != 0) {
        float scale;

        special = 1;
        descriptorScale = *(float *)(dmg + DMG_SCALE);
        scale = descriptorScale;
        if (dmg[DMG_KIND] != DMG_KIND_SPECIAL) {
            special = 0;
        }
        if (special && *(short *)(p + 0xAA) == OCLASS_TARGET_6969
            && *(float *)(health + HEALTH_REMAINING) <= 0.0f) {
            special = 0;
        }

        if (*(float *)(c + CTX_SAME_CLASS) != 0.0f) {
            unsigned char *attacker = *(unsigned char **)(dmg + DMG_ATTACKER);

            if (attacker != 0
                && *(short *)(p + 0xAA) == *(short *)(attacker + 0xAA)) {
                *(float *)(dmg + DMG_SCALE) =
                    scale * *(float *)(c + CTX_SAME_CLASS);
            }
        }
        if (useExtraScale) {
            *(float *)(dmg + DMG_SCALE) *= *(float *)(c + CTX_EXTRA_SCALE);
        }
    }

    damage = mobyEffectQueryStateValue_Metropolis(m, dmg);
    p[0xA8] = 0xFF;

    if (mobyColorPulseMaskAllowsCurrentBit_Metropolis(m, c) != 0) {
        damage = *(float *)(health + HEALTH_REMAINING);
        dmg = 0;
    } else if (*(float *)(p + 0x18) < *(float *)(c + CTX_HEIGHT)) {
        damage = *(float *)(health + HEALTH_REMAINING);
        dmg = 0;
    }

    if (!special) {
        *(float *)(health + HEALTH_REMAINING) -= damage;
    }
    if (thresholds != 0) {
        mobyUpdateTimedThresholdBits_Metropolis(m, thresholds, health);
    }
    if (damage == 0.0f) {
        return 0;
    }

    mobyAccumulatePlayerDamageMeter_Metropolis(m, health[HEALTH_METER], damage);

    *(short *)(c + CTX_ATTACKER_IX) = -1;
    if (dmg != 0) {
        unsigned char *attacker = *(unsigned char **)(dmg + DMG_ATTACKER);

        if (attacker != 0) {
            *(short *)(c + CTX_ATTACKER_IX) =
                (short)((attacker - g_mobyPoolBase) >> 8);
        }
    }

    minFraction = *(float *)(c + CTX_MIN_FRACTION);
    floorDamage = (float)*(short *)(health + HEALTH_MAX) * minFraction;
    gapThreshold = (floorDamage <= 0.0f) ? GAP_SHORT : GAP_LONG;

    noFloor = c[CTX_NO_FLOOR];
    if (noFloor == 0) {
        int elapsed = g_mobyDamageTickCounter - *(int *)(c + CTX_LAST_TICK);

        if (elapsed <= 0) {
            elapsed = -elapsed;    /* trapping `neg`; see the matchable note */
        }
        if (gapThreshold < elapsed && damage < floorDamage) {
            damage = floorDamage;
        }
    }

    if (special) {
        code = HIT_HEAVY;
    } else {
        healthAfter = *(float *)(health + HEALTH_REMAINING);

        if (healthAfter <= 0.0f) {
            code = HIT_FATAL;
        } else {
            float maxHealth = (float)*(short *)(health + HEALTH_MAX);

            if (maxHealth * *(float *)(c + CTX_BIG_FRACTION) <= damage) {
                code = HIT_HEAVY;
            } else if (maxHealth * minFraction <= damage) {
                code = HIT_MEDIUM;
            } else {
                unsigned char *attacker =
                    dmg ? *(unsigned char **)(dmg + DMG_ATTACKER) : 0;

                if (damage != 0.0f && noFloor == 0 && attacker != 0
                    && *(short *)(attacker + 0xAA) == OCLASS_ATTACKER_71) {
                    code = HIT_MEDIUM;
                } else if (descriptorScale != 0.0f) {
                    code = HIT_MINOR;
                }
            }
        }

        if (healthAfter <= 0.0f && *(short *)(p + 0xAA) == OCLASS_TARGET_6619) {
            code = HIT_FATAL_6619;
        }

        if (dmg != 0) {
            unsigned char *attacker = *(unsigned char **)(dmg + DMG_ATTACKER);

            if (attacker != 0
                && *(short *)(attacker + 0xAA) == OCLASS_ATTACKER_6211
                && *(int *)(c + CTX_NO_6211) == 0) {
                code = (healthAfter <= 0.0f) ? HIT_FATAL : HIT_MEDIUM;
            }
        }

        if (useExtraScale && (unsigned int)(code - 1) <= 2u) {
            code = HIT_FORCED;
        }
    }

    if (code == 0) {
        return 0;
    }
    if (*(unsigned short *)(c + CTX_SUPPRESS) & 3) {
        return 0;
    }

    if (p[0x95] == c[CTX_OWNER] && code < HIT_FATAL) {
        if (c[CTX_NO_EXEMPT] != 0) {
            return 0;
        }
        if ((unsigned int)c[CTX_HIT_COUNT] < 2u) {
            return 0;
        }
    }

    if (dmg != 0 && (*(int *)(dmg + DMG_FLAGS) & 1)) {
        *(Task13QwordCopy *)impulse =
            *(const Task13QwordCopy *)(dmg + DMG_IMPULSE);
    } else {
        vecScale_Metropolis(impulse, (const float *)(p + 0xC0), -1.0f);
        impulse[2] = 1.0f;
        *(unsigned int *)&impulse[3] = 0x45AFDF66u;
    }

    proceed = 1;
    if (*(int *)(c + CTX_FILTER) & 1) {
        int idMatches = 1;

        if (c[CTX_STATE] != 0xFF && p[0x20] != c[CTX_STATE]) {
            idMatches = 0;
        }
        if (idMatches && c[CTX_OWNER] != 0xFF && p[0x95] != c[CTX_OWNER]) {
            idMatches = 0;
        }
        if (idMatches && code != HIT_FATAL) {
            proceed = 0;
        }
    }

    if (*(int *)(c + CTX_COOLDOWN) != 0 || requireDead != 0) {
        if (!(*(float *)(health + HEALTH_REMAINING) <= 0.0f)) {
            goto pulse_only;
        }
    }
    if (!proceed) {
        goto pulse_only;
    }

    if (metropolisRecoveredDirectCall_00480568(m, c, impulse, code, -1) == 0) {
        return code;
    }

    *(int *)(c + CTX_LAST_TICK) = g_mobyDamageFrameStamp;

    if (c[CTX_OWNER] != 0xFF && c[CTX_OWNER] != 0) {
        mobySetStateAndRememberPrevious_Metropolis(m, c[CTX_STATE], c[CTX_OWNER]);
        c[CTX_HIT_COUNT] = 0;
    } else {
        if (c[CTX_STATE] != 0xFF) {
            if (c[CTX_STATE] != 0) {
                mobySetStateAndRememberPrevious_Metropolis(m, c[CTX_STATE], -1);
            }
        }
        c[CTX_HIT_COUNT] = 0;
    }
    mobyUpdateEffectMotionAndDamagePulse_Metropolis(m, c);
    return code;

pulse_only:
    c[CTX_PULSE_BYTE] = 0xFF;
    mobyStartColorPulse_Metropolis(m, c);
    return code;
}
