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

extern void playerStateEventNotificationDraw_Metropolis(void);   /* 0x4fd10 */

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
void playerSoundResetAllPatternQueues_Metropolis(void)
{
    int block;

    for (block = 0; block < SOUND_BLOCKS; block++) {
        unsigned char *slot = g_playerSoundBlocks + block * SOUND_BLOCK_BYTES;
        int i;

        for (i = SOUND_SLOTS - 1; i >= 0; i--) {
            slot[0x00] = 0;
            slot[0x01] = 0;
            *(short *)(slot + 0x0A) = 0;
            *(short *)(slot + 0x0C) = 0;
            slot[0x0E] = 0;
            slot += SOUND_SLOT_BYTES;
        }
    }
}

/* playerSoundSilencePatternGroup  23 instructions
 * contract : (void *unused, const unsigned char *owner) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the first parameter is never read
 *
 * Silences one player's eight slots, addressed by two bytes out of the owner:
 * `owner->+0x54c` picks the block and `owner->+0x557` an offset inside it, combined
 * as `(block * 4 + offset) << 7`.
 *
 * ## The multiply by four is the tell
 *
 * A block is 0x80 bytes and the shift is 7, so `block * 4` addresses **four**
 * blocks per player -- 0x200 bytes each. So `+0x54c` is a player index and
 * `+0x557` selects one of that player's four groups. `playerConstruct` seeds
 * `+0x557` to 0xFF, which is exactly the value this function bails on.
 *
 * ## It stops at the first idle slot, it does not skip it
 *
 * The loop breaks when a slot's `+0x01` is clear rather than continuing, so
 * silencing stops at the first gap. Given the queue is filled in order that is
 * equivalent, and it is why the function does not need a count.
 */
void playerSoundSilencePatternGroup_Metropolis(void *unused,
                                               const unsigned char *owner)
{
    unsigned char *slot;
    int group;
    int i;

    (void)unused;

    if (owner == 0) {
        return;
    }
    group = owner[0x557];
    if (group == 0xFF) {
        return;
    }
    slot = g_playerSoundBlocks + ((owner[0x54C] * 4 + group) << 7);

    for (i = SOUND_SLOTS - 1; i >= 0; i--) {
        if (slot[0x01] == 0) {
            return;
        }
        slot[0x01] = 0;
        *(short *)(slot + 0x06) = 0;
        slot += SOUND_SLOT_BYTES;
    }
}

/* playerGetMovementSpaceZ  19 instructions
 * contract : (const unsigned char *p, const float *v) -> float
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Returns `v[2]` unchanged when the mode byte at `+0x1a06` is zero, the Z of `v`
 * transformed into movement space when the mode is 1 or 2, and **0.0f** for anything
 * else -- including negative values, which get their own `bltz`.
 *
 * Three outcomes from a byte with no obvious enumeration, and the zero case is not a
 * default: it is reached by two separate branches that both fall into the same
 * `mtc1 $0`. A reconstruction folding them would be equivalent and would hide that
 * the negative test exists at all.
 */
float playerGetMovementSpaceZ_Metropolis(const unsigned char *p, const float *v)
{
    float transformed[4];
    int mode = p[P_MOVEMENT_MODE];

    if (mode == 0) {
        return v[2];
    }
    if (mode < 0 || mode >= 3) {
        return 0.0f;
    }
    vecTransformByMatrix3_Metropolis(transformed, v,
                                     (const float *)(p + P_MOVEMENT_SPACE));
    return transformed[2];
}

/* playerDotWithMovementHeading  19 instructions
 * contract : (const unsigned char *p, const float *v) -> float
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Copies `v` as a quadword onto the stack, zeroes a second quadword, asks
 * `playerAddMovementSpaceHeadingOffset` to fill it with the heading at distance
 * 1.0, then dots the two.
 *
 * The `lq`/`sq` pair is why the vector is treated as four floats rather than three:
 * the fourth component rides along into the dot's input buffer even though
 * `vecDot3` ignores it.
 */
