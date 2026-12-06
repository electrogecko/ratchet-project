/* shelf-compile-profile: opt_stack */

struct GuberMasterMsgMoby {
    unsigned char pad0[68];
    unsigned char f44;
    unsigned char pad1[11];
    unsigned char f50;
};

extern int guberIsHostInSessionList_Metropolis(int);

int guberMobyShouldAcceptMasterMessage_Metropolis(struct GuberMasterMsgMoby *g, unsigned char a1, unsigned char a2)
{
    int res = 0;
    int ok = 1;

    if (a2 != g->f44)
    {
        ok = 0;
        if (guberIsHostInSessionList_Metropolis(a2) != 0)
        {
            *(int *)((unsigned char *)g + 68) = a2;
            res = 1;
        }
    }
    if (ok)
    {
        if (g->f50 < a1)
        {
            res = 1;
        }
        else if (g->f50 >= 193 && a1 <= 63)
        {
            res = 1;
        }
    }
    return res;
}
