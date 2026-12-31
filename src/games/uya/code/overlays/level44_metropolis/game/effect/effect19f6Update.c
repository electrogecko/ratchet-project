// shelf-compile-profile: g0_opt_stack_eeas_loop6

typedef unsigned char u8;
extern int *g_34f4ec;
extern void effect19f6InitOrUpdateCore_Metropolis(u8 *, u8 *, void *, int);
extern void family2ObjectReleaseForMobyAndQueuePacket_Metropolis(u8 *);
extern void family2ObjectQueueReleasePacket_Metropolis(void *);
extern void soundStopHandlesForOwner_Metropolis(u8 *, int);
extern void mobySetStateAndRememberPrevious_Metropolis(u8 *, int, int);
extern int mobyConsumeStateEntryLatch_Metropolis(u8 *);
extern void mobyAnimBlendToSequence_Metropolis(u8 *, int, int, int);
extern int mobyUpdateEffectMotionAndDamagePulse_Metropolis(u8 *, u8 *);

void effect19f6Update_Metropolis(u8 *obj)
{
    u8 *data = *(u8 **)(obj + 104);
    int *link = *(int **)(obj + 144);
    void *owner = *(void **)link;
    int *table = g_34f4ec;
    int value;
    int state;

    table += *(int *)(data + 416);
    value = table[34];
    link[6] = value;
    effect19f6InitOrUpdateCore_Metropolis(obj, data, owner, value);
    if (data[62] == 2) {
        family2ObjectReleaseForMobyAndQueuePacket_Metropolis(obj);
        family2ObjectQueueReleasePacket_Metropolis(owner);
        *(int *)(obj + 152) = 0;
        *(unsigned short *)(obj + 52) |= 0x41;
        *(unsigned short *)(obj + 52) &= ~0x1000;
        soundStopHandlesForOwner_Metropolis(obj, 1);
        mobySetStateAndRememberPrevious_Metropolis(obj, 37, -1);
    }

    /* Re-read the state after the release path can change it. */
    state = obj[32];
    switch (state) {
    case 2:
        if (mobyConsumeStateEntryLatch_Metropolis(obj) && obj[67] != 2)
            mobyAnimBlendToSequence_Metropolis(obj, 2, 0, 10);
        if (obj[96] & 2)
            mobySetStateAndRememberPrevious_Metropolis(obj, 1, -1);
        break;
    case 1:
        if (mobyConsumeStateEntryLatch_Metropolis(obj) && obj[67] != 0)
            mobyAnimBlendToSequence_Metropolis(obj, 0, 0, 10);
        break;
    case 3:
        if (mobyConsumeStateEntryLatch_Metropolis(obj) && obj[67] != 3)
            mobyAnimBlendToSequence_Metropolis(obj, 3, 0, 10);
        if (mobyUpdateEffectMotionAndDamagePulse_Metropolis(obj, data + 224) & 2)
            mobySetStateAndRememberPrevious_Metropolis(obj, 1, -1);
        break;
    }
}
