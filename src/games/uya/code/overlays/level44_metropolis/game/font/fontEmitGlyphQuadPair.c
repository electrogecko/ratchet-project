// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

extern unsigned *D_00249150;
extern int D_00240490, D_00240494;

int fontEmitGlyphQuadPair_Metropolis(float x, float y, float w, float h, int u, int v, int du, int dv,
       float dx, float dy, unsigned long color, unsigned long shadow, unsigned long texture, int snap)
{
    int left = (int)(x * 16.f) + D_00240490 - 8;
    int right = (int)((x + w) * 16.f) + D_00240490 - 8;
    int top = (int)(y * 16.f) + D_00240494 - 8;
    int bottom = (int)((y + h) * 16.f) + D_00240494 - 8;
    int ix = (int)(dx * 16.f), iy = (int)(dy * 16.f);
    int x0 = left + ix;
    int x1 = right + ix;
    int y0 = top + iy;
    int y1 = bottom + iy;
    int endU = u + du, endV = v + dv;
    unsigned long *packet;
    int u0 = u << 4, u1 = endU << 4;

    if (left > 0x9000 || right < 0x7000 || top > 0x9000 || bottom < 0x7000)
        return 0;

    if (snap) {
        left = (left & 0xfff0) + 8;
        right = (right & 0xfff0) + 8;
        top = (top & 0xfff0) + 8;
        bottom = (bottom & 0xfff0) + 8;
        x0 = (x0 & 0xfff0) + 8;
        x1 = (x1 & 0xfff0) + 8;
        y0 = (y0 & 0xfff0) + 8;
        y1 = (y1 & 0xfff0) + 8;
    }

    packet = (unsigned long *)D_00249150;
    packet[0] = texture;
    packet[1] = 340;
    packet[2] = 10 | ((unsigned long)u << 4) | ((unsigned long)(endU - 1) << 14) |
                ((unsigned long)v << 24) | ((unsigned long)(endV - 1) << 34);
    packet[3] = shadow;
    packet[4] = (v << 20) + u0;
    packet[5] = x0 | ((unsigned long)y0 << 16);
    packet[6] = (v << 20) + u1;
    packet[7] = x1 | ((unsigned long)y0 << 16);
    packet[8] = (endV << 20) + u0;
    packet[9] = x0 | ((unsigned long)y1 << 16);
    packet[10] = (endV << 20) + u1;
    packet[11] = x1 | ((unsigned long)y1 << 16);

    packet[12] = texture;
    packet[13] = 340;
    packet[14] = 10 | ((unsigned long)u << 4) | ((unsigned long)(endU - 1) << 14) |
                ((unsigned long)v << 24) | ((unsigned long)(endV - 1) << 34);
    packet[15] = color;
    packet[16] = (v << 20) + u0;
    packet[17] = left | ((unsigned long)top << 16);
    packet[18] = (v << 20) + u1;
    packet[19] = right | ((unsigned long)top << 16);
    packet[20] = (endV << 20) + u0;
    packet[21] = left | ((unsigned long)bottom << 16);
    packet[22] = (endV << 20) + u1;
    packet[23] = right | ((unsigned long)bottom << 16);

    D_00249150 += 48;
    return 1;
}
