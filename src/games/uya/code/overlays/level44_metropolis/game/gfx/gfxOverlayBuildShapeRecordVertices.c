/* shelf-compile-profile: opt_stack */
#include "uya_overlay_types.h"

void gfxBuildOverlayRadialShapeVertices_Metropolis(void *);
void gfxBuildOverlayOrientedShapeVertices_Metropolis(void *);

void *gfxOverlayBuildShapeRecordVertices_Metropolis(short *arg0) {
    if (*arg0 == 0) {
        gfxBuildOverlayRadialShapeVertices_Metropolis(arg0);
        arg0 = (short *)((unsigned char *)arg0 + 32);
    } else if (*arg0 == 1) {
        gfxBuildOverlayOrientedShapeVertices_Metropolis(arg0);
        arg0 = (short *)((unsigned char *)arg0 + 48);
    }
    return arg0;
}
