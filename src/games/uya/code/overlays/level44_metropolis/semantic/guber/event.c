/* GuberEvent -- semantic reconstruction (Task 13, guber cluster).
 *
 * SEMANTIC, NOT BYTE-EXACT. Not linked. See .agents/tasks/13_semantic_reconstruction.md.
 *
 * A fixed pool of 192 events on a free list, with a packed timing word.
 *
 * The 0x5C stride is proven twice over: InitPool advances by 0x5C when resetting
 * each entry, and its second loop steps backwards by 0x5C when linking them. The
 * last field Reset touches is +0x58, so 0x58 + 4 == 0x5C exactly accounts for the
 * structure with nothing left over.
 */

typedef struct GuberEvent {
    unsigned int packed;      /* +0x00  bits 4-9 payload length, bits 13+ duration */
    unsigned int setFrame;    /* +0x04  frame counter when SetTiming last ran      */
    int targetUID;            /* +0x08  DispatchToObject resolves it to an object  */
    unsigned char payload[0x40]; /* +0x0c  poisoned with 0xCDCDCDCD by Reset       */
    int deadlineFrame;        /* +0x4c  setFrame + delay                           */
    int owner;                /* +0x50  Reset writes -1, not 0                     */
    unsigned char readCursor; /* +0x54  payload read offset, reset before dispatch  */
    unsigned char flag55;     /* +0x55                                             */
    unsigned char pad56[0x2]; /* +0x56                                             */
    struct GuberEvent *next;  /* +0x58  free-list link; Reset does NOT clear it    */
} GuberEvent;

typedef char uya_assert_GuberEvent[(sizeof(GuberEvent) == 0x5C) ? 1 : -1];

#define GUBER_EVENT_POOL_COUNT 192

extern GuberEvent *g_guberEventFreeHead;    /* 0x1daae0 */
extern GuberEvent *g_guberEventActiveHead;  /* 0x1daae4 */
extern GuberEvent  g_guberEventPool[GUBER_EVENT_POOL_COUNT];  /* D_308BC0 */
extern int         g_frameCounter;          /* D_1A5E50 + 0x128 */

extern void memFill32_Metropolis(void *dst, unsigned int value, int size);

/* guberEventReset  21 instructions
 * contract : (event)
 * confidence: high -- every store accounted for
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * note     : the payload is filled with 0xCDCDCDCD, a debug poison, so a reader
 *            of an unset field sees an obviously-wrong value rather than zero.
 *            Two details are deliberate and easy to normalise away by mistake:
 *            `owner` is set to -1 rather than 0, and `next` is NOT cleared --
 *            Reset runs while the event is on a list, so clearing the link would
 *            corrupt it.
 */
void guberEventReset_Metropolis(GuberEvent *e)
{
    e->targetUID = 0;
    e->setFrame = 0;
    e->packed = 0;
    memFill32_Metropolis(e->payload, 0xCDCDCDCD, 0x40);
    e->owner = -1;
    e->deadlineFrame = 0;
    e->readCursor = 0;
    e->flag55 = 0;
}

/* guberEventAlloc  8 instructions
 * contract : () -> GuberEvent *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * hazard   : no empty check. If the free list is exhausted, head is null and this
 *            dereferences it. Not guarded here -- adding a check the original
 *            lacks would make the reconstruction wrong.
 * reach    : requires 192 concurrently live events. guberEventInitPool threads a
 *            pool at 0x308bc0 spanning 0x4500 bytes at stride 0x5c, which is
 *            exactly 192, and its link loop runs 0xBE = 190 times. Whether 192 can
 *            be exhausted in play is unproven; the bound is at least known.
 * note     : it does two things, not one -- pops from the free list AND pushes
 *            the popped event onto a second list at 0x1daae4. Reading only the
 *            first store makes this look like a plain pop.
 */
GuberEvent *guberEventAlloc_Metropolis(void)
{
    GuberEvent *e = g_guberEventFreeHead;

    g_guberEventFreeHead = e->next;
    e->next = g_guberEventActiveHead;
    g_guberEventActiveHead = e;

    return e;
}

/* guberEventFree  12 instructions
 * contract : (event)
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : does not unlink from the active list -- callers must have done that
 *            already. guberEventRemoveQueued is the function that walks +0x58.
 * note     : Reset runs before the push, so an event on the free list always has
 *            a poisoned payload.
 */
void guberEventFree_Metropolis(GuberEvent *e)
{
    guberEventReset_Metropolis(e);
    e->next = g_guberEventFreeHead;
    g_guberEventFreeHead = e;
}

