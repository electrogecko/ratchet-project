/* Player session teardown, collision probes and guber event queueing (Task 13,
 * semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void mobyGetJointWorldPosition_Metropolis(void *moby, int joint, float *out);
extern void *effectOClass0ea7Create_Metropolis(void *moby, void *a, float *pos,
                                               int flags, void *b, int c, int d,
                                               float scale);
extern void *vaGetMissionDef_Metropolis(int index);
extern int metropolisRecoveredDirectCall_004531a0(const float *point,
                                                  const float *volume, float *out,
                                                  float radius);
extern int guberEventQueuedExists_Metropolis(unsigned char *p, int kind);
extern void *vaGuberEventCreate_Metropolis(void *object, int kind, int a, int b);
extern void guberEventWriteBytes_Metropolis(void *event, const void *src, int bytes);
extern void dampFloatTowardTarget_Metropolis(float *value, float target, float rate);
extern void matchHudQueueTimedTextMessage_Metropolis(const void *text);
extern void playerDeleteWeaponMobySlots_Metropolis(unsigned char *p);
extern void mobyUnregisterTrackedSlotMoby_Metropolis(void *moby);
extern void vaMobyDeleteFunc_Metropolis(void *moby);
extern void playerClearVehicleChildPendingState_Metropolis(unsigned char *p,
                                                           int session);
extern void family2ObjectMigrateAbandonedOwners_Metropolis(void);
extern void guberMobyHandlePlayerLeft_Metropolis(int slot, int session);
extern int netSessionIsShuttingDown(void);
extern float playerGetMovementSpaceZ_Metropolis(const unsigned char *p,
                                                const float *v);

extern unsigned char g_netSession[];      /* 0x1a5e50 */
#define SESSION_PLAYER_STATE 0x7D5        /* one byte per slot */

extern unsigned char *g_playerSlots[];    /* 0x2494e0 -- eight player pointers */
extern int *g_missionCount;               /* 0x2412a0 */
extern int *g_missionActiveTable;         /* %gp_rel -0x6ea0 */
extern float g_turretMuzzleScale;         /* %gp_rel -0x1590 */
extern int g_turretEffectMode;            /* 0x241780 -> +0x180 */

#define P_IS_LOCAL       0x1A14
#define P_MOBY           0x2524
#define P_REMOTE_SOURCE  0x2558
#define P_MOVEMENT_MODE  0x1A06

#define EVENT_KIND_ATTACHED_A 8
#define EVENT_KIND_ATTACHED_B 6

/* playerTurretGetMuzzleJointPosition  60 instructions
 * contract : (Moby *turret, void *a, void *b, short mode, void *c, int handle)
 *            -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the effect creator's eight arguments are forwarded, not typed
 *
 * MISNOMER: it gets a joint position and then **spawns an effect there**. The name
 * covers the first eight instructions.
 *
 * ## The muzzle index alternates, and mode 10 resets it
 *
 * `pvars->+0x1d8` holds 0 or 1 and is toggled with `xori 1` at the end -- so
 * consecutive shots come out of alternating muzzles. A `mode` of exactly 10 forces it
 * to 0 instead of toggling, which is how a burst is made to restart on the left.
 *
 * The toggle happens **only when the effect was created**; a failed creation leaves
 * the index where it was, so the next shot retries the same muzzle.
 *
 * ## The sixth argument is written into the effect, not passed to it
 *
 * `handle` is compared against 0xFFFFFFFF and, if different, stored at the returned
 * effect's `+0x90`. So it is an optional back-reference the creator knows nothing
 * about.
 *
 * ## One creator argument is chosen by a global mode
 *
 * `g_turretEffectMode != 2` selects the caller's fifth argument; equal selects zero.
 * Written as `xori` + `movn`, so the comparison against 2 costs no branch.
 *
 * The `mode` parameter arrives sign-extended from a halfword, which is how we know
 * it is declared `short`.
 */
