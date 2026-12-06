/* Effect child-slot management, 109d sibling separation and spatial queries (Task 13, semantic
 * reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int  effectChildListIsFull_Metropolis(void);                  /* 0x3ca068 */
extern void effectChildListRemove_Metropolis(void *childMoby);       /* 0x3ca0a0 */
extern void attachedMobyDeleteChildWithBurst_Metropolis(void *moby); /* 0x3c9d60 */
extern int  randomIntMod_Metropolis(int modulus);                    /* 0x474710 */
extern float randomFloatRange_Metropolis(float lo, float hi);        /* 0x474788 */
extern float randomAngleRadians_Metropolis(void);                    /* 0x474840 */
extern void randomScatterVectorSmall_Metropolis(float a, float b, float *out); /* 0x474950 */
extern float vaFastCosf_Metropolis(float x);                         /* 0x4524a8 */
extern float vaFastSinf_Metropolis(float x);                         /* 0x4524c0 */
extern float vecDistance_Metropolis(const float *a, const float *b);  /* 0x452068 */
extern float vecDistance3_Metropolis(const float *a, const float *b); /* 0x4520a0 */
extern float vecDot3_Metropolis(const float *a, const float *b);      /* 0x451fb0 */
extern float vecLength_Metropolis(const float *v);                    /* 0x451ff0 */
extern void vecNormalizeToLength_Metropolis(float length, float *out, const float *in); /* 0x4521a0 */
extern int  family2ObjectFindDeferredCreateSlotByUid_Metropolis(int uid);          /* 0x52f6d8 */
extern void *family2ObjectNextDeferredCreateSlotObject_Metropolis(int slot, int *index); /* 0x52f710 */

extern void *effectChildList_Metropolis[16];         /* 0x249710 */
extern int   effectChildListCount_Metropolis;        /* 0x249750 */
extern void *mobyActiveUpdateChainHead_Metropolis;   /* 0x2485e8 */
extern float g_effect109dSiblingRadius;              /* 0x247794, gp-relative */
extern float g_effect109dScatterA;                   /* 0x24778c, gp-relative */
extern float g_effect109dScatterB;                   /* 0x247790, gp-relative */

#define MOBY_POSITION    0x0010
#define MOBY_STATE       0x0020   /* byte */
#define MOBY_PCHAIN      0x0028
#define MOBY_PVAR        0x0068
#define MOBY_COLLDATA    0x0098
#define MOBY_OCLASS      0x00AA   /* short */

/* "group" pvars -- the small layout */
#define GPV_CHILD_COUNT  0x0000
#define GPV_CHILDREN     0x0010   /* Moby *[5] */
#define GPV_VECTORS      0x00E0   /* float[5][4] */

/* "109d" pvars -- the large layout */
#define PV_DOT_VECTOR    0x0110
#define PV_CREATE_UID    0x02AC
#define PV_QUEUED_COUNT  0x02FC
#define PV_QUEUED        0x0310

#define CHILD_LIST_SLOTS 16
#define OCLASS_166F      0x166F