/* guberEventInitPool  32 instructions
 * contract : ()
 * confidence: high -- both loops and their bounds accounted for
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * note     : the reset loop covers all 192 entries but the link loop runs only
 *            from index 190 down to 0, so entry[191].next is never written. That
 *            is correct, not an oversight: the pool is statically allocated in
 *            zero-initialised memory, verified by reading the retail image at
 *            rom 0xCB53C, where the field is already 0. The loop declines to
 *            write a terminator it already has.
 *
 *            An earlier revision of this comment called it a defect. It is not.
 *            The mistake was reasoning from the code alone without checking the
 *            data the code operates on -- the reconstruction below is unchanged,
 *            but the claim about retail was wrong.
 */
void guberEventInitPool_Metropolis(void)
{
    int i;

    for (i = 0; i < GUBER_EVENT_POOL_COUNT; i++) {
        guberEventReset_Metropolis(&g_guberEventPool[i]);
    }
    for (i = GUBER_EVENT_POOL_COUNT - 2; i >= 0; i--) {
        g_guberEventPool[i].next = &g_guberEventPool[i + 1];
    }
    g_guberEventFreeHead = &g_guberEventPool[0];
}

/* guberEventSetTiming  24 instructions
 * contract : (event, int delay, int duration)
 * confidence: high -- both branches accounted for
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * note     : `packed` keeps its low 13 bits and carries the duration in the upper
 *            19. A zero-or-negative duration clears the upper bits instead of
 *            writing them, so "no duration" and "duration 0" are the same state.
 * note     : retail computes the duration as (frame + delay + duration) - frame,
 *            reloading the frame counter to subtract the value it just added.
 *            That reduces to delay + duration, which is what this writes. A
 *            byte-exact promotion must reproduce the roundabout form; a semantic
 *            one should not pretend the arithmetic is more complex than it is.
 */
void guberEventSetTiming_Metropolis(GuberEvent *e, int delay, int duration)
{
    e->setFrame = g_frameCounter;

    if (duration > 0) {
        e->packed = (e->packed & 0x1FFF) | ((unsigned int)(delay + duration) << 13);
    } else {
        e->packed = e->packed & 0x1FFF;
    }

    e->deadlineFrame = g_frameCounter + delay;
}

extern void *vaGuberGetObjectByUID_Metropolis(int uid);
extern void  memCopy_Metropolis(void *dst, const void *src, int n);

/* guberEventDispatchToObject  17 instructions
 * contract : (event)
 * confidence: high -- both paths and every delay slot accounted for
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * note     : this is what names two fields. +0x08 is resolved to an object by
 *            UID, so it is a target reference rather than scratch; and the byte
 *            at +0x54 is cleared immediately before dispatch, which combined with
 *            ReadBytes advancing it identifies it as a payload read cursor.
 *            Named from the code alone, both would have stayed unk_08/flag54.
 * note     : the cursor is cleared in a delay slot, so it is reset even when the
 *            object lookup fails and nothing is dispatched.
 * note     : dispatch is doubly indirect -- object->+0x14 yields a table, and
 *            that table's +0x14 is the handler, called as (object, event).
 */
void guberEventDispatchToObject_Metropolis(GuberEvent *e)
{
    void *object = vaGuberGetObjectByUID_Metropolis(e->targetUID);

    e->readCursor = 0;
    if (object != 0) {
        void **table = *(void ***)((char *)object + 0x14);
        void (*handler)(void *, GuberEvent *) =
            (void (*)(void *, GuberEvent *))table[0x14 / 4];
        handler(object, e);
    }
}

/* guberEventReadBytes  19 instructions
 * contract : (event, void *dst, int n)
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * hazard   : the cursor is a single byte and nothing bounds it against the 0x40
 *            payload. Reads past the end walk into deadlineFrame at +0x4c, owner
 *            at +0x50 and the cursor itself at +0x54 -- so a long enough read
 *            corrupts the very field that bounds it.
 * reach    : the read cursor advances by whatever the caller asks for, and the
 *            dispatch path is fed by guberEventReceiveRemote, so the length is
 *            influenced by received data. The local writers reconstructed so far
 *            emit at most 12 bytes. The remote path has NOT been audited and no
 *            claim is made about it here.
 * note     : the payload base is event + 0xC, which independently confirms the
 *            payload offset that Reset's memFill32 implied.
 */
void guberEventReadBytes_Metropolis(GuberEvent *e, void *dst, int n)
{
    memCopy_Metropolis(dst, (char *)e + 0x0C + e->readCursor, n);
    e->readCursor = (unsigned char)(e->readCursor + n);
}

