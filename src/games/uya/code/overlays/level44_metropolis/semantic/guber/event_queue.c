/* Guber event queue: search, send, receive (Task 13, semantic reconstruction --
 * not linked). */
#include "uya_overlay_types.h"

extern void *vaGuberGetObjectByMoby_Metropolis(Moby *m);
extern void *vaGuberEventCreate_Metropolis(void *object, int a, int b, int c);
extern void *guberEventAlloc_Metropolis(void);
extern int guberEventGetPacketSize_Metropolis(void *event);
extern void guberEventSpinDelayByPayloadSize_Metropolis(const void *event);
extern void memCopy_Metropolis(void *dst, const void *src, int bytes);
extern void internal_netSendAppMessage(int channel, int a, int peer, int b,
                                       int size, void *payload);

extern void *g_guberEventQueueHead;   /* %gp_rel -0x1dcc -> 0x1daae4 */
extern int g_guberLocalOwnerId;       /* 0x249a74 */
extern int g_guberNetSendTag;         /* 0x240758 */

/* The network session block, in the base ELF rather than this overlay.
 *   +0x004 w  send handle          +0x008 w  local peer id
 *   +0x128 w  current time base, compared against event deadlines
 *   +0x170 w  non-zero: sending is disabled
 *   +0x12c w  peer count           +0x148 w  peer id array
 *   +0x7d4 b  base channel number
 */
extern unsigned char g_netSession[];  /* 0x1a5e50 */
#define SESSION_SEND_HANDLE 0x004
#define SESSION_LOCAL_PEER  0x008
#define SESSION_TIME_BASE   0x128
#define SESSION_PEER_COUNT  0x12C
#define SESSION_PEER_IDS    0x148
#define SESSION_NO_SEND     0x170
#define SESSION_CHANNEL     0x7D4
#define CHANNEL_EVENT_BIT   0x40

/* GuberEvent fields this file touches, on top of those moby_events.c documents:
 *   +0x00 w  header: kind in the low nibble, duration in bits 4..9, and a
 *            deadline offset in bits 13 and up
 *   +0x04 w  timestamp                +0x08 w  target object's packed UID
 *   +0x4c w  priority, compared against the session time base
 *   +0x50 w  destination peer, -1 for a received event
 *   +0x55 b  pending flag             +0x58 w  next in the queue
 */
#define EVENT_HEADER    0x00
#define EVENT_TIMESTAMP 0x04
#define EVENT_TARGET    0x08
#define EVENT_PRIORITY  0x4C
#define EVENT_PEER      0x50
#define EVENT_PENDING   0x55
#define EVENT_NEXT      0x58

#define EVENT_KIND_MASK 0xF

/* guberEventFindQueued  18 instructions
 * contract : (const void *object, int kind, int requirePending) -> void *, the
 *            matching event or NULL
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Walks the queue for an event of `kind` aimed at `object`.
 *
 * ## One `return` serves both outcomes
 *
 * The success path and the exhausted-list path land on the same instruction, which
 * returns the cursor. On success the cursor is the match; on exhaustion it is the
 * NULL that ended the loop. Writing this as two returns is equivalent and loses the
 * reason the function has no null literal anywhere in it.
 *
 * ## `requirePending` is checked after the match, not before
 *
 * A zero `requirePending` returns the first match regardless of its `+0x55`; a
 * non-zero one keeps walking past matches whose pending flag is clear. So the flag
 * narrows the result rather than filtering the search, and a caller passing zero can
 * get back an event that has already been sent.
 */
void *guberEventFindQueued_Metropolis(const void *object, int kind,
                                      int requirePending)
{
    unsigned char *e = (unsigned char *)g_guberEventQueueHead;
    int uid = *(const int *)object;

    while (e != 0) {
        if (*(int *)(e + EVENT_TARGET) == uid
            && (*(int *)(e + EVENT_HEADER) & EVENT_KIND_MASK) == kind) {
            if (requirePending == 0) {
                break;
            }
            if (e[EVENT_PENDING] != 0) {
                break;
            }
        }
        e = *(unsigned char **)(e + EVENT_NEXT);
    }
    return e;
}

/* guberEventFindQueuedForMoby  19 instructions
 * contract : (Moby *m, int kind, int requirePending) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * `guberEventFindQueued` with the object looked up from a moby. A moby with no
 * guber object returns NULL rather than searching for one.
 *
 * The lookup call reuses the incoming `$a0` untouched -- no argument is set up for
 * it -- which is the same unchanged-register-file idiom this cluster has hit
 * several times.
 */
void *guberEventFindQueuedForMoby_Metropolis(Moby *m, int kind, int requirePending)
{
    void *object = vaGuberGetObjectByMoby_Metropolis(m);

    if (object == 0) {
        return 0;
    }
    return guberEventFindQueued_Metropolis(object, kind, requirePending);
}

/* guberEventCreateForMoby  23 instructions
 * contract : (Moby *m, int a, int b, int c) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the three forwarded arguments are untyped; no call site was read
 *
 * The creation counterpart of the function above, and the same shape: resolve the
 * moby's guber object, bail on NULL, forward everything else unchanged.
 */
