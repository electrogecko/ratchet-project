/* Guber moby master migration (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void *vaGetMobyFunctions_Metropolis(Moby *m);
extern int guberMobyChooseSeededMaster_Metropolis(void *object);
extern int guberMobyChooseNextMaster_Metropolis(void *object, float *incumbent,
                                                float *candidate);
extern void guberMobyQueueMasterGrant_Metropolis(void *object, int peer, int seq,
                                                 int localPeer);
extern void guberMobyQueueMasterRelease_Metropolis(void *object, int seq,
                                                   int localPeer);
extern void guberMobyQueueMasterTransfer_Metropolis(void *object, int peer, int seq,
                                                    int localPeer);

extern unsigned char g_netSession[];        /* 0x1a5e50, base ELF */
#define SESSION_LOCAL_PEER 0x008
#define SESSION_TIME_BASE  0x128

extern int g_guberMigrationStamp;           /* %gp_rel -0x1c6c -> 0x1dac44 */
extern float g_guberMigrationThreshold;     /* %gp_rel -0x1c68 -> 0x1dac48 */
extern int *g_guberSeededPeerCount;         /* %gp_rel -0x6ea0 -> 0x1d5a10 */
extern int *g_guberActivePeerCount;         /* 0x2412a0 */
extern int g_guberTickCounter;              /* 0x2412ac */

/* GuberMobyObject fields this file uses, past the 0x18-byte header:
 *   +0x18 w  the moby             +0x20 w  a moby callback, or NULL
 *   +0x24 w  expiry deadline against the session time base, -1 = none
 *   +0x2c b  participates in master migration
 *   +0x30 w  timestamp of the last master change
 *   +0x44 w  the seeded master, -1 until chosen
 *   +0x48 w  current master peer, -1 = none
 *   +0x4c w  previous master peer
 *   +0x51 b  migration sequence number
 */
#define GM_MOBY        0x18
#define GM_CALLBACK    0x20
#define GM_EXPIRY      0x24
#define GM_MIGRATES    0x2C
#define GM_LAST_CHANGE 0x30
#define GM_SEEDED      0x44
#define GM_MASTER      0x48
#define GM_PREV_MASTER 0x4C
#define GM_SEQUENCE    0x51

#define OBJ_STATE      0x08
#define STATE_DEAD     2

#define VT_MOBY_EXPIRE 0x14   /* slot in the moby function record, not the guber one */

#define MIGRATION_COOLDOWN 3000
#define STAGGER_MASK       0xF
#define BUSY_PEER_COUNT    3
#define TRANSFER_MARGIN    0.5f

/* guberMobyUpdateMasterMigration  149 instructions
 * contract : (void *object) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the two peer-count globals are reached through pointers stored at
 *            0x1d5a10 and 0x2412a0; what they count is inferred from the threshold
 *            of 3, not read
 *
 * Family 7's vtable slot `+0x0c`. Decides, once per eligible frame, which peer owns
 * a networked moby -- and does nothing at all for most objects on most frames.
 *
 * ## Five gates before any decision is made
 *
 * In order, and every one of them is a plain return:
 *
 *   1. no moby attached
 *   2. `+0x2c` clear -- the object does not participate in migration
 *   3. object state is 2 (dead)
 *   4. fewer than 3000 time units since `g_guberMigrationStamp`
 *   5. the stagger, below
 *
 * Gate 2 is the correction that matters. `+0x2c` was read from
 * `guberObjectCreateDeferredMasters` as "suppress mastering", because that sweep
 * skips family-7 objects whose `+0x2c` is set. Both are true and the field means
 * neither: **an object with `+0x2c` set gets its master through migration**, so the
 * deferred sweep correctly leaves it alone. One field, two consumers, opposite
 * polarities, and only reading both makes it legible.
 *
 * ## The expiry callback runs before the gates, not after
 *
 * `+0x24` holding a non-negative deadline that the session time has passed sets it
 * to -1 and calls the moby function record's `+0x14` slot with the moby and 0. Then,
 * separately, a non-NULL `+0x20` is called with the moby. Both happen before gate 2,
 * so an object that does not participate in migration still gets its expiry
 * serviced here -- this function is the tick for both jobs and the name only covers
 * one.
 *
 * ## The stagger widens when the session is busy
 *
 * With the peer count below 3 the work runs every frame. At 3 or more it runs only
 * when `(mobyIndex ^ tickCounter) & 0xf` is zero -- one object in sixteen per frame,
 * spread by pool index. `mobyAnimTickMain` uses the same trick with a mask of 3; the
 * index is recovered the same way, by shifting the moby pointer right by 8.
 *
 * Note which count is read depends on the path taken just above: an object that
 * already has a seeded master reads through `0x1d5a10`, one that has just been given
 * one reads through `0x2412a0`. Two different pointers, dereferenced by the same
 * instruction. That is a register reused across a branch, and it is invisible unless
 * both predecessors are traced.
 *
 * ## Only the object's own master evaluates migration
 *
 * `+0x44 == session local peer` or return. So the peer that holds the seed is the
 * one that decides, and every other peer runs the four gates above and stops.
 *
 * ## Grant, release and transfer are three different calls
 *
 * | current master | candidate | action |
 * |---|---|---|
 * | none | a peer | grant |
 * | a peer | none | release |
 * | a peer | a different peer | transfer, if the hysteresis below allows |
 * | equal, or both none | nothing |
 *
 * All three bump `+0x51` and move the old master into `+0x4c`. The sequence number
 * is a byte, so it wraps every 256 changes -- fine for a value only ever compared
 * for equality by the receiving side.
 *
 * ## Transfers need the candidate to be clearly better, not merely better
 *
 * `guberMobyChooseNextMaster` returns two scores through stack pointers -- the
 * incumbent's and the candidate's. A transfer happens only when the candidate beats
 * `g_guberMigrationThreshold` **and** either the incumbent has fallen below that
 * threshold, or the incumbent is worse than **half** the candidate.
 *
 * That factor of two is hysteresis, and it is the whole point: without it two peers
 * with near-equal scores would hand the master back and forth every sixteen frames,
 * each handover costing a queued event. A reconstruction that simplified the
 * condition to "candidate > incumbent" would compile, read correctly, and produce a
 * multiplayer session that thrashes.
 */
