typedef struct Family2Packet {
    char pad[128];
    struct Family2Packet *prev, *next;
} Family2Packet;

extern Family2Packet *D_2495E0;

Family2Packet *family2ObjectFreeQueuedPacket_Metropolis(Family2Packet *p, Family2Packet **h)
{
    Family2Packet *n = p->next, *t;
    if (p->prev) p->prev->next = n;
    if (p->next) p->next->prev = p->prev;
    if (*h == p) *h = p->next;
    t = D_2495E0;
    t->prev = p;
    p->next = t;
    p->prev = 0;
    D_2495E0 = p;
    return n;
}
