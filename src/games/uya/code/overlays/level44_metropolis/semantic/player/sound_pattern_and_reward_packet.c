/* Sound pattern-group tick and weapon reward packet application (Task 13,
 * semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern float vaFastCosf_Metropolis(float a);
extern void vaGiveWeaponUpgradeFunc_Metropolis(unsigned char *field, int weaponId);

extern unsigned char g_obfStoreB[];   /* 0x3a1200 -- stride 209, mod 418 */
extern unsigned char g_obfStoreE[];   /* 0x3b9b40 -- stride 129, mod 258 */
extern unsigned int g_obfSalt;        /* 0x248048 */
extern unsigned char *g_playerRoster[]; /* 0x2496a0 */
extern unsigned char g_soundPatterns[]; /* 0x249a80, 8 x 16 bytes per group */

#define P_UPGRADE_MARKER 0x1A41   /* store B, stride 209, step 3, divide */
#define P_REWARD_MASK    0x1A40
#define P_REWARD_COUNT   0x1A62   /* one obfuscated byte per weapon, store E */
#define P_HIT_FILTER     0x2548

#define REWARD_GRANT_AT 3

static unsigned int decodeDiv(const unsigned char *store, int stride,
                              const unsigned char *field)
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
        buf[i] = store[((row + step) & 7) * stride + marker + 1];
    }
    key = *(unsigned int *)&buf[0]
          ^ (unsigned int)(field - (const unsigned char *)0);
    value = *(unsigned int *)&buf[4] ^ key;
    hi = value >> 16;
    return hi / (((value ^ hi) << 16) + 1);
}

#define decodeB3Div(f) decodeDiv(g_obfStoreB, 209, (f))
#define decodeE3Div(f) decodeDiv(g_obfStoreE, 129, (f))

/* Pattern entry layout, 16 bytes:
 *   +0  b  curve mode, 0 = inactive (doubles as the jump-table index)
 *   +1  b  hold: non-zero suspends the expiry countdown
 *   +2  b  channel (0 or 1)
 *   +3  b  route: 0 -> the output array, non-zero -> the weight array
 *   +4  h  tick divider, counted down before anything happens
 *   +6  h  lifetime countdown
 *   +8  h  phase
 *   +10 h  attack length
 *   +12 h  release length
 *   +14 b  amplitude
 *   +15 b  base
 */

/* playerSoundTickPatternGroup  257 instructions
 * contract : (int *out, const unsigned char *owner) -> int activeCount
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the second averaging stage is unreachable -- see below
 *
 * Advances the eight entries of one sound pattern group, accumulating two channels of
 * output, then averages them.
 *
 * ## THE SECOND AVERAGING STAGE IS DEAD, AND ITS DEAD ADDRESS MUST BE KEPT
 *
 * Four two-element arrays live on the stack: the output, a divisor count, a weight
 * accumulator, and a fourth at `$sp+16`. The fourth is zeroed at entry and **never
 * stored to** -- the main loop computes `$18 + channel*4` at `+0x304` and discards the
 * result without a `sw`.
 *
 * So in the final pass `beqzl $5` always fires and the entire second stage
 * (`weight /= mid; out = out * weight / 255`) never executes. The function's real
 * output is just `out[i] /= count[i]`.
 *
 * The dead `addu $4,$18,$4` is not optimisable away by a reconstruction: it is four
 * bytes of the original. The source presumably assigned an address to a variable that
 * a removed line used to consume. Do not "finish" the store, and do not delete the
 * computation.
 *
 * ## A genuine six-way jump table
 *
 * `+0x00` is both the active flag and the curve selector, dispatched through
 * `0x39cb70[mode]` after `sltiu mode, 6`. Six envelope shapes:
 *
 * | mode | shape |
 * |---|---|
 * | 0 | inactive, entry skipped before the table is reached |
 * | 1 | square: full amplitude during attack, base after |
 * | 2 | triangle: ramp up over attack, down over release |
 * | 3 | rising ramp during attack, **zero** outside |
 * | 4 | falling ramp during release, zero during attack |
 * | 5 | raised cosine, clamped at 255 |
 *
 * Modes 3 and 4 are complements and both fall through to the routing code with `$8`
 * still zero from `+0x108` -- their "no contribution" case is an *addition of zero*,
 * not a skip, so the divisor count still increments.
 *
 * ## Mode 5 reads release before attack; every other mode reads attack first
 *
 * `phase < release` selects its first half. So `+0x0a` and `+0x0c` swap roles between
 * mode 5 and modes 2/3/4, and a shared helper parameterised on (attack, release) gets
 * mode 5 backwards.
 *
 * ## The expiry countdown decrements unconditionally and tests the *old* value
 *
 * `sh` of `count-1` sits in the delay slot of `bgtz` on `count << 16`. An entry at zero
 * is deactivated *and* wraps to 0xFFFF. Since `+0x00` is cleared at the same moment the
 * wrap is invisible, but it is there.
 *
 * ## The tick divider inverts the obvious reading
 *
 * `+0x04` **non-zero** decrements and skips the entry entirely; zero processes it. So
 * the field counts down to "act", it does not count how often to act.
 *
 * ## The active count includes held entries
 *
 * `$21++` is in the delay slot of the hold test, so it runs for every entry with a
 * non-zero mode -- including those whose lifetime has expired this frame.
 *
 * ## A null owner selects group 0
 *
 * `owner == 0` skips straight past the group computation with `$2` still zero from the
 * prologue. Only a `+0x557` of exactly 255 returns early, and it returns **0**, not the
 * count.
 */