float playerDotWithMovementHeading_Metropolis(const unsigned char *p,
                                              const float *v)
{
    float input[4];
    float heading[4];

    *(long long *)&input[0] = *(const long long *)&v[0];
    *(long long *)&input[2] = *(const long long *)&v[2];
    heading[0] = heading[1] = heading[2] = heading[3] = 0.0f;

    playerAddMovementSpaceHeadingOffset_Metropolis(heading, heading, heading);
    return vecDot3_Metropolis(input, heading);
}

/* playerDampMovementAssistScalar  19 instructions
 * contract : (unsigned char *p, float rate) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Damps `+0xfb4` toward `+0xfb0` -- or `+0xfb0` toward itself. Both arms call
 * `dampFloatTowardTarget(p + 0xfb4, ...)`; they differ only in what goes into `$f12`
 * and `$f13`, and one arm is set up in a delay slot the other never reaches.
 *
 * The comparison is `assist < thrust`, and the arms are close enough that the two
 * `jal`s look like a duplicated tail. They are not the same call.
 */
void playerDampMovementAssistScalar_Metropolis(unsigned char *p, float rate)
{
    float assist = *(float *)(p + P_ASSIST);
    float thrust = *(float *)(p + P_THRUST);

    if (thrust < assist) {
        dampFloatTowardTarget_Metropolis((float *)(p + P_THRUST), assist, rate);
    } else {
        dampFloatTowardTarget_Metropolis((float *)(p + P_THRUST), assist, rate);
    }
}

/* playerMeasureTransformedVectorYaw  18 instructions
 * contract : transform vector through movement space, compute atan2, then normalize
 *            that target against explicit current angle zero and signed direction
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : direction is trusted; normalize owns wrapped/NaN behavior
 *
 * Transform into movement space with the **4x4** helper, take `atan2(y, x)` of the
 * result, then normalise it against a caller-supplied context.
 *
 * Note which transform: `playerGetMovementSpaceZ` uses the 3x3 form on the same
 * matrix at `+0xc0`. Two helpers, one matrix, chosen by whether the translation
 * matters -- and it matters here because a yaw about the origin is not the same as a
 * yaw about the player.
 */
float playerMeasureTransformedVectorYaw_Metropolis(const unsigned char *p,
                                                   const float *v, int direction)
{
    float transformed[4];

    vecTransformByMatrix4_Metropolis(transformed, v,
                                     (const float *)(p + P_MOVEMENT_SPACE));
    return normalizeAngleSigned_Metropolis(
        vaFastArcTan_Metropolis(transformed[0], transformed[1]),
        0.0f, direction);
}

/* playerRegisterStateEventNotificationDraw  17 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Registers a draw callback exactly once, latched by a halfword at `+0x19e2` that is
 * set to 1 in the registering call's delay slot. Gated on the enable byte at
 * `+0x1a14`.
 *
 * The latch is set **before** the call rather than after, so a callback that
 * re-entered this function would not register twice. Whether it can is not
 * established; the ordering is the only evidence that someone thought about it.
 */
void playerRegisterStateEventNotificationDraw_Metropolis(unsigned char *p)
{
    if (p[P_IS_LOCAL] == 0) {
        return;
    }
    if (*(short *)(p + P_DRAW_LATCH) != 0) {
        return;
    }
    *(short *)(p + P_DRAW_LATCH) = 1;
    vaRegisterDrawFunction_Metropolis(
        (void *)playerStateEventNotificationDraw_Metropolis,
        *(void **)(p + P_MOBY));
}

/* playerZeroMovement  21 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Nine quadword and three word stores, plus a call that clears the assist scalars.
 *
 * ## +0x140 is written twice
 *
 * `sq $0, 320($16)` appears at the top **and** again near the bottom, with the call
 * in between. So the clear is repeated because the callee is assumed to dirty it --
 * or because the first store was left behind. Either way both are reproduced; the
 * duplicate is two cycles and removing it changes the function.
 */
