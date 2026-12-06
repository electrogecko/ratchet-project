/* shelf-compile-profile: opt_stack */

struct PlayerAttachedState {
    unsigned char pad[6676];
    unsigned char f1a14;
};

extern int guberEventQueuedExists_Metropolis(struct PlayerAttachedState *, int);
extern void *vaGuberEventCreate_Metropolis(struct PlayerAttachedState *, int, int, int);
extern void guberEventWriteBytes_Metropolis(void *, unsigned char *, int);

void playerQueueAttachedMobyStateGuberEvent_Metropolis(struct PlayerAttachedState *p, int a1, int a2, int a3)
{
    unsigned char b;

    if (p->f1a14 == 0)
    {
        return;
    }
    if (a2 != 0)
    {
        if (guberEventQueuedExists_Metropolis(p, 8) == 0)
        {
            void *ev = vaGuberEventCreate_Metropolis(p, 8, 0, 0);

            b = a1;
            guberEventWriteBytes_Metropolis(ev, &b, 1);
            b = a3;
            guberEventWriteBytes_Metropolis(ev, &b, 1);
        }
    }
    else
    {
        if (guberEventQueuedExists_Metropolis(p, 6) == 0)
        {
            void *ev = vaGuberEventCreate_Metropolis(p, 6, 0, 0);

            b = a1;
            guberEventWriteBytes_Metropolis(ev, &b, 1);
            b = a3;
            guberEventWriteBytes_Metropolis(ev, &b, 1);
        }
    }
}
