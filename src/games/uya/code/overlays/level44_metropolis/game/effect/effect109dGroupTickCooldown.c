/* shelf-compile-profile: shared */

struct Effect109dGroupTick {
    unsigned char pad[332];
    unsigned char active;
    unsigned char pad2;
    short timer;
};

struct Effect109dTickObj {
    int pad[26];
    struct Effect109dGroupTick *group;
};

void effect109dGroupTickCooldown_Metropolis(struct Effect109dTickObj *obj)
{
    struct Effect109dGroupTick *group = obj->group;

    if (group->active == 1)
    {
        group->timer++;
        if (group->timer > 300)
        {
            group->active = 0;
            group->timer = 0;
        }
    }
}
