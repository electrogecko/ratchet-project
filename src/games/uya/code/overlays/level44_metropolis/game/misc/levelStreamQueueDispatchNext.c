// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
extern int D_002412A8;
extern void levelStreamQueuePop_Metropolis(char *, int *, int *);
extern int vaModeRequestChange_Metropolis(int, int, int, int, int);
extern void levelStreamQueueInitWrapper_Metropolis(char *);

int levelStreamQueueDispatchNext_Metropolis(char *q)
{
    int a, b;
    int ret;
    if (*(int *)(q + 0x60) != 0)
    {
        q[0x64] = 0;
        q[0x6C] = 1;
        a = 0;
        b = 0;
        ret = 0;
        levelStreamQueuePop_Metropolis(q, &a, &b);
        *(int *)(q + 0x68) = ((unsigned int)(D_002412A8 - 1) < 2) ? 2 : 1;
        if (b == 0)
        {
            ret = vaModeRequestChange_Metropolis(1, *(int *)(q + 0x68), 0, a, 0);
        }
        else if (b == 1)
        {
            ret = vaModeRequestChange_Metropolis(2, *(int *)(q + 0x68), a, 0, 0);
        }
        if (ret < 0)
        {
            levelStreamQueueInitWrapper_Metropolis(q);
        }
        return ret == 0;
    }
    return 0;
}
