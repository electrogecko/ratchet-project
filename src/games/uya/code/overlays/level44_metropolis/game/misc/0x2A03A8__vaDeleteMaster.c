// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
struct Master
{
    unsigned int uid;
    struct Master *next;
    struct Master *prev;
};

extern struct Master *D_00249520[2];
extern struct Master *D_00249540[2];
extern struct Master *vaGetMaster_Metropolis(unsigned int);

struct Master *vaDeleteMaster_Metropolis(unsigned int *uidPtr)
{
    unsigned int uid = *uidPtr;
    int bucket = (uid >> 24) & 0xF;
    struct Master *m = vaGetMaster_Metropolis(uid);
    struct Master *next;
    struct Master **head;
    struct Master **freeList;
    if (m == 0)
    {
        return 0;
    }
    freeList = &D_00249540[bucket];
    head = &D_00249520[bucket];
    next = m->next;
    if (m->prev != 0)
    {
        m->prev->next = next;
    }
    if (m->next != 0)
    {
        m->next->prev = m->prev;
    }
    if (*head == m)
    {
        *head = m->next;
    }
    m->prev = 0;
    m->next = *freeList;
    m->uid = 0xFFFFFFFFU;
    if (*freeList != 0)
    {
        (*freeList)->prev = m;
    }
    *freeList = m;
    return next;
}
