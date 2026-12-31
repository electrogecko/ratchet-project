typedef struct Event {
    unsigned char pad[0x20];
    struct Event *prev, *next;
    int active, kind, data;
} Event;

extern Event *D_002495F8;
extern Event *D_002495FC;

Event *vehicleWeaponNetEventFree_Metropolis(Event *event)
{
    Event *next = event->next;

    if (event->active)
        event->active = 0;
    event->kind = 0;
    event->data = 0;
    if (event->prev)
        event->prev->next = event->next;
    if (event->next)
        event->next->prev = event->prev;
    if (D_002495FC == event)
        D_002495FC = event->next;
    D_002495F8->prev = event;
    event->next = D_002495F8;
    event->prev = 0;
    D_002495F8 = event;
    return next;
}
