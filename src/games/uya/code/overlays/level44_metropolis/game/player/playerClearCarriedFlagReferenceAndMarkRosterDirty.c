/* shelf-compile-profile: opt_stack */
/* Subsystem: player | Shelf: playerClearCarriedFlagReferenceAndMarkRosterDirty */

/* Player state events, history samples and small sound/anim helpers (Task 13,
 * semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void mobySetStateAndRememberPrevious_Metropolis(Moby *m, int state, int prev);
extern void mobyAnimRefreshFramePointers_Metropolis(void *moby);
extern void playerRefreshIdealThrustFromPad_Metropolis(unsigned char *p, int arg,
                                                       float scale);
extern void vecScale_Metropolis(float *dst, const float *src, float k);
extern void soundPlayIndexedGlobalVariant_Metropolis(int index, int variant,
                                                     int flag, int arg3,
                                                     void *moby, int scaled);
extern void uiMarkPlayerRosterSlotDirty_Metropolis(int slot);
extern void playerQueueStateEventNotification_Metropolis(unsigned char *p, int event);
extern void *vaFindPlayerByHandle_Metropolis(int handle);

extern unsigned char g_netSession[];       /* 0x1a5e50, base ELF */
#define SESSION_LOCAL_PEER 0x008
#define SESSION_TIME_BASE  0x128
#define SESSION_NO_SEND    0x170
#define SESSION_PEER_SLOT  0x6AD   /* byte, indexed off a per-player word */
#define SESSION_LAST_SEEN  0x7B0   /* word array, indexed by the byte above */
#define SESSION_VARIANT    0x0A4   /* byte at +0xa4 of a per-player block at +0x5990 */

extern int g_playerStateEventBlockIds[];   /* 0x2404f0, one word per roster slot */
extern unsigned char g_playerStateEventBits[];  /* 0x1fc920, 496 bytes per block */
extern float g_playerWalkThrustBase;       /* 0x246190 */
extern int g_playerHandleXorKey;           /* 0x240640 */
extern unsigned char g_playerSoundBlocks[];/* 0x249a80 */

#define STATE_EVENT_BLOCK_BYTES 496

/* Player offsets, on top of accessors.c and small_helpers.c:
 *   +0x00a0  q  the position sample copied into the history ring
 *   +0x0140/+0x0150/+0x0120/+0x0190  v  the four vectors scaled together
 *   +0x04a0  w  non-zero enables the weapon-id-14 sound variant
 *   +0x04c8  w  weapon id tested against 14
 *   +0x0fb0  f  ideal thrust
 *   +0x1078  w  the resolved replicated-target moby
 *   +0x1dc0  q  32-entry position history ring
 *   +0x2348  w  ring write index          +0x234c  w  ring fill count, capped at 32
 *   +0x2468  f  a per-player thrust multiplier
 *   +0x24a8  h  roster-dirty countdown    +0x24aa  b  roster-dirty flag
 *   +0x24c9  b  roster slot
 *   +0x251c  w  the carried flag reference
 *   +0x2544  w  offset of this player's session block
 */
#define P_POSITION       0x00A0
#define P_VEC_A          0x0140
#define P_VEC_B          0x0150
#define P_VEC_C          0x0120
#define P_VEC_D          0x0190
#define P_SOUND_ENABLE   0x04A0
#define P_SOUND_WEAPON   0x04C8
#define P_ANIM_CLOCK     0x0628
#define P_IDEAL_THRUST   0x0FB0
#define P_THRUST         0x0FB4
#define P_REPL_TARGET    0x1078
#define P_HISTORY        0x1DC0
#define P_HISTORY_INDEX  0x2348
#define P_HISTORY_COUNT  0x234C
#define P_THRUST_MUL     0x2468
#define P_ROSTER_TIMER   0x24A8
#define P_ROSTER_DIRTY   0x24AA
#define P_ROSTER_SLOT    0x24C9
#define P_CARRIED_FLAG   0x251C
#define P_MOBY           0x2524
#define P_SESSION_BLOCK  0x2544
#define P_REMOTE_SOURCE  0x2558
#define P_IS_LOCAL       0x1A14

#define HISTORY_ENTRIES  32

#define SOUND_BLOCK_BYTES 0x80
#define SOUND_SLOT_BYTES  0x10
#define SOUND_SLOTS       8

/* playerTurretChildInit  26 instructions
 * contract : (Moby *m) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Initialises a turret child from its owner. Everything comes through two hops:
 * the moby's pVars at `+0x68`, then the owner pointer those hold at `+0x1f8`.
 *
 * ## Two quadwords are copied and one float is decremented between them
 *
 * `owner + 0x290` lands at `m + 0x10` -- the moby's position -- and then the Z at
 * `m + 0x18` has 1.0 subtracted. So the turret spawns exactly one unit below its
 * owner's reference point, and the adjustment is applied to the copy rather than
 * being folded into the source.
 *
 * The second quadword, `owner + 0x2a0` to `m + 0xf0`, is copied whole with no
 * adjustment.
 *
 * ## 50.0f is written into the owner, not the child
 *
 * `owner + 0x308` and `owner + 0x30c` both get 50.0f. A child initialiser reaching
 * back to write two fields of its parent is worth flagging: whatever those are, the
 * turret's existence is what sets them.
 */

/* playerClearCarriedFlagReferenceAndMarkRosterDirty  25 instructions
 * contract : (unsigned char *p, int force) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Drops the carried-flag reference at `+0x251c` and marks the UI roster slot dirty.
 *
 * ## A local player ignores the second argument entirely
 *
 * The `+0x1a14` test jumps **past** the `force` check, so for a local player the
 * clear always happens. A remote player needs `force`. That asymmetry is a
 * branch-likely into the middle of the function and is easy to read as a plain early
 * return.
 *
 * ## The roster timer is set only if it is not already running
 *
 * `+0x24a8` gets 20 only when it reads zero, so a second drop inside the window does
 * not extend it. The dirty flag at `+0x24aa` is set unconditionally, which means the
 * flag and the timer disagree about how many drops happened -- deliberately, since
 * the flag is a latch and the timer is a debounce.
 */
void playerClearCarriedFlagReferenceAndMarkRosterDirty_Metropolis(unsigned char *p,
                                                                  int force)
{
    if (p[P_IS_LOCAL] == 0 && force == 0) {
        return;
    }
    if (*(int *)(p + P_CARRIED_FLAG) == 0) {
        return;
    }

    *(int *)(p + P_CARRIED_FLAG) = 0;
    p[P_ROSTER_DIRTY] = 1;
    uiMarkPlayerRosterSlotDirty_Metropolis(p[P_ROSTER_SLOT]);

    if (*(short *)(p + P_ROSTER_TIMER) != 0) {
        return;
    }
    *(short *)(p + P_ROSTER_TIMER) = 20;
}