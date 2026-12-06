/* Attached-moby guber event dispatch and nearest swingshot orb selection
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void guberEventReadBytes_Metropolis(void *event, void *dst, int bytes);
extern unsigned char *mobyGetPVarStateObject_Metropolis(void *moby);
extern void playerAddMovementSpaceVerticalOffsetWrapper_Metropolis(
    unsigned char *p, float *dst, const float *src, float offset);
extern void playerQueueWeaponRewardCreateEvent_Metropolis(unsigned char *p);
extern void vaWeaponStripMeFunc_Metropolis(unsigned char *p);
extern void cameraResetPlayerToDefaultContext_Metropolis(int slot, int mode);
extern int playerStateEventBitIsSet_Metropolis(unsigned char *p, int bit);
extern void playerQueueStateEventNotification_Metropolis(unsigned char *p, int bit);
extern void *attachedMobyCreateOClass1080_Metropolis(void *moby, unsigned char *p,
                                                     int when);
extern void *attachedMobyCreateOClass10ad_Metropolis(void *moby, unsigned char *p,
                                                     int when);
extern int weaponAvailabilityMapWeaponIdToBitIndex_Metropolis(int weaponId);
extern void playerApplyWeaponRewardPacket_Metropolis(unsigned char *p,
                                                     const unsigned char *packet);
extern float vecDistance_Metropolis(const float *a, const float *b);
extern int spawnPointTransformLocalVector_Metropolis(const float *v, int index,
                                                     int mode);
extern int vaCollLineFix_Metropolis(const float *a, const float *b, int mask,
                                    void *ignore, int flags);
extern float playerScoreAssistTargetWorld_Metropolis(unsigned char *p,
                                                     const float *target,
                                                     int *outInRange, float refYaw,
                                                     float distBonus,
                                                     float yawLimit,
                                                     float pitchLimit);

extern unsigned char g_obfStoreA[];      /* 0x3b6fe0 */
extern unsigned char *g_playerRoster[];  /* 0x2496a0 */
extern unsigned char g_matchStats[];     /* 0x34f2a0, 36 bytes per player */
extern void *g_swingshotOrbs[32];        /* 0x260e28 */

#define P_POSITION      0x00A0
#define P_POS_Y         0x00A8
#define P_FACING_YAW    0x00B8
#define P_TILT          0x00B0
#define P_LOS_MODE      0x02CC
#define P_ORB_TARGET    0x15E0
#define P_ORB_SCORE     0x15E8
#define P_ORB_VALID     0x15EE
#define P_MARKER_A      0x19E4
#define P_MARKER_B      0x19E6
#define P_SPACE_MODE    0x1A06
#define P_EVENT_LATCH   0x1A0A
#define P_IS_LOCAL      0x1A14
#define P_CAMERA_SLOT   0x24C9
#define P_LAND_TIMER    0x2450
#define P_SPAWNED_MOBY  0x2458
#define P_TARGET_ENABLE 0x24FE
#define P_MOBY          0x2524
#define P_LINK          0x2530
#define P_PLAYER_INDEX  0x2544

#define REWARD_WEAPON 9
#define REWARD_EVENT  57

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

