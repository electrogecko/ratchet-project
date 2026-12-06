/* Player forward probe, first-person toggle, respawn notifications and proximity
 * counters (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void playerResolveMovementCollisionAndGroundContact_Metropolis(
    unsigned char *p);
extern int playerProbeForwardCollision_Metropolis(unsigned char *p, float *out,
                                                  float yawA, float yawB);
extern float vecLength3_Metropolis(const float *v);
extern float vaFastArcTan_Metropolis(float dy, float dx);
extern int mobyIsDynamicClassTag9_Metropolis(void *moby);
extern void vecNormalizeToLength_Metropolis(float length, float *dst,
                                            const float *src);
extern int playerStateEventBitIsSet_Metropolis(const unsigned char *p, int bit);
extern void playerQueueStateEventNotification_Metropolis(unsigned char *p, int e);
extern void playerQueueStateEventVariantNotification_Metropolis(unsigned char *p,
                                                                int e, int v);
extern float vecDistanceSquared_Metropolis(const float *a, const float *b);
extern void memCopy_Metropolis(void *dst, const void *src, int bytes);

extern unsigned char g_obfStoreA[];    /* 0x3b6fe0 */
extern unsigned char g_netSession[];   /* 0x1a5e50 */
extern unsigned char *g_playerSlots[]; /* 0x2494e0 */
extern unsigned char g_matchState[];   /* 0x34f4a0 */
extern unsigned char g_probeHitBlock[];/* 0x25ba80 */
extern int g_frameCounter;             /* 0x2412ac */
extern int *g_matchConfig;             /* 0x2417c0 */
extern int g_matchClock;               /* 0x24145c */
extern int g_respawnGateFlag;          /* %gp_rel -0x6ce4 */

#define P_PROBE_MARKER    0x1A18   /* obfuscated, 255/3/divide */
#define P_PROBE_ANGLE     0x0210
#define P_PROBE_DIST      0x0208
#define P_PROBE_HIT       0x0214
#define P_PROBE_DYNAMIC   0x0215
#define P_STICK_X         0x0110
#define P_POSITION        0x00A0
#define P_ROSTER_SLOT     0x24C9
#define P_IS_LOCAL        0x1A14
#define P_TEAM            0x2558
#define P_SESSION_BLOCK   0x2544
#define P_FP_BLOCK        0x1260
#define P_FP_MODE         0x1310
#define P_ASSIST_TIMER    0x03E4
#define P_LINK            0x2530

#define SESSION_VARIANT_BASE 0x5990

/* playerUpdateForwardProbe  93 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Runs the movement/ground resolve, then -- on one frame in three -- probes forward
 * and records what it hit.
 *
 * ## The obfuscated gate reads a *byte*, not a halfword
 *
 * The 255/3/divide decode of `+0x1a18` is followed by `lbu` on the stack slot, so
 * only the low **eight** bits of the quotient are tested. Every other consumer of
 * this family reads a halfword or a whole word. Reproduced; a halfword read would
 * agree except when the quotient's bits 8..15 are the only ones set.
 *
 * A non-zero decode **returns**, so the field is a suppression flag.
 *
 * ## The stagger is keyed on roster slot and uses a real divide
 *
 * `(frameCounter + rosterSlot) % 3` must be zero -- `div` and `mfhi`, not a mask,
 * because 3 is not a power of two. The fifth staggering form in this project and the
 * first with a non-power-of-two period.
 *
 * ## Two result bytes are cleared before the probe and set after
 *
 * `+0x214` and `+0x215` are zeroed, the distance seeded to 4.0, and only a hit
 * refills them. So a frame that probes and misses leaves them clear, while a frame
 * that does not probe at all leaves the *previous* values standing -- the stagger and
 * the clear are not the same gate.
 *
 * ## The hit angle is measured from the probe block, not the player
 *
 * `atan2(hit->+0x48, |hit->+0x40|)` -- the horizontal length of one vector against
 * the vertical component of another field in the same block. That is a surface
 * inclination, not a bearing, which the name does not suggest.
 *
 * `+0x215` records that something was hit and `+0x214` that it was a dynamic class-9
 * moby; the second is only reached when `hit->+0x18` is non-NULL.
 */