/* effectChildListAdd  180 instructions worth of bytes / 45 instructions
 * contract : (void *childMoby) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE COUNT IS *NOT* INCREMENTED ON A SUCCESSFUL ADD
 *
 * This is the single most important thing in the function and it is easy to miss because the
 * increment is physically the last thing in the body. Three paths leave the scan:
 *
 *   - a free slot is found  ->  `b 0x3ca188` with `sw $17,0($6)` in the delay slot: the moby is
 *                               stored and control jumps **past** the increment straight to the
 *                               epilogue;
 *   - the scan runs off the end (16 slots all occupied, which `effectChildListIsFull` just said
 *                               was not the case) -> `b 0x3ca17c`, which *does* increment;
 *   - the list was full -> the replacement path, which increments.
 *
 * So the normal, expected path -- add into a free slot -- leaves `effectChildListCount` alone,
 * while `effectChildListRemove` decrements on every removal. The counter therefore drifts
 * negative over a session. Nothing in the overlay reads it for a decision that I have found, but
 * this is the mechanism behind the "count and list can disagree" note filed against
 * `effectChildListIsFull` in `child_list_and_timers.c` -- that function ignores the count and
 * rescans, which is why the drift is invisible.
 *
 * ## The replacement path nets out to zero
 *
 * When the list is full a random slot 0..15 is evicted: the occupant is burst-deleted, then
 * `effectChildListRemove` is called on it (which decrements), the slot is overwritten, and the
 * tail increments. Net change zero -- correct, but only by accident of two opposite errors.
 *
 * Note the eviction calls **both** `attachedMobyDeleteChildWithBurst` and
 * `effectChildListRemove`, and only then stores. `effectChildListRemove` will clear the slot it
 * is about to be written to, so the store is not redundant -- it must stay after the remove.
 *
 * ## The same global is reached two different ways in one function
 *
 * `effectChildListCount` at `0x249750` is loaded gp-relative on the scan-exhausted path
 * (`lw $2,5648($28)`, $gp = 0x248140) and absolutely on the replacement path
 * (`lui $2,0x25; lw $2,-26800($2)`), and the single store back is absolute. Two addressing
 * modes for one variable in forty-five instructions -- a byte-exact attempt has to reproduce the
 * split, which usually means the two paths came from different inline expansions.
 *
 * ## Duplicated scan pointer
 *
 * `$4` (read cursor) and `$6` (write cursor) advance in lockstep from the same base and are
 * always equal; `$3` is a third copy taken in a delay slot. Reproducing this needs the two
 * separate pointer variables Ghidra shows (`piVar2`/`piVar4`), not one.
 */
void effectChildListAdd_Metropolis(void *childMoby)
{
    void **read;
    void **write;
    int i;

    if (effectChildListIsFull_Metropolis() == 0) {
        read = effectChildList_Metropolis;
        write = read;
        i = 0;
        do {
            if (*read == 0) {
                *write = childMoby;   /* returns here -- no increment */
                return;
            }
            i++;
            write = write + 1;
            read = read + 1;
        } while (i < CHILD_LIST_SLOTS);
    } else {
        void **slot = &effectChildList_Metropolis[randomIntMod_Metropolis(CHILD_LIST_SLOTS)];

        attachedMobyDeleteChildWithBurst_Metropolis(*slot);
        effectChildListRemove_Metropolis(*slot);
        *slot = childMoby;
    }
    effectChildListCount_Metropolis = effectChildListCount_Metropolis + 1;
}

/* effect109dGroupHasNearbySibling  164 bytes / 41 instructions
 * contract : (Moby *groupMoby, Moby *candidate) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the pvar layout -- see the offset conflict below
 *
 * ## THE CHILD COUNT IS RE-READ FROM MEMORY ON EVERY ITERATION
 *
 * `lw $2,0($19)` appears three times: once as the entry guard and once on each of the two paths
 * that reach the loop tail. GCC will not cache it across the `vecDistance3` call, so a callee
 * that shrinks `childCount` shortens this loop mid-flight. Preserve the reload; hoisting it into
 * a local changes the emitted loop.
 *
 * ## OFFSET CONFLICT AT PVAR +0x00 -- RECORDED, NOT RESOLVED
 *
 * This function and `effect109dGroupRandomTen` below read `moby->pVar[+0x00]` as a signed word
 * child count and `+0x10` as a `Moby *[5]`. But `effect109dGroupStartCooldown` and
 * `effect109dGroupTickCooldown` (`child_list_and_timers.c`) read `+0x00` as a `short` timer and
 * `+0x02` as a byte flag -- overlapping the same word. Ghidra itself types the two families with
 * two different structs (`Effect109dGroupPVars` here, a raw pointer there), and the large "109d"
 * functions further down this file use a third layout entirely (`+0x110`, `+0x2ac`, `+0x2fc`,
 * `+0x310`).
 *
 * At least two distinct pvar shapes are in play behind the shared "109d" naming. I have not
 * found a call site that proves which oclass gets which, so I have not renamed anything. Do not
 * assume a single struct.
 *
 * ## Delay-slot detail
 *
 * The pvar load `lw $19,104($4)` sits in the delay slot of the null-candidate test, so it runs
 * even when the function is about to return false on a null candidate. Harmless -- `pVar` is
 * always present on a live moby -- but it is a real memory read on the early-out path.
 *
 * `beqzl $4, tail` (null child slot) annuls its `lw $2,0($19)` when the slot is occupied, and the
 * self-comparison's delay slot computes `&child->position` unconditionally even when the branch
 * to the tail is taken. Both are dead work on one path each.
 *
 * The `addiu $2,$0,1` that produces the `true` return sits in the delay slot of a **non-likely**
 * `bc1t`, so `$2` is set to 1 whether or not the branch is taken and is then clobbered by the
 * next `lw $2,0($19)`. Do not read that as a flag that survives.
 */
