// shelf-compile-profile: g8_quadframe_leaf_ps2eeas

typedef unsigned long Word;

void loadingGifEmitTintedSprite_Metropolis(Word **cursor, int buffer, int width, int height,
                                         int pitch, int x0, int y0, int x1, int y1,
                                         int red, int green, int blue, int alpha)
{
    /* Set the scissor rectangle and framebuffer. */
    *(*cursor)++ = 0x2000000000000001UL;
    *(*cursor)++ = 0xeeeeeeeeeeeeeeeeUL;
    *(*cursor)++ = ((Word)(width - 1) << 16) | ((Word)(height - 1) << 48);
    *(*cursor)++ = 0x41;
    *(*cursor)++ = (Word)(buffer >> 13) | ((Word)pitch << 16);
    *(*cursor)++ = 0x4d;

    /* Packed sprite primitive, tint and two corners. */
    *(*cursor)++ = 0x4400000000008001UL;
    *(*cursor)++ = 0x5510;
    *(*cursor)++ = 0x306;
    *(*cursor)++ = (Word)red | ((Word)green << 8) | ((Word)blue << 16) | ((Word)alpha << 24);
    *(*cursor)++ = (Word)x0 | ((Word)y0 << 16);
    *(*cursor)++ = (Word)x1 | ((Word)y1 << 16);

    /* Finish the packet with TEXFLUSH. */
    *(*cursor)++ = 0x1000000000008001UL;
    *(*cursor)++ = 0xeeeeeeeeeeeeeeeeUL;
    *(*cursor)++ = 0;
    *(*cursor)++ = 0x3f;
}
