/* shelf-compile-profile: opt_stack_nosched1 */

#include "uya_overlay_types.h"
/* Guber object release and moby lifecycle (Task 13, semantic reconstruction -- not linked). */
#include "proposed/guber.h"

extern void **vaGetMobyFunctions_Metropolis(void *moby);
extern void vaMobyDeleteFunc_Metropolis(void *moby);
extern GuberObject *guberObjectRelease_Metropolis(GuberObject *o);

/* guberMobyDeleteAndMobyDelete  35 instructions
 * contract : (void *moby) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Tears down the guber object bound to a moby, then deletes the moby itself.
 *
 * The guber object is found by calling the moby's own function table slot +0x04 --
 * the same slot guberMobyEnsureStatic calls on the dynamic path. So slot +0x04 is
 * "give me your guber object", and EnsureStatic was not calling an initialiser
 * after all. Worth correcting anyone's mental model, including this file's.
 *
 * The reset block is the single densest source of GuberMobyObject fields in the
 * cluster: +0x38 through +0x4c go to -1, +0x2c and +0x30 and +0x50 to 0, +0x51 to
 * 1. Written in retail's order, which is not sorted by offset -- preserved rather
 * than tidied so the correspondence to the assembly stays checkable.
 *
 * Note moby is cleared *before* guberObjectRelease runs, so release cannot follow
 * the pointer back. Deliberate ordering, not incidental.
 */

void guberMobyDeleteAndMobyDelete_Metropolis(void *moby)
{
    void **funcs = vaGetMobyFunctions_Metropolis(moby);
    GuberMobyObject *(*getObject)(void *) =
        (GuberMobyObject *(*)(void *))funcs[0x04 / 4];
    GuberMobyObject *o = getObject(moby);

    if (o != 0) {
        o->moby = 0;
        guberObjectRelease_Metropolis(&o->base);

        o->unk_4c = -1;
        o->flag51 = 1;
        o->controlFlag = 0;
        o->masterDeadlineFrame = 0;
        o->masterHandle = -1;
        o->masterPeer = -1;
        o->unk_38 = -1;
        o->unk_44 = -1;
        o->unk_3c = -1;
        o->unk_40 = -1;
        o->flag50 = 0;
    }

    vaMobyDeleteFunc_Metropolis(moby);
}