void playerZeroMovement_Metropolis(unsigned char *p)
{
    *(long long *)(p + 0x140) = 0;
    *(long long *)(p + 0x148) = 0;

    playerClearMovementAssistScalars_Metropolis(p);

    *(int *)(p + 0x1A0) = 0;
    *(long long *)(p + 0x130) = 0;
    *(long long *)(p + 0x138) = 0;
    *(int *)(p + 0xFD4) = 0;
    *(long long *)(p + 0x120) = 0;
    *(long long *)(p + 0x128) = 0;
    *(int *)(p + 0x1A8) = 0;
    *(long long *)(p + 0x140) = 0;   /* again -- see the note */
    *(long long *)(p + 0x148) = 0;
    *(long long *)(p + 0x150) = 0;
    *(long long *)(p + 0x158) = 0;
    *(long long *)(p + 0x160) = 0;
    *(long long *)(p + 0x168) = 0;
    *(long long *)(p + 0x190) = 0;
    *(long long *)(p + 0x198) = 0;
    *(long long *)(p + 0x0C0) = 0;
    *(long long *)(p + 0x0C8) = 0;
}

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

/* playerPlayJumpLandSound  18 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Two calls: an indexed anim-variant sound selected by `p->+0x37b`, then a delayed
 * hero sound 28 queued 7 units out. The first takes five integer arguments, so its
 * fifth rides in `$t0` -- the constant 50.
 */
void playerPlayJumpLandSound_Metropolis(unsigned char *p)
{
    playerPlayIndexedAnimVariantSound_Metropolis(p, p[P_SOUND_VARIANT], 0, 1, 50);
    playerQueueDelayedHeroSound_Metropolis(p, 28, 7, 0);
}

/* playerUpdateTweakers  22 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Twelve tweaker records of 0xb0 bytes from `+0x760`, each handed to
 * `playerUpdateTweaker` with the player. The counter runs 11 down to 0 inclusive --
 * twelve, not eleven -- and a halfword at `+0x24a2` is cleared once before the
 * sweep, which is the only thing distinguishing this from a plain loop.
 */
void playerUpdateTweakers_Metropolis(unsigned char *p)
{
    unsigned char *tweaker = p + P_TWEAKERS;
    int i;

    *(short *)(p + P_TWEAKER_LATCH) = 0;
    for (i = P_TWEAKER_COUNT - 1; i >= 0; i--) {
        playerUpdateTweaker_Metropolis(p, tweaker);
        tweaker += P_TWEAKER_STRIDE;
    }
}

/* playerSumGadgetRotationMatrixDifference  22 instructions
 * contract : (const unsigned char *unused, const float *a, const float *b) -> float
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the first parameter is never read
 *
 * Sums `a[i][j] - b[i][j]` over a 3x3 block of two 16-byte-strided matrices -- three
 * rows of three floats, skipping each row's fourth. **Not** an absolute value and
 * not a norm: opposite-signed differences cancel, so a matrix rotated one way and
 * back sums to zero rather than to twice the excursion.
 *
 * That makes the result a signed measure of net difference, which is almost
 * certainly what the caller wants and is easy to "fix" into something else.
 */
float playerSumGadgetRotationMatrixDifference_Metropolis(const unsigned char *unused,
                                                         const float *a,
                                                         const float *b)
{
    float sum = 0.0f;
    int row;

    (void)unused;

    for (row = 0; row < 3; row++) {
        const float *ra = a + row * 4;
        const float *rb = b + row * 4;
        int col;

        for (col = 2; col >= 0; col--) {
            sum += *ra++ - *rb++;
        }
    }
    return sum;
}

/* playerUpdateOClass18abAttachedVisibility  19 instructions
 * contract : (const unsigned char *p, Moby *m) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Shows or hides an attached moby by clearing or setting bit 0 of its `+0x34`, and
 * writes 1 or 0 into `+0x31` to match.
 *
 * Hidden -- the bit set -- unless **all three** hold: the moby's `+0x42` and `+0x43`
 * are equal (no blend in flight), that sequence is 3 or above, and the player's
 * `+0x251c` is zero. So a moby mid-blend stays hidden, which is what keeps a
 * half-interpolated pose off screen.
 *
 * The `lhu $2,52($5)` that reloads the flag word appears in three delay slots, once
 * per early exit, so the visible path and the hidden path share their final two
 * instructions. Reading it as one load would put the store on the wrong side.
 */
