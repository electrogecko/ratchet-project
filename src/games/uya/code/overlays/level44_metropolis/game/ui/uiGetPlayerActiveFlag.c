/* Per-player active flag, indexed by player slot.
 *
 * The caller passes a player index -- uiTryOpenPlayerPauseRootMenu reuses the
 * same value for uiGetPlayerPauseRootMenuHandle -- and tests the result with
 * bnez, so the getter returns a flag.
 *
 * The manifest records these two entries with conflicting declarations of the
 * shared symbol, [4] and [1], which is why they could not be concatenated
 * verbatim. Either size compiles to the exact retail words: both sit under the
 * -G8 threshold and so both select $gp-relative addressing, which is the part
 * that actually matters. [4] is used here as the meaningful width for a
 * four-player array. g_arr_18976 is defined in level44_metropolis_externs.ld.
 */

extern unsigned char g_arr_18976[4];

int uiGetPlayerActiveFlag_Metropolis(int idx) { return g_arr_18976[idx]; }

void uiSetPlayerActiveFlag_Metropolis(int idx, char v) { g_arr_18976[idx] = v; }