/* playerHandleAttachedMobyGuberEvent  303 instructions
 * contract : (unsigned char *p, void *event) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Dispatches four guber event types that attach or detach a moby to the player, and on
 * the two "attach" types awards the killer a weapon reward.
 *
 * ## Types 5 and 7 share a body through two different branch forms
 *
 * Type 5 arrives via a `beql` whose delay slot is the first `lbu` of the decode; type 7
 * arrives via a plain `beq` to that same `lbu`. So the two entry points differ by one
 * instruction of setup and then run identical code -- and the *only* place they diverge
 * again is 200 instructions later, where 5 picks bit 24 and `oClass 0x1080` and 7 picks
 * bit 23 and `oClass 0x10ad`.
 *
 * ## `$s1` stops being the event pointer halfway through
 *
 * At `+0x28c` it is overwritten with `event->+0x04 + (event->+0x00 >> 13) + byte * 1000`
 * -- a timestamp assembled from two fields of the event and one already-read byte. Every
 * later use is that number. A reconstruction that keeps the event pointer live past this
 * point has to invent a second variable the original does not have.
 *
 * ## The local path saves and restores the position around two calls
 *
 * `+0xa0` is copied to the stack, `playerAddMovementSpaceVerticalOffsetWrapper` and
 * `playerQueueWeaponRewardCreateEvent` run, and then the **quadword is copied back**. So
 * whatever those two do to the position is deliberately discarded and only their other
 * effects survive.
 *
 * ## Two stat counters, at +120 and +122 of a 36-byte per-player record
 *
 * `+122` is bumped for the victim unconditionally; `+120` is bumped for the killer only
 * when the killer byte is not 255. Both are indexed by
 * `weaponAvailabilityMapWeaponIdToBitIndex(9) * 4`, so the kind index is shared and the
 * two counters are deaths and kills of the same category.
 *
 * ## The reward packet is built by hand and fed straight to the applier
 *
 * `packet[0]` killer index, `[1]` = 57, `[2]` victim index, `[3]` = 9,
 * `[8..11]` = killer uid -- exactly the layout `playerApplyWeaponRewardPacket` reads.
 * That closes the loop: this is where reward pickups originate, and weapon 9 is the only
 * weapon this path ever awards.
 *
 * ## Types 6 and 8 write 1, 2 or 3 through the same three-way, spelled differently
 *
 * Type 6 uses `beqz`+jump for its last arm, type 8 uses `bnez` -- identical semantics,
 * different encodings, and both land on one `sw $2, 132($3)`. Both then clear
 * `+0x2458`.
 *
 * ## The vehicle guard is an AND of three things that defaults to *allow*
 *
 * `link != 0 && link->+0x27b && decodeA5(+0x19e4) == 0x31` blocks. A null link or a
 * clear byte skips the decode entirely and permits the attach -- so the expensive test
 * is last, which is the right order and easy to invert when reading.
 */
