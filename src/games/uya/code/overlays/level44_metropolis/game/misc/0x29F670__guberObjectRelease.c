// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
struct GuberObj
{
    unsigned int uid;
    int owner;
    int state;
    struct GuberObj *next;
    struct GuberObj *prev;
};

extern struct GuberObj *D_002494C0[2];
extern struct GuberObj *D_002494E0[2];
extern int D_249A74;
extern void vaDeleteMaster_Metropolis(struct GuberObj *);

struct GuberObj *guberObjectRelease_Metropolis(struct GuberObj *obj)
{
    int bucket = ((unsigned char *)obj)[3] & 0xF;
    struct GuberObj **freeList = &D_002494E0[bucket];
    struct GuberObj **head = &D_002494C0[bucket];
    struct GuberObj *next = obj->next;
    obj->state = 2;
    if (D_249A74 != -1 && obj->owner == D_249A74)
    {
        vaDeleteMaster_Metropolis(obj);
    }
    if (obj->prev != 0)
    {
        obj->prev->next = obj->next;
    }
    if (obj->next != 0)
    {
        obj->next->prev = obj->prev;
    }
    if (*head == obj)
    {
        *head = obj->next;
    }
    obj->prev = 0;
    obj->next = *freeList;
    if (*freeList != 0)
    {
        (*freeList)->prev = obj;
    }
    *freeList = obj;
    return next;
}
