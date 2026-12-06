/* Per-player draw-flag refresh for the local view (Task 13, semantic reconstruction --
 * not linked). */
#include "uya_overlay_types.h"

extern int playerCanUseControlAssist_Metropolis(void *player);
extern void playerRefreshPrimaryWeaponMobyViewMode_Metropolis(void *player, int mode);

extern unsigned char vaPlayerObfuscateAddr_Metropolis[];       /* store A body, 0x3b6fe1 */
extern unsigned char vaPlayerObfuscateWeaponAddr_Metropolis[]; /* store B body, 0x3a1201 */
extern int *g_activePlayerCount;   /* *(int **)0x2412a0 */
extern int g_viewPlayerIndex;      /* 0x241298 -- see the note */
extern int g_currentMode;          /* 0x2412a8 */

#define PLAYER_TABLE_BASE 0x2F77C0
#define PLAYER_STRIDE     0x4500

#define P_TARGET_MARK   0x0314   /* store A, step 3, divide */
#define P_VIEW_MOBY     0x0424
#define P_WEAPON_MOBY   0x0450
#define P_WEAPON_MOBY_2 0x0454
#define P_WEAPON_ID     0x0478
#define P_MARKER_A      0x19E4
#define P_MARKER_B      0x19E6
#define P_EVENT_LATCH   0x1A0A
#define P_TARGET_ENABLE 0x24FE
#define P_IDLE_BLOCK    0x2500
#define P_CARRIED_FLAG  0x251C

#define MOBY_STATE      0x0020
#define MOBY_MODE_BITS  0x0034

static unsigned int decodeA5(const unsigned char *field)
{
    unsigned char buf[8];
    unsigned int marker = *field;
    unsigned int row;
    unsigned int key;
    int i;
    int step;

    if (marker == 0) {
        return 0;
    }
    row = ((unsigned int)(field - (const unsigned char *)0) - marker) & 7;
    for (i = 0, step = 0; step < 40; i++, step += 5) {
        buf[i] = vaPlayerObfuscateAddr_Metropolis[((row + step) & 7) * 255 + marker];
    }
    key = *(unsigned int *)&buf[0]
          ^ (unsigned int)(field - (const unsigned char *)0);
    return *(unsigned int *)&buf[4] ^ key;
}

static unsigned int decodeA3Div(const unsigned char *field)
{
    unsigned char buf[8];
    unsigned int marker = *field;
    unsigned int row;
    unsigned int key;
    unsigned int value;
    unsigned int hi;
    int i;
    int step;

    if (marker == 0) {
        return 0;
    }
    row = ((unsigned int)(field - (const unsigned char *)0) - marker) & 7;
    for (i = 0, step = 0; step < 24; i++, step += 3) {
        buf[i] = vaPlayerObfuscateAddr_Metropolis[((row + step) & 7) * 255 + marker];
    }
    key = *(unsigned int *)&buf[0]
          ^ (unsigned int)(field - (const unsigned char *)0);
    value = *(unsigned int *)&buf[4] ^ key;
    hi = value >> 16;
    return hi / (((value ^ hi) << 16) + 1);
}

