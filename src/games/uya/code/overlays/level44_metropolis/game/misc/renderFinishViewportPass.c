// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D97B4 D_001D97C4 D_001DCF88
struct CamSlot
{
    char pad0[0x450];
    int f450;
    char pad454[0xC];
};

struct ProjState
{
    char pad0[0x228];
    float f228;
    float f22c;
    int pad230[2];
    float f238;
    float f23c;
    int pad240[4];
    int f250;
    int f254;
    int f258;
};

extern struct CamSlot vaGAME_CAMERA_Metropolis[];
extern struct ProjState D_259980;
extern unsigned char D_001D97B4, D_00245045, D_00245046;
extern float D_00245048, D_0024504C, D_00245050, D_001D97C4;
extern unsigned char D_002480E4, D_002480E5, D_002480E6;
extern float D_002480E8, D_002480EC, D_002480F0, D_002480F4;
extern int D_001DCF88, D_002480F8;
extern void renderRefreshProjectionScalars_Metropolis(void);

void renderFinishViewportPass_Metropolis(int idx)
{
    struct CamSlot *cam = &vaGAME_CAMERA_Metropolis[idx];
    if (cam->f450 != 0)
    {
        D_259980.f250 = D_001D97B4;
        D_259980.f254 = D_00245045;
        D_259980.f258 = D_00245046;
        D_259980.f228 = D_00245048;
        D_259980.f22c = D_0024504C;
        D_259980.f238 = D_00245050;
        D_259980.f23c = D_001D97C4;
        D_001DCF88 = 0x40000;
    }
    else
    {
        D_259980.f250 = D_002480E4;
        D_259980.f254 = D_002480E5;
        D_259980.f258 = D_002480E6;
        D_259980.f228 = D_002480E8;
        D_259980.f22c = D_002480EC;
        D_259980.f238 = D_002480F0;
        D_259980.f23c = D_002480F4;
        D_001DCF88 = 0x7D0000;
    }
    renderRefreshProjectionScalars_Metropolis();
    D_002480F8 = 0;
}
