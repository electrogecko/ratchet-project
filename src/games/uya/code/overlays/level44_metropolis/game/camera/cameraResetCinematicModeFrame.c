/* shelf-compile-profile: opt_stack */
#include "uya_overlay_types.h"

typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    char pad[512];
    char unk200[48];
    u128 unk230;
    char pad2[675 - 576];
    unsigned char unk2A3;
    char pad3[696 - 676];
    float unk2B8;
    char pad4[712 - 700];
    float unk2C8;
    char pad5[1120 - 716];
} CamSlot;

typedef struct {
    char pad[48];
    u128 unk30;
    char pad2[126 - 64];
    short unk7E;
    char pad3[148 - 128];
    int idx;
} CinState;

extern CamSlot D_0024A040[];

void memCopy_Metropolis(CinState *, void *, int);

void cameraResetCinematicModeFrame_Metropolis(CinState *st) {
    CamSlot *slot = &D_0024A040[st->idx];
    st->unk30 = slot->unk230;
    memCopy_Metropolis(st, slot->unk200, 48);
    st->unk7E = 0;
    slot->unk2A3 = 0;
    D_0024A040[st->idx].unk2C8 = 0.075f;
    D_0024A040[st->idx].unk2B8 = 0.075f;
}
