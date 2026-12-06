/* shelf-compile-profile: shared */

struct PVarLink {
    int pad[2];
    int active;
};

struct PVarStateObject {
    int pad[38];
    struct PVarLink *link;
};

int pVarStateObjectHasActiveLink_Metropolis(struct PVarStateObject *obj)
{
    struct PVarLink *link = obj->link;

    if (link != 0)
    {
        if (link->active != 0)
        {
            return 1;
        }
    }
    return 0;
}