int playerSoundTickPatternGroup_Metropolis(int *out, const unsigned char *owner)
{
    int weight[2];
    int mid[2];
    int count[2];
    unsigned char *entry;
    int group = 0;
    int active = 0;
    int i;

    if (owner != 0) {
        if (owner[1367] == 255) {
            return 0;
        }
        group = owner[1356] * 4 + owner[1367];
    }

    for (i = 0; i < 2; i++) {
        weight[i] = 0;
        mid[i] = 0;
        count[i] = 0;
        out[i] = 0;
    }

    for (i = 0; i < 8; i++) {
        int mode;
        int phase;
        int period;
        int attack;
        int release;
        int value = 0;

        entry = g_soundPatterns + group * 128 + i * 16;
        if (entry[0] == 0) {
            continue;
        }
        active++;

        if (entry[1] == 0) {
            short life = *(short *)(entry + 6);
            *(short *)(entry + 6) = life - 1;
            if (life <= 0) {
                entry[0] = 0;
            }
        }

        if (*(short *)(entry + 4) != 0) {
            *(short *)(entry + 4) = *(short *)(entry + 4) - 1;
            continue;
        }

        attack = *(short *)(entry + 10);
        release = *(short *)(entry + 12);
        period = attack + release;
        phase = (short)(*(unsigned short *)(entry + 8) + 1);
        *(short *)(entry + 8) = (short)phase;
        phase = phase % period;

        mode = entry[0];
        switch (mode) {
        case 1:
            value = (phase < attack) ? entry[14] + entry[15] : entry[15];
            break;
        case 2:
            if (phase < attack) {
                value = entry[14] * phase / attack + entry[15];
            } else {
                value = entry[14] * (period - phase) / release + entry[15];
            }
            break;
        case 3:
            if (phase < attack) {
                value = entry[14] * phase / attack + entry[15];
            }
            break;
        case 4:
            if (phase >= attack) {
                value = entry[14] * (period - phase) / release + entry[15];
            }
            break;
        case 5: {
            float t;

            if (phase < release) {
                t = (float)phase * 3.1415927f / (float)release;
            } else {
                t = 3.1415927f
                    - (float)(phase - release) * 3.1415927f / (float)attack;
            }
            value = (int)((vaFastCosf_Metropolis(t) * (float)entry[14]
                           + (float)entry[14]) * 0.5f)
                    + entry[15];
            if (value >= 256) {
                value = 255;
            }
            break;
        }
        default:
            break;
        }

        if (entry[3] != 0) {
            (void)(mid + entry[2]);       /* address computed, never stored -- keep */
            weight[entry[2]] += value;
        } else {
            out[entry[2]] += value;
        }
        count[entry[2]]++;
    }

    for (i = 0; i < 2; i++) {
        if (count[i] != 0) {
            out[i] = out[i] / count[i];
        }
        if (mid[i] != 0) {
            weight[i] = weight[i] / mid[i];
            out[i] = out[i] * weight[i] / 255;
        }
    }
    return active;
}

