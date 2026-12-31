typedef struct Family2Packet {
    char pad[128];
    struct Family2Packet *prev, *next;
} Family2Packet;

extern Family2Packet *D_2495EC, *D_2495E8;

Family2Packet *family2ObjectFreeOutgoingPacket_Metropolis(Family2Packet *p)
{
    Family2Packet *n = p->next, *t;
    if (p->prev) p->prev->next = n;
    if (p->next) p->next->prev = p->prev;
    if (D_2495EC == p) D_2495EC = p->next;
    t = D_2495E8;
    t->prev = p;
    p->next = t;
    p->prev = 0;
    D_2495E8 = p;
    return n;
}
