// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
struct CamState
{
    char pad0[0x24C];
    int f24c;
    char pad250[0x50];
    short f2a0;
    char pad2a2;
    unsigned char f2a3;
    char pad2a4[0x14];
    float f2b8;
    float f2bc;
    float f2c0;
    float f2c4;
    float f2c8;
    float f2cc;
    char pad2d0[0x190];
};

extern struct CamState vaGAME_CAMERA_Metropolis[];

void func_004314D0(char *ctx)
{
    struct CamState *cam = &vaGAME_CAMERA_Metropolis[*(int *)(ctx + 0x94)];
    if (cam->f24c == 0x51 || cam->f24c == 4)
    {
        return;
    }
    if (cam->f2a0 == 0)
    {
        cam->f2a3 = 0;
        *(short *)(ctx + 0x7E) = 2;
        vaGAME_CAMERA_Metropolis[*(int *)(ctx + 0x94)].f2c8 = 0.018f;
        vaGAME_CAMERA_Metropolis[*(int *)(ctx + 0x94)].f2b8 = 0.018f;
        vaGAME_CAMERA_Metropolis[*(int *)(ctx + 0x94)].f2cc = 0.25f;
        vaGAME_CAMERA_Metropolis[*(int *)(ctx + 0x94)].f2bc = 0.25f;
        cam->f2c0 = 0.5f;
    }
    else
    {
        cam->f2a0 = 0;
        *(short *)(ctx + 0x7E) = 4;
    }
}
