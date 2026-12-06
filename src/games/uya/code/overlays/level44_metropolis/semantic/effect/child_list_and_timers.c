/* Effect child list, small tick helpers and oclass tests (Task 13, semantic reconstruction --
 * not linked). */
#include "uya_overlay_types.h"

extern void effectMotionTransformVectorToMobyLocal_Metropolis(void *moby, float *out,
                                                              const float *v, void *ctx);
extern void *effectOClass0307Create_Metropolis(const float *position, const float *rotation,
                                               unsigned char alphaStep, float initialScale,
                                               float perFrameScaleFactor);

extern void *effectChildList_Metropolis[16];   /* 0x249710 */
extern int effectChildListCount_Metropolis;
extern int g_effect109dGroupOClasses[5];       /* 0x2476a8 */
extern unsigned char g_effectDefaultAnchor[];  /* 0x242ab0 */

#define MOBY_PVAR       0x0068
#define MOBY_STATE_TMR  0x0096   /* short */

#define PV_COOLDOWN_TMR 0x0000   /* short */
#define PV_COOLDOWN_ON  0x0002

#define CHILD_LIST_SLOTS 16

/* effectChildListClear  12 instructions
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## IT WALKS BACKWARDS WHERE ITS TWO SIBLINGS WALK FORWARDS
 *
 *     p = &DAT_0024974c; i = 0xf;
 *     do { *p = 0; i--; p--; } while (-1 < i);
 *
 * Sixteen slots cleared from the **last** down to the first, while `effectChildListIsFull`
 * and `effectChildListRemove` both scan from `effectChildList_Metropolis` upwards. The base
 * address only appears in this function as its *end* (`0x24974c` = base + 15*4), which is why
 * it does not share the symbol.
 *
 * The same descending-clear idiom as `vaEnterNetworkedGameplaySystems` (batch 83). Reproduce
 * the direction: the forward loop produces different addressing.
 *
 * ## It does not reset the count
 *
 * `effectChildListCount_Metropolis` is decremented by `effectChildListRemove` but never
 * cleared here, so a clear leaves the count stale.
 */
void effectChildListClear_Metropolis(void)
{
    void **p = &effectChildList_Metropolis[15];
    int i = 15;

    do {
        *p = 0;
        i--;
        p--;
    } while (i > -1);
}

/* effectChildListIsFull  14 instructions
 * contract : (void) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE COUNTER IS INCREMENTED BEFORE THE TEST
 *
 * `i++` sits above the null check and the bound is `i < 0x10`, so the loop visits all sixteen
 * slots but the emitted comparison differs from a plain `for (i = 0; i < 16; i++)`.
 *
 * It ignores `effectChildListCount_Metropolis` entirely and scans for a null slot instead --
 * so the count and the list can disagree without this function noticing.
 */
int effectChildListIsFull_Metropolis(void)
{
    void **p = effectChildList_Metropolis;
    int i = 0;

    do {
        i++;
        if (*p == 0) {
            return 0;
        }
        p++;
    } while (i < CHILD_LIST_SLOTS);
    return 1;
}

/* effectChildListRemove  17 instructions
 * contract : (void *childMoby) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Clears the first matching slot and decrements the count. A moby appearing twice would leave
 * the second entry behind; a moby not present leaves the count untouched.
 */
void effectChildListRemove_Metropolis(void *childMoby)
{
    void **p = effectChildList_Metropolis;
    int i = 0;

    do {
        i++;
        if (*p == childMoby) {
            *p = 0;
            effectChildListCount_Metropolis--;
            return;
        }
        p++;
    } while (i < CHILD_LIST_SLOTS);
}

/* effectSpawnLinkedStateObject  8 instructions
 * contract : (unsigned int owner, unsigned char *pvar, unsigned int a, unsigned int b,
 *             const float *position) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE QUAD COPY IS LAST, AFTER FOUR WORD STORES INTO THE *SECOND* QUAD
 *
 * `pvar[0x10]`, `[0x14]`, `[0x1c]` and `[0x20]` are written, and only then is `pvar[0x00]`
 * overwritten wholesale from `position`. Nothing overlaps, but the ordering means a reader
 * that assumes the vector lands first will misread the scheduling.
 *
 * Note `pvar[0x18]` is skipped -- a gap between `+0x14` and `+0x1c`.
 */