void playerTurretGetMuzzleJointPosition_Metropolis(Moby *turret, void *a, void *b,
                                                  short mode, void *c, int handle)
{
    unsigned char *pvars = *(unsigned char **)((char *)turret + 0x68);
    float joint[4];
    unsigned char *effect;

    if (mode == 10) {
        *(int *)(pvars + 0x1D8) = 0;
    } else {
        *(int *)(pvars + 0x1D8) = 1;
    }

    mobyGetJointWorldPosition_Metropolis(turret, *(int *)(pvars + 0x1D8), joint);

    effect = (unsigned char *)effectOClass0ea7Create_Metropolis(
        turret, a, joint, 0x10001,
        (g_turretEffectMode == 2) ? 0 : c, 1, 0, g_turretMuzzleScale);
    if (effect == 0) {
        return;
    }
    if (handle != -1) {
        *(int *)(effect + 0x90) = handle;
    }
    *(int *)(pvars + 0x1D8) ^= 1;
}

/* playerProbeNearestActiveCollisionVolume  63 instructions
 * contract : (const float *point, float *outDistanceSquared, float radius) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Scans every mission definition for the nearest volume the point falls inside, and
 * returns its index or -1.
 *
 * ## "Nearest" is decided by distance, "best" by index -- and they disagree
 *
 * Two things are tracked: the smallest distance seen so far in `$f20`, and the
 * **largest index** seen so far in `$s1`, updated by `movn` on `slt $s1, $index`.
 * The index is only accepted when the distance also improves, but the distance is
 * accepted whenever it improves regardless of the index test.
 *
 * So a later volume that is closer but has a *lower* index updates the distance and
 * not the answer. The returned index and the returned distance can therefore
 * describe different volumes. Reproduced exactly; this is the kind of thing that
 * looks like a min-search until both `movn`s are traced.
 *
 * ## The distance is squared on the way out
 *
 * `$f20 * $f20` into `*outDistanceSquared`, and the initial value is 1024.0
 * (0x44800000) -- so a miss reports 1048576.0 rather than infinity, and the caller
 * cannot distinguish "nothing found" from "found at exactly 1024" except by the
 * return value.
 *
 * ## The mission count is re-read every iteration
 *
 * Both the table pointer at 0x2412a0 and the count it points to are reloaded at the
 * bottom of the loop, so a definition list that shrinks mid-scan is respected.
 */
int playerProbeNearestActiveCollisionVolume_Metropolis(const float *point,
                                                       float *outDistanceSquared,
                                                       float radius)
{
    float best = 1024.0f;
    int bestIndex = -1;
    int i = 0;

    while (i < *g_missionCount) {
        const unsigned char *def =
            (const unsigned char *)vaGetMissionDef_Metropolis(i);
        const unsigned char *volume;
        float distance[4];
        int index;

        if (def != 0
            && (volume = *(const unsigned char *const *)(def + 0x2530)) != 0) {
            index = metropolisRecoveredDirectCall_004531a0(
                point, (const float *)(volume + 0x3B0), distance, radius);

            if (index != -1 && distance[0] < best) {
                if (bestIndex < index) {
                    bestIndex = index;
                }
                best = distance[0];
            }
        }
        i++;
    }

    if (outDistanceSquared != 0) {
        *outDistanceSquared = best * best;
    }
    return bestIndex;
}

/* playerQueueAttachedMobyStateGuberEvent  60 instructions
 * contract : (unsigned char *p, int byteA, int useKind8, int byteB) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Queues a two-byte guber event, kind 8 or kind 6, but only for a local player and
 * only if one of that kind is not already queued.
 *
 * ## The two arms are the same code twice with one constant changed
 *
 * Kind 8 and kind 6 differ by nothing else -- same existence check, same creation,
 * same two writes. Ninety instructions where a variable would have taken forty-five.
 * Reproduced as two arms rather than one parameterised path, because merging them
 * would be a different function.
 *
 * ## Both bytes are written to the same stack slot
 *
 * `sb $17, 0($29)` then `sb $18, 0($29)`, each followed by a one-byte
 * `guberEventWriteBytes`. So the payload is built one byte at a time through a single
 * scratch byte rather than as a two-byte buffer -- and the **second** store lands in
 * a delay slot before the first write's call has returned in program order, which is
 * only safe because the callee copies immediately.
 *
 * A reconstruction using a two-element array would be equivalent and would lose the
 * fact that the two writes are separate calls.
 */
