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

Event *guberEventFindQueued_Metropolis(int *object, int type, int activeOnly)
{
    int id = *object;
    Event *e;
    for (e = g_guberEventActiveHead; e; e = e->next) {
        if (e->id == id && (e->flags & 15) == type && (!activeOnly || e->active)) break;
    }
    return e;
}
