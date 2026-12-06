/* Guber moby root event dispatch (Task 13, semantic reconstruction -- not
 * linked). */
#include "uya_overlay_types.h"

extern void guberEventReadBytes_Metropolis(void *event, void *dst, int bytes);
extern void *guberMobyCreateDynamicFromUID_Metropolis(int uid, int classUid,
                                                      int arg, int flag);
extern void *vaGuberGetObjectByUID_Metropolis(int uid);
extern void guberMobyApplyMasterGrant_Metropolis(void *object, int peer, int seq);
extern void guberMobyApplyMasterRelease_Metropolis(void *object, int peer, int seq);
extern void guberMobyApplyMasterTransfer_Metropolis(void *object, int peer, int seq,
                                                    int from);

/* Family 7's storage, baked in here as a constant rather than read from
 * g_guberFamilyStorage -- 512 objects of 84 bytes at 0x33fcc8. */
#define FAMILY7_STORAGE 0x0033FCC8u
#define FAMILY7_BYTES   0x0000A800u
#define FAMILY7_STRIDE  84

#define OBJ_UID_BYTE3  0x03   /* the family nibble, reached as a byte */
#define OBJ_OWNER      0x04
#define OBJ_STATE      0x08
#define OBJ_VTABLE     0x14
#define STATE_DEAD     2
#define FAMILY_MOBY    7

#define VT_HANDLE_EVENT 0x14
#define VT_ON_CREATED   0x18

#define GM_LINK        0x34
#define GM_SEEDED      0x44
#define GM_MASTER      0x48
#define GM_FLAG50      0x50
#define GM_SEQUENCE    0x51
#define GM_MIGRATES    0x2C

/* The event header's seed field, bits 10..12. */
#define EVENT_SEED_SHIFT 10
#define EVENT_SEED_MASK  7

#define EVENT_KIND_CREATE   0
#define EVENT_KIND_GRANT    1
#define EVENT_KIND_RELEASE  2
#define EVENT_KIND_TRANSFER 3
#define EVENT_KIND_PEER_GONE 4

/* guberMobyRootHandleEvent  194 instructions
 * contract : (void *object, void *event) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the first parameter is never read; it is declared because this is
 *            reached through a vtable slot whose other implementations take it
 *
 * The receiving half of the guber moby protocol: five event kinds, dispatched
 * through a real jump table at 0x39e380 rather than a chain of comparisons.
 *
 * ## The dispatch is bounded before it indexes
 *
 * `kind = header & 0xf`, then `kind < 5` before the table load. The table has five
 * live entries and a zero word after them, so the bound is what keeps that zero from
 * ever being jumped to. Worth noting because the mask allows 16 values and the table
 * has 5: the guard is doing real work, not documenting an invariant.
 *
 * ## Every payload is read with the same three-argument call
 *
 * `guberEventReadBytes(event, &slot, n)` advances a cursor inside the event, so the
 * reads are sequential and their *order* is the wire format. Kind 0 reads three
 * words; kinds 1 and 2 read a word then two bytes; kind 3 a word then three bytes;
 * kind 4 just two bytes. Reordering any of them silently misparses the packet, and
 * nothing in the function would look wrong.
 *
 * ## Three kinds share a four-step preamble
 *
 * Grant, release and transfer all: read a UID, resolve it with
 * `vaGuberGetObjectByUID`, require the family nibble to be 7, and require the state
 * not to be 2. Only then do they call their handler. The family check is done as
 * `object->+0x03 & 0xf` -- byte 3 of the UID word, which on little-endian is bits
 * 24..27, the same nibble `guberObjectCreateDeferredMasters` extracts with a shift
 * and a mask. Two spellings of one field.
 *
 * ## The seeded master arrives in the event header, not the payload
 *
 * Kind 0 pulls `(header >> 10) & 7` and writes it straight into the new object's
 * `+0x44`. So the creator's choice of seed rides in three spare header bits rather
 * than costing a payload byte -- which is why `guberMobyUpdateMasterMigration` can
 * find a seed already present on an object it never seeded itself.
 *
 * ## Kind 4 walks the family array directly
 *
 * A peer disappearing does not go through the active list; it sweeps all 512
 * family-7 slots by address, from 0x33fcc8 in steps of 84. No state check either --
 * dead objects are swept too.
 *
 * For each migrating object: if the departing peer was the **seed**, the object is
 * fully reset (owner, link and master to -1, sequence restarted at 1) and reseeded
 * to the replacement peer. If it was merely the **master**, only owner, link and
 * master are cleared and the seed is left alone.
 *
 * Setting `+0x04` to -1 is what hands the object back to
 * `guberObjectCreateDeferredMasters`, which creates masters for exactly the
 * ownerless. So disconnect recovery is two functions and one sentinel, not a
 * dedicated path.
 *
 * ## The two branches are one `bnel` apart and easy to merge
 *
 * The seed case and the master case write the same first three fields; only the seed
 * case continues into the sequence reset. They are written as a branch-likely into
 * the shared tail, so the disassembly makes the second case look like a fallthrough
 * of the first. It is not -- the second is reached only when the first test fails.
 */