void playerQueueAttachedMobyStateGuberEvent_Metropolis(unsigned char *p, int byteA,
                                                       int useKind8, int byteB)
{
    unsigned char scratch;
    void *event;
    int kind;

    if (p[P_IS_LOCAL] == 0) {
        return;
    }

    kind = useKind8 ? EVENT_KIND_ATTACHED_A : EVENT_KIND_ATTACHED_B;

    if (guberEventQueuedExists_Metropolis(p, kind) != 0) {
        return;
    }
    event = vaGuberEventCreate_Metropolis(p, kind, 0, 0);

    scratch = (unsigned char)byteA;
    guberEventWriteBytes_Metropolis(event, &scratch, 1);
    scratch = (unsigned char)byteB;
    guberEventWriteBytes_Metropolis(event, &scratch, 1);
}

/* playerResolveMovementSpaceVerticalStep  63 instructions
 * contract : (const unsigned char *p, const float *base, const float *step,
 *             int *outCount) -> float
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Quantises a vertical offset into whole steps and returns the residual height.
 *
 * ## The count is used three ways in four instructions
 *
 * `n = trunc(step.z / size)`, and then `n` appears as a multiplier on the height, as
 * `n * n` in a `mult`, and inside `(n*n + n) / 2` -- the triangular number. So the
 * result is a cumulative sum of `n` steps, not a single scaled step, and the `sra 1`
 * is the divide by two.
 *
 * That is the whole function's substance and it is four instructions wide. A
 * reconstruction that read `mult $4,$3,$3` as an overflow check rather than as the
 * square would produce a linear ramp instead of a quadratic one.
 *
 * ## Mode 0 takes a completely different path
 *
 * With `+0x1a06` clear the residual is `base.z + step.z * 0.5` and no count is
 * written unless the pointer is non-NULL -- the triangular sum never happens. Modes 3
 * and up return 0.0.
 *
 * ## The out-count is written twice on the transform path
 *
 * Once with the raw `n`, then again after the residual is re-divided by the step
 * size. Both stores are live; the second overwrites the first with the *residual's*
 * count, which is what the caller actually gets.
 */
float playerResolveMovementSpaceVerticalStep_Metropolis(const unsigned char *p,
                                                        const float *base,
                                                        const float *step,
                                                        int *outCount)
{
    float size = *(const float *)(p + 0x0000);   /* the caller's $f12 */
    float residual;
    int n;

    if (p[P_MOVEMENT_MODE] == 0) {
        if (outCount != 0) {
            *outCount = 0;
        }
        return base[2] + step[2] * 0.5f;
    }
    if (p[P_MOVEMENT_MODE] < 0 || p[P_MOVEMENT_MODE] >= 3) {
        return 0.0f;
    }

    n = (int)(step[2] / size);
    residual = base[2] + step[2] * (float)n
               - (float)((n * n + n) >> 1) * size;
    if (outCount != 0) {
        *outCount = n;
    }

    residual = playerGetMovementSpaceZ_Metropolis(p, step);
    n = (int)(residual / size);
    if (outCount != 0) {
        *outCount = n;
    }
    return residual;
}

/* playerGetPadFly  61 instructions
 * contract : (const unsigned char *p, float *out, float *state, float rate) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * MISNOMER -- it neither reads the pad nor flies. It damps two axes toward the
 * **negated** contents of `p->+0x110`/`+0x114`, clamps each to [-1, 1], and copies
 * the result out.
 *
 * ## The negation is the input, not a sign convention on the output
 *
 * `neg.s` on both components before they become the damp targets, and the outputs
 * are copied straight. So the state chases the opposite of the source -- an
 * inversion applied once at the input, which is far easier to miss than one applied
 * at the output.
 *
 * ## Both clamps are branch-likely and write only when they fire
 *
 * `> 1.0` stores 1.0 and `< -1.0` stores -1.0, each in a delay slot, and the value
 * is then reloaded from memory rather than kept in a register. Four loads of the
 * same field in ten instructions -- the shape that says the compiler could not prove
 * `out` and `state` do not alias.
 *
 * ## The two axes are damped in the opposite order to the way they are stored
 *
 * `state[2]` is damped first and written to `out[0]`; `state[1]` second, to
 * `out[1]`. So the pair is not `(x, y)` in either buffer consistently. Reproduced.
 */
