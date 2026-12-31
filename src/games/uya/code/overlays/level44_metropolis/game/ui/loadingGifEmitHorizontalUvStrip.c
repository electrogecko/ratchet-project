// shelf-compile-profile: g8_opt_stack_noczd_eeas_loop6_g8

typedef unsigned long Word;

void loadingGifEmitHorizontalUvStrip_Metropolis(Word **cursor, int start, int top,
                                               int right, int bottom, int depth)
{
    register int left __asm__("$5") = start;
    int width = right - left;
    int count = width >> 9;
    /* Retail divides before the loop. Widths from 0 to 511 give a zero divisor. */
    int step = width / count;
    int i;

    *(*cursor)++ = (count | 0x8000) | ((Word)0x9000 << 46);
    *(*cursor)++ = 0x55;

    for (i = 0; i < count; ++i) {
        *(*cursor)++ = (Word)left | ((Word)top << 16) | ((Word)depth << 32);
        left += step;
        *(*cursor)++ = (Word)left | ((Word)bottom << 16) | ((Word)depth << 32);
    }
}
