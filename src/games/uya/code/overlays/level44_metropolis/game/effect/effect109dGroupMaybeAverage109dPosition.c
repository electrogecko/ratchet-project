/* shelf-compile-profile: shared */

struct Effect109dGroupAvg {
    int type;
    unsigned char pad0[116];
    int f78;
    unsigned char pad1[196];
    int f140;
};

struct Effect109dAvgObj {
    unsigned char pad[104];
    struct Effect109dGroupAvg *group;
};

extern void effect109dGroupAverage109dPosition_Metropolis(struct Effect109dAvgObj *, int);

void effect109dGroupMaybeAverage109dPosition_Metropolis(struct Effect109dAvgObj *obj)
{
    struct Effect109dGroupAvg *group = obj->group;

    if (group->f78 != 0)
    {
        int t = group->type;

        if (t == 5 || group->f140 == 1)
        {
            if (t != 0)
            {
                effect109dGroupAverage109dPosition_Metropolis(obj, t);
            }
        }
    }
}
