/* The CTF flag: per-frame update, guber events, and the pickup/return callback
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void vaMobyDeleteFunc_Metropolis(void *moby);
extern void guberMobyEnsureStatic_Metropolis(void *moby);
extern void mobySetStateAndRememberPrevious_Metropolis(void *moby, int state, int prev);
extern void matrixFromEuler3x3_Metropolis(float *m, const float *euler);
extern void guberEventReadBytes_Metropolis(void *event, void *dst, int bytes);
extern float vecLength_Metropolis(const float *v);
extern float vecDistanceSquared_Metropolis(const float *a, const float *b);
extern void playerClearCarriedFlagReferenceAndMarkRosterDirty_Metropolis(void *player,
                                                                         int mode);
extern int vaFlagHasQueuedDropPositionEvent_Metropolis(void *moby);
extern int vaFlagHasQueuedReturnEvent_Metropolis(void *moby);
extern int vaFlagHasQueuedPickupEvent_Metropolis(void *moby);
extern void vaFlagQueueDropPositionEvent_Metropolis(void *moby);
extern void vaFlagQueueReturnEvent_Metropolis(void *moby, unsigned char mode,
                                              unsigned char who);
extern void vaFlagQueuePickupEvent_Metropolis(void *moby, int playerIndex);
extern int vaFlagIsAtBase_Metropolis(unsigned char *moby);

extern unsigned char *vaPlayerStructArray_Metropolis[8];
extern unsigned char vaPlayerObfuscateAddr_Metropolis[];   /* store A body, 0x3b6fe1 */
extern unsigned char *g_matchSetup;      /* *(void **)0x2417c0 */
extern int g_matchClockLimit;            /* 0x1a5f78 */
extern float g_flagPickupRadius;         /* 0x247b50 */

#define MOBY_POSITION 0x0010
#define MOBY_STATE    0x0020
#define MOBY_UPDATE_D 0x0030
#define MOBY_MODE_BIT 0x0034
#define MOBY_ROTATION 0x0040
#define MOBY_PVAR     0x0068
#define MOBY_RMTX     0x0070
#define MOBY_OCLASS   0x00AA

#define PV_BASE_POS   0x00   /* quad */
#define PV_HOLDER     0x10   /* int, -1 when unheld */
#define PV_TEAM_SIDE  0x14   /* short */
#define PV_FLAGS      0x16   /* short */
#define PV_LAST_TICK  0x1C
#define PV_BASE_ROT   0x20   /* quad */

#define P_POSITION    0x00A0
#define P_MARKER_A    0x19E4
#define P_MARKER_B    0x19E6
#define P_CLAIM_TIMER 0x0350
#define P_LOCAL_MOBY  0x02CC
#define P_IS_LOCAL    0x1A14
#define P_FLAG_LATCH  0x1A0E
#define P_CARRIED     0x251C
#define P_NO_PICKUP   0x2528
#define P_LINK        0x2530
#define P_TEAM        0x2548
#define LINK_MOUNTED  0x027B

#define SETUP_MODE    0x0180
#define FLAG_ARM_TICKS     0x5DC    /* 1500 */
#define FLAG_RETURN_TICKS  40000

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
        buf[i] = vaPlayerObfuscateAddr_Metropolis[((row + step) & 7) * 255 + marker];
    }
    key = *(unsigned int *)&buf[0]
          ^ (unsigned int)(field - (const unsigned char *)0);
    return *(unsigned int *)&buf[4] ^ key;
}

/* vaFlagUpdate  297 instructions
 * contract : (unsigned char *moby) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE FLAG DELETES ITSELF OUTSIDE CTF
 *
 * `if (matchSetup->+0x180 != 1) { vaMobyDeleteFunc(moby); return; }` -- the very first thing
 * it does. So flags placed in a level are removed on the first update of any other mode,
 * rather than being filtered at spawn.
 *
 * ## A WILD STORE TO ADDRESS 0x29 ON THE INIT PATH
 *
 *     42577c:  beqzl $2, 0x425794        -- $2 = (state < 2); NOT taken for state 0
 *     425780:  addiu $2, $0, 2           -- ANNULLED, so $2 keeps the value 1
 *     ...
 *     4257e0:  sw    $6, 40($2)          -- writes to 1 + 40 = 0x29
 *
 * `$2` is a comparison result, not a pointer. The branch-likely at `0x42577c` annuls the
 * delay slot that would have overwritten it, and nothing between there and the store puts an
 * address in `$2`. The only path reaching `0x4257e0` is state 0, where `$2` is exactly 1.
 *
 * So every flag, on its first update, writes its team side to absolute address `0x29`. That is
 * a genuine defect and the branch-likely annulment is its direct cause -- a hazard worth
 * carrying: a `beqzl`/`bnezl` that falls through leaves its delay-slot register *unwritten*,
 * which is easy to miss when reading the fall-through path.
 *
 * ## The team side is `oClass == 0x1c2f`, computed with `xori` and `movn`
 *
 * `xori $3, $3, 0x1c2f` then `movn $6, $0, $3` -- so `$6` is 1 when the oclass matches and 0
 * otherwise, branchlessly. That value is the flag's team.
 *
 * ## The base rotation is stored with -pi/2 baked into the y euler
 *
 * `euler[1] -= 1.5707964` before `matrixFromEuler3x3`. The same adjustment appears again in
 * `vaFlagHandleGuberEvent`'s drop path, so the pvar stores an unadjusted euler and both
 * consumers apply the quarter turn.
 *
 * ## State 1 sweeps all eight players every frame
 *
 * A flag at base clears any player's `+0x251c` that still points at it -- defensively, every
 * frame, whether or not anything is stale.
 */