void playerUpdateForwardProbe_Metropolis(unsigned char *p)
{
    unsigned char gathered[8];
    const unsigned char *field = p + P_PROBE_MARKER;
    unsigned int marker;
    unsigned int row;
    unsigned int key;
    unsigned int value;
    int i;
    int step;

    marker = *field;
    if (marker == 0) {
        return;
    }
    row = ((unsigned int)(field - (const unsigned char *)0) - marker) & 7;
    for (i = 0, step = 0; step < 24; i++, step += 3) {
        gathered[i] = g_obfStoreA[((row + step) & 7) * 255 + marker + 1];
    }
    key = *(unsigned int *)&gathered[0]
          ^ (unsigned int)(field - (const unsigned char *)0);
    value = *(unsigned int *)&gathered[4] ^ key;
    {
        unsigned int hi = value >> 16;

        value = hi / (((value ^ hi) << 16) + 1);
    }
    if ((unsigned char)value != 0) {
        return;
    }

    playerResolveMovementCollisionAndGroundContact_Metropolis(p);

    if ((g_frameCounter + p[P_ROSTER_SLOT]) % 3 != 0) {
        return;
    }

    p[P_PROBE_HIT] = 0;
    p[P_PROBE_DYNAMIC] = 0;
    *(float *)(p + P_PROBE_DIST) = 4.0f;

    if (playerProbeForwardCollision_Metropolis(p, (float *)(p + P_PROBE_DIST),
                                               0.7f, 4.0f) == 0) {
        return;
    }

    *(float *)(p + P_PROBE_ANGLE) = vaFastArcTan_Metropolis(
        *(const float *)(g_probeHitBlock + 0x48),
        vecLength3_Metropolis((const float *)(g_probeHitBlock + 0x40)));

    if (*(void *const *)(g_probeHitBlock + 0x18) == 0) {
        return;
    }
    p[P_PROBE_DYNAMIC] = 1;
    if (mobyIsDynamicClassTag9_Metropolis(
            *(void *const *)(g_probeHitBlock + 0x18)) != 0) {
        p[P_PROBE_HIT] = 1;
    }
}

/* playerToggleFirstPersonMode  96 instructions
 * contract : (unsigned char *p, int mode) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Three modes, three different sets of camera constants, and no shared tail.
 *
 * | mode | effect |
 * |---|---|
 * | 0 | leave first person: clear the session variant byte, zero two quadwords, set bit 0 of `+0x1280`, pitch limits ±1.5533, fov 1.15, `+0x1310 = 0` |
 * | 1 | enter first person: normalise `+0x1190` to length 1 against the link's `+0x380`, clear the same quadwords, **clear** bit 0, then the mode-0 constants again with `+0x1310 = 1` |
 * | 2 | a third camera: pitch limits ±1.2217, fov 2.0, and two extra fields at `+0x1260` and `+0x12c4` |
 *
 * ## Mode 1 and mode 0 write the same three constants
 *
 * 0x3f933333 (1.15), 0x3fc6d3f2 (1.5533) and its negation appear in both arms,
 * materialised separately in each. Only the bit-0 polarity and `+0x1310` differ. So
 * the "toggle" is almost entirely duplicated code, and reading one arm tells you
 * nothing about which is which.
 *
 * ## Mode 2 sets a *positive* value where the others set a negative
 *
 * `+0x1250` gets -6.0 and `+0x12c4` gets +6.0 -- the same magnitude with opposite
 * signs into two different fields, five instructions apart. Modes 0 and 1 touch
 * neither.
 *
 * ## Mode 0 also clears the assist timer
 *
 * `+0x3e4 = 0`, which none of the other arms do. So leaving first person cancels a
 * charging control assist and entering it does not.
 */
void playerToggleFirstPersonMode_Metropolis(unsigned char *p, int mode)
{
    unsigned char *variant =
        g_netSession + SESSION_VARIANT_BASE + *(int *)(p + P_SESSION_BLOCK);

    if (mode == 0) {
        variant[0xA4] = 0;
        *(long long *)(p + 0x1260) = 0;
        *(long long *)(p + 0x1268) = 0;
        *(long long *)(p + 0x1270) = 0;
        *(long long *)(p + 0x1278) = 0;
        *(unsigned short *)(p + 0x1280) |= 1;
        *(float *)(p + 0x132C) = 1.15f;
        *(float *)(p + 0x1254) = 1.55332f;
        *(float *)(p + 0x1258) = -1.55332f;
        *(short *)(p + P_ASSIST_TIMER) = 0;
        *(int *)(p + P_FP_MODE) = 0;
        return;
    }

    vecNormalizeToLength_Metropolis(1.0f,
        (float *)(p + 0x1190),
        (const float *)(*(unsigned char **)(p + 0x2530) + 0x380));

    *(long long *)(p + 0x1260) = 0;
    *(long long *)(p + 0x1268) = 0;
    *(long long *)(p + 0x1270) = 0;
    *(long long *)(p + 0x1278) = 0;
    *(unsigned short *)(p + 0x1280) &= (unsigned short)~1;

    if (mode == 1) {
        variant[0xA4] = (unsigned char)mode;
        *(float *)(p + 0x132C) = 1.15f;
        *(int *)(p + P_FP_MODE) = mode;
        *(float *)(p + 0x1254) = 1.55332f;
        *(float *)(p + 0x1258) = -1.55332f;
        return;
    }
    if (mode != 2) {
        return;
    }

    variant[0xA4] = (unsigned char)mode;
    *(float *)(p + 0x132C) = 2.0f;
    *(int *)(p + P_FP_MODE) = mode;
    *(float *)(p + 0x1260) = -6.0f;
    *(float *)(p + 0x12C4) = 6.0f;
    *(float *)(p + 0x1254) = 1.22173f;
    *(float *)(p + 0x1258) = -1.22173f;
    *(int *)(p + 0x1268) = 0;
}

