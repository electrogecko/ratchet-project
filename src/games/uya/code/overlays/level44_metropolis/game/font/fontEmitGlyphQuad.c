// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

extern unsigned *D_00249150;
extern int D_00240490, D_00240494;

int fontEmitGlyphQuad_Metropolis(float x, float y, float w, float h, int u, int v, int du, int dv,
       unsigned long color, unsigned long texture, int snap)
{
    int left = (int)(x * 16.f) + D_00240490 - 8;
    int right = (int)((x + w) * 16.f) + D_00240490 - 9;
    int top = (int)(y * 16.f) + D_00240494 - 8;
    int bottom = (int)((y + h) * 16.f) + D_00240494 - 9;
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
    }

    packet = (unsigned long *)D_00249150;
    packet[0] = texture;
    packet[1] = 340;
    packet[2] = 10 | ((unsigned long)u << 4) | ((unsigned long)(endU - 1) << 14) |
                ((unsigned long)v << 24) | ((unsigned long)(endV - 1) << 34);
    packet[3] = color;
    packet[4] = (v << 20) + u0;
    packet[5] = left | ((unsigned long)top << 16);
    packet[6] = (v << 20) + u1;
    packet[7] = right | ((unsigned long)top << 16);
    packet[8] = (endV << 20) + u0;
    packet[9] = left | ((unsigned long)bottom << 16);
    packet[10] = (endV << 20) + u1;
    packet[11] = right | ((unsigned long)bottom << 16);

    D_00249150 += 24;
    return 1;
}
