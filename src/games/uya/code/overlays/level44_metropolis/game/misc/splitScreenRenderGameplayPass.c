/* shelf-compile-profile: opt_stack_nosplit */
typedef unsigned char u8;
typedef struct {
    u8 pad0[0x2534];
    int f2534;
} Player;
extern int D_00242B80;
extern Player* D_002494A0[8];
void padUpdateAllControllers_Metropolis(void);
void padUpdateFromCachedPacket_Metropolis(int);
void modeUpdateGameplay_Metropolis(void);
void playerSoundUpdateAllPatternOutputs_Metropolis(void);
void splitScreenRenderGameplayPass_Metropolis(void) {
    if (D_00242B80 != 0) {
        padUpdateAllControllers_Metropolis();
    } else {
        Player** p = D_002494A0;
        int i = 7;
        for (; i >= 0; i--, p++) {
            Player* pl = *p;
            if (pl != 0 && pl->f2534 != 0) {
                padUpdateFromCachedPacket_Metropolis(pl->f2534);
            }
        }
    }
    modeUpdateGameplay_Metropolis();
    playerSoundUpdateAllPatternOutputs_Metropolis();
}