/* playerQueueRespawnStateEventNotifications  92 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Fires up to six respawn tutorial notifications, each behind its own already-seen
 * check, and **returns after the first one it queues**.
 *
 * ## Every arm exits, so at most one notification per call
 *
 * Six `beqz $0, epilogue` branches. So the events come out one per invocation in
 * priority order, not all at once -- which is what makes the ordering below matter.
 *
 * ## Event 3 needs two bits clear, not one
 *
 * Bits 2 **and** 3 are both tested before the variant notification `(2, 3)` is
 * queued. Every other arm tests one bit. So event 3 is suppressed by either of two
 * predecessors having fired.
 *
 * ## Two arms are additionally gated on match state
 *
 * Event 4 needs a signed byte at `matchConfig->+0x18f` to be non-zero; events 5 and
 * 20 need `matchClock % 10 < 6` **and** `matchConfig->+0x180 != 2`. So the last three
 * only appear during six ticks in every ten of a particular match mode -- a
 * duty-cycled hint rather than a one-shot.
 *
 * The `% 10` is a real `div`/`mfhi`, computed twice from the same global because the
 * two arms are separate basic blocks.
 */
void playerQueueRespawnStateEventNotifications_Metropolis(unsigned char *p)
{
    if (playerStateEventBitIsSet_Metropolis(p, 0) == 0) {
        playerQueueStateEventNotification_Metropolis(p, 0);
        return;
    }
    if (playerStateEventBitIsSet_Metropolis(p, 2) == 0
        && playerStateEventBitIsSet_Metropolis(p, 3) == 0) {
        playerQueueStateEventVariantNotification_Metropolis(p, 2, 3);
        return;
    }
    if (playerStateEventBitIsSet_Metropolis(p, 1) == 0) {
        playerQueueStateEventNotification_Metropolis(p, 1);
        return;
    }
    if (playerStateEventBitIsSet_Metropolis(p, 4) == 0
        && *(const signed char *)((const unsigned char *)g_matchConfig + 0x18F)
               != 0) {
        playerQueueStateEventNotification_Metropolis(p, 4);
        return;
    }
    if (g_matchClock % 10 < 6
        && playerStateEventBitIsSet_Metropolis(p, 5) == 0
        && *(const int *)((const unsigned char *)g_matchConfig + 0x180) != 2) {
        playerQueueStateEventNotification_Metropolis(p, 5);
        return;
    }
    if (g_matchClock % 10 < 6
        && playerStateEventBitIsSet_Metropolis(p, 20) == 0
        && *(const int *)((const unsigned char *)g_matchConfig + 0x180) != 2) {
        playerQueueStateEventNotification_Metropolis(p, 20);
    }
}

/* playerAccumulateNearbyPlayerRelationCounters  94 instructions
 * contract : (const unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the three counters at 0x34ec00 are named by offset only
 *
 * Walks the eight player slots and bumps three global counters based on distance and
 * team.
 *
 * ## Three radii, tested against a *squared* distance
 *
 * `vecDistanceSquared` once, compared against 5.0625 (0x40a20000), 2.25
 * (0x40100000) and 6.25 (0x40c80000). Those are 2.25², 1.5² and 2.5² -- so the real
 * radii are 2.25, 1.5 and 2.5 and the constants are pre-squared in the source, not
 * computed.
 *
 * Note the ordering: the **middle** radius is the smallest. So the three tests are
 * not nested bands, and a player can satisfy the third without the second.
 *
 * ## Same-team players are skipped, opposite-team ones are counted
 *
 * `+0x2558` equal means skip -- the field this cluster otherwise treats as the remote
 * packet source doubles as a team id here, or the two happen to coincide. Recorded as
 * observed; nothing else in the cluster reads it this way.
 *
 * ## The third counter is conditional on the first two
 *
 * `+0x208` is bumped once after the loop, only if the mid-radius counter fired
 * (`$s6`) **and** at least one player was inside the outer radius (`$s5 > 0`). So it
 * counts *situations*, not players, and it is the only counter incremented outside
 * the loop.
 *
 * ## The loop runs 7 down to 0 and the cursor advances in the delay slot
 *
 * Every skip path advances `$s2` by 4 through a branch-likely delay slot -- five
 * separate copies of the same increment. The seventh descending `bgez` loop here.
 */