/* playerApplyWeaponRewardPacket  258 instructions
 * contract : (unsigned char *p, const unsigned char *packet) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Applies one weapon-reward pickup: rejects duplicates and self-sourced packets, bumps
 * a per-weapon counter, and grants the upgrade on the third.
 *
 * ## A FIFTH obfuscation store -- and it fixes the modulus
 *
 * `+0x1a62 + weapon` decodes through `0x3b9b40` with **stride 129**, step 3, divide.
 * Its inline writer uses modulus **258**.
 *
 * The known writer for the 255-stride stores uses modulus **510**. Two data points,
 * both `2 * stride`. So the modulus is not a free constant: it is derived, and the
 * unseen writers for the 209- and 193-stride stores should use 418 and 386.
 *
 * That is a prediction, not an observation -- flagged as such in the notes.
 *
 * ## Three reward pickups grant one upgrade
 *
 * The counter is read, incremented as `(v + 1) << 16 >> 16`, re-encoded, then **read
 * back through the full decode** and compared to 3. Reading the incremented value from
 * the register instead would be equivalent and four instructions shorter; the original
 * round-trips through the obfuscated store, which is what makes the tamper check
 * meaningful.
 *
 * ## The upgrade bit is tested twice with the roster check between
 *
 * `playerHasWeaponUpgradeBit` is inlined at `+0x028` and again at `+0x110`, identically,
 * on the same field and index. Nothing between them can change it -- the roster
 * comparison only reads. Forty wasted instructions that must be reproduced.
 *
 * ## Self-sourced rewards are rejected by a field comparison, not an index one
 *
 * `roster[packet[2]]->+0x2548 == p->+0x2548` rejects. A negative `packet[2]` skips the
 * check entirely (the `bltz` leaves the default 1 in place), so an unattributed reward
 * is always accepted.
 *
 * ## The increment is sign-extended through a halfword
 *
 * `(v << 16) + 0x10000` then `sra 16` -- an add of 1 in the high half followed by an
 * arithmetic shift. At 32767 it wraps negative, and the `== 3` test would then never
 * fire again for that weapon.
 */
void playerApplyWeaponRewardPacket_Metropolis(unsigned char *p,
                                              const unsigned char *packet)
{
    unsigned char buf[8];
    unsigned char *field;
    unsigned int address;
    unsigned int marker;
    unsigned int key;
    unsigned int row;
    unsigned int raw;
    int weapon = *(const signed char *)(packet + 3);
    int source;
    int value;
    int i;
    int step;

    if (weapon == -1 || weapon == 10) {
        return;
    }

    /* inlined playerHasWeaponUpgradeBit */
    if ((decodeB3Div(p + P_UPGRADE_MARKER) >> weapon) & 1) {
        return;
    }

    source = *(const signed char *)(packet + 2);
    if (source >= 0
        && *(int *)(g_playerRoster[source] + P_HIT_FILTER)
               == *(int *)(p + P_HIT_FILTER)) {
        return;
    }

    /* the same test again, verbatim */
    if ((decodeB3Div(p + P_UPGRADE_MARKER) >> weapon) & 1) {
        return;
    }

    field = p + P_REWARD_COUNT + weapon;
    address = (unsigned int)(field - (unsigned char *)0);

    value = (short)(((int)decodeE3Div(field) << 16) + 0x10000 >> 16);

    if (*field == 0) {
        *field = ++g_obfStoreE[0];
    } else {
        unsigned char old = *field;
        *field = g_obfStoreE[1];
        g_obfStoreE[1] = old;
    }

    marker = *field;
    raw = ((unsigned int)value << 16) | ((unsigned int)value & 0xFFFF);
    key = *(unsigned int *)&g_obfStoreE[((address * g_obfSalt) % 258) * 4];
    *(unsigned int *)&buf[0] = address ^ key;
    *(unsigned int *)&buf[4] = raw ^ key;

    row = (address - marker) & 7;
    for (i = 0, step = 0; step < 24; i++, step += 3) {
        g_obfStoreE[((row + step) & 7) * 129 + marker + 1] = buf[i];
    }

    field = p + P_REWARD_COUNT + *(const signed char *)(packet + 3);
    if ((short)decodeE3Div(field) != REWARD_GRANT_AT) {
        return;
    }

    vaGiveWeaponUpgradeFunc_Metropolis(p + P_REWARD_MASK,
                                       *(const signed char *)(packet + 3));
}
