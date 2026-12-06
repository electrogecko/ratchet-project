/* Player landing prediction, weapon slot teardown, weapon event queue and
 * replicated target sync (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern float vaFastArcTan_Metropolis(float dy, float dx);
extern float vaFastSinf_Metropolis(float x);
extern float vaFastCosf_Metropolis(float x);
extern float angleAbsDelta_Metropolis(float a, float b);
extern int vaCollLineFix_Metropolis(const float *from, const float *to, int flags,
                                    void *moby, int e);
extern int mobyHasOClass18ab_Metropolis(unsigned char *p, void *moby);
extern void mobyVisualCloneDeleteSlots_Metropolis(void *slots);
extern void vaMobyDeleteFunc_Metropolis(void *moby);
extern void metropolisRecoveredDirectCall_00451f10(void *block);
extern void internal_netSendAppMessage(int channel, int handle, int peer, int tag,
                                       int size, void *payload);
extern void *mobyGetOwnerPlayer_Metropolis(void *moby);

extern unsigned char g_netSession[];       /* 0x1a5e50 */
#define SESSION_SEND_HANDLE 0x004
#define SESSION_TIME_BASE   0x128
#define SESSION_NO_SEND     0x170
#define SESSION_CHANNEL     0x7D4

extern unsigned char g_obfStoreA[];        /* 0x3b6fe0 */
extern int g_weaponEventTag;               /* 0x24072c */
extern float g_collisionHitZ;              /* 0x25ba28 */
extern int g_playerHandleXorKey;           /* 0x240640 */
extern int g_replicatedHandleKey;          /* %gp_rel -0x7b00 */

#define P_MOVEMENT_MODE  0x1A06
#define P_POSITION       0x00A0
#define P_HEIGHT         0x00A8
#define P_FACING         0x00B8
#define P_VEL_X          0x0140
#define P_SPEED          0x01A4
#define P_STEP_LIMIT     0x01F4
#define P_MARKER_A       0x19E4
#define P_SLOT_MOBY_A    0x0450
#define P_SLOT_MOBY_B    0x0454
#define P_SLOT_VISIBLE   0x0458
#define P_SLOT_CLONE     0x046A
#define P_SLOT_KIND      0x0474
#define P_SLOT_WEAPON_ID 0x0478
#define P_SLOT_ARG       0x0464
#define P_IS_LOCAL       0x1A14
#define P_CLONE_SLOTS    0x1780
#define P_REPL_TARGET    0x1078
#define P_REMOTE_SOURCE  0x2558
#define SLOT_STRIDE      0x50

#define PLAYER_STATE_MAGIC_TELEPORT 0x92

/* playerPredictForwardLandingClearance  96 instructions
 * contract : (const unsigned char *p) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Casts a line from where the player is heading and reports whether the surface it
 * finds is within a step's height. Four gates first, all returning 0.
 *
 * ## Movement-space mode 2 is rejected, 0 and 1 are not
 *
 * `mode == 2` returns immediately. Every other consumer of this byte treats 1 and 2
 * as the same case; this one singles out 2. So the mode is not a two-valued
 * "transform or not" -- 1 and 2 differ somewhere, and this is the first function to
 * show it.
 *
 * ## Speed is compared against step height over 20
 *
 * `+0x1a4 < +0x1f4 / 20.0` returns 0 -- moving too slowly to need the check. The
 * divisor 0x41a00000 is 20.0, and it is a divide rather than a multiply by 0.05.
 *
 * ## The heading must agree with the facing to within 0.5245 radians
 *
 * `angleAbsDelta(atan2(vel.x, vel.y), facing)` against 0x3f066a92 (about 0.5245, or
 * 30 degrees). Beyond that the player is sliding rather than running forward and the
 * prediction is skipped.
 *
 * ## The probe end point is built from cos/sin of the facing, scaled by 0.75
 *
 * `+0x1f4 * 0.75` in X and Y, plus 0.47 in Z, and the far end is the same point one
 * unit lower. So the cast is a short vertical segment placed three quarters of a step
 * ahead -- not a ray along the movement direction, which is what "forward" suggests.
 *
 * ## The answer is a band, not a threshold
 *
 * The hit's Z minus the player's must be **below 0.37** and **above -1.0**. Two
 * separate comparisons with opposite polarity, so a surface far below fails just as a
 * wall does. Only the band returns 1.
 */
