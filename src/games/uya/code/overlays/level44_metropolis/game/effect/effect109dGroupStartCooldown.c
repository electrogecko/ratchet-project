/* shelf-compile-profile: shared */

struct Effect109dGroup {
    unsigned char pad[332];
    unsigned char active;
    unsigned char pad2;
    short timer;
};

struct Effect109dObj {
    int pad[26];
    struct Effect109dGroup *group;
};

int effect109dGroupStartCooldown_Metropolis(struct Effect109dObj *obj)
{
    struct Effect109dGroup *group = obj->group;

    if (group->active == 0)
    {
        group->timer = 0;
        group->active = 1;
        return 1;
    }
    return 0;
}