int effect109dGroupHasNearbySibling_Metropolis(void *groupMoby, void *candidate)
{
    unsigned char *pvar = *(unsigned char **)((unsigned char *)groupMoby + MOBY_PVAR);
    void **children;
    int i;

    if (candidate == 0) {
        return 0;
    }
    if (*(int *)(pvar + GPV_CHILD_COUNT) <= 0) {
        return 0;
    }

    children = (void **)(pvar + GPV_CHILDREN);
    i = 0;
    do {
        void *child = *children;

        if (child != 0 && child != candidate) {
            float d = vecDistance3_Metropolis(
                          (const float *)((unsigned char *)child + MOBY_POSITION),
                          (const float *)((unsigned char *)candidate + MOBY_POSITION));
            if (d < g_effect109dSiblingRadius) {
                return 1;
            }
        }
        i++;
        children = children + 1;
    } while (i < *(int *)(pvar + GPV_CHILD_COUNT));

    return 0;
}

/* effect109dGroupRandomTen  180 bytes / 45 instructions
 * contract : (Moby *groupMoby) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the two scatter constants are read but their meaning is not recoverable from here
 *
 * ## THE SEPARATION RESPONSE SHRINKS THE VECTOR INSTEAD OF PUSHING APART
 *
 * When a child is found to have a sibling inside `g_effect109dSiblingRadius`, the reaction is
 * `vecNormalizeToLength(0.5f * |v|, v, v)` -- that is, halve the vector in place. There is no
 * direction term at all: nothing is computed from the *offending* sibling's position. Two
 * children that crowd each other simply both slow down, and if they are still crowded next frame
 * they halve again, converging on zero rather than separating. Whatever `+0xe0` is (a velocity or
 * a target offset -- the callers will say), this is a damping, not a repulsion.
 *
 * `vecNormalizeToLength` renormalises and rescales, so a zero-length vector goes through a
 * divide by its own length. Whether that traps depends on the callee; flagged, not chased.
 *
 * ## FIVE SLOTS, NOT TEN -- THE "TEN" IS THE DIE
 *
 * `$19` starts at 4 and the loop is `bgez`, so the body runs for 4,3,2,1,0: **five** iterations.
 * The ten in the name is `randomIntMod(10)` -- each slot gets an independent 1-in-10 chance per
 * call of being re-scattered. The child array (`+0x10`, stride 4) and the vector array (`+0xe0`,
 * stride 16) are therefore both five entries long, which is also the length of the oclass table
 * in `effectOClassIs109dGroup`.
 *
 * ## GHIDRA DROPPED THE SECOND FLOAT ARGUMENT TO THE SCATTER CALL
 *
 * The export renders `randomScatterVectorSmall_Metropolis(uRam0024778c, vec)`. The assembly loads
 * **two** gp-relative floats, `$f12 = [0x24778c]` and `$f13 = [0x247790]`, before the call. This
 * is the same float-argument loss already catalogued for the widget setters (batch 80) and the
 * child-effect creators (batch 84): Ghidra recovers `$f12` and stops. Take float arity from the
 * `lwc1`s into `$f12`+ immediately before the `jal`, never from the export.
 *
 * ## The vector cursor advances in two places
 *
 * `addiu $16,$16,16` appears once in the `beqzl` delay slot (no nearby sibling -> annulled if
 * there is one) and once after the normalize. Exactly one increment per iteration either way, but
 * they are two distinct instructions, not a common tail.
 *
 * The child pointer is re-loaded from `+0x10` on both sides of the scatter branch (`lw $5,0($17)`
 * in the branch-likely delay slot and again at the join) because the scatter call may write it.
 */
