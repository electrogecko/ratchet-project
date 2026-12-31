// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_quadword.h"

typedef unsigned char u8;
typedef struct {
    u8 *parent;
    float scale;
} ChildState;

extern u8 *vaMobyCreateFunc_Metropolis(int, int);
extern void mobySetColorRgb_Metropolis(u8 *, int, int, int);
extern void mobyGetJointWorldPosition_Metropolis(u8 *, int, u8 *);
extern void mobyAnimBlendToSequence_Metropolis(u8 *, int, int, int);
extern void mobyRefreshTransformBoundsAndGrid_Metropolis(u8 *);

u8 *effectOClass18dfCreate18e1Child_Metropolis(u8 *parent, float scale)
{
    u8 *child = vaMobyCreateFunc_Metropolis(0x18e1, 128);

    if (child) {
        register short alpha __asm__("$7") = 255;
        ChildState *state = *(ChildState **)(child + 104);

        state->scale = scale;
        state->parent = parent;
        *(short *)(child + 50) = alpha;
        child[48] = 255;
        child[49] = 1;
        mobySetColorRgb_Metropolis(child, 128, 128, 128);
        mobyGetJointWorldPosition_Metropolis(parent, 0, child + 16);

        *(UyaQuadword *)(child + 192) = *(UyaQuadword *)(parent + 192);
        *(UyaQuadword *)(child + 208) = *(UyaQuadword *)(parent + 208);
        *(UyaQuadword *)(child + 224) = *(UyaQuadword *)(parent + 224);

        if (child[67])
            mobyAnimBlendToSequence_Metropolis(child, 0, 0, 10);
        mobyRefreshTransformBoundsAndGrid_Metropolis(child);
        child[32] = 0;
        *(unsigned short *)(child + 52) |= 5;
    }
    return child;
}
