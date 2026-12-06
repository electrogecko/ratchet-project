/* shelf-compile-profile: opt_stack */
#include "uya_overlay_types.h"

typedef struct {
    int unk0[5];
    int unk14;
    int unk18[2];
    int unk20[12];
    int unk50[4];
    int unk60;
    int unk64[4];
    int unk74;
} EngineSub;

typedef struct {
    int unk0;
    EngineSub *sub;
} EngineState;

extern EngineState D_002493D0;
extern EngineSub D_002F65F0;

void memFill32_Metropolis(void *, int, int);

EngineState *uiInitEngineState_Metropolis(void) {
    D_002493D0.sub = &D_002F65F0;
    memFill32_Metropolis(D_002F65F0.unk18, 0, 8);
    memFill32_Metropolis(D_002493D0.sub, 0, 20);
    memFill32_Metropolis(D_002493D0.sub->unk20, 0, 48);
    memFill32_Metropolis(D_002493D0.sub->unk50, 0, 16);
    memFill32_Metropolis(D_002493D0.sub->unk64, 0, 16);
    D_002493D0.sub->unk60 = 0;
    D_002493D0.sub->unk74 = 0;
    D_002493D0.sub->unk14 = 0;
    return &D_002493D0;
}
