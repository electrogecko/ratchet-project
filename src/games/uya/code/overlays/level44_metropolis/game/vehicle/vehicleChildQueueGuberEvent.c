/* shelf-compile-profile: opt_stack */

struct VehicleChildGuber {
    unsigned char pad0[804];
    int f324;
    unsigned char pad1[8];
    int f330;
};

extern void *guberEventFindQueued_Metropolis(struct VehicleChildGuber *, int, int);
extern unsigned char *vaGuberEventCreate_Metropolis(struct VehicleChildGuber *, int, int, int);
extern void guberEventWriteBytes_Metropolis(void *, int *, int);

void vehicleChildQueueGuberEvent_Metropolis(struct VehicleChildGuber *g, int val, unsigned short id, int flag)
{
    if (id == 6 || id == 14)
    {
        if (g->f324 != 0)
        {
            return;
        }
        g->f324 = 1;
    }
    if (guberEventFindQueued_Metropolis(g, id, 0) == 0)
    {
        unsigned char *ev = vaGuberEventCreate_Metropolis(g, id, 0, -1);
        int v = val;

        guberEventWriteBytes_Metropolis(ev, &v, 4);
        *(int *)(ev + 80) = flag;
        g->f330 = 0;
    }
}
