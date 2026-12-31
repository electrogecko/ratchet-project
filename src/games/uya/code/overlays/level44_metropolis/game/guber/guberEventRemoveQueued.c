// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8
// shelf-hoist-only: g_guberEventActiveHead

typedef struct Event { // 0x5C
    /* 0x00 */ int flags;
    /* 0x04 */ int pad;
    /* 0x08 */ int id;
    /* 0x0C */ char data[73];
    /* 0x55 */ unsigned char active;
    /* 0x56 */ char reserved[2];
    /* 0x58 */ struct Event *next;
} Event;
extern Event *g_guberEventActiveHead;

extern void guberEventFree_Metropolis(Event *);

void guberEventRemoveQueued_Metropolis(Event *target)
{
    Event *prev = 0, *e;
    for (e = g_guberEventActiveHead; e; e = e->next) {
        if (e == target) {
            if (!prev) g_guberEventActiveHead = target->next;
            else prev->next = target->next;
            target->next = 0;
            guberEventFree_Metropolis(target);
            break;
        }
        prev = e;
    }
}
