/* shelf-compile-profile: g8_opt_stack */

#include "uya_overlay_types.h"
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

extern void guberEventReset_Metropolis(GuberEvent *e);
extern void guberEventFree_Metropolis(GuberEvent *e);
extern void guberEventInitPool_Metropolis(void);
extern void guberEventSetTiming_Metropolis(GuberEvent *e, int delay, int duration);
extern void guberEventDispatchToObject_Metropolis(GuberEvent *e);
extern void guberEventReadBytes_Metropolis(GuberEvent *e, void *dst, int n);
extern void guberEventRemoveQueued_Metropolis(GuberEvent *e);
extern void guberEventWriteBytes_Metropolis(GuberEvent *e, const void *src, int n);
extern void guberEventDispatchExpiredQueued_Metropolis(void);

GuberEvent *guberEventAlloc_Metropolis(void)
{
    GuberEvent *e = g_guberEventFreeHead;

    g_guberEventFreeHead = e->next;
    e->next = g_guberEventActiveHead;
    g_guberEventActiveHead = e;

    return e;
}
