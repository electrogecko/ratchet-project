/* shelf-compile-profile: opt_stack */
#include "uya_overlay_types.h"

typedef struct {
    char pad[80];
    unsigned char *unk50;
    char pad2[1120 - 84];
} CamSlot;

extern CamSlot D_0024A040[];

void cameraSetDistanceClampVector_Metropolis(int idx, float x, float y, float z) {
    CamSlot *slot = &D_0024A040[idx];
    unsigned char *s = slot->unk50;
    if (*(short *)(s + 134) == 0) {
        unsigned char *sub = *(unsigned char **)(s + 112) + 528;
        if (x != -1.0f) *(float *)(sub + 60) = x;
        if (y != -1.0f) *(float *)(sub + 64) = y;
        if (z != -1.0f) *(float *)(sub + 68) = z;
    }
}
