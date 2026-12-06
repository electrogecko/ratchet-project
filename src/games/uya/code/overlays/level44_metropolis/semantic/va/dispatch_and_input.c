/* Moby function-table dispatch, pad history search, guber master lookup, part update loop
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void *vaSoundPlayFunc_Metropolis(int def, unsigned int flags, void *moby, int a);
extern void networkClearPacketHandlers_Metropolis(void);
extern void netTeardownA_Metropolis(int a);   /* 0x1999a8 */
extern void netTeardownB_Metropolis(int a);   /* 0x1999b0 */

extern unsigned char mobyFunctionsTable_Metropolis[];
extern unsigned char mobyFunctionsIndexByMClass_Metropolis[];
extern unsigned char mobyFallbackFunctionsIndexByMClass_Metropolis[];
extern short mobyLoadedOClassByMClass_Metropolis[];
extern unsigned char mobyMClassByOClass_Metropolis[];
extern unsigned char partUpdateVtable_Metropolis[];   /* 0x292d80 */

extern int g_defaultPadHistoryDepth;   /* 0x225a90 */
extern int g_pendingMode;              /* 0x242a90 */
extern signed char g_modeDisabled[];   /* 0x242a78 */
extern int g_modeStackDepth;           /* 0x243568 */
extern int g_modeStack[];              /* 0x2487b0 */
extern int g_modeChangeArgA;           /* 0x243560 */
extern int g_modeChangeArgB;           /* 0x243564 */
extern void *g_modeChangeFlagPtr;      /* 0x24356c */
extern int g_currentMode;              /* 0x2412a8 */
extern unsigned char *guberMasterPoolBaseByFamily_Metropolis;
extern unsigned char *guberMasterPoolStrideByFamily_Metropolis;
extern unsigned char *guberMasterActiveListByFamily_Metropolis;
extern unsigned char *g_partArrayBase;   /* 0x248808 */
extern int g_partArrayCount;             /* 0x248810 */
extern unsigned char *g_partIterCursor;  /* 0x248828 */
extern unsigned char *g_partIterEnd;     /* 0x24882c */
extern void *g_partIterReturnAddr;       /* 0x248820 */

#define MOBY_OCLASS   0x00AA
#define MOBY_MCLASS   0x00AC
#define MOBY_PPARENT  0x00B8
#define MOBY_PCLASS   0x00B0

#define FUNCS_GET_OBJECT  0x00
#define FUNCS_GET_DAMAGER 0x04
#define FUNCS_ENTRY_SIZE  9      /* words, not bytes -- see the note */

#define PAD_DEFAULT_STATE 0x225900
#define PAD_HISTORY_DEPTH 400
#define PAD_RING_INDEX    0x018E
#define PAD_RING_BASE     0x01E0
#define PAD_RING_SLOTS    30

#define PART_SIZE 0x40

/* vaGetMobyFunctions  28 instructions
 * contract : (unsigned char *moby) -> unsigned char *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## IT NEVER RETURNS NULL, WHICH MAKES A CHECK IN `vaGetDamager` DEAD
 *
 * Both arms return a table pointer -- the real one if the mclass's loaded oclass still
 * matches the moby's, the fallback otherwise. There is no null path. `vaGetDamager` below
 * tests the result against null anyway, and that branch is unreachable.
 *
 * ## The staleness check is the whole point
 *
 * `mobyLoadedOClassByMClass[mclass] == moby->oClass` asks whether the class slot still holds
 * the class this moby was created against. If a level swap reused the slot, the moby gets a
 * *fallback* function table rather than the wrong one. So mobys can outlive their class data
 * and degrade instead of crashing.
 *
 * ## The table index is scaled by 9, not by a power of two
 *
 * `index * 9` on a word-typed base, so entries are 36 bytes -- nine function pointers. An
 * odd stride, which is why the emitted code uses a multiply rather than a shift.
 */
