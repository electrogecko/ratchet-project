/* shelf-compile-profile: shared */

struct Effect109dChildSlotPVar {
    unsigned char pad[816];
    int slot;
};

struct Effect109dChildSlotMoby {
    unsigned char pad0[32];
    unsigned char state;
    unsigned char pad1[71];
    struct Effect109dChildSlotPVar *pvar;
};

struct Effect109dGroupSlotPVar {
    unsigned char pad0[764];
    int count;
    unsigned char pad1[16];
    struct Effect109dChildSlotMoby *children[8];
    int slot;
};

struct Effect109dGroupSlotMoby {
    unsigned char pad[104];
    struct Effect109dGroupSlotPVar *pvar;
};

void effect109dRenumberQueuedChildSlots_Metropolis(struct Effect109dGroupSlotMoby *moby)
{
    struct Effect109dGroupSlotPVar *pv = moby->pvar;
    int idx = 1;
    int i;

    pv->slot = 0;
    for (i = 0; i < pv->count; i++)
    {
        struct Effect109dChildSlotMoby *child = pv->children[i];

        if ((unsigned char)(child->state + 3) >= 2 && child->state != 37 && child->pvar != (struct Effect109dChildSlotPVar *)pv)
        {
            child->pvar->slot = idx;
            idx++;
        }
    }
}
