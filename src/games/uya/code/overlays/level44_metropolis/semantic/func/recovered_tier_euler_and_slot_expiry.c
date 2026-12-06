/* Recovered direct-call euler accumulation and slot expiry (Task 16, unnamed recovered-call
 * tier -- not linked). Brief: .agents/tasks/16_unnamed_directcall_tier.md */
#include "uya_overlay_types.h"

extern float angleAddWrapPi_Metropolis(float angle, float delta);   /* 0x452f08 */

extern int g_rocketSlotKey[];    /* 0x2472b8, stride 8 -- reached gp-relative */
extern int g_rocketSlotStamp[];  /* 0x2472bc, stride 8 -- reached absolutely, SAME record */
extern int g_frameStamp;         /* 0x1a5f78 */

#define ROCKET_SLOTS   8
#define SLOT_TTL       2000

/* metropolisRecoveredDirectCall_0047bb78  92 bytes / 23 instructions
 * proposed : eulerAddWrapped  == metropolisRecoveredDirectCall_0047bb78 0x47bb78
 * evidence : three calls to `angleAddWrapPi` on the three components of two vectors; sole caller
 *            `mobyUpdateEffectMotionStandard`.
 * contract : (float *dst, const float *src) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE COMPONENTS ARE PROCESSED z, y, x -- DESCENDING
 *
 *     dst[2] = angleAddWrapPi(dst[2], src[2]);   /- +0x08 -/
 *     dst[1] = angleAddWrapPi(dst[1], src[1]);   /- +0x04 -/
 *     dst[0] = angleAddWrapPi(dst[0], src[0]);   /- +0x00 -/
 *
 * The offsets in the assembly run `8, 4, 0`. A forward `for (i = 0; i < 3; i++)` loop -- or three
 * statements in x, y, z order -- emits the loads and stores in the opposite sequence. This is the
 * fourth descending-order construct in the tier after `cameraResetPlayerSlotRecords` (batch 2),
 * `playerResetRecordSentinels` (batch 9) and Task 13's `effectChildListClear`. **Descending is
 * this codebase's default; check the direction before writing any loop.**
 *
 * ## Each addition is a real call -- there is no inlining and no loop
 *
 * Three separate `jal`s with the operands marshalled in each delay slot (`lwc1 $f13,N($17)`), and
 * the result stored immediately after each returns. `$16`/`$17` hold the two vectors across all
 * three calls, which is the only reason two callee-saved registers are used.
 *
 * Wrapping is `angleAddWrapPi`'s business, not this function's -- it adds and wraps to
 * (-pi, pi]. Treating the operands as plain floats loses that.
 */
void eulerAddWrapped_Metropolis(float *dst, const float *src)
{
    dst[2] = angleAddWrapPi_Metropolis(dst[2], src[2]);
    dst[1] = angleAddWrapPi_Metropolis(dst[1], src[1]);
    dst[0] = angleAddWrapPi_Metropolis(dst[0], src[0]);
}

/* metropolisRecoveredDirectCall_003f7a68  100 bytes / 25 instructions
 * proposed : rocketSlotInvalidateIfRecent  == metropolisRecoveredDirectCall_003f7a68 0x3f7a68
 * evidence : sole caller `miniRocketTubeShotCreate`; it scans eight paired records for a matching
 *            key and clears the key when the record's stamp is inside a 2000-tick window.
 * contract : (int key) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `0x1a5f78` -- see the conflict note below
 *
 * ## TWO FIELDS OF ONE RECORD, REACHED TWO DIFFERENT WAYS
 *
 *     addiu $5,$28,-3720      ; 0x2472b8  -- gp-relative, the key
 *     addiu $6,$6,29372       ; 0x2472bc  -- absolute,    the stamp
 *
 * These are four bytes apart and both advance by 8 per iteration, so they are the two halves of a
 * single 8-byte record -- yet one is addressed through `$gp` and the other through `lui`. This is
 * the **fifth** sighting of the split-addressing tell, and the tightest: not two paths through one
 * function, but two fields of one struct in one loop. It reliably means the two symbols were
 * declared separately rather than as a struct.
 *
 * ## A MATCH DOES NOT END THE SCAN UNLESS THE RECORD IS RECENT
 *
 *     if (key matches) {
 *         if (frameStamp - 2000 < slotStamp) { slot = -1; return; }   /- recent: kill and stop -/
 *         /- stale: fall through and keep scanning -/
 *     }
 *
 * So several slots may carry the same key, and only a *recent* one is invalidated. A stale match
 * is skipped silently and the loop continues -- which is why the function cannot be written as a
 * find-then-act.
 *
 * The clear writes `-1`, the same "empty" sentinel as `playerResetRecordSentinels` (batch 9) and
 * `activeRecordFindHandleByKey` (batch 12). Consistent across the tier for word-sized slots, while
 * `0xff` fills byte-sized ones.
 *
 * ## CONFLICT -- `0x1a5f78` was named a packet tag in Task 13
 *
 * Task 13 batch 114 read `0x1a5f78` as `g_family2PacketTag`, purely because
 * `effect109dQueueDetachChildEvent` passes it to `family2ObjectBuildPacketHeader`. Here it is
 * arithmetic: `value - 2000` compared against a per-slot stamp, which only makes sense for a
 * **monotonic frame or time counter**.
 *
 * A frame counter passed into a packet header is entirely plausible -- packets carry timestamps --
 * so the likeliest resolution is that the Task 13 name is wrong rather than that these are
 * different globals. **Recorded, not renamed**; the third open conflict in this tier.
 */
void rocketSlotInvalidateIfRecent_Metropolis(int key)
{
    int i = 0;

    do {
        if (g_rocketSlotKey[i * 2] == key) {
            if (g_frameStamp - SLOT_TTL < g_rocketSlotStamp[i * 2]) {
                g_rocketSlotKey[i * 2] = -1;
                return;
            }
        }
        i++;
    } while (i < ROCKET_SLOTS);
}
