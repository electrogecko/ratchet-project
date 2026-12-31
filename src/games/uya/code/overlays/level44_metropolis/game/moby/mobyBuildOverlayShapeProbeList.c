// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_quadword.h"

typedef unsigned char u8;
typedef struct { u8 *obj; int size; } Request;
extern Request D_0028F6E0[];
extern int D_00248620;
extern void gfxBuildOverlayShapePacketList_Metropolis(void *, int);

int mobyBuildOverlayShapeProbeList_Metropolis(u8 *obj, UyaQuadword *out)
{
    int *count = (int *)0x70002000;
    UyaQuadword *cursor;
    int i;

    if (!out)
        out = (UyaQuadword *)0x70000000;
    if (obj) {
        u8 *model = *(u8 **)(obj + 36);
        if (!model)
            return 0;
        if (model[15]) {
            register int size __asm__("$2") = 4096;
            D_0028F6E0[0].obj = obj;
            D_0028F6E0[0].size = size;
            D_00248620 = 1;
            gfxBuildOverlayShapePacketList_Metropolis(count, 8192);
        } else {
            return 0;
        }
    } else {
        return 0;
    }
    if (!*count)
        return 0;

    /* Normalize both supported packet types to two quadwords per probe. */
    cursor = (UyaQuadword *)0x70002030;
    for (i = 0; i < *count; i++) {
        int type = *(short *)cursor;
        if (type == 0) {
            out[0] = cursor[1];
            clearQuadword(out + 1);
            cursor += 2;
            out += 2;
        } else if (type == 1) {
            out[0] = cursor[1];
            out[1] = cursor[2];
            cursor += 3;
            out += 2;
        }
    }
    return *(volatile int *)count;
}