void effectSpawnLinkedStateObject_Metropolis(unsigned int owner, unsigned char *pvar,
                                             unsigned int a, unsigned int b,
                                             const float *position)
{
    *(unsigned int *)(pvar + 0x10) = a;
    *(unsigned int *)(pvar + 0x14) = b;
    *(unsigned int *)(pvar + 0x1C) = owner;
    *(unsigned int *)(pvar + 0x20) = 1;
    *(long long *)(pvar + 0x00) = *(long long *)&position[0];
    *(long long *)(pvar + 0x08) = *(long long *)&position[2];
}

/* effect109dTickMoby96Timer  8 instructions
 * contract : (unsigned char *moby) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## `-1` IS AN "OFF" SENTINEL AND THE TIMER COUNTS *UP*
 *
 * `if (t != -1) t++;` -- so this is an age, not a countdown, and a timer parked at `-1` is
 * frozen. Note that a timer legitimately reaching `-1` by overflow would freeze permanently;
 * at one tick per frame that is about eighteen minutes.
 *
 * Contrast the `vaFastDecTime*` family, which counts down and treats zero as the terminal.
 */
void effect109dTickMoby96Timer_Metropolis(unsigned char *moby)
{
    if (*(short *)(moby + MOBY_STATE_TMR) != -1) {
        *(short *)(moby + MOBY_STATE_TMR) = *(short *)(moby + MOBY_STATE_TMR) + 1;
    }
}

/* effect109fTickStateTimer  8 instructions
 * contract : (unsigned char *moby) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the two functions are identical only if `Moby.stateTimer` is at `+0x96`;
 *            Ghidra names the field in one and gives the raw offset in the other
 *
 * ## AN EIGHTH TWIN PAIR
 *
 * Byte-for-byte the same eight instructions as `effect109dTickMoby96Timer` above. One is
 * typed against `Moby *` and the other against a raw `int`, which is the only reason they
 * decompile differently.
 */
void effect109fTickStateTimer_Metropolis(unsigned char *moby)
{
    if (*(short *)(moby + MOBY_STATE_TMR) != -1) {
        *(short *)(moby + MOBY_STATE_TMR) = *(short *)(moby + MOBY_STATE_TMR) + 1;
    }
}

/* effectTargetListEmitterResolveStateField  7 instructions
 * contract : (int oClass, int fieldKey, int *sizeOut) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## A ONE-KEY VERSION OF `weaponPickupResolveStateField`
 *
 * Same contract, same size-out convention, same four-byte block -- but only key `0` is valid
 * and the address is a bare literal rather than gp-relative. The `oClass` parameter is
 * accepted and never read.
 *
 * Unlike the weapon version there is no "compute a zero on the branch that does not need it"
 * artefact; this one is as small as the shape allows.
 */
void *effectTargetListEmitterResolveStateField_Metropolis(int oClass, int fieldKey,
                                                          int *sizeOut)
{
    if (fieldKey != 0) {
        return 0;
    }
    *sizeOut = 4;
    return (void *)0x247C90;
}

/* effectOClassIs109dGroup  14 instructions
 * contract : (int oClass) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * A linear scan of a **five-entry** table at `0x2476a8`. The same increment-before-test shape
 * as `effectChildListIsFull`.
 *
 * The table address is a bare literal, not a symbol -- so the five oclasses that make up a
 * "109d group" are only discoverable by reading that memory.
 */
int effectOClassIs109dGroup_Metropolis(int oClass)
{
    int *p = g_effect109dGroupOClasses;
    int i = 0;

    do {
        i++;
        if (*p == oClass) {
            return 1;
        }
        p++;
    } while (i < 5);
    return 0;
}

