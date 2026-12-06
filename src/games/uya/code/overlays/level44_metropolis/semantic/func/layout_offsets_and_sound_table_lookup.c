/* Unnamed layout-offset and sound-table lookup helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct FuncSoundMapEntry {
    int key;
    int value;
} FuncSoundMapEntry;

typedef struct FuncSoundMapRecord {
    short key;
    short index;
    int value;
} FuncSoundMapRecord;

extern const FuncSoundMapEntry g_soundMapEntries[]; /* 0x3bc380 */

/* func_0045D4A8  27 instructions
 * contract : (layout, x, y) -> 0 after applying flag-selected offsets
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : layout and destination pointers are unchecked
 *
 * ## HORIZONTAL AND VERTICAL FLAGS FORM TWO INDEPENDENT GATES
 *
 * With bit 0 clear, bit 1 suppresses the vertical half-height subtraction.
 * With bit 2 clear, x loses either half the width or the full width according
 * to bit 3. Width, height, and flags are loaded before their respective gates.
 */
int func_0045D4A8(const unsigned char *layout, int *x, int *y)
{
    int width = *(int *)(layout + 0x58);
    int height = *(int *)(layout + 0x5C);
    unsigned int flags = *(const unsigned int *)(layout + 0x60);

    if ((flags & 1) == 0 && (flags & 2) == 0)
        *y -= height >> 1;

    if ((flags & 4) == 0) {
        if ((flags & 8) != 0)
            *x -= width;
        else
            *x -= width >> 1;
    }
    return 0;
}

/* func_004B7D30  27 instructions
 * contract : (record) -> void; resolve signed-short key into index and value
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : table termination is trusted and the resulting index is truncated to short
 *
 * ## THE SENTINEL ENTRY'S VALUE IS A VALID FALLBACK
 *
 * The scan starts at entry zero and stops on either an exact key or key -1.
 * It always copies the stopping entry's value, including the sentinel value,
 * while publishing the number of entries skipped at record +2.
 */
void func_004B7D30(FuncSoundMapRecord *record)
{
    int index = 0;

    while (g_soundMapEntries[index].key != -1 &&
           g_soundMapEntries[index].key != record->key)
        ++index;

    record->index = (short)index;
    record->value = g_soundMapEntries[index].value;
}
