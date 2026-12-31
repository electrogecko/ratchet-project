// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8

typedef unsigned char u8;
typedef struct { u8 pad[28]; u8 **records; } Model;
typedef struct Slot {
    short id, count;
    u8 state, pad[7];
    u8 *data;
    int param;
    Model *model;
    int field18;
    struct Slot *next;
    u8 reserved[32];
} Slot;
typedef struct {
    u8 pad[36];
    Model *model;
    u8 reserved[40];
    Slot *head;
} Object;
extern Slot D_002651C0[24];

Slot *func_0046B0A0(Object *obj, int id, int param)
{
    Slot *slot;
    u8 *record;
    int i;

    for (i = 0; i < 24; ++i)
        if (!D_002651C0[i].state)
            break;
    if (i == 24)
        return 0;

    slot = D_002651C0 + i;
    slot->state = 2;
    slot->param = param;
    slot->id = id;
    slot->model = obj->model;
    record = obj->model->records[(short)id + 1];
    slot->count = record[2];
    slot->data = record + (record[0] + 4);

    /* Insert the initialized record at the head of the object list. */
    slot->next = obj->head;
    obj->head = slot;
    return slot;
}
