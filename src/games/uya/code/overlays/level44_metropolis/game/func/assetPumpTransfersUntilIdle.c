/* shelf-compile-profile: opt_stack */

struct AssetTransferState {
    int f00;
    short f04;
};

extern struct AssetTransferState g_assetTransferStateBlock_Metropolis;

extern void trackUpdateStateMachine_Metropolis(void);
extern void func_00194760(void);
extern void func_0x00193680(void);
extern void func_00194758(void);
extern void fastBusyWait_Metropolis(int);

short assetPumpTransfersUntilIdle_Metropolis(int wait) {
    if (wait) {
        do {
            trackUpdateStateMachine_Metropolis();
            func_00194760();
            func_0x00193680();
            func_00194758();
            if (g_assetTransferStateBlock_Metropolis.f04 == 0) {
                break;
            }
            fastBusyWait_Metropolis(10000);
        } while (g_assetTransferStateBlock_Metropolis.f04 != 0);
    } else {
        trackUpdateStateMachine_Metropolis();
        func_00194760();
        func_0x00193680();
        func_00194758();
    }
    return g_assetTransferStateBlock_Metropolis.f04;
}
