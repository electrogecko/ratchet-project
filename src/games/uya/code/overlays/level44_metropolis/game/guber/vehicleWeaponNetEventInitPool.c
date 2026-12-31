// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8
// shelf-hoist-only: D_001DDD68

typedef struct Event {
    int pad[8];
    struct Event *prev, *next;
    int fields[18];
} Event;

extern Event D_0034DD00[50];
extern Event D_0034DC90[];
extern Event *vehicleWeaponNetEventActiveList_Metropolis;
extern Event *D_001DDD68;

void vehicleWeaponNetEventInitPool_Metropolis(void)
{
    int i;
    Event *previous = D_0034DC90;
    register unsigned high __asm__("$10");
    register Event *first __asm__("$7");

    /* Keep the pool high half live for the free-list head. */
    __asm__ ("lui %0,%%hi(%1)" : "=r"(high) : "i"(D_0034DD00));
    __asm__ ("addiu %0,%1,%%lo(%2)" : "=r"(first) : "r"(high), "i"(D_0034DD00));

    {
        register Event *last __asm__("$9") = first + 49;
        Event *next;
        Event *event;

        __asm__ ("" : "+r"(high), "+r"(first) : "r"(last));
        next = first + 1;
        event = first;
        for (i = 0; i < 50; ++i, ++next, ++previous, ++event) {
            event->fields[0] = 0;
            event->fields[9] = 0;
            event->fields[6] = 0;
            event->fields[7] = 0;
            event->fields[8] = 0;
            event->fields[1] = 0;
            event->fields[2] = 0;
            event->fields[14] = 0;

            if (i == 0)
                first->prev = 0;
            else
                event->prev = previous;

            if (i == 49)
                last->next = 0;
            else
                event->next = next;
        }
    }

    {
        register Event *pool __asm__("$2");
        __asm__ ("addiu %0,%1,%%lo(%2)" : "=r"(pool) : "r"(high), "i"(D_0034DD00));
        vehicleWeaponNetEventActiveList_Metropolis = 0;
        D_001DDD68 = pool;
    }
}