void effect109dGroupRandomTen_Metropolis(void *groupMoby)
{
    unsigned char *pvar = *(unsigned char **)((unsigned char *)groupMoby + MOBY_PVAR);
    void **children = (void **)(pvar + GPV_CHILDREN);
    float *vec = (float *)(pvar + GPV_VECTORS);
    int n = 4;

    do {
        void *candidate;

        if (randomIntMod_Metropolis(10) == 0) {
            randomScatterVectorSmall_Metropolis(g_effect109dScatterA, g_effect109dScatterB, vec);
        }
        candidate = *children;

        if (effect109dGroupHasNearbySibling_Metropolis(groupMoby, candidate)) {
            float len = vecLength_Metropolis(vec);
            vecNormalizeToLength_Metropolis(len * 0.5f, vec, vec);
        }
        vec = vec + 4;
        n--;
        children = children + 1;
    } while (n >= 0);
}

/* effect109dPruneInactiveQueuedChildren  172 bytes / 43 instructions
 * contract : (Moby *moby) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## REMOVING AN ELEMENT SKIPS THE ONE THAT REPLACES IT
 *
 * The compaction is a correct memmove -- everything above `i` slides down one and the count is
 * decremented -- but the index still advances. `$5` is set to `i + 1` in the `beqz` delay slot at
 * `0x3e7420` (a **non-likely** branch, so it lands even when the shift loop is skipped entirely),
 * and the loop tail does `$4 = $5`. So after a removal at `i` the next iteration examines `i + 1`,
 * and the entry that just slid *into* `i` is never tested.
 *
 * A run of two adjacent dead children therefore leaves the second one queued for at least one
 * more pass. This is the classic erase-while-iterating defect and it is genuinely in the ROM --
 * reproduce it, do not fix it. It joins the four `va` defects in the same category.
 *
 * ## Three states are removed, and they are tested in two different ways
 *
 *     if ((unsigned char)(state + 3) < 2)   -> states 0xfd and 0xfe  (i.e. -3 and -2 signed)
 *     else if (state == 0x25)               -> state 37, '%'
 *
 * The first is the standard GCC range-test idiom for `state == -3 || state == -2` on an unsigned
 * char; the second is a plain compare. That asymmetry means the source almost certainly wrote
 * them as separate comparisons and GCC only found the pair -- so `{-3, -2}` are adjacent for a
 * reason and 37 is unrelated.
 *
 * Note that `state` is loaded with `lbu` (unsigned) but Ghidra prints `char cVar1` and then
 * compares against `'%'`; the values 0xfd/0xfe only look negative because of that.
 *
 * ## It is a leaf with no frame at all
 *
 * No `$29` adjustment, no `$31` save -- forty-three instructions of pure pointer work. The
 * queued count at `+0x2fc` is re-loaded from memory **five** separate times because the
 * compaction store `sw $2,-4($3)` may alias it; a local copy would change the emitted code.
 *
 * The array base is held in both `$7` and `$8` (a duplicated pointer, the same idiom as
 * `effectChildListAdd`), and the `i * 4` scaling appears twice -- once before the loop and once
 * in the tail delay slot -- because the loop is entered below the first `sll`.
 */
