/* Proven empty unnamed leaf entries
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

/* Each entry is exactly `jr $ra; nop`: it performs no memory access, preserves
 * all state except the architectural control transfer, and leaves v0 untouched. */

/* func_003BC400  2 instructions
 * confidence: exact -- complete body and return delay slot proven
 * matchable: unknown -- mechanical detector could not map a retail instruction stream
 */
void func_003BC400(void)
{
}

/* func_003E7E70  2 instructions
 * confidence: exact -- complete body and return delay slot proven
 * matchable: unknown -- mechanical detector could not map a retail instruction stream
 */
void func_003E7E70(void)
{
}

/* func_0040DC48  2 instructions
 * confidence: exact -- complete body and return delay slot proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void func_0040DC48(void *moby)
{
}

/* func_00410028  2 instructions
 * confidence: exact -- complete body and return delay slot proven
 * matchable: unknown -- mechanical detector could not map a retail instruction stream
 */
void func_00410028(void)
{
}

/* func_00423A90  2 instructions
 * confidence: exact -- complete body and return delay slot proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void func_00423A90(void *arg0, void *arg1)
{
}

/* func_00430B78  2 instructions
 * confidence: exact -- complete body and return delay slot proven
 * matchable: unknown -- mechanical detector could not map a retail instruction stream
 */
void func_00430B78(void)
{
}

/* func_00432270  2 instructions
 * confidence: exact -- complete body and return delay slot proven
 * matchable: unknown -- mechanical detector could not map a retail instruction stream
 */
void func_00432270(void)
{
}

/* func_00433640  2 instructions
 * confidence: exact -- complete body and return delay slot proven
 * matchable: unknown -- mechanical detector could not map a retail instruction stream
 */
void func_00433640(void)
{
}

/* func_00433648  2 instructions
 * confidence: exact -- complete body and return delay slot proven
 * matchable: unknown -- mechanical detector could not map a retail instruction stream
 */
void func_00433648(void)
{
}
