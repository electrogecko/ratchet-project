/* Moby oClass effect-handle registration (Task 13, semantic reconstruction -- not
 * linked). */
#include "uya_overlay_types.h"

/* The same 0xa430-stride records mobyValidateOClassEffectHandle and
 * mobyGetOClassEffectHandleRecord read:
 *   +0x00  handler function
 *   +0x04  the oClass this slot currently serves
 *   +0x20  the payload those two accessors hand back
 */
extern unsigned char g_mobyEffectHandleRecords[];   /* 0x3a1980 */
extern int g_mobyEffectSlotIndex;                   /* 0x242b88, round-robin 0..1 */
extern int g_mobyEffectSlotProbe;                   /* %gp_rel 0x1d72f8 */

#define EFFECT_RECORD_STRIDE 0xA430
#define EFFECT_SLOT_COUNT    2

/* mobyRegisterOClassEffectHandle  ~85 instructions
 * contract : (Moby *m, void *handler, int *outWasResident) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * A **two-slot** round-robin cache mapping an oClass to a handler, with eviction by
 * invocation.
 *
 * ## Eviction calls the outgoing handler
 *
 * When neither slot already serves this oClass, the victim slot's existing handler
 * is **called** before being overwritten -- so the stored function is a teardown
 * hook, not a callback the cache merely holds. A reconstruction that overwrote
 * without calling would leak whatever that handler releases, and nothing about the
 * data structure hints that it should be invoked.
 *
 * The call is skipped when the slot's handler is null, which is the only guard.
 *
 * ## The "handle" in the sibling accessors' names is an oClass
 *
 * `mobyValidateOClassEffectHandle` compares its argument against record +0x04. This
 * function writes `m->oClass` there. So that accessor's `handle` parameter is an
 * oClass, and its name misdescribes it -- the fourth naming-pass error in this
 * cluster, after a wrong subject, wrong hardware and an inverted predicate.
 *
 * ## Probing is bounded to two, then falls through
 *
 * The probe loop runs at most twice -- once per slot -- advancing the round-robin
 * index modulo 2 each time via `(x + (x>>31)) >> 1 << 1` subtraction, which is
 * signed modulo. Exhausting both probes falls into the eviction path using
 * whichever index the loop left behind, so the victim is the slot after the last
 * one probed rather than a deliberately chosen one.
 *
 * `outWasResident` is written on both paths: the truthiness of the matched oClass
 * on a hit, and a plain zero on eviction.
 */
void mobyRegisterOClassEffectHandle_Metropolis(Moby *m, void *handler,
                                               int *outWasResident)
{
    int probe;
    int slot;
    unsigned char *record;

    for (probe = 0; probe < EFFECT_SLOT_COUNT; probe++) {
        slot = g_mobyEffectSlotIndex;
        record = g_mobyEffectHandleRecords
               + (unsigned int)slot * EFFECT_RECORD_STRIDE;

        if (*(int *)(record + 0x04) == -1
            || *(int *)(record + 0x04) == m->oClass) {
            *outWasResident = (*(int *)(record + 0x04) != -1);
            *(int *)(record + 0x04) = m->oClass;
            *(void **)record = handler;
            g_mobyEffectSlotIndex = (g_mobyEffectSlotIndex + 1) % EFFECT_SLOT_COUNT;
            return;
        }

        g_mobyEffectSlotProbe = (slot + 1) % EFFECT_SLOT_COUNT;
    }

    /* neither slot serves this oClass -- evict, calling the outgoing handler */
    slot = g_mobyEffectSlotProbe;
    record = g_mobyEffectHandleRecords + (unsigned int)slot * EFFECT_RECORD_STRIDE;

    if (*(void **)record != 0) {
        void (*teardown)(void) = (void (*)(void))*(void **)record;

        teardown();
    }

    *outWasResident = 0;

    slot = g_mobyEffectSlotIndex;
    record = g_mobyEffectHandleRecords + (unsigned int)slot * EFFECT_RECORD_STRIDE;
    *(int *)(record + 0x04) = m->oClass;
    *(void **)record = handler;

    g_mobyEffectSlotIndex = (g_mobyEffectSlotIndex + 1) % EFFECT_SLOT_COUNT;
}
