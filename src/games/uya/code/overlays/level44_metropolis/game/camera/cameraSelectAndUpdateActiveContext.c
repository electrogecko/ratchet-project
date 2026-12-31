// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef unsigned char u8;
typedef void (*Callback)(u8 *);
typedef struct {
    Callback callbacks[5];
} Mode;
extern Mode D_003BC280[];
extern u8 D_0024A040[][1120];
extern u8 D_24B2D0[][48][176];
extern u8 D_255C50[][48];
extern void cameraDispatchModeUpdateCallback_Metropolis(u8 *);
extern int cameraCandidateCanReplaceActive_Metropolis(int, u8 *, u8 *);
extern void cameraActivateContext_Metropolis(u8 *, int);
extern void func_0043A3B0(int, u8 *);
extern void cameraRunPerPlayerCallbacks_Metropolis(int);

static inline void copy3(float *dst, float *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}

int cameraSelectAndUpdateActiveContext_Metropolis(int player)
{
    u8 *slot = D_0024A040[player];
    u8 *current = *(u8 **)(slot + 80);
    u8 *candidate;
    int i, changed = 0;
    Callback update;

    cameraDispatchModeUpdateCallback_Metropolis(current);
    for (i = 0; i < 48; i++) {
        if (!D_255C50[player][i])
            continue;
        candidate = D_24B2D0[player][i];
        if (candidate != current &&
            cameraCandidateCanReplaceActive_Metropolis(player, candidate, current)) {
            current = candidate;
            changed = 1;
        }
    }

    if (changed)
        cameraActivateContext_Metropolis(current, 0);

    update = D_003BC280[*(short *)(current + 140)].callbacks[3];
    func_0043A3B0(player, current);
    if (update)
        update(current);
    copy3((float *)(current + 100), (float *)(current + 48));
    cameraRunPerPlayerCallbacks_Metropolis(player);
    return -1;
}
