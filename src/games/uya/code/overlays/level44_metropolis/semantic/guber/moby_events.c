/* Guber master-ownership events (Task 13, semantic reconstruction -- not linked).
 *
 * Four functions that build and queue the network messages coordinating which
 * peer owns ("masters") an object. Reconstructed together because they share one
 * shape and only make sense side by side: create an event, stamp its owner, write
 * a fixed payload, and for two of them record a local deadline.
 *
 * Wire format, from the guberEventWriteBytes calls in order:
 *
 *   type 0  DYNAMIC_CREATE   u32 uid, u32 classId, u32 sourceOrMinusOne
 *   type 1  MASTER_GRANT     u32 uid, u8, u8
 *   type 2  MASTER_RELEASE   u32 uid, u8, u8
 *   type 3  MASTER_TRANSFER  u32 uid, u8, u8, u8
 *
 * Every payload leads with the UID, which is what lets the receiving peer resolve
 * the message without any other context -- consistent with guberEventDispatchToObject
 * looking up targetUID.
 */
#include "proposed/guber.h"

extern void *g_guberEventBroker;   /* %gp_rel gp-0x1c70 = 0x1dac40; unnamed in the
                                    * symbol file, address is inside gp's reach. */

extern GuberEvent *vaGuberEventCreate_Metropolis(void *broker, int type,
                                                 int a2, int a3);
extern void guberEventWriteBytes_Metropolis(GuberEvent *e, const void *src, int n);
extern unsigned int guberObjectReserveNextUid_Metropolis(int family, int owner);

/* The delay carried in packed bits 13+, added to setFrame to get a frame
 * deadline. GuberEvent.deadlineFrame is the event's own copy; the two writers
 * below cache the same value on the object. */
#define GUBER_EVENT_DELAY(e) ((e)->setFrame + ((e)->packed >> 13))

/* guberMobyQueueMasterRelease  40 instructions
 * contract : (GuberMobyObject *o, unsigned char a, unsigned char b) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the two payload bytes are opaque -- both are masked to 8 bits from
 *            argument registers and written straight out, so nothing in this
 *            function says what they mean. Named positionally on purpose.
 * note     : unlike Grant and Transfer, Release does NOT record a deadline. It is
 *            giving ownership up, so there is nothing left to time out.
 */
void guberMobyQueueMasterRelease_Metropolis(GuberMobyObject *o,
                                            unsigned char a, unsigned char b)
{
    GuberEvent *ev = vaGuberEventCreate_Metropolis(g_guberEventBroker,
                                                   GUBER_EVENT_MASTER_RELEASE, 0, 0);
    unsigned int uid = o->base.uidWord;
    unsigned char byte;

    ev->owner = o->masterPeer;

    guberEventWriteBytes_Metropolis(ev, &uid, 4);
    byte = a; guberEventWriteBytes_Metropolis(ev, &byte, 1);
    byte = b; guberEventWriteBytes_Metropolis(ev, &byte, 1);
}

/* guberMobyQueueMasterGrant  47 instructions
 * contract : (GuberMobyObject *o, int target, unsigned char a, unsigned char b) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * note     : the only one of the four that takes its target explicitly rather than
 *            reading o->masterPeer. Granting is how a peer is *chosen*, so the
 *            object does not know it yet -- the other three act on an already
 *            established relationship. That asymmetry is the evidence for
 *            masterPeer being a peer id rather than an owner id.
 */
void guberMobyQueueMasterGrant_Metropolis(GuberMobyObject *o, int target,
                                          unsigned char a, unsigned char b)
{
    GuberEvent *ev = vaGuberEventCreate_Metropolis(g_guberEventBroker,
                                                   GUBER_EVENT_MASTER_GRANT, 0, 0);
    unsigned int uid = o->base.uidWord;
    unsigned char byte;

    ev->owner = target;

    guberEventWriteBytes_Metropolis(ev, &uid, 4);
    byte = a; guberEventWriteBytes_Metropolis(ev, &byte, 1);
    byte = b; guberEventWriteBytes_Metropolis(ev, &byte, 1);

    o->masterDeadlineFrame = GUBER_EVENT_DELAY(ev);
}

/* guberMobyQueueMasterTransfer  53 instructions
 * contract : (GuberMobyObject *o, unsigned char a, unsigned char b,
 *             unsigned char c) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * note     : identical to Grant apart from taking three payload bytes instead of
 *            two and reading the peer from the object. The extra byte is the only
 *            structural difference between granting and transferring on the wire.
 */
void guberMobyQueueMasterTransfer_Metropolis(GuberMobyObject *o, unsigned char a,
                                             unsigned char b, unsigned char c)
{
    GuberEvent *ev = vaGuberEventCreate_Metropolis(g_guberEventBroker,
                                                   GUBER_EVENT_MASTER_TRANSFER, 0, 0);
    unsigned int uid = o->base.uidWord;
    unsigned char byte;

    ev->owner = o->masterPeer;

    guberEventWriteBytes_Metropolis(ev, &uid, 4);
    byte = a; guberEventWriteBytes_Metropolis(ev, &byte, 1);
    byte = b; guberEventWriteBytes_Metropolis(ev, &byte, 1);
    byte = c; guberEventWriteBytes_Metropolis(ev, &byte, 1);

    o->masterDeadlineFrame = GUBER_EVENT_DELAY(ev);
}

/* guberMobyQueueDynamicCreateEvent  52 instructions
 * contract : (unsigned int classId, GuberEvent **outEvent, const int *source)
 *            -> unsigned int uid
 * confidence: high -- including the branch-likely, see below
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Reserves a UID in family 7 with owner -1 (which ReserveNextUid resolves to the
 * local id) and announces the creation. Family 7 is the same family
 * guberMobyMasterInit creates its root object in.
 *
 * The third argument is optional and read only for its first word; when absent the
 * payload carries 0xFFFFFFFF. The second is an optional out-parameter for the event
 * itself, so the caller can keep writing to the payload after this returns -- which
 * is why the fixed part of the message is only three words.
 *
 * Both optional arguments are guarded by branch-likely (`bnel`) with the store in
 * the delay slot, so the delay slot executes only when the branch is taken. Read
 * as an ordinary branch this would store through a null pointer.
 *
 * The 0xFA passed as vaGuberEventCreate's fourth argument is unique to this
 * function; every other caller passes 0. Recorded, not explained.
 */
unsigned int guberMobyQueueDynamicCreateEvent_Metropolis(unsigned int classId,
                                                         GuberEvent **outEvent,
                                                         const int *source)
{
    unsigned int uid = guberObjectReserveNextUid_Metropolis(7, -1);
    unsigned int sourceWord = 0xFFFFFFFF;
    GuberEvent *ev;

    ev = vaGuberEventCreate_Metropolis(g_guberEventBroker,
                                       GUBER_EVENT_DYNAMIC_CREATE, 0, 0xFA);
    if (source != 0) {
        sourceWord = (unsigned int)*source;
    }

    guberEventWriteBytes_Metropolis(ev, &uid, 4);
    guberEventWriteBytes_Metropolis(ev, &classId, 4);
    guberEventWriteBytes_Metropolis(ev, &sourceWord, 4);

    if (outEvent != 0) {
        *outEvent = ev;
    }
    return uid;
}