int playerPredictForwardLandingClearance_Metropolis(const unsigned char *p)
{
    float from[4];
    float to[4];
    float heading;
    float step;
    float delta;

    if (p[P_MOVEMENT_MODE] == 2) {
        return 0;
    }
    if (*(const float *)(p + P_SPEED)
        < *(const float *)(p + P_STEP_LIMIT) / 20.0f) {
        return 0;
    }

    heading = vaFastArcTan_Metropolis(*(const float *)(p + P_VEL_X),
                                      *(const float *)(p + P_VEL_X + 4));
    if (0.52450f < angleAbsDelta_Metropolis(heading,
                                            *(const float *)(p + P_FACING))) {
        return 0;
    }

    from[0] = *(const float *)(p + P_POSITION);
    from[1] = *(const float *)(p + P_POSITION + 4);
    from[2] = *(const float *)(p + P_POSITION + 8);
    from[3] = *(const float *)(p + P_POSITION + 12);

    step = *(const float *)(p + P_STEP_LIMIT) * 0.75f;
    from[0] += vaFastCosf_Metropolis(*(const float *)(p + P_FACING)) * step;
    from[1] += vaFastSinf_Metropolis(*(const float *)(p + P_FACING)) * step;
    from[2] += 0.47f;

    to[0] = from[0];
    to[1] = from[1];
    to[2] = from[2] - 1.0f;
    to[3] = from[3];

    if (vaCollLineFix_Metropolis(from, to, 2, *(void *const *)(p + 0x2524),
                                 0) == 0) {
        return 0;
    }

    delta = g_collisionHitZ - *(const float *)(p + P_HEIGHT);
    if (!(delta < 0.37f)) {
        return 0;
    }
    if (-1.0f < delta) {
        return 1;
    }
    return 0;
}

/* playerDeactivateWeaponMobySlot  105 instructions
 * contract : (unsigned char *p, int slot, int arg) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Tears down one weapon slot -- the per-slot counterpart to
 * `playerDeleteWeaponMobySlots`, and it does noticeably more.
 *
 * ## The kind is written to 3 before the teardown and 0 after
 *
 * `+0x474 = 3` marks the slot as tearing down; the moby's own `+0x64` callback runs;
 * then kind and id are both zeroed. So a callback that inspects the slot sees kind 3,
 * a value no other function in this cluster writes.
 *
 * An already-3 slot returns immediately, which is what makes the teardown
 * re-entrant-safe.
 *
 * ## The two mobys are deleted under different conditions again
 *
 * `+0x450` needs `mobyHasOClass18ab` and takes the visual-clone teardown; `+0x454` is
 * deleted **unless the slot is 3**. So slot 3's second moby is deliberately kept --
 * a special case `playerDeleteWeaponMobySlots` does not have, because that one always
 * deletes both.
 *
 * ## The 254/253 sentinels appear here too
 *
 * Both short-circuit the callback, and 253 skips further than 254 does. Same pair
 * `playerResolveOrRefreshCachedTargetMoby` tests -- so they are a moby-wide
 * "deleted"/"deleting" convention rather than a weapon thing.
 *
 * ## The tail clears one or three blocks depending on the slot
 *
 * Always `+0xf10`; additionally `+0xa40` and `+0xaf0` when the slot is 1. Three calls
 * to a 16-byte clear helper, gated by an equality that reads as a loop bound.
 */
void playerDeactivateWeaponMobySlot_Metropolis(unsigned char *p, int slot, int arg)
{
    unsigned char *s = p + slot * SLOT_STRIDE;
    unsigned char *moby;
    int weaponId = *(int *)(s + P_SLOT_WEAPON_ID);

    *(int *)(s + P_SLOT_ARG) = arg;
    if (*(int *)(s + P_SLOT_KIND) == 3) {
        return;
    }
    *(int *)(s + P_SLOT_KIND) = 3;

    moby = *(unsigned char **)(s + P_SLOT_MOBY_A);
    if (moby != 0 && moby[0x20] != 254 && moby[0x20] != 253) {
        void (*fn)(void) = *(void (**)(void))(moby + 0x64);

        if (fn != 0) {
            fn();
        }
    }

    s = p + slot * SLOT_STRIDE;
    s[P_SLOT_VISIBLE] = 0;
    *(int *)(s + P_SLOT_KIND) = 0;
    *(int *)(s + P_SLOT_WEAPON_ID) = 0;

    if (p[P_IS_LOCAL] != 0 && slot == 0) {
        *(short *)(p + 0x1DAC) = 0;
    }

    s = p + slot * SLOT_STRIDE;
    if (*(void **)(s + P_SLOT_MOBY_A) != 0
        && mobyHasOClass18ab_Metropolis(p, *(void **)(s + P_SLOT_MOBY_A)) != 0) {
        s[P_SLOT_CLONE] = 0;
        mobyVisualCloneDeleteSlots_Metropolis(p + P_CLONE_SLOTS);
        vaMobyDeleteFunc_Metropolis(*(void **)(s + P_SLOT_MOBY_A));
        *(void **)(s + P_SLOT_MOBY_A) = 0;
    }

    s = p + slot * SLOT_STRIDE;
    if (*(void **)(s + P_SLOT_MOBY_B) != 0 && slot != 3) {
        vaMobyDeleteFunc_Metropolis(*(void **)(s + P_SLOT_MOBY_B));
        *(void **)(s + P_SLOT_MOBY_B) = 0;
    }

    if (slot == 0 && weaponId != -1
        && *(int *)(p + P_SLOT_KIND) == 2
        && (*(int *)(p + P_SLOT_WEAPON_ID) == 6
            || *(int *)(p + P_SLOT_WEAPON_ID) == 12)) {
        metropolisRecoveredDirectCall_00451f10(p + 0xF10);
    }
    if (slot == 1) {
        metropolisRecoveredDirectCall_00451f10(p + 0xA40);
        metropolisRecoveredDirectCall_00451f10(p + 0xAF0);
    }
}