void effect109dPruneInactiveQueuedChildren_Metropolis(void *moby)
{
    unsigned char *pvar = *(unsigned char **)((unsigned char *)moby + MOBY_PVAR);
    void **queued = (void **)(pvar + PV_QUEUED);
    int i = 0;

    if (*(int *)(pvar + PV_QUEUED_COUNT) <= 0) {
        return;
    }

    do {
        unsigned char state = *((unsigned char *)queued[i] + MOBY_STATE);

        if ((unsigned char)(state + 3) < 2 || state == 0x25) {
            int j = i + 1;

            while (j < *(int *)(pvar + PV_QUEUED_COUNT)) {
                queued[j - 1] = queued[j];
                j++;
            }
            *(int *)(pvar + PV_QUEUED_COUNT) = *(int *)(pvar + PV_QUEUED_COUNT) - 1;
        }
        i = i + 1;   /* advances even after a removal -- see above */
    } while (i < *(int *)(pvar + PV_QUEUED_COUNT));
}

/* effect109dClearSiblingMoby98IfVectorActive  172 bytes over two ranges / 43 instructions
 * contract : (Moby *moby) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `+0x110` is treated as a 3-vector because `vecDot3` is the consumer; nothing here
 *            proves it is a direction rather than, say, a plane normal
 *
 * ## THE ONLY SIDE EFFECT LIVES IN A BRANCH-LIKELY DELAY SLOT
 *
 *     bc1tl 0x3e727c
 *       sw   $0,152($16)      <- sibling->collData = 0
 *
 * `bc1tl` is branch-likely: the store executes **only when the branch is taken**, i.e. only when
 * `0.0 < dot(self->pvar[+0x110], sibling->pvar[+0x110])`, and is annulled on fall-through. The
 * whole purpose of the function is inside an annulled slot. Write it as the body of the `if` --
 * but a byte-exact attempt must get GCC to fill that slot, which usually means the source had the
 * store as the sole statement of the `if`.
 *
 * This is the same shape as the `vaFlagUpdate` store-to-`0x29` finding (batch 91), except there
 * the annulment produced a bug and here it is the intended behaviour.
 *
 * ## A null object ends the walk instead of skipping it
 *
 * The loop condition is `next != 0 && next->object != 0`. A deferred-create slot whose object
 * pointer at `+0x1c` is null terminates the entire iteration, so any siblings behind it are never
 * visited. Whether that can happen depends on
 * `family2ObjectNextDeferredCreateSlotObject`; recorded, not chased.
 *
 * ## Comparison against zero via a register, and an early restore
 *
 * The threshold is `mtc1 $0, $f20` -- a float zero built from `$0`, not loaded from a pool -- and
 * the test is `c.lt.s $f20, $f0` (`0.0 < dot`), so a dot of exactly zero does **not** clear.
 *
 * `ld $16,16($29)` appears twice: once in the delay slot of the loop-exit branch and once at the
 * join. The epilogue restore is scheduled into a delay slot, which is why the two copies exist.
 *
 * ## A dead instruction sits inside the function's address span
 *
 * The body ranges are `0x3e7218-0x3e7253` and `0x3e7258-0x3e72c7`: the word at `0x3e7254` is
 * excluded. It is a `nop` stranded after the unconditional `b 0x3e7288` and its delay slot --
 * unreachable padding, not code. Worth knowing when comparing sizes: the function is 172 bytes of
 * *reachable* body inside a 176-byte span.
 */
void effect109dClearSiblingMoby98IfVectorActive_Metropolis(void *moby)
{
    unsigned char *pvar = *(unsigned char **)((unsigned char *)moby + MOBY_PVAR);
    int slot = family2ObjectFindDeferredCreateSlotByUid_Metropolis(
                   *(int *)(pvar + PV_CREATE_UID));
    int index = 0;
    void *entry;

    while ((entry = family2ObjectNextDeferredCreateSlotObject_Metropolis(slot, &index)) != 0) {
        unsigned char *sibling = *(unsigned char **)((unsigned char *)entry + 0x1C);

        if (sibling == 0) {
            break;
        }
        if (sibling != (unsigned char *)moby) {
            unsigned char *siblingPvar = *(unsigned char **)(sibling + MOBY_PVAR);
            float dot = vecDot3_Metropolis((const float *)(pvar + PV_DOT_VECTOR),
                                           (const float *)(siblingPvar + PV_DOT_VECTOR));
            if (0.0f < dot) {
                *(void **)(sibling + MOBY_COLLDATA) = 0;
            }
        }
        index = index + 1;
    }
}