unsigned char *vaGetMobyFunctions_Metropolis(unsigned char *moby)
{
    unsigned char mclass = moby[MOBY_MCLASS];

    if (mobyLoadedOClassByMClass_Metropolis[mclass] == *(short *)(moby + MOBY_OCLASS)) {
        return &mobyFunctionsTable_Metropolis[
            mobyFunctionsIndexByMClass_Metropolis[mclass] * FUNCS_ENTRY_SIZE * 4];
    }
    return &mobyFunctionsTable_Metropolis[
        mobyFallbackFunctionsIndexByMClass_Metropolis[mclass] * FUNCS_ENTRY_SIZE * 4];
}

/* vaGetMobyFunctionsByOClass  35 instructions
 * contract : (int oClass) -> unsigned char *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The same lookup starting from an oclass instead of a moby -- and unlike its sibling this
 * one **can** return null, when the oclass maps to mclass `0xff`. So the two functions have
 * different contracts despite sharing a name stem and a body.
 *
 * The oclass comparison here is widened to 64 bits (`(longlong)` on both sides) where the
 * moby version compares shorts. Same result, different instructions.
 */
unsigned char *vaGetMobyFunctionsByOClass_Metropolis(int oClass)
{
    unsigned char mclass = mobyMClassByOClass_Metropolis[oClass];

    if (mclass == 0xFF) {
        return 0;
    }
    if ((long long)mobyLoadedOClassByMClass_Metropolis[mclass] == (long long)oClass) {
        return &mobyFunctionsTable_Metropolis[
            mobyFunctionsIndexByMClass_Metropolis[mclass] * FUNCS_ENTRY_SIZE * 4];
    }
    return &mobyFunctionsTable_Metropolis[
        mobyFallbackFunctionsIndexByMClass_Metropolis[mclass] * FUNCS_ENTRY_SIZE * 4];
}

/* vaPadRingBitsOn  36 instructions
 * contract : (int buttonMask, int lookbackFrames, int *outAge, void *padState) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE SECOND ARGUMENT IS A LOOKBACK DEPTH IN FRAMES, NOT AN OPCODE
 *
 * This corrects how every earlier reconstruction reads its call sites. The function searches
 * a thirty-entry ring of past pad states, newest first, for up to `lookbackFrames` frames,
 * and returns `bits & buttonMask` from the first frame that has any of them -- zero if none
 * does. So it answers **"was this button down within the last N frames"**.
 *
 * That makes several call sites read correctly for the first time. In
 * `playerTryHandleWeaponFireInput` the charge-release path computes
 * `code = ((int)chargeFrames - base) * 2`, floors it at 1 and caps it at 15, then passes it
 * here -- a *longer charge grants a longer input window*, saturating at fifteen frames. Read
 * as an opcode it was meaningless; read as a lookback it is a charge-scaled buffer.
 *
 * The constants elsewhere are all small frame counts: 3, 5, 8, 10, 14, 15, 18.
 *
 * ## A null pad state substitutes a global, and takes its depth from a different place
 *
 * `padState = 0x225900` and the depth comes from `0x225a90` rather than `padState + 400`.
 * The two are not the same address, so the default path is not simply the global's own
 * field.
 *
 * ## The requested depth is clamped down, never up
 *
 * `if (available < requested) requested = available;` -- so asking for more history than the
 * pad has recorded silently shortens the window instead of failing.
 *
 * ## The ring index is re-read from memory on every iteration
 *
 * `sVar1 = *(short *)(padState + 0x18e)` sits inside the loop, at the bottom. If the pad is
 * updated concurrently the search can straddle two different head positions. Reproduce the
 * reload.
 *
 * ## `outAge` is optional and the value is loaded twice around the branch
 *
 * Both arms of the null check re-read `*puVar4`. One load hoisted above would be equivalent
 * and shorter.
 */