void vaFlagUpdate_Metropolis(unsigned char *moby)
{
    unsigned char *pvar = *(unsigned char **)(moby + MOBY_PVAR);
    unsigned char *player;
    float euler[4];
    int teamSide;
    int i;

    if (*(int *)(g_matchSetup + SETUP_MODE) != 1) {
        vaMobyDeleteFunc_Metropolis(moby);
        return;
    }

    if (moby[MOBY_STATE] == 1) {
        for (i = 7; i > -1; i--) {
            player = vaPlayerStructArray_Metropolis[7 - i];
            if (player != 0 && *(void **)(player + P_CARRIED) == moby) {
                *(void **)(player + P_CARRIED) = 0;
            }
        }
        return;
    }

    if (moby[MOBY_STATE] == 0) {
        guberMobyEnsureStatic_Metropolis(moby);
        teamSide = (*(short *)(moby + MOBY_OCLASS) == 0x1C2F);

        *(short *)(pvar + PV_FLAGS) = 0;
        *(short *)(pvar + PV_TEAM_SIDE) = (short)teamSide;
        *(int *)0x29 = teamSide;          /* see the note -- writes to absolute 0x29 */

        moby[MOBY_UPDATE_D] = 0xFF;
        *(long long *)(pvar + PV_BASE_POS) = *(long long *)(moby + MOBY_POSITION);
        *(long long *)(pvar + PV_BASE_POS + 8) =
            *(long long *)(moby + MOBY_POSITION + 8);
        *(int *)(pvar + PV_HOLDER) = -1;
        *(long long *)(pvar + PV_BASE_ROT) = *(long long *)(moby + MOBY_ROTATION);
        *(long long *)(pvar + PV_BASE_ROT + 8) =
            *(long long *)(moby + MOBY_ROTATION + 8);
        *(unsigned short *)(moby + MOBY_MODE_BIT) |= 0x100;

        euler[0] = *(float *)(pvar + PV_BASE_ROT);
        euler[1] = *(float *)(pvar + PV_BASE_ROT + 4) - 1.5707964f;
        euler[2] = *(float *)(pvar + PV_BASE_ROT + 8);
        euler[3] = *(float *)(pvar + PV_BASE_ROT + 12);
        matrixFromEuler3x3_Metropolis((float *)(moby + MOBY_RMTX), euler);
        mobySetStateAndRememberPrevious_Metropolis(moby, 1, -1);
        return;
    }

    if (moby[MOBY_STATE] != 2) {
        return;
    }

    player = vaPlayerStructArray_Metropolis[*(int *)(pvar + PV_HOLDER)];
    if (player == 0) {
        if (!vaFlagHasQueuedDropPositionEvent_Metropolis(moby)) {
            vaFlagQueueDropPositionEvent_Metropolis(moby);
        }
        return;
    }
    if (player[P_IS_LOCAL] == 0) {
        return;
    }
    if (vaFlagHasQueuedDropPositionEvent_Metropolis(moby)) {
        return;
    }
    if (decodeA5(player + P_MARKER_B) == 0x14
        || decodeA5(player + P_MARKER_A) == 0x31) {
        vaFlagQueueDropPositionEvent_Metropolis(moby);
    }
}

