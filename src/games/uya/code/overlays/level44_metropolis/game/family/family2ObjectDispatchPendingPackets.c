// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8

typedef struct {
    int type, id, time, count;
    int data[27];
} Packet;

typedef struct Node {
    int pad[2];
    Packet packet;
    struct Node *next;
} Node;

typedef struct {
    int id, count;
    int data[10];
} Pending;

typedef struct {
    void (*create)(int, int, Node *);
    char pad[12];
} Callback;

extern struct { char pad[296]; int time; } D_001A5E50;

extern Node *D_002495E4;
extern Pending D_00338150[40];
extern Callback D_003380BC[];
extern int family2ObjectFindClassCallbackIndex_Metropolis(int);
extern int family2ObjectFindDeferredCreateSlot_Metropolis(void);
extern Node *family2ObjectFreeQueuedPacket_Metropolis(Node *, Node **);

void family2ObjectDispatchPendingPackets_Metropolis(void)
{
    Node *node = D_002495E4;

    while (node) {
        Packet *p = &node->packet;
        int i, slot, index;
        int *data;

        switch (p->type) {
        case 0:
            if (p->time > D_001A5E50.time)
                goto skip;
            index = family2ObjectFindClassCallbackIndex_Metropolis(p->count);
            /* A failed lookup retries the same node in the retail loop. */
            if (index < 0)
                continue;
            {
                Callback *callback = &D_003380BC[index];
                __asm__ ("" : "+r"(callback));
                callback->create(p->id, p->count, node);
            }
            break;

        case 3:
            if (p->time > D_001A5E50.time)
                goto skip;
            for (slot = 0; slot < 40; ++slot)
                if (!D_00338150[slot].id)
                    break;
            if (slot == 40) {
                slot = family2ObjectFindDeferredCreateSlot_Metropolis();
                if (slot == -1)
                    return;
            }

            data = p->data;
            D_00338150[slot].id = p->id;
            D_00338150[slot].count = p->count;
            /* Retail trusts the deferred count and has ten words per slot. */
            for (i = 0; i < p->count; ++i)
                D_00338150[slot].data[i] = *data++;
            break;

        default:
skip:
            node = node->next;
            continue;
        }
        node = family2ObjectFreeQueuedPacket_Metropolis(node, &D_002495E4);
    }
}
