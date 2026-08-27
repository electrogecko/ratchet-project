/* Recovered direct-call helpers over the 109d owner table and queued-child list (Task 16,
 * unnamed recovered-call tier -- not linked). Brief: .agents/tasks/16_unnamed_directcall_tier.md */
#include "uya_overlay_types.h"

extern void *g_effect109dOwners[8];   /* 0x2495c0 */

#define MOBY_PVAR         0x0068

/* small ("group") pvars -- pinned in Task 13 batch 114 */
#define GPV_LIST_COUNT    0x0000
#define GPV_OWNER_HANDLE  0x0004

/* large ("109d") pvars */
#define PV_FIELD_26C      0x026C
#define PV_QUEUED_COUNT   0x02FC
#define PV_QUEUED         0x0310
#define PV_FLAG_33E       0x033E   /* byte */

#define OWNER_TABLE_SLOTS 8

/* metropolisRecoveredDirectCall_003e67d8  72 bytes / 18 instructions
 * proposed : effect109dOwnerTargetListCount  == metropolisRecoveredDirectCall_003e67d8 0x3e67d8
 * evidence : it walks the identical eight-slot table at 0x2495c0 that
 *            `effect109dOwnerTargetListRemove` walks (batch 114), matches on the same
 *            `pvars[+0x04]` owner handle, and returns the same `pvars[+0x00]` list count. Its
 *            sole call site tests the result with `bnez`, i.e. as "does this owner have targets".
 * contract : (int ownerHandle) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## IT INDEPENDENTLY CONFIRMS THE BATCH-114 PVAR LAYOUT
 *
 * Task 13 left the small "group" pvar layout flagged as **unresolved**: `+0x00` reads as a signed
 * word list count in some functions and as a `short` timer with a byte flag at `+0x02` in the
 * cooldown pair. This function is a third independent sighting of the word reading -- table
 * `0x2495c0`, handle at `+0x04`, count at `+0x00` -- and it *returns* `+0x00` to a caller that
 * uses it as a count.
 *
 * That does not settle the conflict, but it moves the weight: three functions now read `+0x00` as
 * a word here, one pair reads it as a short elsewhere. The likeliest reading is two different
 * pvar shapes sharing the `109d` name, which is what the effect note already says. Still not
 * renaming anything.
 *
 * ## THE RETURN VALUE IS LOADED IN THE `jr` DELAY SLOT
 *
 *     jr $31
 *       lw $2,0($3)        ; pvars[+0x00]
 *
 * The successful-match path returns through its own `jr`, entirely separate from the
 * fall-off-the-end path at `0x3e6818` which returns zero the same way. Two returns, two delay
 * slots, one of them a load. A single-exit reconstruction schedules differently.
 *
 * ## The slot counter advances on empty slots too
 *
 * `addiu $6,$6,1` sits in the delay slot of the "slot is null" branch, so null slots are counted
 * against the eight-slot bound exactly like occupied ones. Same three-increment-site shape as
 * `effect109dOwnerTargetListRemove`.
 *
 * ## The handle comes from a double indirection at the call site
 *
 *     lw $3,-28320($28)     ; *(int **)0x2412a0   -- the mission-def pointer (batch 114)
 *     lw $2,4($3)
 *     jal ...
 *       lw $4,56($2)        ; handle = def[+0x04][+0x38]
 *
 * `0x2412a0` is the same double-indirected global that `effect109dQueueDetachChildEvent` reads,
 * reached gp-relative here. The owner handle is therefore a field of a mission/def record, not a
 * moby handle.
 */
int effect109dOwnerTargetListCount_Metropolis(int ownerHandle)
{
    void **owners = g_effect109dOwners;
    int slot = 0;

    do {
        unsigned char *owner = (unsigned char *)*owners;

        if (owner != 0) {
            unsigned char *pvars = *(unsigned char **)(owner + MOBY_PVAR);

            if (*(int *)(pvars + GPV_OWNER_HANDLE) == ownerHandle) {
                return *(int *)(pvars + GPV_LIST_COUNT);
            }
        }
        slot++;
        owners = owners + 1;
    } while (slot < OWNER_TABLE_SLOTS);

    return 0;
}

/* metropolisRecoveredDirectCall_003e6880  68 bytes / 17 instructions
 * proposed : effect109dPropagateReleaseToQueuedChildren  == metropolisRecoveredDirectCall_003e6880 0x3e6880
 * evidence : the sole call site sets `pvars[+0x33e] = 1` on the *parent* one instruction before
 *            the `jal`, and this function sets the same `+0x33e` on every queued child. It sits
 *            immediately after `vaSoundPlayByOClassFunc(11, ..., 0x109d)`, the same release sound
 *            `effect109dReleaseAndDetach` plays (batch 114).
 * contract : (Moby *moby, int value) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `+0x26c` is written and never read here; the sole call site loads its value from
 *            `*$16` with no visible provenance, so I cannot say what it means
 *
 * ## THE CALLER SETS THE FLAG ON ITSELF AND THIS SETS IT ON THE CHILDREN
 *
 *     sb  $3,830($19)        ; parent pvars[+0x33e] = 1
 *     jal 0x3e6880
 *       lw $5,0($16)
 *
 * `+0x33e` is a third byte flag in the same cluster as `+0x33c` and `+0x33d`, which
 * `effect109dDetachQueuedChild` writes (batch 114). Seeing the parent and every child receive the
 * same one on the release path is what identifies it as a **propagated** state rather than a
 * per-moby latch.
 *
 * ## It reloads the child count every iteration but snapshots nothing else
 *
 * `lw $2,764($7)` reappears at the bottom of the loop, so a callee that shortened the queue would
 * shorten this loop -- except there is no callee: the body is six instructions of pure stores.
 * GCC reloaded it because the `sw` through `$3` may alias the count. The same aliasing artefact as
 * `effect109dPruneInactiveQueuedChildren`; reproduce the reload.
 *
 * ## The constant 1 is hoisted above the loop
 *
 * `addiu $8,$0,1` is computed once before the loop head and stored through `$8` on every
 * iteration, rather than rematerialised. Contrast `effect109dDetachQueuedChild`, which burned two
 * callee-saved registers on the same literal. Small difference, but it is the kind that decides a
 * byte match.
 *
 * ## No guard on the child pointer
 *
 * `queued[i]` is dereferenced straight to `->pVar` with no null test, unlike
 * `effect109dGroupHasNearbySibling` which checks. A null in the queue faults here.
 */
void effect109dPropagateReleaseToQueuedChildren_Metropolis(void *moby, int value)
{
    unsigned char *pvars = *(unsigned char **)((unsigned char *)moby + MOBY_PVAR);
    void **queued;
    int i;

    if (*(int *)(pvars + PV_QUEUED_COUNT) <= 0) {
        return;
    }

    queued = (void **)(pvars + PV_QUEUED);
    i = 0;
    do {
        unsigned char *child = (unsigned char *)*queued;
        unsigned char *cpv = *(unsigned char **)(child + MOBY_PVAR);

        i++;
        cpv[PV_FLAG_33E] = 1;
        *(int *)(cpv + PV_FIELD_26C) = value;
        queued = queued + 1;
    } while (i < *(int *)(pvars + PV_QUEUED_COUNT));
}