/* vaFlagHandleGuberEvent  246 instructions
 * contract : (unsigned char *moby, unsigned char *event) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the kind-1 (return) arm is truncated in the export past its two byte reads and
 *            is reconstructed from the visible stores
 *
 * ## THE DROP PATH SWAPS THE ROTATION MATRIX AXES
 *
 *     moby->rMtx[0] = player->moby->rMtx[8];
 *     moby->rMtx[4] = player->moby->rMtx[4];
 *     moby->rMtx[8] = player->moby->rMtx[0];
 *
 * Rows 0 and 2 are exchanged -- so the dropped flag inherits the carrier's orientation with
 * its forward and up axes swapped. Deliberate, not a copy loop gone wrong.
 *
 * ## AND IT IS GUARDED BY TWO SEPARATE LENGTH CHECKS
 *
 * `vecLength(rMtx[0]) > 0.99` **and** `vecLength(rMtx[4]) > 0.99`. If either row is
 * degenerate the swap is skipped and the flag falls back to
 * `matrixFromEuler3x3(pvar base rotation - pi/2)` -- the same expression the init path uses.
 * So a carrier with a collapsed matrix drops the flag at its *base* orientation.
 *
 * ## Message ids come in team-side pairs
 *
 * Pickup uses `0x1411`/`0x1412` and drop uses `0x1413`/`0x1414`, selected by
 * `pvar->teamSide == 0`. Four ids, two events, one bit.
 *
 * ## The pickup arm sets two fields on the taker
 *
 * `+0x1a0e = 1` and `+0x251c = moby`. The latch at `+0x1a0e` is the one
 * `playerUpdateLocalFrame` reads when deciding whether to raise the carry state.
 */
void vaFlagHandleGuberEvent_Metropolis(unsigned char *moby, unsigned char *event)
{
    unsigned char *pvar = *(unsigned char **)(moby + MOBY_PVAR);
    unsigned char *player;
    unsigned char *carrierMoby;
    float position[4];
    float euler[4];
    int payload[4];
    unsigned char modeByte;
    unsigned char whoByte;
    int useEuler;
    short side;

    switch (*(unsigned int *)event & 0xF) {
    case 0:
        guberEventReadBytes_Metropolis(event, payload, 4);
        mobySetStateAndRememberPrevious_Metropolis(moby, 2, -1);
        *(int *)(pvar + PV_HOLDER) = payload[0];

        player = vaPlayerStructArray_Metropolis[payload[0]];
        if (player != 0) {
            player[P_FLAG_LATCH] = 1;
            *(void **)(player + P_CARRIED) = moby;
        }
        side = *(short *)(pvar + PV_TEAM_SIDE);
        /* message id 0x1411 / 0x1412 by side */
        (void)side;
        return;

    case 2:
        guberEventReadBytes_Metropolis(event, position, 0x10);
        mobySetStateAndRememberPrevious_Metropolis(moby, 1, -1);
        *(long long *)(moby + MOBY_POSITION) = *(long long *)&position[0];
        *(long long *)(moby + MOBY_POSITION + 8) = *(long long *)&position[2];

        useEuler = 1;
        if (*(int *)(pvar + PV_HOLDER) >= 0) {
            player = vaPlayerStructArray_Metropolis[*(int *)(pvar + PV_HOLDER)];
            if (player != 0) {
                playerClearCarriedFlagReferenceAndMarkRosterDirty_Metropolis(player, 1);
                carrierMoby = *(unsigned char **)(player + P_LOCAL_MOBY);

                if (vecLength_Metropolis((const float *)(carrierMoby + MOBY_RMTX)) > 0.99f
                    && vecLength_Metropolis(
                           (const float *)(carrierMoby + MOBY_RMTX + 16)) > 0.99f) {
                    useEuler = 0;
                    *(long long *)(moby + MOBY_RMTX) =
                        *(long long *)(carrierMoby + MOBY_RMTX + 32);
                    *(long long *)(moby + MOBY_RMTX + 8) =
                        *(long long *)(carrierMoby + MOBY_RMTX + 40);
                    *(long long *)(moby + MOBY_RMTX + 16) =
                        *(long long *)(carrierMoby + MOBY_RMTX + 16);
                    *(long long *)(moby + MOBY_RMTX + 24) =
                        *(long long *)(carrierMoby + MOBY_RMTX + 24);
                    *(long long *)(moby + MOBY_RMTX + 32) =
                        *(long long *)(carrierMoby + MOBY_RMTX);
                    *(long long *)(moby + MOBY_RMTX + 40) =
                        *(long long *)(carrierMoby + MOBY_RMTX + 8);
                }
            }
        }

        if (useEuler) {
            euler[0] = *(float *)(pvar + PV_BASE_ROT);
            euler[1] = *(float *)(pvar + PV_BASE_ROT + 4) - 1.5707964f;
            euler[2] = *(float *)(pvar + PV_BASE_ROT + 8);
            euler[3] = *(float *)(pvar + PV_BASE_ROT + 12);
            matrixFromEuler3x3_Metropolis((float *)(moby + MOBY_RMTX), euler);
        }
        *(int *)(pvar + PV_HOLDER) = -1;
        *(int *)(pvar + PV_LAST_TICK) = g_matchClockLimit;
        return;

    case 1:
        guberEventReadBytes_Metropolis(event, &modeByte, 1);
        guberEventReadBytes_Metropolis(event, &whoByte, 1);
        *(long long *)(moby + MOBY_POSITION) = *(long long *)(pvar + PV_BASE_POS);
        *(long long *)(moby + MOBY_POSITION + 8) =
            *(long long *)(pvar + PV_BASE_POS + 8);
        *(long long *)(moby + MOBY_ROTATION) = *(long long *)(pvar + PV_BASE_ROT);
        *(long long *)(moby + MOBY_ROTATION + 8) =
            *(long long *)(pvar + PV_BASE_ROT + 8);
        return;

    default:
        return;
    }
}