int vaPadRingBitsOn_Metropolis(int buttonMask, int lookbackFrames, int *outAge,
                               void *padState)
{
    unsigned char *pad;
    int available;
    int i = 1;

    if (padState == 0) {
        pad = (unsigned char *)PAD_DEFAULT_STATE;
        available = g_defaultPadHistoryDepth;
    } else {
        pad = (unsigned char *)padState;
        available = *(int *)(pad + PAD_HISTORY_DEPTH);
    }

    if (available < lookbackFrames) {
        lookbackFrames = available;
    }
    if (lookbackFrames + 1 <= 1) {
        return 0;
    }

    for (;;) {
        short head = *(short *)(pad + PAD_RING_INDEX);
        unsigned int *slot = (unsigned int *)(pad + PAD_RING_BASE
                                              + (((head - i) + PAD_RING_SLOTS)
                                                 % PAD_RING_SLOTS) * 4);

        if ((*slot & buttonMask) != 0) {
            if (outAge != 0) {
                *outAge = i - 1;
                return *slot & buttonMask;
            }
            return *slot & buttonMask;
        }
        i++;
        if (i >= lookbackFrames + 1) {
            return 0;
        }
    }
}

/* vaGetDamager  39 instructions
 * contract : (unsigned char *moby) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## `vaGetMobyFunctions` IS CALLED TWICE IN A ROW ON THE SAME MOBY
 *
 * The result of the first call is tested against null and then **thrown away**; the else arm
 * calls it again. Since the function never returns null (see above), the test always takes
 * the else, so the emitted code makes two identical calls on every invocation and the first
 * one's result is never used.
 *
 * ## The parent walk climbs to the root, discarding what it finds
 *
 *     while (parent != 0) { moby = moby->pParent; parent = moby->pParent; }
 *
 * It stops at the moby whose parent is null -- the root -- and the object is then fetched
 * from *that*. So a damager attributed to a child moby is reported against the top of its
 * hierarchy. The loop variable is reset to null on every iteration of the test, which is why
 * a failed walk returns null rather than the last object.
 */
void *vaGetDamager_Metropolis(unsigned char *moby)
{
    unsigned char *funcs;
    void *result;
    void *parent;

    funcs = vaGetMobyFunctions_Metropolis(moby);
    if (funcs == 0) {
        parent = *(void **)(moby + MOBY_PPARENT);
    } else {
        funcs = vaGetMobyFunctions_Metropolis(moby);
        result = (*(void *(**)(void *))(funcs + FUNCS_GET_DAMAGER))(moby);
        if (result != 0) {
            return result;
        }
        parent = *(void **)(moby + MOBY_PPARENT);
    }

    result = 0;
    while (parent != 0) {
        result = 0;
        moby = *(unsigned char **)(moby + MOBY_PPARENT);
        parent = *(void **)(moby + MOBY_PPARENT);
    }

    funcs = vaGetMobyFunctions_Metropolis(moby);
    if (funcs != 0) {
        result = (*(void *(**)(void *))(funcs + FUNCS_GET_OBJECT))(moby);
    }
    return result;
}

/* vaSoundMobyPlayFunc  41 instructions
 * contract : (int soundIndex, unsigned int flags, unsigned char *moby) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Plays a sound from the moby's class sound table and registers the handle so the sound
 * follows the moby.
 *
 * ## THREE SEPARATE WAYS TO DECLINE, ALL RETURNING -1
 *
 * A null moby, a null class, a null sound table, or an index past the class's sound count.
 * The count is a **byte** at `class + 0xd` and the comparison is widened to 64 bits, so a
 * negative index passes the bound check -- the guard is `count <= index`, not
 * `(unsigned)index >= count`.
 *
 * ## The registration writes three fields at three different strides from one base
 *
 * `handle * 0x80` indexes a table at `0x1fe280`-ish, and the three stores land at `+0x28`,
 * `-0x04` and `-0x16` from it. The middle one is written through a differently-based symbol
 * (`&DAT_001fe27c + iVar2`), which is why the offsets look inconsistent.
 */
int vaSoundMobyPlayFunc_Metropolis(int soundIndex, unsigned int flags, unsigned char *moby)
{
    unsigned char *cls;
    int handle;

    if (moby == 0) {
        return -1;
    }
    cls = *(unsigned char **)(moby + 0x24);
    if (cls == 0) {
        return -1;
    }
    if (*(void **)(cls + 0x28) == 0 || (long long)cls[0xD] <= (long long)soundIndex) {
        return -1;
    }

    handle = (int)vaSoundPlayFunc_Metropolis(
        *(int *)(cls + 0x28) + soundIndex * 0x20, flags, moby, 0);
    if (handle >= 0) {
        int slot = handle * 0x80;

        *(int *)(slot + 0x1FE2A8) = -1;
        *(unsigned char **)(slot + 0x1FE27C) = moby;
        *(short *)(slot + 0x1FE26A) = (short)soundIndex;
    }
    return handle;
}

