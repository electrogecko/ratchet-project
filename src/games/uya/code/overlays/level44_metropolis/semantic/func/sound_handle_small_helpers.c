/* Small fixed-table sound-handle mutators
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char g_soundHandleRecords_Metropolis[];      /* 0x1fe1a0 */

typedef struct FuncSoundQword {
    unsigned int word[4];
} FuncSoundQword;

static unsigned char *soundHandleRecord(unsigned int handle)
{
    return g_soundHandleRecords_Metropolis + handle * 0x80;
}

/* soundMarkHandleFlag40_Metropolis  16 instructions
 * contract : for handles 0..51, set flag 0x40 and copy a qword payload; always return one
 * confidence: high -- objdump exposes the omitted a1 payload pointer
 * matchable: NO -- retail copies the payload with aligned R5900 lq/sq
 * risks    : valid handles require a qword-aligned payload pointer
 *
 * ## MARKS A SOUND RECORD AND REPLACES ITS +0xF0 PAYLOAD
 */
int soundMarkHandleFlag40_Metropolis(
    int handle, const void *payload)
{
    if ((unsigned int)handle < 52u) {
        unsigned char *record = soundHandleRecord((unsigned int)handle);
        *(unsigned int *)(record + 0x118) |= 0x40u;
        *(FuncSoundQword *)(record + 0xF0) = *(const FuncSoundQword *)payload;
    }
    return 1;
}

/* soundSetHandleVolume_Metropolis  9 instructions
 * contract : set the signed low halfword volume for handles 0..51; always return one
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : input is narrowed to 16 bits without saturation
 *
 * ## REPLACES THE SOUND RECORD'S +0xCC VOLUME HALFWORD
 */
int soundSetHandleVolume_Metropolis(int handle, int volume)
{
    if ((unsigned int)handle < 52u)
        *(short *)(soundHandleRecord((unsigned int)handle) + 0xCC) = (short)volume;
    return 1;
}

/* soundSetHandlePitch_Metropolis  9 instructions
 * contract : set the pitch word for handles 0..51; always return one
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * ## REPLACES THE SOUND RECORD'S +0xD8 PITCH WORD
 */
int soundSetHandlePitch_Metropolis(int handle, int pitch)
{
    if ((unsigned int)handle < 52u)
        *(int *)(soundHandleRecord((unsigned int)handle) + 0xD8) = pitch;
    return 1;
}
