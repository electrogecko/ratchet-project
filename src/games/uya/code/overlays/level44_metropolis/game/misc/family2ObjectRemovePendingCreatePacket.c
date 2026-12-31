// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef struct Packet { int unused[2], data[31]; struct Packet *next; } Packet;
extern Packet *D_002495E4;
extern void family2ObjectFreeQueuedPacket_Metropolis(Packet *, Packet **);

void family2ObjectRemovePendingCreatePacket_Metropolis(int id)
{
    Packet *p;
    for (p = D_002495E4; p; p = p->next) {
        int *body = p->data;
        if (!body[0] && body[1] == id) {
            family2ObjectFreeQueuedPacket_Metropolis(p, &D_002495E4);
            return;
        }
    }
}