/* vaRefreshViewPlayerMobyFlags  459 instructions
 * contract : (void) -> void
 * confidence: medium
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the control flow is reconstructed structurally -- every decode and every flag
 *            write is placed, but the export's `goto` fabric collapses several arms that
 *            share a tail, and the exact bracketing of the four-term `||` is inferred
 *
 * Decides, for each active player, whether their moby and weapon mobys are drawn.
 *
 * ## THE PLAYER TABLE IS ADDRESSED AS ABSOLUTE GLOBALS, NOT THROUGH A POINTER
 *
 * Every field appears as `(&DAT_002f91a4)[i * 0x1140]` and similar -- the address of *player
 * zero's* field, indexed by `i * 0x1140` on an `int *`, i.e. `i * 0x4500` bytes. So the
 * compiler resolved the fixed table at link time and there is no base pointer in the
 * function at all.
 *
 * Subtracting `0x2f77c0` recovers the familiar offsets: `0x19e4`, `0x19e6`, `0x1a0a`,
 * `0x24fe`, `0x2500`, `0x251c`, `0x2544`, plus `0x424`, `0x450`, `0x454`, `0x478`.
 *
 * ## FIVE INDEPENDENT REASONS TO DRAW, OR-ED TOGETHER
 *
 * `assist || targetMarkNonZero || mounted || stateIs14or7a || ...` -- and the whole thing is
 * additionally gated on `i == g_viewPlayerIndex`. So the expensive decode work runs for
 * every player and only the viewed one can actually be shown.
 *
 * ## `0x241298` IS A VIEW-PLAYER INDEX HERE, NOT A COUNT
 *
 * It is compared against a loop index that is itself bounded by `*g_activePlayerCount`
 * (`0x2412a0`). An earlier file (`player/update_local_frame.c`, batch 56) treats `0x241298`
 * as a count -- `*g_playerCountPtr > 0` and `i < *g_playerCountPtr`. **Those two readings are
 * inconsistent and one of them is wrong.** Flagged rather than silently changed; resolving it
 * needs a third call site.
 *
 * ## THE DRAW BIT IS `0x0001` AND THE WEAPON BITS ARE `0x0041`
 *
 * The view moby gets `|= 1` when shown and `&= ~1` when hidden. The weapon moby is cleared
 * with `&= 0xffbe`, which clears bits 0 and 6 together -- so hiding a weapon also clears
 * something the draw path sets separately.
 *
 * ## THE WEAPON-HIDE PATH ONLY RUNS IN MODE 0 AND FOR WEAPON 10
 *
 * `weaponId == 10 && weaponMoby != 0 && g_currentMode == 0 && weaponMoby->state != 0`. Four
 * conditions for one `&= 0xffbe`, and the wrench is the only weapon it applies to.
 *
 * ## THE HIDE LOOP WALKS TWO MOBYS THROUGH ONE POINTER FIELD
 *
 * `moby = player->+0x450; ... moby = player->+0x454;` inside a `while (true)` whose exit is
 * the second pointer being null. Both arms of the inner `if` end by reloading `+0x454`, so
 * the loop clears the primary weapon moby and then the secondary, and terminates.
 *
 * Reproduce the double reload -- it is what makes the loop finite.
 */
void vaRefreshViewPlayerMobyFlags_Metropolis(void)
{
    unsigned char *player;
    unsigned char *moby;
    int shown;
    int mounted;
    int stateFlag;
    int assist;
    int i;

    if (*g_activePlayerCount <= 0) {
        return;
    }

    for (i = 0; i < *g_activePlayerCount; i++) {
        player = (unsigned char *)(PLAYER_TABLE_BASE + i * PLAYER_STRIDE);

        mounted = ((unsigned short)decodeA3Div(player + P_TARGET_MARK) != 0);

        if (!mounted && player[P_EVENT_LATCH] != 0) {
            if (decodeA5(player + P_MARKER_A) == 1
                || decodeA5(player + P_MARKER_A) == 0x1D) {
                mounted = 1;
            }
        }

        shown = 0;
        if (g_viewPlayerIndex == *(int *)(player + 0x2544)) {
            if (decodeA5(player + P_MARKER_A) == 1
                || decodeA5(player + P_MARKER_A) == 0x1D
                || player[P_TARGET_ENABLE] != 0
                || player[P_IDLE_BLOCK] != 0) {
                shown = 1;
            }
        }

        stateFlag = 0;
        if (decodeA5(player + P_MARKER_B) == 0x14
            || decodeA5(player + P_MARKER_A) == 0x7A) {
            stateFlag = (player[P_EVENT_LATCH] != 0);
        }

        assist = playerCanUseControlAssist_Metropolis(player);

        if ((assist || mounted || shown || stateFlag) && i == g_viewPlayerIndex) {
            moby = *(unsigned char **)(player + P_VIEW_MOBY);
            *(unsigned short *)(moby + MOBY_MODE_BITS) |= 1;

            if (*(int *)(player + P_WEAPON_ID) == 10) {
                moby = *(unsigned char **)(player + P_WEAPON_MOBY);
                if (moby != 0 && g_currentMode == 0 && moby[MOBY_STATE] != 0) {
                    *(unsigned short *)(moby + MOBY_MODE_BITS) &= 0xFFBE;
                }
            }
            playerRefreshPrimaryWeaponMobyViewMode_Metropolis(player, 1);
            continue;
        }

        if (decodeA5(player + P_MARKER_A) == 0x31 || stateFlag) {
            /* carried-flag holder: leave the flags alone */
            continue;
        }

        moby = *(unsigned char **)(player + P_VIEW_MOBY);
        *(unsigned short *)(moby + MOBY_MODE_BITS) &= 0xFFFE;

        moby = *(unsigned char **)(player + P_WEAPON_MOBY);
        for (;;) {
            if (moby != 0) {
                *(unsigned short *)(moby + MOBY_MODE_BITS) &= 0xFFFE;
            }
            moby = *(unsigned char **)(player + P_WEAPON_MOBY_2);
            if (moby == 0) {
                break;
            }
            *(unsigned short *)(moby + MOBY_MODE_BITS) &= 0xFFFE;
            break;
        }
    }
}