/* effectFindNearestOClass166f  164 bytes / 41 instructions
 * contract : (Moby *from) -> Moby *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## 9999.0 IS A RANGE CAP, NOT JUST A SEED
 *
 * The running best distance starts at `0x461c3c00` = 9999.0f and the test is strict `<`. A
 * `0x166f` moby farther away than 9999 units is therefore **never** returned, even when it is the
 * only one in the level. The function silently means "nearest within 9999", and a caller that
 * treats a null return as "none exist" is wrong at long range.
 *
 * ## The whole active chain is walked, unfiltered
 *
 * It starts at `mobyActiveUpdateChainHead` (`0x2485e8`) and follows `+0x28` to the end, testing
 * `oClass` at `+0xaa` against `0x166f`. There is no early exit -- the full chain is traversed on
 * every call regardless of how close the first hit is.
 *
 * ## Ghidra's shape is an artefact of three branch-likely delay slots
 *
 * The export contains `pMVar3 = pMVar2->pChain` written out three separate times inside an
 * if/else ladder. In the assembly there is one `lw $16,40($16)`, replicated into the delay slots
 * of `bnel` (class mismatch), `bc1fl` (not closer) and the fall-through. Reconstruct it as a
 * single advance at the bottom of the loop; the triplication is the decompiler, not the source.
 *
 * Note this calls `vecDistance` (`0x452068`) while `effect109dGroupHasNearbySibling` above calls
 * `vecDistance3` (`0x4520a0`). Two different distance routines, 56 and 48 bytes -- they are not
 * interchangeable and the choice is presumably 4-component vs 3-component.
 */
void *effectFindNearestOClass166f_Metropolis(void *from)
{
    unsigned char *m = (unsigned char *)mobyActiveUpdateChainHead_Metropolis;
    void *best = 0;
    float bestDistance = 9999.0f;

    while (m != 0) {
        if (*(short *)(m + MOBY_OCLASS) == OCLASS_166F) {
            float d = vecDistance_Metropolis((const float *)((unsigned char *)from + MOBY_POSITION),
                                             (const float *)(m + MOBY_POSITION));
            if (d < bestDistance) {
                bestDistance = d;
                best = m;
            }
        }
        m = *(unsigned char **)(m + MOBY_PCHAIN);
    }
    return best;
}

/* effect1a1bVectorWithinArenaBounds  148 bytes / 37 instructions
 * contract : (const float *v) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE BOUNDS ARE INCLUSIVE AND THE CONSTANT REGISTER IS REUSED
 *
 * `$f0` is built with `lui $1,0xc120; mtc1 $1,$f0` -- that is -10.0f assembled in an integer
 * register and moved across, not loaded from a literal pool. It serves all three lower tests and
 * is then **overwritten** with +10.0f (`0x41200000`) for the three upper tests. One register,
 * two constants; a reconstruction that keeps two named constants live may schedule differently.
 *
 * Both ends use `c.lt.s` with the bound on the failing side -- `x < -10` fails, `10 < x` fails --
 * so the box is closed: exactly ±10.0 passes.
 *
 * Despite the name there is nothing arena-shaped about ±10 in world units (world positions in
 * this overlay are in units of 1024). This is far more likely a normalised or local-space vector
 * test. The Ghidra symbol is carried, not endorsed.
 *
 * ## An annulled load on the very first test
 *
 *     bc1fl 0x3e9fec
 *       lwc1 $f2,4($4)      <- y, loaded only if x passed
 *
 * `y` is not fetched at all when `x < -10`. Only `x` (`$f3`) is loaded unconditionally; `y` and
 * `z` are fetched lazily as the tests progress. So this function reads between 4 and 12 bytes of
 * the vector depending on the data -- relevant if it is ever pointed at the tail of a buffer.
 *
 * ## Two separate `return 0` tails
 *
 * `0x3e9fe4` (shared by the three lower tests) and `0x3ea054` (shared by the two upper ones),
 * with the second one's zero produced in a delay slot at `0x3ea038` before the branch that uses
 * it. Ghidra's nested `if` with two `return 0` statements mirrors this correctly -- keep both.
 */
