// shelf-compile-profile: g16_opt_stack_eeas_loop6_g16

typedef void (*Callback)(void);

extern Callback D_253990[][16];
extern int D_247EC0[4];

void cameraQueuePerPlayerCallback_Metropolis(int player, Callback callback)
{
    int i;

    if (D_247EC0[player] < 16) {
        for (i = 0; i < D_247EC0[player]; ++i) {
            if (callback == D_253990[player][i])
                return;
        }
        D_253990[player][D_247EC0[player]] = callback;
        D_247EC0[player]++;
    }
}
