/* shelf-compile-profile: o1 */
#include "uya_overlay_types.h"

void fontInitTextWindow_Metropolis(
    void *window, int top, int bottom, int left, int right,
    int cursorX, int cursorY, int lineHeight, int flags)
{
    unsigned char *out = (unsigned char *)window;

    *(short *)(out + 0x00) = (short)top;
    *(short *)(out + 0x02) = (short)bottom;
    *(short *)(out + 0x04) = (short)left;
    *(short *)(out + 0x06) = (short)right;
    *(short *)(out + 0x08) = (short)cursorX;
    *(short *)(out + 0x0A) = (short)cursorY;
    *(short *)(out + 0x10) = (short)lineHeight;
    *(short *)(out + 0x12) = (short)flags;
    *(short *)(out + 0x16) = 0;
    *(short *)(out + 0x0C) = 0;
    *(short *)(out + 0x0E) = 0;
    *(short *)(out + 0x14) = 0;
}
