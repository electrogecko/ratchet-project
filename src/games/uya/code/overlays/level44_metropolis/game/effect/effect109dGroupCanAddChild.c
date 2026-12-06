/* shelf-compile-profile: opt_stack */

struct GroupData {
    int count;
    char pad[16 - 4];
    struct Moby *children[1];
};

struct ChildPVar {
    char pad[624];
    struct Moby *parent;
};

struct Moby {
    char pad0[104];
    void *pvar;
    char pad1[170 - 108];
    short oclass;
};

extern int effectOClassIs109dGroup_Metropolis(short);

int effect109dGroupCanAddChild_Metropolis(struct Moby *m, int a1, struct Moby *child) {
    struct GroupData *d = (struct GroupData *)m->pvar;
    short oc = child->oclass;
    int i;
    (void)a1;
    if (!effectOClassIs109dGroup_Metropolis(oc)) {
        return 0;
    }
    if (oc != 4253 && oc != 4255 && oc != 4254) {
        return 1;
    }
    for (i = 0; i < d->count; i++) {
        struct Moby *c = d->children[i];
        if (c == child) {
            return 0;
        }
        if (child->oclass == 4254 && c->oclass == 4255) {
            if (((struct ChildPVar *)c->pvar)->parent == child) {
                return 0;
            }
        }
    }
    return 1;
}