void playerGetPadFly_Metropolis(const unsigned char *p, float *out, float *state,
                                float rate)
{
    float targetX = -*(const float *)(p + 0x110);
    float targetY = -*(const float *)(p + 0x114);

    dampFloatTowardTarget_Metropolis(&state[2], targetX, rate);
    if (state[2] > 1.0f) {
        state[2] = 1.0f;
    }
    if (state[2] < -1.0f) {
        state[2] = -1.0f;
    }
    out[0] = state[2];

    dampFloatTowardTarget_Metropolis(&state[1], targetY, rate);
    if (state[1] > 1.0f) {
        state[1] = 1.0f;
    }
    if (state[1] < -1.0f) {
        state[1] = -1.0f;
    }
    out[1] = state[1];
}

/* playerDeleteRemoteForSession  67 instructions
 * contract : (const unsigned char *session) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Tears down whichever of the eight player slots belongs to a departing session.
 *
 * ## The loop counter is also the slot index passed downstream
 *
 * `$s4` counts 0..7 and is incremented in **four different delay slots** -- one per
 * skip condition -- as well as at the bottom. It is then handed to
 * `guberMobyHandlePlayerLeft` as the slot. So the counter is not merely a loop
 * variable and a `continue` that forgot to advance it would corrupt the guber call
 * rather than just loop.
 *
 * ## A local player is torn down without the shutdown check
 *
 * `+0x1a14` set skips straight past `netSessionIsShuttingDown`. So a departing local
 * player is always deleted, while a remote one is spared during shutdown -- which is
 * what stops the teardown from racing the session's own cleanup.
 *
 * ## The per-slot state byte is a guard *and* a latch
 *
 * `session[0x7d5 + slot]` equal to 2 skips the slot; otherwise it is **set** to 2
 * before any deletion happens. So the teardown is idempotent per slot and the value
 * 2 means "already gone".
 *
 * ## Order matters in the teardown
 *
 * Weapon slots, then the tracked-slot unregister, then the moby delete, then the two
 * pointers are nulled, then the vehicle child, then the family-2 migration, then the
 * guber notification. The moby is unregistered before it is deleted and the player's
 * `+0x2524` is cleared after both -- so nothing downstream can reach a freed moby
 * through the player.
 */
void playerDeleteRemoteForSession_Metropolis(const unsigned char *session)
{
    int slot;

    for (slot = 0; slot < 8; slot++) {
        unsigned char *p = g_playerSlots[slot];
        unsigned char *state;

        if (p == 0) {
            continue;
        }
        if (*(void **)(p + P_REMOTE_SOURCE) == 0) {
            continue;
        }
        if (*(const void *const *)(p + P_REMOTE_SOURCE) != (const void *)session) {
            continue;
        }
        if (p[P_IS_LOCAL] == 0 && netSessionIsShuttingDown() != 0) {
            continue;
        }

        state = (unsigned char *)(g_netSession + SESSION_PLAYER_STATE + slot);
        if (*state == 2) {
            continue;
        }
        *state = 2;

        matchHudQueueTimedTextMessage_Metropolis(session + 0x1B0);
        playerDeleteWeaponMobySlots_Metropolis(p);
        mobyUnregisterTrackedSlotMoby_Metropolis(*(void **)(p + P_MOBY));
        vaMobyDeleteFunc_Metropolis(*(void **)(p + P_MOBY));
        *(int *)(p + P_MOBY) = 0;
        *(int *)(p + P_REMOTE_SOURCE) = 0;
        g_playerSlots[slot] = 0;

        playerClearVehicleChildPendingState_Metropolis(p, *(const int *)session);
        family2ObjectMigrateAbandonedOwners_Metropolis();
        guberMobyHandlePlayerLeft_Metropolis(slot, *(const int *)session);
        return;
    }
}
