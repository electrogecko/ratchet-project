/* Unnamed sound-record field dispatch
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct FuncSoundQword128 {
    unsigned long long lo;
    unsigned long long hi;
} FuncSoundQword128;

/* func_004B8008  33 instructions
 * contract : (record,selector,source,readProbe) -> void; copy one of seven source forms into its selected record field
 * confidence: high -- dead signed-halfword read, unsigned selector bound, jump-table cases, offsets, and pointer case are proven
 * matchable: NO -- selectors one and two use R5900 128-bit integer lq/sq
 * risks    : readProbe is dereferenced unconditionally even though the loaded halfword is discarded
 */
void func_004B8008(unsigned char *record, unsigned int selector,
    const void *source, const short *readProbe)
{
    volatile short discarded = *readProbe;

    (void)discarded;
    switch (selector) {
    case 0:
        *(unsigned int *)(record + 0x0C) = *(const unsigned int *)source;
        break;
    case 1:
        *(FuncSoundQword128 *)(record + 0x40) = *(const FuncSoundQword128 *)source;
        break;
    case 2:
        *(FuncSoundQword128 *)(record + 0x50) = *(const FuncSoundQword128 *)source;
        break;
    case 3:
        *(float *)(record + 0x08) = *(const float *)source;
        break;
    case 4:
        *(unsigned int *)(record + 0x10) = *(const unsigned int *)source;
        break;
    case 5:
        *(const void **)(record + 0x14) = source;
        break;
    case 6:
        *(unsigned int *)(record + 0x18) = *(const unsigned int *)source;
        break;
    }
}