/* guberEventRemoveQueued  23 instructions
 * contract : (event)
 * confidence: high -- the search loop, both unlink cases and the delay slots
 *            are all accounted for
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * note     : this closes the question left open by Reset. Reset deliberately does
 *            not clear `next` because unlinking is this function's job: it walks
 *            the active list, patches either the head or the predecessor, clears
 *            the link, and only then frees. An event not on the list is silently
 *            ignored rather than freed.
 */
void guberEventRemoveQueued_Metropolis(GuberEvent *e)
{
    GuberEvent *prev = 0;
    GuberEvent *cur = g_guberEventActiveHead;

    while (cur != 0) {
        if (cur == e) {
            if (prev != 0) {
                prev->next = e->next;
            } else {
                g_guberEventActiveHead = e->next;
            }
            e->next = 0;
            guberEventFree_Metropolis(e);
            return;
        }
        prev = cur;
        cur = prev->next;
    }
}

extern int g_localOwnerId;   /* 0x249a74 */

/* guberEventWriteBytes  30 instructions
 * contract : (event, const void *src, int n)
 * confidence: high -- every instruction accounted for, including the conditional
 *            field update
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * hazard   : the cursor is one byte and nothing bounds it against the 0x40
 *            payload, same as ReadBytes. Note the high-water mark stored in packed
 *            bits 4-9 IS masked to 0x3F, so the recorded length saturates while
 *            the cursor keeps advancing -- the two disagree past 63 bytes.
 * reach    : the local writers reconstructed so far emit at most 12 bytes, well
 *            inside the payload. Unproven for any writer not yet read.
 *
 * This function names `packed` bits 4-9. After advancing the cursor it compares
 * the stored value against the new cursor and writes it back only when the cursor
 * is larger -- a high-water mark. Bits 4-9 therefore hold the **payload length**,
 * and the 0x3F mask caps it at 63 against a 0x40-byte payload, which is
 * self-consistent.
 *
 * That revises an earlier reading. guberEventClampLateRemoteDuration spins on
 * these same bits, so it paces on payload size, not on a duration -- more reason
 * to treat its canonical name as unverified.
 */
void guberEventWriteBytes_Metropolis(GuberEvent *e, const void *src, int n)
{
    unsigned int length;

    memCopy_Metropolis((char *)e + 0x0C + e->readCursor, src, n);
    e->readCursor = (unsigned char)(e->readCursor + n);

    length = (e->packed >> 4) & 0x3F;
    if (length < (unsigned int)e->readCursor) {
        e->packed = (e->packed & ~0x3F0u) | ((e->readCursor & 0x3F) << 4);
    }
}

/* guberEventDispatchExpiredQueued  57 instructions
 * contract : ()
 * confidence: high -- both loops, all four unlink/skip paths and every delay slot
 *            accounted for
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Two passes, and the split matters: the list is partitioned first and dispatched
 * second. Handlers can therefore queue new events without the walk observing
 * them, which a single fused loop would not survive.
 *
 * Pass 1 moves expired, unflagged events off the active list onto a local list.
 * "Expired" is setFrame + (packed >> 13) < frameCounter, using the duration
 * SetTiming writes into the upper bits. Events with flag55 set are skipped
 * entirely and stay queued.
 *
 * Pass 2 decides delivery by ownership: an event is dispatched when owner is -1
 * (the value Reset writes, so unowned) or when owner matches the local id.
 * Anything owned by another party is **freed without dispatching** -- the
 * network-visible behaviour is that remote-owned events are dropped locally
 * rather than run.
 *
 * Every event reaching pass 2 is freed, dispatched or not.
 */
void guberEventDispatchExpiredQueued_Metropolis(void)
{
    GuberEvent *cur = g_guberEventActiveHead;
    GuberEvent *prev = 0;
    GuberEvent *expired = 0;

    while (cur != 0) {
        GuberEvent *next = cur->next;

        if (cur->flag55 == 0 &&
            (int)(cur->setFrame + (cur->packed >> 13)) <= g_frameCounter) {
            if (prev != 0) {
                prev->next = next;
            } else {
                g_guberEventActiveHead = next;
            }
            cur->next = expired;
            expired = cur;
        } else {
            prev = cur;
        }
        cur = next;
    }

    while (expired != 0) {
        GuberEvent *e = expired;
        int owner = e->owner;

        expired = e->next;
        if (owner == -1 || owner == g_localOwnerId) {
            guberEventDispatchToObject_Metropolis(e);
        }
        guberEventFree_Metropolis(e);
    }
}