void playerAccumulateNearbyPlayerRelationCounters_Metropolis(
    const unsigned char *p)
{
    int outerHits = 0;
    int midFired = 0;
    int i;

    for (i = 7; i >= 0; i--) {
        const unsigned char *other = g_playerSlots[7 - i];
        float d2;

        if (other == 0 || other == p) {
            continue;
        }
        d2 = vecDistanceSquared_Metropolis((const float *)(p + P_POSITION),
                                           (const float *)(other + P_POSITION));
        if (*(const int *)(other + P_TEAM) == *(const int *)(p + P_TEAM)) {
            continue;
        }
        if (other[P_IS_LOCAL] != 0 && other[P_ROSTER_SLOT] == 0
            && d2 < 5.0625f) {
            *(int *)(g_matchState + 0x204) += 1;
            continue;
        }
        if (p[P_IS_LOCAL] != 0 && p[P_ROSTER_SLOT] == 0 && d2 < 2.25f) {
            midFired = 1;
            *(int *)(g_matchState + 0x200) += 1;
            continue;
        }
        if (d2 < 6.25f) {
            outerHits++;
        }
    }

    if (midFired && outerHits > 0) {
        *(int *)(g_matchState + 0x208) += 1;
    }
}

/* playerWeaponEventQueueHasReadyEvent  91 instructions
 * contract : (const void *queue, int slot, int requireFlags, void *outCopy) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Walks the weapon event list for one slot and reports whether the head entry is due,
 * optionally copying it out.
 *
 * ## The search and the readiness test are separate loops in one
 *
 * The list walk matches `entry->+0x02 == slot` and, when `requireFlags` is set, also
 * `entry->+0x03 & 0x0c`. Only after the walk falls out does the readiness test run --
 * on whatever entry it stopped at, which may be NULL.
 *
 * ## A future timestamp returns 0 without consuming anything
 *
 * `entry->+0x04 > sessionTime` returns immediately. So the queue is time-ordered and
 * the first not-yet-due entry stops the whole query.
 *
 * ## The wraparound window is 100, checked in both directions
 *
 * For event kind 12 the entry's `+0x2d` byte is compared against the remote block's
 * `+0xc34`. Ahead by less than 100 returns 0; behind, the comparison is redone
 * against `remote - 256` and a difference under 100 also returns 0. That second form
 * is the byte counter's wrap handled explicitly -- so a sequence that has just rolled
 * past 255 is still recognised as recent.
 *
 * Reproduced with both branches. Collapsing them into a single unsigned difference
 * would be equivalent for the wrap and different for a genuine 200-tick gap.
 *
 * ## The copy is 80 bytes and the slot is stamped into it
 *
 * `memCopy(out, entry, 80)` then `out->+0x02 = slot`. So the caller's buffer records
 * which slot asked, overwriting whatever the entry held there -- the field is
 * redundant in the copy and authoritative in the list.
 */
int playerWeaponEventQueueHasReadyEvent_Metropolis(const void *queue, int slot,
                                                   int requireFlags, void *outCopy)
{
    const unsigned char *q = (const unsigned char *)queue;
    const unsigned char *entry = *(const unsigned char *const *)(q + 0x364);
    const unsigned char *p;
    const unsigned char *remote;
    int kind;

    slot &= 0xFF;

    while (entry != 0) {
        if (entry[0x02] == slot) {
            if (requireFlags == 0 || (entry[0x03] & 0x0C) != 0) {
                break;
            }
        }
        entry = *(const unsigned char *const *)(entry + 0x20);
    }
    if (entry == 0) {
        return 0;
    }
    if (*(const int *)(g_netSession + 0x128) < *(const int *)(entry + 0x04)) {
        return 0;
    }

    p = *(const unsigned char *const *)(q + 0x368);
    kind = *(const short *)entry;

    if (p[P_IS_LOCAL] == 0) {
        if (kind == 12) {
            int stamp;
            int current;

            remote = *(const unsigned char *const *)(p + P_TEAM);
            stamp = entry[0x2D];
            current = *(const int *)(remote + 0xC34);

            if (current < stamp) {
                if (stamp - current < 100) {
                    return 0;
                }
            } else if (stamp < current) {
                if (stamp - (current - 256) < 100) {
                    return 0;
                }
            }
            remote = *(const unsigned char *const *)(p + P_TEAM);
            if (*(const int *)(remote + 0xC34) == stamp
                && entry[0x2C] < remote[0xC31]) {
                return 0;
            }
        } else if (kind != 6) {
            if (*(const int *)(p + slot * 80 + 0x478) != kind) {
                return 0;
            }
        }
    }

    if (outCopy != 0) {
        memCopy_Metropolis(outCopy, entry, 80);
        ((unsigned char *)outCopy)[0x02] = (unsigned char)slot;
    }
    return entry[0x03];
}
