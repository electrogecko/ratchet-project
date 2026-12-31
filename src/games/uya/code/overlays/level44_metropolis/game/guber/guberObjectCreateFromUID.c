// shelf-compile-profile: g8_opt_stack_nosplit_ps2eeas

typedef struct GuberDynamic Guber;
typedef struct {
    int pad[2];
    void (*init)(Guber *);
} GuberOps;
struct GuberDynamic {
    unsigned uid;
    int owner, active;
    Guber *next, *prev;
    GuberOps *ops;
};

extern Guber *D_002494C0[], *D_002494E0[];
extern int D_00249A74;
extern struct Master *vaCreateMaster_Metropolis(void *, int);

Guber *guberObjectCreateFromUID_Metropolis(int uid, int owner)
{
    register unsigned offset __asm__("$3") = ((unsigned)uid >> 22) & 60;
    register Guber **live __asm__("$4") = D_002494C0;
    Guber **freeList;
    Guber *obj;
    Guber **slot;

    /* Both tables use the same byte offset. Keep the free list base separate. */
    __asm__ ("" : "+r"(live), "+r"(offset));
    __asm__ ("la %0,%1" : "=r"(freeList) : "i"(D_002494E0), "r"(offset));
    live = (Guber **)(offset + (unsigned)live);
    __asm__ ("" : "+r"(offset));
    offset += (unsigned)freeList;
    slot = (Guber **)offset;
    obj = *slot;

    if (obj) {
        *slot = obj->next;
        /* Retail assumes the replacement head is writable. */
        (*slot)->prev = 0;

        obj->prev = 0;
        obj->next = *live;
        if (*live)
            (*live)->prev = obj;
        *live = obj;

        obj->active = 1;
        obj->uid = uid;
        obj->owner = owner;
        obj->ops->init(obj);
        if (D_00249A74 != -1 && owner == D_00249A74)
            vaCreateMaster_Metropolis(obj, 1);
        return obj;
    }
    return 0;
}
