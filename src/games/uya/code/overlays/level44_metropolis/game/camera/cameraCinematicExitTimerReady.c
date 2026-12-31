// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8

extern void *cameraFindPlayerContextByMode_Metropolis(int, int);

typedef struct {
    int pad[7];
    short *timers;
} Slot;

extern Slot *g_cameraTargetModeTable;

int cameraCinematicExitTimerReady_Metropolis(int ignoreSecondaryTimer)
{
    char *p = cameraFindPlayerContextByMode_Metropolis(0, 33);
    short *t = g_cameraTargetModeTable[*(short *)(p + 132)].timers;
    int ok = 0;

    if (ignoreSecondaryTimer) {
        if (t[36] > 150)
            goto ready;
    } else if (t[36] > 150 && t[35] <= 0) {
ready:
        ok = 1;
    }
    return ok;
}
