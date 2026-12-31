// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D5D78

extern short D_00228700[];
extern int D_001D5D78, D_0024160C;
extern void loadingImageInitPrimaryPackets_Metropolis(void);
extern void loadingImageInitSecondaryPackets_Metropolis(void);

void loadingImageInitAllPackets_Metropolis(void)
{
    D_001D5D78 = D_00228700[168];
    D_0024160C = D_00228700[169];
    loadingImageInitPrimaryPackets_Metropolis();
    loadingImageInitSecondaryPackets_Metropolis();
}
