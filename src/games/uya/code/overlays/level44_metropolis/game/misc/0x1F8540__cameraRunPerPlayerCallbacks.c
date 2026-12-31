// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
typedef void (*CamCb)(int);
extern int D_00247EC0;
extern CamCb D_00253990[][16];

void cameraRunPerPlayerCallbacks_Metropolis(int playerIdx)
{
    int i;
    for (i = 0; i < (&D_00247EC0)[playerIdx]; i++)
    {
        D_00253990[playerIdx][i](playerIdx);
    }
    (&D_00247EC0)[playerIdx] = 0;
}