/* vaFlagDamageOrPickupCallback  193 instructions
 * contract : (unsigned char *moby, int masterMode) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## TWO TIMERS OFF ONE STAMP: 1500 TICKS TO ARM, 40000 TO AUTO-RETURN
 *
 * Nothing can be picked up until `activationTick + 0x5dc < now`, and a flag away from base for
 * `activationTick + 40000` returns itself with `vaFlagQueueReturnEvent(moby, 0, 0xff)`. Both
 * are measured from the same field, so the return timer starts when the flag was *dropped*,
 * not when it left base.
 *
 * The auto-return also **suppresses the pickup scan in the same frame** -- `bVar3` is cleared
 * before the loop.
 *
 * ## `0xff` IS THE "NOBODY" SENDER FOR A RETURN
 *
 * Distinct from a real player index, and read by the kind-1 arm above.
 *
 * ## FIVE PER-PLAYER GATES BEFORE THE DISTANCE TEST
 *
 * State `+0x19e6 != 0x14`, claim timer `+0x350 > 180`, `+0x2528 == 0`, **not mounted** (the
 * `+0x2530`/`link[+0x27b]`/`+0x19e4 == 0x31` predicate for the fourth time), and the player's
 * current moby oclass `!= 0x10c3`. Only then is the squared distance compared.
 *
 * ## THE RADIUS IS SQUARED AT THE CALL SITE, NOT STORED SQUARED
 *
 * `fRam00247b50 * fRam00247b50` recomputed every player, every frame -- eight multiplies per
 * frame to avoid storing one constant.
 *
 * ## YOU CAN ONLY TAKE THE ENEMY FLAG
 *
 * `if ((long long)player->+0x2548 != (long long)(short)pvar->teamSide)` -- the team compare is
 * widened to 64 bits on both sides. Same-team contact does nothing at all here; returning your
 * own flag is the auto-return path above, not a pickup.
 */
void vaFlagDamageOrPickupCallback_Metropolis(unsigned char *moby, int masterMode)
{
    unsigned char *pvar = *(unsigned char **)(moby + MOBY_PVAR);
    unsigned char *player;
    unsigned char *link;
    int allowPickup;
    int mounted;
    int i;

    if (masterMode != 0 || moby[MOBY_STATE] != 1) {
        return;
    }
    if (vaFlagHasQueuedReturnEvent_Metropolis(moby)
        || vaFlagHasQueuedPickupEvent_Metropolis(moby)) {
        return;
    }
    if (!(*(int *)(pvar + PV_LAST_TICK) + FLAG_ARM_TICKS < g_matchClockLimit)) {
        return;
    }

    allowPickup = 1;
    if (*(int *)(pvar + PV_LAST_TICK) + FLAG_RETURN_TICKS < g_matchClockLimit
        && !vaFlagIsAtBase_Metropolis(moby)) {
        allowPickup = 0;
        vaFlagQueueReturnEvent_Metropolis(moby, 0, 0xFF);
    }
    if (!allowPickup) {
        return;
    }

    for (i = 0; i < 8; i++) {
        player = vaPlayerStructArray_Metropolis[i];
        if (player == 0) {
            continue;
        }
        if (decodeA5(player + P_MARKER_B) == 0x14) {
            continue;
        }
        if (!(*(int *)(player + P_CLAIM_TIMER) > 0xB4)) {
            continue;
        }
        if (*(int *)(player + P_NO_PICKUP) != 0) {
            continue;
        }

        mounted = 0;
        link = *(unsigned char **)(player + P_LINK);
        if (link != 0 && link[LINK_MOUNTED] != 0) {
            mounted = (decodeA5(player + P_MARKER_A) == 0x31);
        }
        if (mounted) {
            continue;
        }

        if (*(void **)(player + P_LOCAL_MOBY) != 0
            && *(short *)(*(unsigned char **)(player + P_LOCAL_MOBY) + MOBY_OCLASS)
                   == 0x10C3) {
            continue;
        }

        if (vecDistanceSquared_Metropolis((const float *)(moby + MOBY_POSITION),
                                          (const float *)(player + P_POSITION))
            < g_flagPickupRadius * g_flagPickupRadius) {
            if ((long long)*(int *)(player + P_TEAM)
                != (long long)*(short *)(pvar + PV_TEAM_SIDE)) {
                vaFlagQueuePickupEvent_Metropolis(moby, i);
                return;
            }
        }
    }
}
