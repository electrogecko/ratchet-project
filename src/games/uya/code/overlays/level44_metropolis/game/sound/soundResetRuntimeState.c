// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8
// shelf-hoist-only: D_001D86FC

#include "metropolis_quadword.h"

extern unsigned char D_001FE1A0[];
extern unsigned char D_1FE1F0[];
extern int D_001D86FC;
extern void func_194760(void);
extern int func_193680(void);
extern void func_193EE0(void);
extern void func_139E08(int mode);
extern void soundClearAmbientEmitterRecords_Metropolis(void);

void soundResetRuntimeState_Metropolis(void)
{
    int index;
    unsigned char *record;

    func_194760();
    func_193680();
    func_193EE0();

    D_001D86FC = 180;
    while (func_193680() != 0) {
        func_139E08(0);
        if (D_001D86FC == 0)
            break;
        --D_001D86FC;
    }

    for (index = 3; index >= 0; --index)
        clearQuadword(D_1FE1F0 + index * 16);

    record = D_001FE1A0;
    *(unsigned int *)(record + 0x48) = 0;
    for (index = 0; index < 52; ++index) {
        *(unsigned int *)(record + 0xC0) = 0;
        record[0xD0] = 0;
        record += 0x80;
    }
    soundClearAmbientEmitterRecords_Metropolis();
}
