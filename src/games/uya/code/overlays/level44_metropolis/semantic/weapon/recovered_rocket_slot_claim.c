/* Recovered direct-call rocket-tube slot claim (Task 16, unnamed recovered-call tier --
 * not linked). Brief: .agents/tasks/16_unnamed_directcall_tier.md */
#include "uya_overlay_types.h"

extern unsigned char g_rocketTubeSlotTable[];   /* 0x386820, rows of 96 bytes (batch 13) */
extern int g_rocketSlotKey[];                   /* 0x2472b8, stride 8 (batch 16) */
extern int g_rocketSlotStamp[];                 /* 0x2472bc, stride 8 (batch 16) */
extern int g_rocketRowIndex;                    /* 0x1a5e58 */
extern int g_frameStamp;                        /* 0x1a5f78 */

#define ROW_STRIDE     96
#define CELL_COUNT     24
#define RESERVE_SLOTS  8
#define SLOT_TTL       2000

/* metropolisRecoveredDirectCall_003f7930  304 bytes over two ranges / 76 instructions
 * proposed : rocketTubeClaimSlot  == metropolisRecoveredDirectCall_003f7930 0x3f7930
 * evidence : sole caller `miniRocketTubePatchLaunchEventPayload`; it scans the same 96-byte row
 *            `rocketTubeReleaseSlot` clears (batch 13) and reserves in the same 8-entry key/stamp
 *            array `rocketSlotInvalidateIfRecent` walks (batch 16).
 * contract : (void) -> int   (cell index, or -1 when the row is full)
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `0x1a5e58` (the row index) is unnamed elsewhere
 *
 * ## THE THIRD FUNCTION OVER ONE PAIR OF STRUCTURES -- THE SET IS NOW CLOSED
 *
 * | function | batch | role |
 * |---|---|---|
 * | `rocketTubeClaimSlot` (`0x3f7930`) | this | allocate a cell and reserve it |
 * | `rocketSlotInvalidateIfRecent` (`0x3f7a68`) | 16 | invalidate a recent reservation |
 * | `rocketTubeReleaseSlot` (`0x3f7ad0`) | 13 | clear the cell on teardown |
 *
 * All three are adjacent in memory (`0x3f7930`, `0x3f7a68`, `0x3f7ad0`) and all three touch
 * `0x386820` and/or `0x2472b8`. **The neighbour-sweep rule pays off a fourth time** -- reading any
 * one of these first makes the other two legible, and together they pin the row/cell/reservation
 * model that none of them states alone.
 *
 * ## A CELL IS ONLY FREE IF NO *RECENT* RESERVATION CLAIMS IT
 *
 *     for (cell = 0; cell < 24; cell++) {
 *         if (row[cell] != 0) continue;              /- occupied outright -/
 *         for (i = 0; i < 8; i++) {
 *             if (key[i] != cell) continue;
 *             if (g_frameStamp - 2000 < stamp[i]) goto nextCell;   /- recent: taken -/
 *             key[i] = -1;                                        /- stale: reclaim -/
 *         }
 *         ... cell is free ...
 *     }
 *
 * A zero cell is not sufficient -- the reservation array is consulted, and a **stale** entry
 * (older than 2000 ticks) is actively cleared to `-1` as the scan passes it. So this function
 * garbage-collects expired reservations as a side effect of allocating, and the same 2000-tick
 * window as `rocketSlotInvalidateIfRecent` governs both.
 *
 * The stale-clear store sits in a `beql` **annulled** slot, so it lands only on the iteration
 * where the key matched.
 *
 * ## THE INNER SCAN IS ENTERED TWICE, FROM TWO DIFFERENT TESTS
 *
 * `key[0]` is compared against the cell index **before** the loop (`bne $2,$6`), and the loop then
 * re-tests it at `$5 == 0`. The peeled-first-iteration shape seen in batches 12, 19, 20 and 22 --
 * here it costs a duplicated compare rather than a duplicated advance.
 *
 * ## RESERVATION USES `-1` AS FREE, AND FALLS BACK TO NO RESERVATION AT ALL
 *
 * If all eight reservation slots are occupied, the loop exits through `beqz $2,0x3f7a48` and the
 * function **returns the cell index anyway**, without recording a reservation. So a full
 * reservation array does not block allocation -- it silently drops the bookkeeping, and the cell
 * is then only protected by its own non-zero contents.
 *
 * ## A dead word inside the span
 *
 * `body_ranges` is `0x3f7930-0x3f7a1b, 0x3f7a20-0x3f7a63`: the word at `0x3f7a1c` is excluded --
 * padding stranded after the unconditional `b 0x3f7a44` and its delay slot. 304 reachable bytes in
 * a 308-byte span, the same shape as `effect109dClearSiblingMoby98IfVectorActive` in Task 13.
 */
int rocketTubeClaimSlot_Metropolis(void)
{
    unsigned char *row = g_rocketTubeSlotTable + g_rocketRowIndex * ROW_STRIDE;
    int cell;
    int i;

    for (cell = 0; cell < CELL_COUNT; cell++) {
        if (*(int *)(row + cell * 4) != 0) {
            continue;
        }

        for (i = 0; i < RESERVE_SLOTS; i++) {
            if (g_rocketSlotKey[i * 2] != cell) {
                continue;
            }
            if (g_frameStamp - SLOT_TTL < g_rocketSlotStamp[i * 2]) {
                break;                      /* a recent reservation holds this cell */
            }
            g_rocketSlotKey[i * 2] = -1;    /* stale -- reclaim it */
        }
        if (i < RESERVE_SLOTS) {
            continue;
        }

        for (i = 0; i < RESERVE_SLOTS; i++) {
            if (g_rocketSlotKey[i * 2] == -1) {
                g_rocketSlotKey[i * 2] = cell;
                g_rocketSlotStamp[i * 2] = g_frameStamp;
                break;
            }
        }
        return cell;                        /* returned even if no reservation was free */
    }
    return -1;
}
