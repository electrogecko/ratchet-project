/* shelf-compile-profile: g8_opt_stack_ps2eeas */

/* Unnamed motion-slot allocator
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef unsigned int Vec4 __attribute__((mode(TI)));

typedef struct FuncMotionSlot {
    Vec4 axis;
    float valueF12;
    float valueF13;
    float valueF14;
    void *owner;
} FuncMotionSlot;

extern FuncMotionSlot g_mode8Slots[128]; /* 0x2c0ba0, stride 0x20 */
extern void effectMotionGetMovementAxisVector_Metropolis(
    const Vec4 *position, Vec4 *out, int mode);                       /* 0x47ecc0 */

/* func_004C3A10  31 instructions
 * contract : (owner, optional position, f12/f13/f14) -> slot index, or -1
 * confidence: high
 * matchable: NO -- retail selects and copies the position with aligned R5900 lq/sq
 * risks    : owner/optional position alignment is trusted and allocation is first-free
 *
 * ## GHIDRA DROPPED THE ALLOCATED INDEX RETURN
 *
 * Retail scans 128 records for owner==0. It copies either the optional vector
 * or owner +0x10 through a qword stack temporary, publishes owner and all three
 * independent float lanes, then builds the axis. Full exhaustion returns -1.
 */
int func_004C3A10(
    void *owner, const Vec4 *optionalPosition,
    float valueF12, float valueF13, float valueF14)
{
    int i;

    for (i = 0; i < 128; ++i) {
        FuncMotionSlot *slot = &g_mode8Slots[i];
        if (slot->owner == 0) {
            Vec4 position = optionalPosition != 0
                ? *optionalPosition
                : *(const Vec4 *)((const unsigned char *)owner + 0x10);
            slot->owner = owner;
            slot->valueF12 = valueF12;
            slot->valueF13 = valueF13;
            slot->valueF14 = valueF14;
            effectMotionGetMovementAxisVector_Metropolis(
                &position, &slot->axis, 1);
            return i;
        }
    }
    return -1;
}