void guberMobyUpdateMasterMigration_Metropolis(void *object)
{
    unsigned char *o = (unsigned char *)object;
    Moby *m = *(Moby **)(o + GM_MOBY);
    unsigned char *funcs;
    void (*callback)(Moby *);
    float incumbent;
    float candidate;
    int chosen;
    int localPeer;
    int busy;
    int seq;

    if (m == 0) {
        return;
    }

    if (*(int *)(o + GM_EXPIRY) >= 0
        && *(int *)(o + GM_EXPIRY) <= *(int *)(g_netSession + SESSION_TIME_BASE)) {
        void (*expire)(Moby *, int);

        *(int *)(o + GM_EXPIRY) = -1;
        funcs = (unsigned char *)vaGetMobyFunctions_Metropolis(m);
        expire = *(void (**)(Moby *, int))(funcs + VT_MOBY_EXPIRE);
        expire(*(Moby **)(o + GM_MOBY), 0);
    }

    callback = *(void (**)(Moby *))(o + GM_CALLBACK);
    if (callback != 0) {
        callback(*(Moby **)(o + GM_MOBY));
    }

    if (o[GM_MIGRATES] == 0) {
        return;
    }
    if (*(int *)(o + OBJ_STATE) == STATE_DEAD) {
        return;
    }
    if (!(g_guberMigrationStamp + MIGRATION_COOLDOWN
          < *(int *)(g_netSession + SESSION_TIME_BASE))) {
        return;
    }

    if (*(int *)(o + GM_SEEDED) != -1) {
        busy = *g_guberSeededPeerCount;
    } else {
        *(int *)(o + GM_SEEDED) = guberMobyChooseSeededMaster_Metropolis(o);
        busy = *g_guberActivePeerCount;
    }
    if (busy >= BUSY_PEER_COUNT) {
        int index = (int)(*(char **)(o + GM_MOBY) - (char *)0) >> 8;

        if (((index ^ g_guberTickCounter) & STAGGER_MASK) != 0) {
            return;
        }
    }

    localPeer = *(int *)(g_netSession + SESSION_LOCAL_PEER);
    if (*(int *)(o + GM_SEEDED) != localPeer) {
        return;
    }

    if (!(*(int *)(o + GM_LAST_CHANGE) + MIGRATION_COOLDOWN
          < *(int *)(g_netSession + SESSION_TIME_BASE))
        && *(int *)(o + GM_MASTER) != -1) {
        return;
    }

    chosen = guberMobyChooseNextMaster_Metropolis(o, &incumbent, &candidate);
    localPeer = g_netSession[SESSION_LOCAL_PEER];

    if (*(int *)(o + GM_MASTER) == -1) {
        if (chosen != -1) {
            guberMobyQueueMasterGrant_Metropolis(o, chosen, o[GM_SEQUENCE],
                                                 localPeer);
            seq = o[GM_SEQUENCE];
            *(int *)(o + GM_PREV_MASTER) = -1;
            *(int *)(o + GM_MASTER) = chosen;
            o[GM_SEQUENCE] = (unsigned char)(seq + 1);
            return;
        }
    } else if (chosen == -1) {
        guberMobyQueueMasterRelease_Metropolis(o, o[GM_SEQUENCE], localPeer);
        seq = o[GM_SEQUENCE];
        *(int *)(o + GM_PREV_MASTER) = -1;
        *(int *)(o + GM_MASTER) = -1;
        o[GM_SEQUENCE] = (unsigned char)(seq + 1);
        return;
    }

    if (*(int *)(o + GM_MASTER) == chosen) {
        return;
    }
    if (*(int *)(o + GM_MASTER) == -1) {
        return;
    }
    if (chosen == -1) {
        return;
    }
    if (!(g_guberMigrationThreshold < candidate)) {
        return;
    }
    if (!(incumbent < g_guberMigrationThreshold)
        && !(incumbent < candidate * TRANSFER_MARGIN)) {
        return;
    }

    guberMobyQueueMasterTransfer_Metropolis(o, chosen, o[GM_SEQUENCE],
                                            g_netSession[SESSION_LOCAL_PEER]);
    seq = o[GM_SEQUENCE];
    {
        int previous = *(int *)(o + GM_MASTER);

        *(int *)(o + GM_MASTER) = chosen;
        o[GM_SEQUENCE] = (unsigned char)(seq + 1);
        *(int *)(o + GM_PREV_MASTER) = previous;
    }
}
