// shelf-compile-profile: g32_opt_stack_noczd_ps2eeas_g32

typedef struct Object Object;
struct Object {
    unsigned int uid;
    int owner, state;
    Object *next, *prev;
    void (**methods)(Object *);
};

extern int D_00246080[8];
extern char *D_00249500[8];
extern Object *D_002494C0[8], *D_002494E0[8];
extern int D_00249A74;
extern unsigned int guberObjectPackUid_Metropolis(int, int, int);
extern void vaCreateMaster_Metropolis(Object *, int);

Object *guberObjectCreateLocal_Metropolis(int type, int origin, int owner)
{
    Object *obj;
    Object **active;

    if (origin == -1)
        origin = D_00249A74;

    obj = D_002494E0[type];
    active = D_002494C0 + type;
    if (obj) {
        /* The free list retains a successor for the new head. */
        D_002494E0[type] = obj->next;
        D_002494E0[type]->prev = 0;
        obj->prev = 0;
        obj->next = *active;
        if (*active)
            (*active)->prev = obj;
        *active = obj;

        obj->uid = guberObjectPackUid_Metropolis(type, origin,
                                               ((char *)obj - D_00249500[type]) / D_00246080[type]);
        obj->state = 1;
        obj->owner = owner;
        obj->methods[2](obj);

        if (D_00249A74 != -1 && owner == D_00249A74)
            vaCreateMaster_Metropolis(obj, 1);
        return obj;
    }
    return 0;
}