void *guberEventCreateForMoby_Metropolis(Moby *m, int a, int b, int c)
{
    void *object = vaGuberGetObjectByMoby_Metropolis(m);

    if (object == 0) {
        return 0;
    }
    return vaGuberEventCreate_Metropolis(object, a, b, c);
}

/* guberEventSendPending  48 instructions
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the session block is in the base ELF and its fields are named from use
 *            here alone
 *
 * Walks the queue once and sends every event whose pending flag is set.
 *
 * ## Three ways to stop being pending, and only one of them sends
 *
 * | condition | outcome |
 * |---|---|
 * | `priority > session time base` | flag left **set**, retried next frame |
 * | destination is the local peer | flag cleared, nothing sent |
 * | session send disabled | flag cleared, nothing sent |
 * | otherwise | sent, then flag cleared |
 *
 * The first row is the one that matters: it is the only path that leaves the event
 * pending, and it is written as an early continue rather than as part of the
 * send condition. An event too expensive to send this frame is deferred, not
 * dropped -- so the queue is a priority gate, not just a buffer.
 *
 * ## The channel number is a byte with a bit forced on
 *
 * `session[0x7d4] | 0x40` -- the base channel read as a byte, then bit 6 set to mark
 * it as guber traffic. The OR happens in a branch delay slot, before the packet size
 * is even computed.
 *
 * ## Six arguments, the last two in $t0 and $t1
 *
 * `internal_netSendAppMessage` lives in the base ELF and takes the payload pointer
 * as its sixth argument, in `$t1`. Reading only `$a0`..`$a3` would lose both the
 * size and the payload.
 */
void guberEventSendPending_Metropolis(void)
{
    unsigned char *e = (unsigned char *)g_guberEventQueueHead;

    while (e != 0) {
        if (e[EVENT_PENDING] != 0) {
            if (*(int *)(g_netSession + SESSION_TIME_BASE)
                < *(int *)(e + EVENT_PRIORITY)) {
                /* still too early -- stays pending */
            } else if (*(int *)(e + EVENT_PEER) == g_guberLocalOwnerId) {
                e[EVENT_PENDING] = 0;
            } else if (*(int *)(g_netSession + SESSION_NO_SEND) != 0) {
                e[EVENT_PENDING] = 0;
            } else {
                int channel = g_netSession[SESSION_CHANNEL] | CHANNEL_EVENT_BIT;
                int size = guberEventGetPacketSize_Metropolis(e);

                internal_netSendAppMessage(
                    channel,
                    *(int *)(g_netSession + SESSION_SEND_HANDLE),
                    *(int *)(e + EVENT_PEER),
                    g_guberNetSendTag,
                    size, e);
                e[EVENT_PENDING] = 0;
            }
        }
        e = *(unsigned char **)(e + EVENT_NEXT);
    }
}

/* guberEventReceiveRemote  47 instructions
 * contract : (int unused0, int unused1, int senderPeer, const void *packet)
 *            -> int, the number of bytes consumed
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the first two parameters are never read; they are declared because the
 *            call is made with four registers set
 *
 * Copies one received event into a fresh queue entry, and reports its size so the
 * caller can walk a packed stream.
 *
 * ## The size is computed before anything else and returned on every path
 *
 * `12 + ((header >> 4) & 0x3f)` -- a fixed 12-byte prefix plus a 6-bit length. Every
 * exit returns it, including the one that copies nothing, so the stream stays in
 * step even for packets this function drops. That is why the early exit is a
 * `return size` and not a `return 0`.
 *
 * ## Loopback is dropped by comparing the sender against the local peer
 *
 * `session[0x08] == senderPeer` exits immediately. Nothing is allocated, so a
 * broadcast that reaches its own sender costs one comparison.
 *
 * ## A received event is marked as having no destination
 *
 * `+0x50 = -1` after the copy. `guberEventSendPending` compares that field against
 * the local owner id, so a received event can never be re-sent to itself; but note
 * -1 is not the local owner id in general, so what actually keeps received events
 * off the wire is their pending flag, which arrives clear.
 *
 * ## The lateness test needs both a passed deadline and a non-zero high field
 *
 * `timestamp + (header >> 13) - sessionTimeBase < 0` says the event's deadline has
 * gone by, and `header & 0xffffe000` says the deadline field is actually populated.
 * Only with both does `guberEventSpinDelayByPayloadSize` run -- which, having read
 * it, does nothing but spin. See its own note.
 */
int guberEventReceiveRemote_Metropolis(int unused0, int unused1, int senderPeer,
                                       const void *packet)
{
    unsigned char *e;
    int header = *(const int *)packet;
    int size = ((header >> 4) & 0x3F) + 12;
    int timestamp;

    (void)unused0;
    (void)unused1;

    if (*(int *)(g_netSession + SESSION_LOCAL_PEER) == senderPeer) {
        return size;
    }

    e = (unsigned char *)guberEventAlloc_Metropolis();
    memCopy_Metropolis(e, packet, size);
    *(int *)(e + EVENT_PEER) = -1;

    header = *(int *)(e + EVENT_HEADER);
    timestamp = *(int *)(e + EVENT_TIMESTAMP);
    if (timestamp + (header >> 13)
            - *(int *)(g_netSession + SESSION_TIME_BASE) < 0
        && (header & 0xFFFFE000) != 0) {
        guberEventSpinDelayByPayloadSize_Metropolis(e);
    }
    return size;
}
