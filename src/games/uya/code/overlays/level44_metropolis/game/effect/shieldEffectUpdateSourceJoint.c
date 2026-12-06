/* shelf-compile-profile: g8_opt_stack_nosplit */
struct Sub40 {
    char pad0[0x2524];
    void *unk2524;
};

struct PVar {
    char pad0[0x30];
    int unk30[4];
    struct Sub40 *unk40;
};

struct Moby {
    char pad0[0x68];
    struct PVar *unk68;
};

extern int D_002412A8[];
extern int D_001DC1D4;
extern float mode8GetSharedMeterValue_Metropolis(void);
extern int shieldEffectPlayerCanStayActive_Metropolis(struct Moby *, float);
extern void mobyGetJointWorldPosition_Metropolis(void *, int, int *);
extern void shieldEffectUpdateRingHistoryVisuals_Metropolis(struct Moby *);
extern void shieldEffectDrawShellVisuals_Metropolis(struct Moby *);
extern void shieldEffectEmitLoopParticles_Metropolis(struct Moby *);

void shieldEffectUpdateSourceJoint_Metropolis(struct Moby *moby) {
    struct PVar *pv;
    if (D_002412A8[0] != 0) {
        return;
    }
    pv = moby->unk68;
    if (shieldEffectPlayerCanStayActive_Metropolis(moby, mode8GetSharedMeterValue_Metropolis()) != 0 && D_001DC1D4 != 0x28) {
        mobyGetJointWorldPosition_Metropolis(pv->unk40->unk2524, 0xA, pv->unk30);
        shieldEffectUpdateRingHistoryVisuals_Metropolis(moby);
        shieldEffectDrawShellVisuals_Metropolis(moby);
        shieldEffectEmitLoopParticles_Metropolis(moby);
    }
}
