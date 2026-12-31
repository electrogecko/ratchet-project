// shelf-compile-profile: g32_opt_stack_ps2eeas_g32

typedef struct Object Object;
struct Object {
    unsigned int uid;
    int owner, state;
    Object *next, *prev;
    void (**methods)(Object *);
};

extern int D_00246080[8];
extern char *D_00249500[8];
extern Object *D_002494C0[8];
extern Object *vaFindPlayerByHandle_Metropolis(unsigned int);
extern Object *vehicleChildFindByHandle_Metropolis(unsigned int);
extern Object *family2ObjectFindByUid_Metropolis(unsigned int);

Object *vaGuberGetObjectByUID_Metropolis(unsigned int uid)
{
    int type, slot;
    Object *obj;

    if (uid == 0xffffffffu)
        return 0;
    type = (uid >> 24) & 15;
    slot = uid & 4095;
    if (type == 0)
        return vaFindPlayerByHandle_Metropolis(uid);
    if (type == 3)
        return vehicleChildFindByHandle_Metropolis(uid);
    if (type == 2)
        return family2ObjectFindByUid_Metropolis(uid);

    obj = (Object *)(D_00249500[type] + slot * D_00246080[type]);
    if (obj->uid == uid && obj->state != 2)
        return obj;

    for (obj = D_002494C0[type]; obj; obj = obj->next) {
        if (obj->uid == uid && obj->state != 2)
            return obj;
    }
    return 0;
}
