// shelf-compile-profile: g8_quadframe_ps2eeas

typedef unsigned long Word;

extern void loadingGifEmitQuadStrip_Metropolis(Word **cursor, int startX, int startY, int u, int v,
                                             int right, int bottom, int endU, int endV);

void loadingGifEmitSmallSpriteVariant_Metropolis(Word **cursor, int texture, int texWidth, int texHeight,
    int texPitch, int logWidth, int logHeight, int buffer, int width, int height, int pitch,
    int left, int top, int right, int bottom, int u, int v, int endU, int endV,
    int u2, int v2, int endU2, int endV2,
    int u3, int v3, int endU3, int endV3,
    int u4, int v4, int endU4, int endV4)
{
    /* Configure scissor, source texture and destination framebuffer. */
    *(*cursor)++ = 0x3000000000000001UL;
    *(*cursor)++ = 0xeeeeeeeeeeeeeeeeUL;
    *(*cursor)++ = ((Word)(width - 1) << 16) | ((Word)(height - 1) << 48);
    *(*cursor)++ = 0x41;
    *(*cursor)++ = (Word)(texture >> 8) | ((Word)texPitch << 14) | ((Word)logWidth << 26)
                 | ((Word)logHeight << 30) | (1UL << 34);
    *(*cursor)++ = 7;
    *(*cursor)++ = (Word)(buffer >> 13) | ((Word)pitch << 16);
    *(*cursor)++ = 0x4d;

    /* The first two strips set distinct blend equations. The last two
     * retain the second equation and use their own UV ranges. */
    *(*cursor)++ = 0x1000000000008001UL;
    *(*cursor)++ = 0xeeeeeeeeeeeeeeeeUL;
    *(*cursor)++ = 0x32000000a8UL;
    *(*cursor)++ = 67;
    *(*cursor)++ = 0x2400000000000001UL;
    *(*cursor)++ = 1;
    *(*cursor)++ = 0x80808080UL;
    *(*cursor)++ = 0x356;
    loadingGifEmitQuadStrip_Metropolis(cursor, left, top, u, v, right, bottom, endU, endV);

    *(*cursor)++ = 0x1000000000008001UL;
    *(*cursor)++ = 0xeeeeeeeeeeeeeeeeUL;
    *(*cursor)++ = 0;
    *(*cursor)++ = 0x3f;

    *(*cursor)++ = 0x1000000000008001UL;
    *(*cursor)++ = 0xeeeeeeeeeeeeeeeeUL;
    *(*cursor)++ = 0x3200000068UL;
    *(*cursor)++ = 67;
    *(*cursor)++ = 0x2400000000000001UL;
    *(*cursor)++ = 1;
    *(*cursor)++ = 0x80808080UL;
    *(*cursor)++ = 0x356;
    loadingGifEmitQuadStrip_Metropolis(cursor, left, top, u2, v2, right, bottom, endU2, endV2);

    *(*cursor)++ = 0x1000000000008001UL;
    *(*cursor)++ = 0xeeeeeeeeeeeeeeeeUL;
    *(*cursor)++ = 0;
    *(*cursor)++ = 0x3f;

    *(*cursor)++ = 0x2400000000000001UL;
    *(*cursor)++ = 1;
    *(*cursor)++ = 0x80808080UL;
    *(*cursor)++ = 0x356;
    loadingGifEmitQuadStrip_Metropolis(cursor, left, top, u3, v3, right, bottom, endU3, endV3);

    *(*cursor)++ = 0x1000000000008001UL;
    *(*cursor)++ = 0xeeeeeeeeeeeeeeeeUL;
    *(*cursor)++ = 0;
    *(*cursor)++ = 0x3f;

    *(*cursor)++ = 0x2400000000000001UL;
    *(*cursor)++ = 1;
    *(*cursor)++ = 0x80808080UL;
    *(*cursor)++ = 0x356;
    loadingGifEmitQuadStrip_Metropolis(cursor, left, top, u4, v4, right, bottom, endU4, endV4);

    *(*cursor)++ = 0x1000000000008001UL;
    *(*cursor)++ = 0xeeeeeeeeeeeeeeeeUL;
    *(*cursor)++ = 0;
    *(*cursor)++ = 0x3f;
}
