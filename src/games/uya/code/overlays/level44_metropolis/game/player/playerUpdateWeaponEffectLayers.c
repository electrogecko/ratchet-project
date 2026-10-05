/* shelf-compile-profile: opt_stack */
/* Subsystem: player | Shelf: playerUpdateWeaponEffectLayers */

/* Player small accessors and predicates (Task 13, semantic reconstruction -- not
 * linked).
 *
 * Batched together because each is under 128 bytes and none of them is interesting
 * alone. What they are collectively worth is the field map at the top: nineteen
 * functions touching thirty-odd offsets, most of them pinned by two consumers.
 */
#include "uya_overlay_types.h"

extern void playerSoundQueuePattern_Metropolis(int pattern);
extern int playerResolveMovementInputQuadrant_Metropolis(void);
extern void vecNormalizeToLength_Metropolis(float *v, float length);
extern float vecLength_Metropolis(const float *v);
extern void playerZeroMovement_Metropolis(unsigned char *p);
extern void playerUpdateWeaponEffectAnimLayers_Metropolis(unsigned char *p);
extern void playerUpdatePendingWeaponEffectLayers_Metropolis(unsigned char *p);
extern void playerWeaponEffectLayerNoop_Metropolis(unsigned char *p);

extern int g_playerSoundPatternTable[];   /* 0x39eee0, 98 entries */

/* The player structure is 0x4dc0 bytes (playerConstruct). Offsets this file pins:
 *
 *   +0x0120  v  a vector normalised in place against +0x0fb4
 *   +0x0450  w  tweaker moby, index 3
 *   +0x0458  b  per-slot: weapon moby is visible          (slot stride 0x50)
 *   +0x0460  w  per-slot: weapon moby's visibility mask
 *   +0x0474  w  per-slot: weapon kind; 2 means "has a weapon id"
 *   +0x0478  w  per-slot: weapon id
 *   +0x0544  w  tweaker moby, index 2
 *   +0x0628  f  animation clock          +0x062c  f  window length
 *   +0x0630  w  pending anim sequence    +0x0634  w  pending anim frame
 *   +0x0fb4  f  thrust scalar
 *   +0x1094  w  weapon anim scratch, four 16-byte rows from here
 *   +0x1db0  h  two mine-shot short ids, -1 = empty
 *   +0x245c  w  cleared with "who hit me"
 *   +0x24cc  w  who hit me            +0x24d0  w  who hit me, second field
 *   +0x2524  w  the player's Moby
 *   +0x2528  w  the vehicle child moby
 *   +0x2534  w  a substructure pointer (playerConstruct seeds it)
 *   +0x255d  b  remote state           +0x255f  b  remote state validity, 0xFF = none
 *   +0x4d21  b  \
 *   +0x4d23  b   > cleared by the remote movement reset
 *   +0x4d50  q  /
 *   +0x4d8c  w  the authoritative state id
 */
#define P_AUX_VECTOR      0x0120
#define P_TWEAKER_3       0x0450
#define P_SLOT_VISIBLE    0x0458
#define P_SLOT_VIS_MASK   0x0460
#define P_SLOT_KIND       0x0474
#define P_SLOT_WEAPON_ID  0x0478
#define P_TWEAKER_2       0x0544
#define P_ANIM_CLOCK      0x0628
#define P_ANIM_WINDOW     0x062C
#define P_PENDING_SEQ     0x0630
#define P_PENDING_FRAME   0x0634
#define P_THRUST          0x0FB4
#define P_ANIM_SCRATCH    0x1094
#define P_MINE_SHOT_IDS   0x1DB0
#define P_HIT_EXTRA       0x245C
#define P_WHO_HIT_ME      0x24CC
#define P_WHO_HIT_ME_2    0x24D0
#define P_MOBY            0x2524
#define P_VEHICLE_CHILD   0x2528
#define P_SUBSTRUCT_B     0x2534
#define P_REMOTE_STATE    0x255D
#define P_REMOTE_VALID    0x255F
#define P_REMOTE_FLAG_A   0x4D21
#define P_REMOTE_FLAG_B   0x4D23
#define P_REMOTE_BLOCK    0x4D50
#define P_STATE_ID        0x4D8C

#define SLOT_STRIDE       0x50
#define SLOT_KIND_WEAPON  2

#define SOUND_PATTERN_COUNT 98

/* playerPlaySound  15 instructions
 * contract : (int soundIndex) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Bounds-checks against 98 and indexes a table of pattern ids. Out of range returns
 * -1 into `$v0` -- a return value on a `void` function, and one no caller can see
 * unless it was declared `int` somewhere. Reproduced by returning early; the
 * register write is dead either way.
 */

/* playerUpdateWeaponEffectLayers  13 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Three calls in order, all with the same argument. The third,
 * `playerWeaponEffectLayerNoop`, is eight bytes of `jr $ra` -- a stub that was
 * presumably a third stage once. Kept, because a call to a noop is still a call and
 * removing it would change the frame.
 */
void playerUpdateWeaponEffectLayers_Metropolis(unsigned char *p)
{
    playerUpdateWeaponEffectAnimLayers_Metropolis(p);
    playerUpdatePendingWeaponEffectLayers_Metropolis(p);
    playerWeaponEffectLayerNoop_Metropolis(p);
}