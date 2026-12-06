/* shelf-compile-profile: o1 */
/* Subsystem: player | Shelf: playerQueueDelayedHeroSound */

/* Player small helpers: sound queues, movement space, tweakers (Task 13, semantic
 * reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void vecTransformByMatrix3_Metropolis(float *dst, const float *src,
                                             const float *matrix);
extern void vecTransformByMatrix4_Metropolis(float *dst, const float *src,
                                             const float *matrix);
extern float vecDot3_Metropolis(const float *a, const float *b);
extern void playerAddMovementSpaceHeadingOffset_Metropolis(float *dst,
                                                           const float *src,
                                                           float *scratch);
extern void dampFloatTowardTarget_Metropolis(float *value, float target, float rate);
extern float vaFastArcTan_Metropolis(float dy, float dx);
extern float normalizeAngleSigned_Metropolis(
    float target, float current, int direction);
extern void vaRegisterDrawFunction_Metropolis(void *fn, void *arg);
extern void playerClearMovementAssistScalars_Metropolis(unsigned char *p);
extern void playerUpdateTweaker_Metropolis(unsigned char *p, unsigned char *tweaker);
extern void playerPlayIndexedAnimVariantSound_Metropolis(unsigned char *p, int index,
                                                         int a, int b, int c);
extern void playerQueueDelayedHeroSound_Metropolis(unsigned char *p, int sound,
                                                   int delay, int extra);
extern void memFill32_Metropolis(void *dst, unsigned int value, int bytes);
extern void playerInstallBaseVtable_Metropolis(unsigned char *p);
extern void padUpdateFromRawPacket_Metropolis(void *pad, const void *packet,
                                              int bytes);

extern void playerStateEventNotificationDrawCallback_Metropolis(void);   /* 0x4fd10 */

/* Eight per-player sound blocks of 0x80 bytes at 0x249a80, each eight 16-byte
 * pattern slots:
 *   +0x00 b  slot in use          +0x01 b  playing
 *   +0x06 h  cleared when silenced
 *   +0x0a h  \
 *   +0x0c h   > cleared on a full reset
 *   +0x0e b  /
 */
extern unsigned char g_playerSoundBlocks[];   /* 0x249a80 */
#define SOUND_BLOCK_BYTES 0x80
#define SOUND_SLOT_BYTES  0x10
#define SOUND_SLOTS       8
#define SOUND_BLOCKS      8

/* Player offsets used here, on top of those accessors.c documents:
 *   +0x00c0  m  a 3x3 (and 4x4) matrix, the player's movement space
 *   +0x0120  v  auxiliary movement vector
 *   +0x0190  q  \
 *   +0x0180  q   |
 *   +0x0130..+0x0198  q  cleared by playerZeroMovement
 *   +0x01a0  w  \
 *   +0x01a8  w   > also cleared there
 *   +0x0fd4  w  /
 *   +0x037b  b  a sound variant selector
 *   +0x0fb0  f  movement assist scalar, damped toward +0x0fb4
 *   +0x0fb4  f  thrust scalar
 *   +0x1a06  h  the draw function registration latch
 *   +0x1a06/+0x1a14  see below
 *   +0x1a1c  b  draw registration enabled
 *   +0x1a06  h  registered flag
 *   +0x23f0  h  cleared before the tweaker sweep
 *   +0x2470  w  read by the oClass 0x18ab visibility rule
 *   +0x2524  w  the player's Moby
 *   +0x2534  w  substructure B (the pad block lives inside it)
 *   +0x2558  w  the remote packet source
 *   +0x2400  b  a state byte set to 5 at construction
 *   +0x2320  w  the base vtable
 *   +0x23f0  v  eleven tweaker records of 0xb0 from +0x760
 */
#define P_MOVEMENT_SPACE 0x00C0
#define P_ASSIST         0x0FB0
#define P_THRUST         0x0FB4
#define P_SOUND_VARIANT  0x037B
/* +0x1a14 is "this is a local player", not a draw flag: five functions
 * across this cluster branch on it and the polarity only makes sense that
 * way -- local players skip the remote-staleness test, skip the carried-flag
 * argument check, and are the only ones that register a draw callback. */
#define P_IS_LOCAL       0x1A14
#define P_DRAW_LATCH     0x19E2
#define P_TWEAKERS       0x0760
#define P_TWEAKER_STRIDE 0xB0
#define P_TWEAKER_COUNT  12
#define P_TWEAKER_LATCH  0x24A2
#define P_MOBY           0x2524
#define P_SUBSTRUCT_B    0x2534
#define P_REMOTE_SOURCE  0x2558
#define P_HERO_SOUNDS    0x23F0
#define P_STRUCT_BYTES   17664
#define P_STATE_BYTE     17647
#define P_VTABLE         0x0014
#define P_MOVEMENT_MODE  0x1A06

/* The pad block inside substructure B. Edge detection: the current word is copied
 * to a "previous" slot and cleared before the packet is decoded into it. */
#define PAD_BUTTONS      0x1A0
#define PAD_BUTTONS_PREV 0x1AC
#define PAD_EDGES        0x1B0
#define PAD_EDGES_PREV   0x1BC
#define PAD_SOURCE       0x348
#define PAD_PACKET_BYTES 20

/* playerSoundResetAllPatternQueues  22 instructions
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Eight blocks of eight slots, five fields cleared per slot. Both loops are the
 * descending `bgez` form for the inner and an ascending `slti` for the outer, in the
 * same function -- so the shape is the compiler's choice per loop, not a house
 * style.
 *
 * The block stride is computed as `block << 7` each time round rather than being
 * carried, which is what makes 0x80 the block size rather than 8 slots of 16
 * happening to add up.
 */

/* playerQueueDelayedHeroSound  17 instructions
 * contract : (unsigned char *p, int sound, int delay, int extra) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Two 8-byte slots at `+0x23f0`. The first with a zero at `+0x00` takes the request;
 * if both are busy the call is **dropped silently**, unlike
 * `playerRememberMineShotShortId` which overwrites its second slot. Two
 * two-slot queues in the same struct with opposite overflow policies.
 *
 * The four halfwords are stored out of order -- `+0x02`, `+0x00`, `+0x06`, `+0x04` --
 * because the busy flag at `+0x00` is written second so the slot is fully populated
 * before it is marked taken. That ordering only matters if something else reads the
 * queue asynchronously, which is a hint worth keeping.
 */
void playerQueueDelayedHeroSound_Metropolis(unsigned char *p, int sound, int delay,
                                            int extra)
{
    short *slot = (short *)(p + P_HERO_SOUNDS);
    int i;

    for (i = 0; i < 2; i++) {
        if (slot[0] == 0) {
            slot[1] = (short)sound;
            slot[0] = 1;
            slot[3] = (short)extra;
            slot[2] = (short)delay;
            return;
        }
        slot += 4;
    }
}