// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D5F30 D_001DCD4C

typedef unsigned char u8;
extern u8 *D_001D5F30;
extern u8 *D_001DCD4C;
extern int mobyCountActiveInStateOrPVarGate_Metropolis(int, int, int);
extern int oClass0cbeHasQueuedArmEvent_Metropolis(u8 *);
extern void oClass0cbeQueueArmEvent_Metropolis(u8 *);
extern int oClass0cbeHasQueuedTeamChoiceEvent_Metropolis(u8 *);
extern void oClass0cbeQueueTeamChoiceEvent_Metropolis(u8 *);
extern int oClass0cbeHasQueuedPathActivateEvent_Metropolis(u8 *);
extern void oClass0cbeQueuePathActivateEvent_Metropolis(u8 *);

int oClass0cbeMaybeQueueStateEvents_Metropolis(u8 *obj, int skip)
{
    u8 *p, *other;
    int index;

    if (!skip && obj[32] == 2) {
        p = *(u8 **)(obj + 104);
        if (!*(int *)(p + 64)) {
            if (!mobyCountActiveInStateOrPVarGate_Metropolis(*(int *)(p + 176), 5, 0) &&
                !oClass0cbeHasQueuedArmEvent_Metropolis(obj))
                oClass0cbeQueueArmEvent_Metropolis(obj);
        } else {
            if (!*(int *)(D_001D5F30 + 384)) {
                index = *(int *)(p + 180);
                if (index >= 0) {
                    other = (u8 *)((index << 8) + (unsigned int)D_001DCD4C);
                    if (*(short *)(other + 170) == 0x1c57 && other[32] == 2 &&
                        !oClass0cbeHasQueuedTeamChoiceEvent_Metropolis(obj))
                        oClass0cbeQueueTeamChoiceEvent_Metropolis(obj);
                }
            }

            if (!mobyCountActiveInStateOrPVarGate_Metropolis(*(int *)(p + 172), 7, 0) &&
                *(int *)(p + 188) >= (int)((*(int *)(p + 184) * 10 + 30) * 60.0f) &&
                !oClass0cbeHasQueuedPathActivateEvent_Metropolis(obj))
                oClass0cbeQueuePathActivateEvent_Metropolis(obj);
        }
    }
    return 0;
}