/* playerWeaponEventQueueUpdate  105 instructions
 * contract : (unsigned char *q) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the 32-byte packet's field meanings are named from their sources
 *
 * Two independent jobs: flush up to two pending acknowledgements, then age the head
 * of the event list.
 *
 * ## The ack packet is built even when sending is off
 *
 * All six stores happen before the `SESSION_NO_SEND` test, same as the hit-reaction
 * packets. The slot halfword is combined with the session block index as
 * `(block << 16) | slot`, so one word carries both.
 *
 * ## The slot is cleared whether or not the packet went out
 *
 * `-1` is written back after the branch rejoins, so a suppressed send still consumes
 * the pending ack. That is the difference from `guberEventSendPending`, which leaves
 * an unsent event pending.
 *
 * ## The timeout counter is reset by the *player's* visibility byte
 *
 * `p->+0x458` non-zero zeroes `+0x36e`; otherwise it increments. So the age counter
 * only advances while the weapon moby is hidden, which is what makes 61 frames of it
 * meaningful rather than a wall clock.
 *
 * ## Two thresholds, 61 frames and 6000 ticks
 *
 * The counter reaching 61 clears the pending slot; separately, an entry whose
 * timestamp plus 6000 has passed gets its `+0x02` set to 255 -- a different sentinel
 * on a different clock. The entry is then unlinked regardless, and the list count at
 * `+0x360` is decremented.
 *
 * ## Entry kinds 1 and 2 write different fields on expiry
 *
 * Kind 1 stores the timestamp into `+0x36c`; kind 2 zeroes both `+0x36c` and
 * `+0x36e`. Everything else falls through to the 6000-tick check. Three outcomes
 * from a byte compared against two constants.
 */
void playerWeaponEventQueueUpdate_Metropolis(unsigned char *q)
{
    unsigned char packet[32];
    unsigned char *p;
    unsigned char *entry;
    int i;

    for (i = 1; i >= 0; i--) {
        short slot = *(short *)(q + 0x370 + (1 - i) * 2);

        if (slot == -1) {
            continue;
        }
        p = *(unsigned char **)(q + 0x368);

        packet[0x1C] = 13;
        *(int *)&packet[0x0C] = *(int *)(g_netSession + SESSION_TIME_BASE);
        *(int *)&packet[0x10] = 16;
        *(int *)&packet[0x18] =
            (*(int *)(p + 0x2544) << 16) | (unsigned short)slot;
        *(int *)&packet[0x14] = 0;

        if (*(int *)(g_netSession + SESSION_NO_SEND) == 0) {
            internal_netSendAppMessage(
                g_netSession[SESSION_CHANNEL] | 0x40,
                *(int *)(g_netSession + SESSION_SEND_HANDLE),
                -1, g_weaponEventTag, 32, packet);
        }
        *(short *)(q + 0x370 + (1 - i) * 2) = -1;
    }

    p = *(unsigned char **)(q + 0x368);
    if (p[P_SLOT_VISIBLE] != 0) {
        *(short *)(q + 0x36E) = 0;
    } else {
        *(unsigned short *)(q + 0x36E) += 1;
    }

    if (*(short *)(q + 0x36C) != 0 && *(short *)(q + 0x36E) >= 61) {
        *(short *)(q + 0x36C) = 0;
    }

    entry = *(unsigned char **)(q + 0x364);
    if (entry == 0) {
        return;
    }
    if (*(int *)(g_netSession + SESSION_TIME_BASE) < *(int *)(entry + 0x04)) {
        return;
    }

    if (entry[0x03] == 1) {
        *(short *)(q + 0x36C) = (short)*(int *)(entry + 0x04);
    } else if (entry[0x03] == 2) {
        *(short *)(q + 0x36C) = 0;
        *(short *)(q + 0x36E) = 0;
    } else if (*(int *)(entry + 0x04) + 6000
               < *(int *)(g_netSession + SESSION_TIME_BASE)) {
        entry[0x02] = 255;
    }

    entry = *(unsigned char **)(q + 0x364);
    q[0x360] = (unsigned char)(q[0x360] - 1);
    *(unsigned char **)(q + 0x364) = *(unsigned char **)(entry + 0x20);
}

