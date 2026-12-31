// shelf-compile-profile: g8_quadframe_ps2eeas

typedef unsigned long Word;

extern void loadingGifEmitQuadStrip_Metropolis(Word **cursor, int startX, int startY, int u, int v,
                                             int right, int bottom, int endU, int endV);

void loadingGifEmitScaledSpriteCore_Metropolis(Word **cursor, int texture, int texWidth, int texHeight,
    int texPitch, int logWidth, int logHeight, int buffer, int width, int height, int pitch,
    int left, int top, int right, int bottom, int u, int v, int endU, int endV)
{
    /* Configure scissor, source texture and destination framebuffer. */
    *(*cursor)++ = 0x4000000000000001UL;
    *(*cursor)++ = 0xeeeeeeeeeeeeeeeeUL;
    *(*cursor)++ = ((Word)(width - 1) << 16) | ((Word)(height - 1) << 48);
    *(*cursor)++ = 0x41;
    *(*cursor)++ = (Word)(texture >> 8) | ((Word)texPitch << 14) | ((Word)logWidth << 26)
                 | ((Word)logHeight << 30) | (1UL << 34);
    *(*cursor)++ = 7;
    *(*cursor)++ = (Word)(buffer >> 13) | ((Word)pitch << 16);
    *(*cursor)++ = 0x4d;
    *(*cursor)++ = 0x30802;
    *(*cursor)++ = 0x48;

    /* Set the neutral tint and sprite primitive before emitting the strip. */
    *(*cursor)++ = 0x2400000000000001UL;
    *(*cursor)++ = 1;
    *(*cursor)++ = 0x80808080UL;
    *(*cursor)++ = 0x316;
    loadingGifEmitQuadStrip_Metropolis(cursor, left, top, u, v, right, bottom, endU, endV);

    *(*cursor)++ = 0x1000000000008001UL;
    *(*cursor)++ = 0xeeeeeeeeeeeeeeeeUL;
    *(*cursor)++ = 0;
    *(*cursor)++ = 0x3f;
}
