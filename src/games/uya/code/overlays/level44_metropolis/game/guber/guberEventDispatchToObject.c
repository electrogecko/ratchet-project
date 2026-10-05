/* shelf-compile-profile: opt_stack */

/* Guber Subsystem: Guber Event Dispatch
 *
 * Resolves target Guber object by UID and invokes the handler callback
 * at vtable offset 0x14.
 */

typedef struct GuberEvent {
    unsigned int packed;
    unsigned int setFrame;
    int targetUID;
    unsigned char payload[0x40];
    int deadlineFrame;
    int owner;
    unsigned char readCursor;
    unsigned char flag55;
    unsigned char pad56[0x2];
    struct GuberEvent *next;
} GuberEvent;

extern void *vaGuberGetObjectByUID_Metropolis(int uid);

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
