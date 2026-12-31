// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
struct CamEntry
{
    char pad[0x1C];
    char *state;
};

struct PlayerSlot
{
    char pad0[0x24C];
    int f24c;
    char pad250[0x53];
    unsigned char f2a3;
    char pad2a4[0x14];
    float f2b8;
    char pad2bc[0xC];
    float f2c8;
    char pad2cc[0x194];
};

extern struct CamEntry *g_cameraTargetModeTable;
extern struct PlayerSlot vaGAME_CAMERA_Metropolis[];
extern char *vaGetMissionDef_Metropolis(int);
extern void cameraRequestProjectionScaleTransition_Metropolis(int, int, int, float, float, float, float);

void cameraInitializeCinematicModeState_Metropolis(char *cam)
{
    int pIdx = *(int *)(cam + 0x94);
    char *m = vaGetMissionDef_Metropolis(pIdx);
    char *st = g_cameraTargetModeTable[*(short *)(cam + 0x84)].state;
    if (*(void **)(m + 0x2528) != 0)
    {
        int s = *(int *)(m + 0x254C);
        if (s == 5 || s == 3)
        {
            return;
        }
    }
    {
        struct PlayerSlot *ps = &vaGAME_CAMERA_Metropolis[pIdx];
        ps->f2a3 = 0;
        *(short *)(cam + 0x7E) = 2;
        ps->f24c = 0;
        ps->f2c8 = 0.018f;
        ps->f2b8 = 0.018f;
        *(int *)(m + 0x2450) = 0;
        *(int *)(st + (pIdx << 2) + 0x20) = 0;
        cameraRequestProjectionScaleTransition_Metropolis(pIdx, 0x1E, 3, 1.1100293f, 0.005f, 0.2f, 0.0f);
    }
}