void playerHandleAttachedMobyGuberEvent_Metropolis(unsigned char *p, void *event)
{
    unsigned char bytes[8];
    unsigned char packet[16];
    unsigned char *link;
    unsigned char *state;
    unsigned char *killer;
    unsigned char *target;
    float saved[4];
    int type = *(int *)event & 0xF;
    int when;
    int kind;
    int value;

    if (type == 5 || type == 7) {
        if (decodeA5(p + P_MARKER_B) == 0x14) {
            return;
        }

        link = *(unsigned char **)(p + P_LINK);
        if (link != 0 && link[635] != 0 && decodeA5(p + P_MARKER_A) == 0x31) {
            return;
        }

        guberEventReadBytes_Metropolis(event, &bytes[0], 1);
        guberEventReadBytes_Metropolis(event, &bytes[1], 1);

        state = mobyGetPVarStateObject_Metropolis(*(void **)(p + P_MOBY));
        state[14] = 3;

        if (p[P_IS_LOCAL] != 0) {
            *(long long *)&saved[0] = *(long long *)(p + P_POSITION);
            *(long long *)&saved[2] = *(long long *)(p + P_POSITION + 8);
            playerAddMovementSpaceVerticalOffsetWrapper_Metropolis(
                p, (float *)(p + P_POSITION), (const float *)(p + P_POSITION),
                0.69999999f);
            playerQueueWeaponRewardCreateEvent_Metropolis(p);
            *(long long *)(p + P_POSITION) = *(long long *)&saved[0];
            *(long long *)(p + P_POSITION + 8) = *(long long *)&saved[2];
        }

        vaWeaponStripMeFunc_Metropolis(p);
        (*(int (**)(unsigned char *, int, int, int, int))(
            *(unsigned char **)(p + 0x14) + 52))(p, 49, 1, 0, 1);

        (*(unsigned char **)(p + P_LINK))[635] = 1;
        p[P_SPACE_MODE] = 0;
        *(int *)(p + P_LAND_TIMER) = 0;
        if (p[P_IS_LOCAL] != 0) {
            cameraResetPlayerToDefaultContext_Metropolis(p[P_CAMERA_SLOT], 1);
        }
        p[P_EVENT_LATCH] = 1;

        *(int *)(p + P_TILT) = 0;
        *(int *)(p + P_TILT + 4) = 0;
        when = *(int *)((unsigned char *)event + 4)
               + ((unsigned int)*(int *)event >> 13)
               + bytes[1] * 1000;

        if (type == 5) {
            if (!playerStateEventBitIsSet_Metropolis(p, 24)) {
                playerQueueStateEventNotification_Metropolis(p, 24);
            }
            *(void **)(p + P_SPAWNED_MOBY) =
                attachedMobyCreateOClass1080_Metropolis(
                    *(void **)(p + P_MOBY), p, when);
        } else {
            if (!playerStateEventBitIsSet_Metropolis(p, 23)) {
                playerQueueStateEventNotification_Metropolis(p, 23);
            }
            *(void **)(p + P_SPAWNED_MOBY) =
                attachedMobyCreateOClass10ad_Metropolis(
                    *(void **)(p + P_MOBY), p, when);
        }

        state = mobyGetPVarStateObject_Metropolis(*(void **)(p + P_MOBY));
        if (state != 0) {
            state[14] = 3;
        }

        kind = weaponAvailabilityMapWeaponIdToBitIndex_Metropolis(REWARD_WEAPON);
        (*(unsigned short *)(g_matchStats
                             + *(int *)(p + P_PLAYER_INDEX) * 36
                             + kind * 4 + 122))++;

        if (bytes[0] == 255) {
            return;
        }
        (*(unsigned short *)(g_matchStats + bytes[0] * 36 + kind * 4 + 120))++;

        killer = g_playerRoster[bytes[0]];
        if (killer == 0 || killer[P_IS_LOCAL] == 0) {
            return;
        }

        packet[1] = REWARD_EVENT;
        packet[2] = p[P_PLAYER_INDEX];
        packet[3] = REWARD_WEAPON;
        *(int *)&packet[8] = *(int *)killer;
        packet[0] = killer[P_PLAYER_INDEX];
        playerApplyWeaponRewardPacket_Metropolis(killer, packet);
        return;
    }

    if (type == 6) {
        guberEventReadBytes_Metropolis(event, &bytes[2], 1);
        guberEventReadBytes_Metropolis(event, &bytes[3], 1);

        state = mobyGetPVarStateObject_Metropolis(*(void **)(p + P_MOBY));
        if (state != 0) {
            state[14] = 1;
        }
        target = *(unsigned char **)(p + P_SPAWNED_MOBY);
        if (target == 0) {
            return;
        }
        value = bytes[2] ? 2 : (bytes[3] ? 3 : 1);
        *(int *)(*(unsigned char **)(target + 104) + 132) = value;
        *(void **)(p + P_SPAWNED_MOBY) = 0;
        return;
    }

    if (type == 8) {
        guberEventReadBytes_Metropolis(event, &bytes[4], 1);
        guberEventReadBytes_Metropolis(event, &bytes[5], 1);

        state = mobyGetPVarStateObject_Metropolis(*(void **)(p + P_MOBY));
        if (state != 0) {
            state[14] = 1;
        }
        target = *(unsigned char **)(p + P_SPAWNED_MOBY);
        if (target == 0) {
            return;
        }
        value = bytes[4] ? 2 : (bytes[5] ? 3 : 1);
        *(int *)(*(unsigned char **)(target + 104) + 132) = value;
        *(void **)(p + P_SPAWNED_MOBY) = 0;
    }
}

/* playerRefreshNearestSwingshotOrbTarget  311 instructions
 * contract : (unsigned char *p, int wideCone) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Walks the 32-entry orb table, scores each candidate through
 * `playerScoreAssistTargetWorld`, and latches the best one plus a line-of-sight check.
 *
 * ## The cone limits are computed by two *separate* three-way selections
 *
 * `$f14` and `$f15` are chosen independently, each by its own forty-instruction decode
 * of `+0x19e4` against 0x2c, each falling back on the `wideCone` argument:
 *
 *     limit = (state == 0x2c || wideCone) ? 85deg : 45deg
 *
 * and then **both** are overwritten with 5deg when the state is 1 or 0x1d or
 * `+0x24fe` is set. Two decodes producing the same answer, followed by two more that
 * can discard it. Four gathers of one field to fill two registers.
 *
 * ## The orb's own range can veto, and zero means "no limit"
 *
 * `orb->+0x68->+0x20` is compared to the distance -- unless it is exactly 0.0f, in which
 * case the check is skipped by an equality test on a float. The same field is then used
 * as the score's distance bonus, again with 16.0 substituted when it is zero.
 *
 * ## Three rejections before any scoring
 *
 * `orb->+0x34 & 1`, `playerY - orbY > 3.0`, and `distance > 16.0`. The vertical test is
 * signed and one-sided: an orb *above* the player is never rejected by it.
 *
 * ## `+0x31` adds ten to the score rather than rejecting
 *
 * A set byte skips the penalty; a clear one adds 10.0. So the flag makes an orb
 * preferred, and the sense is inverted from a rejection flag.
 *
 * ## The scan is a 32-entry array that also stops on null
 *
 * `slti $19, 32` and a `bnezl` on the loaded pointer -- two independent terminators. The
 * index is carried in `$s2`/`$s3` as a pair (current and next) so the bound is tested on
 * the *incremented* value before the load.
 *
 * ## Two line-of-sight casts, and the second reuses the first's raised Z
 *
 * The first casts from the player's position with Z raised 0.5 to the orb's `+0x10`,
 * mask 2. If `+0x2cc` is set, a second runs with mask 4, the player's moby as the
 * ignore, and `+0x18` of the scratch overwritten by the *first* point's Z -- making it a
 * horizontal cast at the raised height. Either hit abandons the target.
 *
 * ## The orb's position is loaded in a delay slot to fill the callee's argument
 *
 * `sq $2, 16($sp)` sits in the `jal vaCollLineFix` delay slot and initialises the second
 * argument the call is about to read. Same shape as the damp calls elsewhere in the
 * cluster.
 */
