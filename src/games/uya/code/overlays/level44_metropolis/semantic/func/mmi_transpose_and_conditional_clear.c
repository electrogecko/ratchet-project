/* Unnamed MMI transpose and conditional record clear
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

/* func_00452A00  16 instructions
 * contract : (dst,src) -> void; transposes three four-word rows into three padded column rows
 * confidence: high -- lq/sq ranges and every pext/pcpy lane are proven
 * matchable: NO -- retail uses R5900 128-bit MMI pextlw/pextuw/pcpyld/pcpyud
 */
void func_00452A00(unsigned int *dst, const unsigned int *src)
{
    dst[0] = src[0];
    dst[1] = src[4];
    dst[2] = src[8];
    dst[3] = 0;
    dst[4] = src[1];
    dst[5] = src[5];
    dst[6] = src[9];
    dst[7] = 0;
    dst[8] = src[2];
    dst[9] = src[6];
    dst[10] = src[10];
    dst[11] = 0;
}

void func_004B7FC8(int value, unsigned char *recordOrNull)
{
    if (recordOrNull == 0 ||
            recordOrNull[0x13] != *(unsigned int *)(recordOrNull + 0x4C))
        return;
    *(int *)(recordOrNull + 0x00) = value;
    if (value == 0) {
        *(int *)(recordOrNull + 0x1C) = 0;
        *(int *)(recordOrNull + 0x40) = 0;
        recordOrNull[0x10] = 0;
        recordOrNull[0x13] = 0;
    }
}
