// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8

typedef struct {
    char pad[190];
    unsigned char flags;
} Moby;

typedef struct {
    char pad[28];
    Moby *moby;
} Object;

typedef struct {
    int uid, team;
    Object *object;
} Target;

extern Target D_0033F950[40];
extern Object *family2ObjectFindByUid_Metropolis(int);

int family2ObjectRegisterActiveActorTarget_Metropolis(int uid, int team)
{
    int i;

    for (i = 0; i < 40; ++i)
        if (!D_0033F950[i].uid)
            break;
    if (i == 40)
        return -1;

    D_0033F950[i].object = family2ObjectFindByUid_Metropolis(uid);
    if (!D_0033F950[i].object)
        return -1;

    if (team == 0) {
        D_0033F950[i].object->moby->flags |= 16;
        D_0033F950[i].object->moby->flags &= ~8;
    } else if (team == 1) {
        D_0033F950[i].object->moby->flags |= 8;
        D_0033F950[i].object->moby->flags &= ~16;
    } else {
        D_0033F950[i].object->moby->flags &= ~8;
        D_0033F950[i].object->moby->flags &= ~16;
    }

    D_0033F950[i].team = team;
    D_0033F950[i].uid = uid;
    return 1;
}
