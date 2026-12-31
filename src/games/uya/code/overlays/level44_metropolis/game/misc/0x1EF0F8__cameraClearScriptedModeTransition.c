// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
typedef int qword __attribute__((mode(TI)));

struct CamEntry
{
    char pad[0x1C];
    struct CamState *state;
};

struct CamState
{
    char pad[0x38];
    unsigned char f38[4];
    unsigned char f3c[4];
};

struct PlayerSlot
{
    char pad0[0x200];
    char mtx[0x30];
    qword pos;
    char pad240[0x220];
};

extern struct PlayerSlot vaGAME_CAMERA_Metropolis[];
extern struct CamEntry *g_cameraTargetModeTable;
extern void memCopy_Metropolis(void *, void *, int);
extern void cameraResetScriptedModeBasis_Metropolis(char *);

void cameraClearScriptedModeTransition_Metropolis(char *cam)
{
    int pIdx = *(int *)(cam + 0x94);
    struct PlayerSlot *ps = &vaGAME_CAMERA_Metropolis[pIdx];
    struct CamState *st = g_cameraTargetModeTable[*(short *)(cam + 0x84)].state;
    if (st->f3c[pIdx] != 0)
    {
        st->f3c[pIdx] = 0;
        *(qword *)(cam + 0x30) = ps->pos;
        memCopy_Metropolis(cam, ps->mtx, 0x30);
    }
    else
    {
        int *p70 = *(int **)(cam + 0x70);
        p70[0] = 0;
        p70[2] = 0;
        p70[1] = 0;
        p70[3] = 0;
        p70[4] = 0;
        p70[5] = 0;
        p70[6] = 0;
        cameraResetScriptedModeBasis_Metropolis(cam);
    }
    st->f38[*(int *)(cam + 0x94)] = 0;
    *(short *)(cam + 0x7E) = 0;
}
