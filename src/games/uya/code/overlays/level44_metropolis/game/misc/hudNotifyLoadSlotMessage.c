// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
typedef struct { unsigned short id, pad, time; unsigned char flags, extra; } Message;
extern Message *D_0024837C;
extern int hudTextureFindMessageIndex_Metropolis(int);

void hudNotifyLoadSlotMessage_Metropolis(char *slot, int key)
{
    int i = hudTextureFindMessageIndex_Metropolis(key);
    if (i < 0) i = 0;
    *(int *)slot = D_0024837C[i].id;
    *(short *)(slot + 64) = i;
    slot[66] = D_0024837C[i].flags;
    *(int *)(slot + 68) = D_0024837C[i].time;
}
