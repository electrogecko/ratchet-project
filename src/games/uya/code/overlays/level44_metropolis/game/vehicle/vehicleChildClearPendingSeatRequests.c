extern int *D_002412A0;
extern unsigned char *vaGetMissionDef_Metropolis(int index);

void vehicleChildClearPendingSeatRequests_Metropolis(int seatRequestState, int childHandle)
{
    int i;

    for (i = 0; i < *D_002412A0; ++i) {
        unsigned char *player = vaGetMissionDef_Metropolis(i);
        unsigned char *pendingChild;

        if (*(int *)(player + 0x254C) != seatRequestState)
            continue;
        pendingChild = *(unsigned char **)(player + 0x252C);
        if (pendingChild != 0 && *(int *)pendingChild == childHandle)
            *(int *)(player + 0x254C) = 0;
    }
}
