// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D5A10

#include "metropolis_quadword.h"

typedef unsigned char u8;
typedef float Vec[4] __attribute__((aligned(16)));
extern int *D_001D5A10;
extern int fastBsphereCheck_Metropolis(float *, float);
extern void vaVU0_addGSRegister_Metropolis(int, unsigned long);
extern void lavaGunDrawFlameRibbonPass_Metropolis(u8 *, int, int, float);
extern void lavaGunDrawMuzzleGlowPass_Metropolis(u8 *, float *, int, float);
extern void lavaGunDrawGroundFlameSlots_Metropolis(u8 *);

void lavaGunDrawCallback_Metropolis(u8 *obj)
{
    Vec bounds;
    u8 *p;

    if (!obj || *(short *)(obj + 170) != 4260 || obj[32] == 254 || obj[32] == 253)
        return;
    p = *(u8 **)(obj + 104);
    if (!p)
        return;
    if (*D_001D5A10 >= 2) {
        *(UyaQuadword *)bounds = *(UyaQuadword *)(obj + 16);
        bounds[3] = 25.0f;
        if (fastBsphereCheck_Metropolis(bounds, 96.0f) < 0)
            return;
    }

    vaVU0_addGSRegister_Metropolis(71, 0x53001);
    lavaGunDrawFlameRibbonPass_Metropolis(obj, 0x7f7f7f7f, 75, 0.05f);
    if (*(float *)(p + 64)) {
        lavaGunDrawMuzzleGlowPass_Metropolis(obj, (float *)(p + 16), 0x7f10307f, 0.25f);
        lavaGunDrawMuzzleGlowPass_Metropolis(obj, (float *)(p + 16), 0x3f08183f, 0.5f);
    }
    lavaGunDrawGroundFlameSlots_Metropolis(obj);
    vaVU0_addGSRegister_Metropolis(71, 0x5360b);
}
