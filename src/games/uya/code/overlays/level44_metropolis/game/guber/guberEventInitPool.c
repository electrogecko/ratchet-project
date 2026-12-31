// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8
// shelf-hoist-only: g_guberEventFreeHead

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

enum { GUBER_EVENT_POOL_COUNT = 192 };
extern GuberEvent g_guberEventPool[GUBER_EVENT_POOL_COUNT];
extern GuberEvent *g_guberEventFreeHead;
extern void guberEventReset_Metropolis(GuberEvent *event);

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
