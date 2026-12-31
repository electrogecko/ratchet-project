typedef struct Moby {
    char pad[32];
    signed char state;
    char pad1[7];
    struct Moby *next;
    char pad2[8];
    unsigned short flags;
    char pad3[46];
    void (*update)(struct Moby *);
    char pad4[66];
    short oclass;
} Moby;

typedef struct { long flags; char tail[56]; } Particle;

extern int D_002412A8, D_001D4CEC, D_00248810;
extern unsigned char D_002491CD;
extern Moby *D_001DCD58;
extern char D_002485EC[];
extern Particle *D_00248808;

extern void renderSetScreenClearRgb_Metropolis(int, int, int);
extern int vaModeRequestChange_Metropolis(int, int, int, int, int);
extern int modeNoPendingBlockingOverlay_Metropolis(void);
extern void frameClearTransientRenderState_Metropolis(void);
extern void soundUpdateListenerAndBackend_Metropolis(void);
extern Moby *mobyBuildActiveUpdateChainVu_Metropolis(void *);
extern void mobyRefreshTransformBoundsAndGrid_Metropolis(Moby *);
extern void mobyAnimTickMain_Metropolis(Moby *);
extern void cameraUpdateAllPlayersAndDefaultView_Metropolis(void);
extern void mode8PartUpdateHookNoop_Metropolis(void);
extern void vaPartType58UpdateAlphaScaleFall_Metropolis(Particle *);
extern void frameUpdateGameplayCounters_Metropolis(void);

void mode8Update_Metropolis(void)
{
    Moby *m;
    int i;

    renderSetScreenClearRgb_Metropolis(0, 0, 0);
    if (!D_002412A8 && (D_001D4CEC & 1)) {
        if (!vaModeRequestChange_Metropolis(4, 1, 1, 0, 0))
            return;
    }
    if (modeNoPendingBlockingOverlay_Metropolis())
        return;

    frameClearTransientRenderState_Metropolis();
    soundUpdateListenerAndBackend_Metropolis();

    D_001DCD58 = mobyBuildActiveUpdateChainVu_Metropolis(D_002485EC);
    for (m = D_001DCD58; m; m = m->next) {
        if (m->state < 0)
            continue;
        if (m->oclass == 3521) {
            m->update(m);
            if (!(m->flags & 4))
                mobyRefreshTransformBoundsAndGrid_Metropolis(m);
        } else if (m->oclass == 3250 || m->oclass == 2818 || m->oclass == 601 ||
                   m->oclass == 2652 || m->oclass == 4498) {
            mobyAnimTickMain_Metropolis(m);
            mobyRefreshTransformBoundsAndGrid_Metropolis(m);
        }
    }

    if (D_002491CD)
        cameraUpdateAllPlayersAndDefaultView_Metropolis();

    mode8PartUpdateHookNoop_Metropolis();
    for (i = 0; i <= D_00248810; i++) {
        Particle *part = &D_00248808[i];

        if ((part->flags & 0x80ff) == 255)
            vaPartType58UpdateAlphaScaleFall_Metropolis(part);
    }
    frameUpdateGameplayCounters_Metropolis();
}
