/* shelf-compile-profile: opt_stack */
typedef struct {
    unsigned char pad0[4];
    short unk04;
    unsigned char unk06;
    unsigned char pad7[0x11];
    void (*unk18)(int, int);
    int unk1c;
} AsyncState;

extern AsyncState g_assetTransferStateBlock_Metropolis;
extern int func_00194C30(void);
extern void func_1264E0(int);

void assetAsyncTransferServiceCallback_Metropolis(int a0) {
    if (a0 == 1) {
        if (g_assetTransferStateBlock_Metropolis.unk04 == 0) {
            g_assetTransferStateBlock_Metropolis.unk18 = 0;
            g_assetTransferStateBlock_Metropolis.unk1c = 0;
        } else if (func_00194C30() != 0) {
            g_assetTransferStateBlock_Metropolis.unk04 = 2;
        } else {
            func_1264E0(0);
            {
                int a1 = (g_assetTransferStateBlock_Metropolis.unk06 == 0);
                void (*cb)(int, int) = g_assetTransferStateBlock_Metropolis.unk18;
                g_assetTransferStateBlock_Metropolis.unk04 = 0;
                g_assetTransferStateBlock_Metropolis.unk06 = 0;
                if (cb != 0) {
                    int arg = g_assetTransferStateBlock_Metropolis.unk1c;
                    g_assetTransferStateBlock_Metropolis.unk18 = 0;
                    g_assetTransferStateBlock_Metropolis.unk1c = 0;
                    cb(arg, a1);
                }
            }
        }
    }
}