void guberMobyRootHandleEvent_Metropolis(void *object, void *event)
{
    unsigned char *e = (unsigned char *)event;
    unsigned char *o;
    int kind = *(int *)e & 0xF;
    int uid;
    unsigned char a, b, c;

    (void)object;

    if (kind >= 5) {
        return;
    }

    switch (kind) {
    case EVENT_KIND_CREATE: {
        int newUid, classUid, notifyUid;
        unsigned char *created;
        unsigned char *vtable;
        void (*handle)(void *, void *);

        guberEventReadBytes_Metropolis(e, &newUid, 4);
        guberEventReadBytes_Metropolis(e, &classUid, 4);
        guberEventReadBytes_Metropolis(e, &notifyUid, 4);

        created = (unsigned char *)guberMobyCreateDynamicFromUID_Metropolis(
            classUid, newUid, 0, 1);

        *(int *)(created + GM_SEEDED) =
            (*(int *)e >> EVENT_SEED_SHIFT) & EVENT_SEED_MASK;

        vtable = *(unsigned char **)(created + OBJ_VTABLE);
        handle = *(void (**)(void *, void *))(vtable + VT_HANDLE_EVENT);
        handle(created, e);

        o = (unsigned char *)vaGuberGetObjectByUID_Metropolis(notifyUid);
        if (o != 0) {
            unsigned char *ovt = *(unsigned char **)(o + OBJ_VTABLE);
            void (*onCreated)(void *, void *) =
                *(void (**)(void *, void *))(ovt + VT_ON_CREATED);

            onCreated(o, created);
        }
        return;
    }

    case EVENT_KIND_GRANT:
        guberEventReadBytes_Metropolis(e, &uid, 4);
        guberEventReadBytes_Metropolis(e, &a, 1);
        guberEventReadBytes_Metropolis(e, &b, 1);
        o = (unsigned char *)vaGuberGetObjectByUID_Metropolis(uid);
        if (o == 0 || (o[OBJ_UID_BYTE3] & 0xF) != FAMILY_MOBY
            || *(int *)(o + OBJ_STATE) == STATE_DEAD) {
            return;
        }
        guberMobyApplyMasterGrant_Metropolis(o, a, b);
        return;

    case EVENT_KIND_RELEASE:
        guberEventReadBytes_Metropolis(e, &uid, 4);
        guberEventReadBytes_Metropolis(e, &a, 1);
        guberEventReadBytes_Metropolis(e, &b, 1);
        o = (unsigned char *)vaGuberGetObjectByUID_Metropolis(uid);
        if (o == 0 || (o[OBJ_UID_BYTE3] & 0xF) != FAMILY_MOBY
            || *(int *)(o + OBJ_STATE) == STATE_DEAD) {
            return;
        }
        guberMobyApplyMasterRelease_Metropolis(o, a, b);
        return;

    case EVENT_KIND_TRANSFER:
        guberEventReadBytes_Metropolis(e, &uid, 4);
        guberEventReadBytes_Metropolis(e, &a, 1);
        guberEventReadBytes_Metropolis(e, &b, 1);
        guberEventReadBytes_Metropolis(e, &c, 1);
        o = (unsigned char *)vaGuberGetObjectByUID_Metropolis(uid);
        if (o == 0 || (o[OBJ_UID_BYTE3] & 0xF) != FAMILY_MOBY
            || *(int *)(o + OBJ_STATE) == STATE_DEAD) {
            return;
        }
        guberMobyApplyMasterTransfer_Metropolis(o, a, b, c);
        return;

    case EVENT_KIND_PEER_GONE: {
        unsigned char *end;
        int gone;
        int replacement;

        guberEventReadBytes_Metropolis(e, &a, 1);
        guberEventReadBytes_Metropolis(e, &b, 1);
        gone = a;
        replacement = b;

        o = (unsigned char *)FAMILY7_STORAGE;
        end = o + FAMILY7_BYTES;
        for (; o < end; o += FAMILY7_STRIDE) {
            if (o[GM_MIGRATES] == 0) {
                continue;
            }
            if (*(int *)(o + GM_SEEDED) == gone) {
                *(int *)(o + OBJ_OWNER) = -1;
                *(int *)(o + GM_LINK) = -1;
                *(int *)(o + GM_MASTER) = -1;
                o[GM_FLAG50] = 0;
                o[GM_SEQUENCE] = 1;
                *(int *)(o + GM_SEEDED) = replacement;
            } else if (*(int *)(o + GM_MASTER) == gone) {
                *(int *)(o + OBJ_OWNER) = -1;
                *(int *)(o + GM_LINK) = -1;
                *(int *)(o + GM_MASTER) = -1;
            }
        }
        return;
    }
    }
}
