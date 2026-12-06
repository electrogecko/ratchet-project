/* shelf-compile-profile: opt_stack */

struct PlayerControlAssistAux {
    unsigned char pad[452];
    unsigned int f1c4;
    unsigned int f1c8;
};

struct PlayerControlAssist {
    unsigned char pad0[996];
    unsigned short timer;
    unsigned char pad1[8526];
    struct PlayerControlAssistAux *aux;
};

extern int playerCanUseControlAssist_Metropolis(struct PlayerControlAssist *);
extern void vaFastDecTimeShort_Metropolis(unsigned short *);

void playerUpdateControlAssistTimer_Metropolis(struct PlayerControlAssist *p)
{
    if (playerCanUseControlAssist_Metropolis(p) != 0)
    {
        vaFastDecTimeShort_Metropolis(&p->timer);
        return;
    }
    if (p->aux->f1c4 & 3)
    {
        if (p->aux->f1c4 & 2)
        {
            p->timer++;
        }
        if (p->aux->f1c4 & 1)
        {
            p->timer++;
        }
    }
    if (p->aux->f1c8 & 3)
    {
        if (p->aux->f1c8 & 2)
        {
            vaFastDecTimeShort_Metropolis(&p->timer);
        }
        if (p->aux->f1c8 & 1)
        {
            vaFastDecTimeShort_Metropolis(&p->timer);
        }
    }
}
