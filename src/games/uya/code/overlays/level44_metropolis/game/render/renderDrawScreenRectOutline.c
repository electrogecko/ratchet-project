/* shelf-compile-profile: opt_stack_nosplit */
typedef unsigned long u64;

extern int D_00240490;
extern int D_00240494;
void renderDrawPackedVertexQuad_Metropolis(u64*, int);

void renderDrawScreenRectOutline_Metropolis(int x0, int y0, int x1, int y1, u64 z, int color) {
    u64 buf[4];
    int px0 = (x0 << 4) + D_00240490 - 8;
    int py0 = (y0 << 4) + D_00240494 - 8;
    int px1 = (x1 << 4) + D_00240490 - 8;
    int py1 = (y1 << 4) + D_00240494 - 8;
    u64 zhi = z << 32;
    buf[0] = (u64)px0 | ((u64)py0 << 16) | zhi;
    buf[1] = (u64)px1 | ((u64)py0 << 16) | zhi;
    buf[2] = (u64)px0 | ((u64)py1 << 16) | zhi;
    buf[3] = (u64)px1 | ((u64)py1 << 16) | zhi;
    renderDrawPackedVertexQuad_Metropolis(buf, color);
}