void playerRefreshNearestSwingshotOrbTarget_Metropolis(unsigned char *p, int wideCone)
{
    unsigned char *orb;
    unsigned char *info;
    unsigned char *best = 0;
    float scratch[8];
    float bestScore = 100000000.0f;
    float score;
    float dist;
    float yawLimit;
    float pitchLimit;
    int inRange;
    int i;

    p[P_ORB_VALID] = 0;

    for (i = 0; i < 32; i++) {
        orb = (unsigned char *)g_swingshotOrbs[i];
        if (orb == 0) {
            break;
        }
        if ((*(unsigned short *)(orb + 52) & 1) != 0) {
            continue;
        }
        if (*(float *)(p + P_POS_Y) - *(float *)(orb + 24) > 3.0f) {
            continue;
        }

        info = *(unsigned char **)(orb + 104);
        dist = vecDistance_Metropolis((const float *)(p + P_POSITION),
                                      (const float *)(orb + 16));
        if (*(float *)(info + 32) != 0.0f && *(float *)(info + 32) < dist) {
            continue;
        }
        if (dist > 16.0f) {
            continue;
        }

        yawLimit = (decodeA5(p + P_MARKER_A) == 0x2C || wideCone)
                       ? 1.4835298f : 0.78539819f;
        pitchLimit = (decodeA5(p + P_MARKER_A) == 0x2C || wideCone)
                         ? 1.4835298f : 0.78539819f;

        if (decodeA5(p + P_MARKER_A) == 1
            || decodeA5(p + P_MARKER_A) == 0x1D
            || p[P_TARGET_ENABLE] != 0) {
            pitchLimit = 0.087266460f;
            yawLimit = 0.087266460f;
        }

        score = playerScoreAssistTargetWorld_Metropolis(
            p, (const float *)orb, &inRange, *(float *)(p + P_FACING_YAW),
            (*(float *)(info + 32) == 0.0f) ? 16.0f : *(float *)(info + 32),
            yawLimit, pitchLimit);
        if (inRange) {
            continue;
        }

        if (orb[49] == 0) {
            score += 10.0f;
        }
        if (*(int *)(info + 28) >= 0
            && spawnPointTransformLocalVector_Metropolis(
                   (const float *)(p + P_POSITION), *(int *)(info + 28), 0)) {
            continue;
        }

        if (score < bestScore) {
            bestScore = score;
            best = orb;
        }
    }

    if (best == 0) {
        return;
    }
    *(unsigned char **)(p + P_ORB_TARGET) = best;

    *(long long *)&scratch[0] = *(long long *)(p + P_POSITION);
    *(long long *)&scratch[2] = *(long long *)(p + P_POSITION + 8);
    scratch[2] += 0.5f;
    *(long long *)&scratch[4] = *(long long *)(best + 16);
    *(long long *)&scratch[6] = *(long long *)(best + 24);

    if (vaCollLineFix_Metropolis(&scratch[0], &scratch[4], 2, best, 0)) {
        return;
    }
    if (*(int *)(p + P_LOS_MODE) != 0) {
        scratch[6] = scratch[2];
        if (vaCollLineFix_Metropolis(&scratch[0], &scratch[4], 4,
                                     *(void **)(p + P_MOBY), 0)) {
            return;
        }
    }

    *(float *)(p + P_ORB_SCORE) = bestScore;
    p[P_ORB_VALID] = 1;
}