int effect1a1bVectorWithinArenaBounds_Metropolis(const float *v)
{
    if (v[0] < -10.0f || v[1] < -10.0f || v[2] < -10.0f) {
        return 0;
    }
    if (10.0f < v[0]) {
        return 0;
    }
    if (10.0f < v[1] || 10.0f < v[2]) {
        return 0;
    }
    return 1;
}

/* effect1a91RandomHorizontalVector  156 bytes / 39 instructions
 * contract : (float lo, float hi, float *out) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the argument *order* in the original source is unrecoverable -- see below
 *
 * ## IT IS NOT A UNIFORM DISC: THE SECOND ANGLE SURVIVES AS A LENGTH SCALE
 *
 *     r  = randomFloatRange(lo, hi);
 *     a1 = randomAngleRadians();
 *     a2 = randomAngleRadians();
 *     out.x = cos(a1) * sin(a2) * r;
 *     out.y = sin(a1) * sin(a2) * r;
 *     out.z = 0;
 *
 * This is the standard spherical construction with the `cos(a2) * r` z-term replaced by a hard
 * zero -- but `sin(a2)` is left multiplying x and y. The result is a horizontal vector whose
 * length is `r * sin(a2)`, not `r`, so the magnitude is biased toward zero and the requested
 * `[lo, hi]` range is an upper bound rather than the actual distribution. If the intent was "a
 * random horizontal vector of length in [lo,hi]", `sin(a2)` should have been dropped along with
 * the z term. Recorded as behaviour, not corrected.
 *
 * ## `sin(a2)` IS COMPUTED TWICE
 *
 * `vaFastSinf` is called with `$f12 = $f22` at both `0x4159c4` and `0x4159e4` -- the same
 * argument, in the same register, with no intervening write. Four transcendental calls where
 * three would do. That is a source-level duplication (the two component expressions were each
 * written out in full), so a byte-exact reconstruction must write it the same way; a common
 * subexpression would collapse it.
 *
 * ## The out pointer is in `$4` while the range is in `$f12`/`$f13`
 *
 * Nothing marshals arguments before the `randomFloatRange` call -- `$f12` and `$f13` are passed
 * straight through from this function's own caller. Under the EE ABI float and integer argument
 * registers are assigned **independently**, so `(float lo, float hi, float *out)` and
 * `(float *out, float lo, float hi)` compile to the identical register assignment and the
 * assembly cannot distinguish them. I have kept Ghidra's order; treat it as arbitrary.
 *
 * ## The epilogue is interleaved with live float math
 *
 * `out.z = 0` is stored, then `$31`, `$f22`, `$f21`, `$f23` are restored, and only *then* does
 * the final `mul.s $f20,$f20,$f23` run and `out.y` get written -- using `$f23` after its stack
 * slot has been reloaded into it (a harmless reload of the same value). `$f20` is restored last,
 * after its final use. Do not tidy the ordering; it is the register allocator's, and it is the
 * kind of detail that decides whether the tail matches.
 */
void effect1a91RandomHorizontalVector_Metropolis(float lo, float hi, float *out)
{
    float r = randomFloatRange_Metropolis(lo, hi);
    float a1 = randomAngleRadians_Metropolis();
    float a2 = randomAngleRadians_Metropolis();

    out[0] = vaFastCosf_Metropolis(a1) * vaFastSinf_Metropolis(a2) * r;
    out[2] = 0.0f;
    out[1] = vaFastSinf_Metropolis(a1) * vaFastSinf_Metropolis(a2) * r;
}
