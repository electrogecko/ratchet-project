// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D5A50 D_001DA700
extern char D_001DA700;
extern char D_001A5A46[];
extern int D_001D5A50;
extern void playerCreateRemoteForSession_Metropolis(void), playerDeleteRemoteForSession_Metropolis(void);
extern void D_001999A8(void (*)(void)), D_001999B0(void (*)(void));
extern void networkRegisterPacketHandlers_Metropolis(void), mobyClearTrackedOverflowTable_Metropolis(void), guberObjectPoolsInitAll_Metropolis(void);
extern void vehicleChildSystemInit_Metropolis(void), family2ObjectInitPools_Metropolis(void), guberEventInitPool_Metropolis(void), guberMobyRootCreate_Metropolis(void);
extern void attachedMoby1080ListClear_Metropolis(void), effectChildListClear_Metropolis(void), attachedMoby10adListClear_Metropolis(void), attachedMoby10aeChildListClear_Metropolis(void);
void vaInitNetworkedGameplaySystems_Metropolis(void)
{
    D_001A5A46[0] = 0;
    D_001D5A50 = 5;
    D_001999A8(playerCreateRemoteForSession_Metropolis);
    D_001999B0(playerDeleteRemoteForSession_Metropolis);
    networkRegisterPacketHandlers_Metropolis();
    mobyClearTrackedOverflowTable_Metropolis();
    guberObjectPoolsInitAll_Metropolis();
    vehicleChildSystemInit_Metropolis();
    family2ObjectInitPools_Metropolis();
    D_001DA700 = 0;
    guberEventInitPool_Metropolis();
    guberMobyRootCreate_Metropolis();
    attachedMoby1080ListClear_Metropolis();
    effectChildListClear_Metropolis();
    attachedMoby10adListClear_Metropolis();
    attachedMoby10aeChildListClear_Metropolis();
}

