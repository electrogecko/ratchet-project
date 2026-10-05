/* shelf-compile-profile: shared */
#include "uya_overlay_types.h"

typedef struct Mode8Slot {
    char pad[0x1C];
    int state;
} Mode8Slot;

extern Mode8Slot g_mode8Slots[];

void mode8ClearSlotState_Metropolis(int slot) {
    if (slot >= 0) {
        Mode8Slot *p = &g_mode8Slots[slot];
        p->state = 0;
    }
}
