// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D4D1C
typedef struct { unsigned char data[4]; } Params;
extern Params D_00225820[];
extern unsigned char D_00241264;
extern int D_002405A8, D_001D4D1C;
extern void streamDiscReadStart_Metropolis(int, int, int, Params *);
extern void func_00194760(void);
extern void func_0x00193680(void);

int assetRunImmediateTransferPump_Metropolis(int id, int a, int b)
{
    Params p = D_00225820[0];
    p.data[1] = D_00241264;
    D_002405A8 = 0;
    D_001D4D1C = 0;
    streamDiscReadStart_Metropolis(a, b, id, &p);
    func_00194760();
    func_0x00193680();
    return 1;
}
