/* Shared text-window initialization pair
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

/* fontInitTextWindow_Metropolis  14 instructions
 * contract : initialize a 0x18-byte text window from eight short-valued arguments
 * confidence: high -- objdump callsites prove a1-a3, t0-t3, and stack[0]
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : every input is narrowed to 16 bits without range validation
 *
 * ## STORES BOUNDS, CURSOR, LINE HEIGHT, FLAGS, AND CLEARS FOUR RUNTIME FIELDS
 */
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

/* fontSetWindow_Metropolis  8 instructions
 * contract : forward the complete nine-argument text-window initializer ABI
 * confidence: high -- retail explicitly relocates caller stack[0] around its call frame
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : preserves all narrowing and pointer assumptions of the initializer
 *
 * ## FORWARDS A1-A3, T0-T3, AND THE NINTH STACK ARGUMENT UNCHANGED
 */
void fontSetWindow_Metropolis(
    void *window, int top, int bottom, int left, int right,
    int cursorX, int cursorY, int lineHeight, int flags)
{
    fontInitTextWindow_Metropolis(
        window, top, bottom, left, right,
        cursorX, cursorY, lineHeight, flags);
}