/* effectMotionGetLocalZComponent  10 instructions
 * contract : (void *moby, const float *v, void *ctx) -> float
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## IT TRANSFORMS A WHOLE VECTOR TO READ ONE COMPONENT
 *
 * `effectMotionTransformVectorToMobyLocal` writes four floats into a stack buffer and this
 * returns the word at `+0x08` -- the z. The other three are computed and discarded on every
 * call.
 */
float effectMotionGetLocalZComponent_Metropolis(void *moby, const float *v, void *ctx)
{
    float local[4];

    effectMotionTransformVectorToMobyLocal_Metropolis(moby, local, v, ctx);
    return local[2];
}

/* effect109dGroupStartCooldown  10 instructions
 * contract : (unsigned char *moby) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Returns false when a cooldown is already running, so the caller can tell a fresh start from
 * a redundant one. The timer is zeroed *before* the flag is set.
 */
int effect109dGroupStartCooldown_Metropolis(unsigned char *moby)
{
    unsigned char *pvar = *(unsigned char **)(moby + MOBY_PVAR);

    if (pvar[PV_COOLDOWN_ON] != 0) {
        return 0;
    }
    *(short *)(pvar + PV_COOLDOWN_TMR) = 0;
    pvar[PV_COOLDOWN_ON] = 1;
    return 1;
}

/* effect109dGroupTickCooldown  16 instructions
 * contract : (unsigned char *moby) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE FLAG IS TESTED FOR EQUALITY WITH 1, NOT FOR TRUTH
 *
 * `if (active == 1 && ...)` -- so a cooldown flag set to any other non-zero value never ticks
 * down and never clears. `effect109dGroupStartCooldown` only ever writes 1, but the
 * asymmetry is real and must be preserved.
 *
 * ## The increment happens inside the condition
 *
 * `(t = timer + 1, timer = t, 300 < (short)t)` -- the store lands whether or not the bound is
 * exceeded, so the timer advances even on the frame it is about to be reset.
 *
 * The bound is compared **as a signed short** after the increment, so a timer that somehow
 * exceeded 32767 would wrap negative and never expire.
 */
void effect109dGroupTickCooldown_Metropolis(unsigned char *moby)
{
    unsigned char *pvar = *(unsigned char **)(moby + MOBY_PVAR);
    unsigned short t;

    if (pvar[PV_COOLDOWN_ON] != 1) {
        return;
    }
    t = (unsigned short)(*(short *)(pvar + PV_COOLDOWN_TMR) + 1);
    *(short *)(pvar + PV_COOLDOWN_TMR) = (short)t;
    if ((short)t > 300) {
        *(short *)(pvar + PV_COOLDOWN_TMR) = 0;
        pvar[PV_COOLDOWN_ON] = 0;
    }
}

/* effectOClass0307CreateAtDefaultAnchor  10 instructions
 * contract : (const float *position, unsigned char alphaStep, float initialScale,
 *             float perFrameScaleFactor) -> Moby *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : source-level float/integer ordering is ABI-ambiguous; roles are proven by the
 *            corrected callee and five call sites
 *
 * ## CORRECTION: FOUR ARGUMENTS AND A RETURN, NOT TWO ARGUMENTS AND VOID
 *
 * The prior reconstruction followed Ghidra and omitted `$f12/$f13`, typed `$4` as an opaque
 * 64-bit value, and discarded `$2`. The wrapper actually preserves two incoming floats, moves
 * byte `$5` to `$6`, supplies `0x242ab0` as rotation in `$5`, and tail-consumes the create
 * helper's returned moby. Callers at `0x3dc92c` and `0x3de548` immediately test `$2` and write
 * its alpha byte, proving the return contract.
 */
void *effectOClass0307CreateAtDefaultAnchor_Metropolis(const float *position,
                                                        unsigned char alphaStep,
                                                        float initialScale,
                                                        float perFrameScaleFactor)
{
    return effectOClass0307Create_Metropolis(
        position, (const float *)g_effectDefaultAnchor, alphaStep,
        initialScale, perFrameScaleFactor);
}
