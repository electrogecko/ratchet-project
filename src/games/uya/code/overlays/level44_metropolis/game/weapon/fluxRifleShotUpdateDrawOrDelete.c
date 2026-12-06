/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef int s32;

extern s32 fluxRifleShotUpdateTrailSegments_Metropolis(u8 *moby);
extern s32 fluxRifleShotUpdateImpactSlot_Metropolis(u8 *moby);
extern void fluxRifleShotDrawCallback_Metropolis(void);
extern void vaRegisterDrawFunction_Metropolis(void (*cb)(void), u8 *moby);
extern void vaMobyDeleteFunc_Metropolis(u8 *moby);

void fluxRifleShotUpdateDrawOrDelete_Metropolis(u8 *moby) {
    s32 s0 = fluxRifleShotUpdateTrailSegments_Metropolis(moby);
    s32 v0 = fluxRifleShotUpdateImpactSlot_Metropolis(moby);
    if (s0 == 0 && v0 == 0) {
        if (*(u8 *)(moby + 0x20) == 2) {
            vaMobyDeleteFunc_Metropolis(moby);
        }
    } else {
        vaRegisterDrawFunction_Metropolis(fluxRifleShotDrawCallback_Metropolis, moby);
    }
}
