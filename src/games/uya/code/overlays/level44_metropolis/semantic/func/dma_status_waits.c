/* Unnamed DMA/MMIO status waits
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

/* func_004BBA5C  10 instructions
 * contract : (base) -> void; polls base-0x3000 until status bit 0x100 clears
 * confidence: exact -- MMIO offset, mask, loop target, and nop spacing are proven
 * matchable: NO -- volatile C cannot encode the fixed polling schedule or return-delay ra clobber
 * hazard: no timeout; a status engine that leaves bit 0x100 set hangs forever
 * reach: hardware liveness is outside the overlay and remains unproven
 */
void func_004BBA5C(unsigned char *base)
{
    volatile unsigned int *status =
        (volatile unsigned int *)(base - 0x3000);
    while ((*status & 0x100) != 0) {
    }
}

/* func_004BCE30  10 instructions
 * contract : (base) -> void; polls base-0x3000 until status bit 0x100 clears
 * confidence: exact -- MMIO offset, mask, loop target, and nop spacing are proven
 * matchable: NO -- volatile C cannot encode the fixed polling schedule or return-delay ra clobber
 * hazard: no timeout; a status engine that leaves bit 0x100 set hangs forever
 * reach: hardware liveness is outside the overlay and remains unproven
 */
void func_004BCE30(unsigned char *base)
{
    volatile unsigned int *status =
        (volatile unsigned int *)(base - 0x3000);
    while ((*status & 0x100) != 0) {
    }
}

/* func_004BD894  10 instructions
 * contract : (base) -> void; polls base-0x2c00 until status bit 0x100 clears
 * confidence: exact -- MMIO offset, mask, loop target, and nop spacing are proven
 * matchable: NO -- volatile C cannot encode the fixed polling schedule or return-delay ra clobber
 * hazard: no timeout; a status engine that leaves bit 0x100 set hangs forever
 * reach: hardware liveness is outside the overlay and remains unproven
 */
void func_004BD894(unsigned char *base)
{
    volatile unsigned int *status =
        (volatile unsigned int *)(base - 0x2C00);
    while ((*status & 0x100) != 0) {
    }
}

/* func_004BD8BC  10 instructions
 * contract : (base) -> void; polls base-0x3000 until status bit 0x100 clears
 * confidence: exact -- MMIO offset, mask, loop target, and nop spacing are proven
 * matchable: NO -- volatile C cannot encode the fixed polling schedule or return-delay ra clobber
 * hazard: no timeout; a status engine that leaves bit 0x100 set hangs forever
 * reach: hardware liveness is outside the overlay and remains unproven
 */
void func_004BD8BC(unsigned char *base)
{
    volatile unsigned int *status =
        (volatile unsigned int *)(base - 0x3000);
    while ((*status & 0x100) != 0) {
    }
}

/* func_004BF550  10 instructions
 * contract : (base) -> void; polls base-0x2c00 until status bit 0x100 clears
 * confidence: exact -- MMIO offset, mask, loop target, and nop spacing are proven
 * matchable: NO -- volatile C cannot encode the fixed polling schedule or return-delay ra clobber
 * hazard: no timeout; a status engine that leaves bit 0x100 set hangs forever
 * reach: hardware liveness is outside the overlay and remains unproven
 */
void func_004BF550(unsigned char *base)
{
    volatile unsigned int *status =
        (volatile unsigned int *)(base - 0x2C00);
    while ((*status & 0x100) != 0) {
    }
}
