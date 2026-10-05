/* shelf-compile-profile: opt_stack */

/* Guber Subsystem: Guber Event Reset
 *
 * Clears event header, poisons payload with 0xCDCDCDCD, sets owner to -1,
 * and resets deadline and cursors.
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

extern void memFill32_Metropolis(void *dst, unsigned int value, int size);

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