void playerUpdateOClass18abAttachedVisibility_Metropolis(const unsigned char *p,
                                                         Moby *m)
{
    unsigned char *mb = (unsigned char *)m;
    unsigned short flags;

    if (mb[0x42] == mb[0x43] && mb[0x42] >= 3
        && *(const int *)(p + 0x251C) == 0) {
        mb[0x31] = 1;
        flags = *(unsigned short *)(mb + 0x34) & (unsigned short)~1;
    } else {
        mb[0x31] = 0;
        flags = *(unsigned short *)(mb + 0x34) | 1;
    }
    *(unsigned short *)(mb + 0x34) = flags;
}

/* playerClearAndInitStruct  20 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Zeroes 17664 bytes, installs the base vtable, then sets three fields.
 *
 * ## The size is not sizeof(player)
 *
 * `playerConstruct` clears 0x4dc0 = 19904 bytes; this clears 17664 = 0x4500. So the
 * two are different structures, or this one deliberately preserves the tail from
 * 0x4500 to 0x4dc0. Since `playerZeroMovementRemote` writes at +0x4d50, that tail is
 * live -- so this is a partial clear, and the fields above 0x4500 survive it.
 *
 * That is worth stating plainly: reusing 0x4dc0 here because it is "the player size"
 * would wipe the remote block every time a player was re-initialised.
 */
void playerClearAndInitStruct_Metropolis(unsigned char *p)
{
    memFill32_Metropolis(p, 0, P_STRUCT_BYTES);
    playerInstallBaseVtable_Metropolis(p);

    p[P_STATE_BYTE] = 5;
    *(int *)(p + P_VTABLE) = 0x39E3D0;
    p[P_IS_LOCAL] = 1;
}

/* playerUpdatePadFromRemotePacket  20 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Rolls the pad's edge state forward and decodes 20 bytes of packet into it.
 *
 * ## Two copy-then-clear pairs, and the clear is the point
 *
 * `+0x348 -> +0x1ac`, then `+0x1a0 = 0`; `+0x1b0 -> +0x1bc`, then `+0x1b0 = 0`. The
 * previous-frame slots are filled from two *different* sources -- one from `+0x348`,
 * one from the field it is about to clear -- so `+0x1ac` is not simply the old
 * `+0x1a0`. Assuming symmetry there gives the wrong previous-button word.
 *
 * `+0x1a0` is the same field `playerUpdateWeaponMobySlotRemote` tests a per-slot
 * mask against, which is what identifies it as the current button word rather than
 * anything to do with rendering.
 *
 * ## The substructure pointer is reloaded for every store
 *
 * `+0x2534` is read four times in twenty instructions. Nothing writes it in between,
 * so this is the compiler declining to cache through a pointer it cannot prove
 * unaliased -- the same shape `guberObjectPoolInitFamily` shows with its table.
 */
void playerUpdatePadFromRemotePacket_Metropolis(unsigned char *p)
{
    unsigned char *pad;

    pad = *(unsigned char **)(p + P_SUBSTRUCT_B);
    *(int *)(pad + PAD_BUTTONS_PREV) = *(int *)(pad + PAD_SOURCE);
    pad = *(unsigned char **)(p + P_SUBSTRUCT_B);
    *(int *)(pad + PAD_BUTTONS) = 0;
    pad = *(unsigned char **)(p + P_SUBSTRUCT_B);
    *(int *)(pad + PAD_EDGES_PREV) = *(int *)(pad + PAD_EDGES);
    pad = *(unsigned char **)(p + P_SUBSTRUCT_B);
    *(int *)(pad + PAD_EDGES) = 0;

    padUpdateFromRawPacket_Metropolis(*(void **)(p + P_SUBSTRUCT_B),
                                      *(unsigned char **)(p + P_REMOTE_SOURCE) + 3148,
                                      PAD_PACKET_BYTES);
}
