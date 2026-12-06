/* Recovered direct-call slot release (Task 16, unnamed recovered-call tier -- not linked).
 * Brief: .agents/tasks/16_unnamed_directcall_tier.md */
#include "uya_overlay_types.h"

extern unsigned char g_rocketTubeSlotTable[];   /* 0x386820, rows of 96 bytes, 4-byte columns */

#define MOBY_PVAR       0x0068
#define MOBY_SLOT_BYTE  0x0094   /* byte */
#define PV_SLOT_INDEX   0x0064
#define PV_SLOT_ROW     0x0068
#define SLOT_ROW_STRIDE 96

/* metropolisRecoveredDirectCall_003f7ad0  76 bytes / 19 instructions
 * proposed : rocketTubeReleaseSlot  == metropolisRecoveredDirectCall_003f7ad0 0x3f7ad0
 * evidence : sole caller `miniRocketTubeShotUpdate`; it clears the owning cell of a two-index
 *            table and mirrors the index into the moby.
 * contract : (Moby *moby) -> void
 * confidence: medium
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `0x386820` is unnamed elsewhere and sits outside the overlay's usual data band; the
 *            row/column reading rests on the `* 96` and `<< 2`
 *
 * ## `-1` GUARDS THE WHOLE BODY, AND IT IS CHECKED AS A WORD BUT USED AS A BYTE
 *
 *     lw  $2,100($6)          ; pvars[+0x64] as a 32-bit word
 *     beq $2,$3,return        ; == -1 -> nothing to release
 *     ...
 *     lbu $2,100($6)          ; the SAME field, now as a byte
 *     sb  $2,148($7)          ; moby[+0x94] = (unsigned char)index
 *
 * The sentinel test is 32-bit, the mirror into the moby is 8-bit, and the table index is 32-bit
 * again. Three loads of one field at three widths. A reconstruction that reads it once into an
 * `int` and casts will not reproduce the loads -- and the byte mirror silently truncates any
 * index above 255, which the word-width sentinel check would not have caught.
 *
 * ## The cell address is row-major with a 96-byte row
 *
 *     cell = 0x386820 + pvars[+0x68] * 96 + pvars[+0x64] * 4;
 *     *cell = 0;
 *
 * 96 bytes per row at 4 bytes per column gives 24 columns. The row index is scaled with a real
 * `mult` against a register-held 96 -- the same pattern as the camera block's 1120 -- while the
 * column uses `sll`. Two index scalings, one `mult` and one shift, in the same address.
 *
 * ## The slot is cleared but the pvar index is not
 *
 * `pvars[+0x64]` still holds the released index on return, so the moby remains pointing at a cell
 * it no longer owns. Whatever reuses the slot must overwrite it; nothing here invalidates it.
 */
void rocketTubeReleaseSlot_Metropolis(void *moby)
{
    unsigned char *m = (unsigned char *)moby;
    unsigned char *pvars = *(unsigned char **)(m + MOBY_PVAR);

    if (*(int *)(pvars + PV_SLOT_INDEX) == -1) {
        return;
    }
    m[MOBY_SLOT_BYTE] = *(unsigned char *)(pvars + PV_SLOT_INDEX);
    *(int *)(g_rocketTubeSlotTable
             + *(int *)(pvars + PV_SLOT_ROW) * SLOT_ROW_STRIDE
             + *(int *)(pvars + PV_SLOT_INDEX) * 4) = 0;
}
