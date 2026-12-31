// shelf-compile-profile: g8_opt_stack_noczd_eeas_loop6_g8

typedef unsigned long Word;

void loadingGifEmitQuadStrip_Metropolis(Word **cursor, int startX, int startY, int u, int v,
                                      int right, int bottom, int endU, int endV)
{
    int width = right - startX;
    int span = endU - u;
    int count = width >> 9;
    /* Retail divides before the loop. Widths from 0 to 511 give a zero divisor. */
    int step = width / count;
    int uvStep = span / count;
    int i;
    int top;
    register int left __asm__("$6");

    top = startY;
    left = startX;
    *(*cursor)++ = (count | 0x8000) | ((Word)0x8800 << 47);
    *(*cursor)++ = 0x5353;

    for (i = 0; i < count; ++i) {
        int next;

        *(*cursor)++ = (Word)u | ((Word)v << 16);
        *(*cursor)++ = (Word)left | ((Word)top << 16);
        next = u + uvStep;
        left += step;
        *(*cursor)++ = (Word)next | ((Word)endV << 16);
        *(*cursor)++ = (Word)left | ((Word)bottom << 16);
        u = next;
    }
}
