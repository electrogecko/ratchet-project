// shelf-compile-profile: g8_opt_stack_nosplit

typedef struct Master Master;
typedef struct MasterOps MasterOps;

struct MasterOps {
    int reserved[2];
    void (*activate)(Master *);
    void (*init)(Master *, MasterOps *);
};

struct Master {
    unsigned uid;
    Master *next;
    Master *prev;
    MasterOps *ops;
};

extern Master *D_00249520[];
extern Master *D_00249540[];

Master *vaCreateMaster_Metropolis(void *obj, int activate)
{
    unsigned char *id = obj;
    register unsigned offset __asm__("$3");
    Master **active = D_00249520;
    Master **freeList = D_00249540;
    Master **pool;
    Master *entry;
    register int flag __asm__("$5") = activate;

    /* UID bits 24..27 select the free and active lists. */
    __asm__ ("" : "+r"(active), "+r"(freeList));
    offset = (id[3] & 15) << 2;
    {
        register Master **base __asm__("$4") = active;
        active = (Master **)(offset + (unsigned)base);
    }
    __asm__ ("" : "+r"(active), "+r"(offset));
    pool = (Master **)(offset + (unsigned)freeList);
    entry = *pool;
    __asm__ ("" : "+r"(entry), "+r"(flag));

    activate = flag;
    if (entry) {
        *pool = entry->next;
        /* Retail assumes the replacement head is writable. */
        (*pool)->prev = 0;

        entry->prev = 0;
        entry->next = *active;
        if (*active)
            (*active)->prev = entry;
        *active = entry;

        {
            register unsigned uid __asm__("$2") = *(unsigned *)id;
            entry->uid = uid;
        }
        {
            register MasterOps *ops __asm__("$5") = entry->ops;
            register void (*init)(Master *, MasterOps *) __asm__("$3") = ops->init;
            init(entry, ops);
        }
        if (activate)
            entry->ops->activate(entry);
        return entry;
    }

    return 0;
}
