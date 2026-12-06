/* Unnamed projectile-slot release and camera-modifier reset helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int g_projectileSlotOwners[];       /* 0x386820, rows stride 0x60 */
extern unsigned char g_cameraModifiers[];  /* 0x255d10, players stride 0x800 */
extern int g_cameraModifierSelection[];    /* 0x248000 */

/* func_003F7AD0  19 instructions
 * contract : (object) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : state and table indices are trusted; neither is range-checked
 *
 * ## RETAIL RELOADS BOTH INDICES AFTER PUBLISHING THE SLOT BYTE
 *
 * A slot value of -1 is the only inactive sentinel. Otherwise its low byte is
 * copied to object +0x94 and the corresponding owner-table cell is cleared.
 * The word slot and row are then loaded again rather than retained.
 */
void func_003F7AD0(unsigned char *object)
{
    unsigned char *state = *(unsigned char **)(object + 0x68);

    if (*(int *)(state + 0x64) != -1) {
        int row;
        int slot;
        object[0x94] = state[0x64];
        row = *(int *)(state + 0x68);
        slot = *(int *)(state + 0x64);
        g_projectileSlotOwners[row * 24 + slot] = 0;
    }
}

/* func_00439670  19 instructions
 * contract : (player index) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : player index is unchecked
 *
 * ## THE WALK RUNS BACKWARD THROUGH THIRTY-TWO 0X40-BYTE SLOTS
 *
 * Only byte +0x1d in each modifier slot is cleared. The initial address is the
 * last slot, so the signed countdown and pointer delay slot visit all 32 slots
 * from index 31 down to zero before clearing the selected modifier to -1.
 */
void func_00439670(int playerIndex)
{
    unsigned char *player = g_cameraModifiers + playerIndex * 0x800;
    int i;

    for (i = 31; i >= 0; --i)
        player[i * 0x40 + 0x1D] = 0;
    g_cameraModifierSelection[playerIndex] = -1;
}