/* vaModeRequestChange  41 instructions
 * contract : (int mode, int push, int argA, int argB, unsigned char *ackFlag) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the fifth parameter arrives in `$t0` as a pointer -- another instance of the
 *            extended-register ABI. Ghidra reports it as `in_t0_lo`/`in_t0_hi`
 *
 * ## FOUR RETURN CODES, AND SUCCESS IS 0
 *
 *     0   accepted
 *    -1   a change is already pending
 *    -2   push requested but the stack is full (depth > 7)
 *    -3   the mode is disabled in `g_modeDisabled[]`
 *
 * The codes are assigned by successive overwrites rather than early returns, so a request
 * that is both pending *and* disabled reports -3 -- the last test wins, not the first.
 *
 * ## The acknowledge flag is cleared before any validation
 *
 * `*ackFlag = 0` runs at the top, so a rejected request still clears the caller's flag.
 *
 * ## The stack stores the CURRENT mode, not the requested one
 *
 * `g_modeStack[depth++] = g_currentMode`. So a push saves where to come back to, which is
 * what `vaModePopStackedChange` restores into `g_pendingMode`.
 *
 * ## A negative mode skips the disabled lookup but not the disabled test
 *
 * `cVar2 = 0` is set first and only overwritten when `mode >= 0`, so a negative mode is
 * never reported as disabled -- it falls through to whatever the earlier tests decided.
 */
int vaModeRequestChange_Metropolis(int mode, int push, int argA, int argB,
                                   unsigned char *ackFlag)
{
    signed char disabled = 0;
    int result;

    if (ackFlag != 0) {
        *ackFlag = 0;
    }

    result = -1;
    if (g_pendingMode == -2) {
        result = 0;
    }
    if (push == 1 && g_modeStackDepth > 7) {
        result = -2;
    }
    if (mode >= 0) {
        disabled = g_modeDisabled[mode];
    }
    if (disabled != 0) {
        result = -3;
    }

    if (result == 0) {
        g_pendingMode = mode;
        g_modeChangeArgA = argA;
        g_modeChangeArgB = argB;
        g_modeChangeFlagPtr = ackFlag;
        if (push == 1) {
            g_modeStack[g_modeStackDepth] = g_currentMode;
            g_modeStackDepth++;
        }
    }
    return result;
}

/* vaGetMaster  34 instructions
 * contract : (int uid) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE UID CARRIES ITS OWN POOL SELECTOR AND INDEX
 *
 *     family = (uid >> 0x16) & 0x3c      -- bits 22..27, pre-scaled to a byte offset
 *     index  = uid & 0xfff               -- low twelve bits
 *
 * The shift-and-mask yields a *word offset* directly rather than a family number, so the
 * three parallel tables are indexed without a further multiply. Sixteen families, 4096
 * objects each.
 *
 * ## The direct hit is verified, and a miss falls back to a linked-list scan
 *
 * `pool[index]->uid != uid` means the slot has been recycled, so the function walks the
 * family's active list instead. A uid whose index slot was reused therefore still resolves,
 * at O(n).
 *
 * ## The list walk reads `uid` before the loop and again at the bottom
 *
 * `iVar1 = pGVar2->uid` appears twice -- once before the `while` and once as its last
 * statement. A `do`/`while` would need one. Reproduce both.
 */
void *vaGetMaster_Metropolis(int uid)
{
    unsigned int family = ((unsigned int)uid >> 0x16) & 0x3C;
    unsigned char *master;
    int foundUid;

    master = (unsigned char *)(*(int *)(&guberMasterPoolBaseByFamily_Metropolis + family)
                               + (uid & 0xFFF)
                                     * *(int *)(&guberMasterPoolStrideByFamily_Metropolis
                                                + family));
    if (*(int *)master == uid) {
        return master;
    }

    master = *(unsigned char **)(&guberMasterActiveListByFamily_Metropolis + family);
    if (master == 0) {
        return 0;
    }
    foundUid = *(int *)master;
    while (foundUid != uid) {
        master = *(unsigned char **)(master + 4);
        if (master == 0) {
            return 0;
        }
        foundUid = *(int *)master;
    }
    return master;
}

