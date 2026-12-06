/* shelf-compile-profile: shared */

struct Effect109dChildMoby;
struct Effect109dGroupFindPVar {
    int count;
    int pad[3];
    struct Effect109dChildMoby *children[1];
    unsigned char pad2[592];
    int tag;
};

struct Effect109dChildMoby {
    unsigned char pad0[104];
    struct Effect109dGroupFindPVar *pvar;
    unsigned char pad1[62];
    short oclass;
};

struct Effect109dGroupFindObj {
    unsigned char pad[104];
    struct Effect109dGroupFindPVar *group;
};

struct Effect109dChildMoby *effect109dGroupFindChildByOClass_Metropolis(struct Effect109dGroupFindObj *obj, int oclass)
{
    struct Effect109dGroupFindPVar *group = obj->group;
    int i;

    for (i = 0; i < group->count; i++)
    {
        struct Effect109dChildMoby *child = group->children[i];

        if (child->oclass == oclass && oclass == 4253 && child->pvar->tag == 1337)
        {
            return child;
        }
    }
    return 0;
}