/* playerSyncReplicatedTargetOwnerHandle  100 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Drops any of three cached moby references that have gone stale, then publishes an
 * obfuscated owner handle for whatever is left.
 *
 * ## Three caches, one predicate, written out three times
 *
 * `+0x1078`, `+0x2454` and `+0x3e0`, each cleared when NULL or when the moby's
 * `+0x20` is 254 or 253. Thirty instructions of the same four-branch shape repeated,
 * with the branch-likely delay slots loading the *next* cache -- so the three tests
 * are chained rather than independent, and adding a fourth would not be a copy-paste.
 *
 * ## The published handle is the target's owner, not the target
 *
 * `mobyGetOwnerPlayer(+0x1078)`, then that owner's primary state marker is decoded
 * and compared against **0x92** -- `PLAYER_STATE_MAGIC_TELEPORT`, already named in
 * state_marker.c. A teleporting owner publishes the null handle instead.
 *
 * ## Two different keys and two different null encodings
 *
 * A live owner publishes `owner->remote->+0x38 ^ g_replicatedHandleKey`; the null case
 * publishes `~g_playerHandleXorKey`. Two distinct globals, and the null is a `nor`
 * rather than a XOR -- so the "no target" value is not the same transform applied to
 * -1, it is a bitwise complement of a different key.
 *
 * `playerResolveReplicatedTargetOwnerHandle` reads the field back with
 * `g_playerHandleXorKey` and compares against -1, which is exactly what `~key`
 * decodes to. The two halves agree; the asymmetry is only in how each side spells it.
 */
void playerSyncReplicatedTargetOwnerHandle_Metropolis(unsigned char *p)
{
    unsigned char gathered[8];
    unsigned char *owner;
    const unsigned char *field;
    unsigned char *moby;
    unsigned int marker;
    unsigned int row;
    unsigned int key;
    unsigned int value;
    int publish = 0;
    int i;
    int step;

    moby = *(unsigned char **)(p + P_REPL_TARGET);
    if (moby == 0 || moby[0x20] == 254 || moby[0x20] == 253) {
        *(int *)(p + P_REPL_TARGET) = 0;
    }
    moby = *(unsigned char **)(p + 0x2454);
    if (moby == 0 || moby[0x20] == 254 || moby[0x20] == 253) {
        *(int *)(p + 0x2454) = 0;
    }
    moby = *(unsigned char **)(p + 0x03E0);
    if (moby == 0 || moby[0x20] == 254 || moby[0x20] == 253) {
        *(int *)(p + 0x03E0) = 0;
    }

    owner = (unsigned char *)mobyGetOwnerPlayer_Metropolis(
        *(void **)(p + P_REPL_TARGET));
    if (owner != 0) {
        field = owner + P_MARKER_A;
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
        if (value != PLAYER_STATE_MAGIC_TELEPORT
            && *(void **)(owner + P_REMOTE_SOURCE) != 0
            && *(void **)(*(unsigned char **)(owner + P_REMOTE_SOURCE) + 4) == 0) {
            publish = 1;
        }
    }

    if (publish) {
        const unsigned char *src =
            *(const unsigned char *const *)(
                *(unsigned char **)(owner + P_REMOTE_SOURCE) + 4);
        unsigned char *dst =
            *(unsigned char **)(*(unsigned char **)(p + P_REMOTE_SOURCE) + 4);

        *(int *)(dst + 0x50) = *(const int *)(src + 0x38) ^ g_replicatedHandleKey;
        return;
    }
    {
        unsigned char *dst =
            *(unsigned char **)(*(unsigned char **)(p + P_REMOTE_SOURCE) + 4);

        *(int *)(dst + 0x50) = ~g_playerHandleXorKey;
    }
}