/* vaUpdateParts  34 instructions
 * contract : (void) -> void
 * confidence: medium-high
 * matchable: NO -- mechanical retail classes: trapping-arithmetic:add,trapping-arithmetic:addi; evidence: Trapping arithmetic — NO
 * risks    : the store of the return address to `0x248820` is read from `$31` before the
 *            function writes it; Ghidra reports it as `unaff_retaddr`. The store is certain,
 *            what reads it is not established here
 *
 * The particle update loop: walks a flat 64-byte-per-entry array and dispatches each live
 * part through a type-indexed table.
 *
 * ## THE ITERATION CURSOR IS A GLOBAL, SO CALLBACKS CAN MOVE IT
 *
 * `g_partIterCursor` is written before each callback and **re-read after it returns**, along
 * with `g_partIterEnd`. So a part updater that deletes its own part -- which every updater in
 * `part_updaters_and_ui.c` does -- can compact the array underneath the loop and adjust both
 * the cursor and the end. The loop is not a simple `for` over a fixed range and cannot be
 * rewritten as one.
 *
 * ## Liveness is the sign bit of byte 1
 *
 * `if (-1 < (char)pbVar1[1])` -- a *signed* test on a byte, so parts with the high bit set
 * are skipped. Skipped parts do not prefetch and do not touch the cursor globals.
 *
 * ## The next entry is prefetched before the callback, not after
 *
 * `prefetch(lVar2, 0)` with `lVar2 = part + 0x40` runs inside the live branch, ahead of the
 * dispatch -- so the prefetch is issued for an address the callback may invalidate.
 *
 * ## The end pointer is recomputed as `(count + 1) * 64`, one entry past the last
 *
 * Written to the global once at the top. The `+ 1` means the terminator is the slot after
 * the last valid one.
 */
void vaUpdateParts_Metropolis(void)
{
    unsigned char *part = g_partArrayBase;

    g_partIterEnd = g_partArrayBase + (g_partArrayCount + 1) * PART_SIZE;

    for (;;) {
        if (part == g_partIterEnd) {
            return;
        }
        if ((signed char)part[1] >= 0) {
            g_partIterCursor = part + PART_SIZE;
            (*(void (**)(void *))&partUpdateVtable_Metropolis[part[0] * 4])(part);
            part = g_partIterCursor;
        } else {
            part += PART_SIZE;
        }
    }
}

/* vaShutdownNetworkedGameplaySystems  21 instructions
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE LOOP CLEARS TWO FIELDS PER SLOT BUT THE BOUND CHECK SITS BETWEEN THEM
 *
 *     while (true) {
 *         slot[0x570] = 0;
 *         if (slot + 0x5c0 > 0x2286ff) break;
 *         slot[0xb2c] = 0;
 *         slot += 0x5c0;
 *     }
 *
 * So the **last slot gets only its first field cleared**. Whether that is intentional or a
 * missing statement, it is what the code does: eight slots of `0x5c0` bytes from `0x225900`,
 * and the eighth keeps whatever was in `+0xb2c`.
 *
 * ## Two unnamed teardown calls precede everything
 *
 * `0x1999a8(0)` and `0x1999b0(0)` -- adjacent addresses, both taking a single zero. They are
 * outside the overlay's symbol table.
 */
void vaShutdownNetworkedGameplaySystems_Metropolis(void)
{
    unsigned char *slot = (unsigned char *)0x225900;

    netTeardownA_Metropolis(0);
    netTeardownB_Metropolis(0);
    networkClearPacketHandlers_Metropolis();
    *(int *)0x225E6C = 0;

    for (;;) {
        *(int *)(slot + 0x570) = 0;
        if ((unsigned int)(slot + 0x5C0) > 0x2286FF) {
            return;
        }
        *(int *)(slot + 0xB2C) = 0;
        slot += 0x5C0;
    }
}
