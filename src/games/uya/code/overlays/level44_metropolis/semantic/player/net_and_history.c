/* Player hit-reaction packets, position history and tweaker detach (Task 13,
 * semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void internal_netSendAppMessage(int channel, int handle, int peer, int tag,
                                       int size, void *payload);
extern void memCopy_Metropolis(void *dst, const void *src, int bytes);
extern void mobyStartColorPulse_Metropolis(void *moby, void *params);
extern int playerTryResolvePositionFromHistorySample_Metropolis(unsigned char *p,
                                                                int attempt);
extern int playerDecodeStateMarker_Metropolis(unsigned char *marker);
extern int playerHasWeaponUpgradeBit_Metropolis(unsigned char *p, int weaponId);
extern int vaFastDecTimeShort_Metropolis(void *timer);
extern void playerPlayIndexedAnimVariantSound_Metropolis(unsigned char *p, int index,
                                                         int variant, int enable,
                                                         int scale);
extern void vaSoundHeroPlayFunc_Metropolis(unsigned char *p, int a, int sound);
extern int playerGetTweakerMoby_Metropolis(const unsigned char *p, const void *moby);
extern void mobyDetachManipulator_Metropolis(void *moby, void *manipulator);
extern float vecLength3_Metropolis(const float *v);
extern void matrixFromEuler4x4_Metropolis(float *matrix, const float *euler);
extern void matrixTranspose3x3To4x4_Metropolis(float *dst, const float *src);
extern void vecTransformByMatrix4_Metropolis(float *dst, const float *src,
                                             const float *matrix);
extern float vaFastArcTan_Metropolis(float dy, float dx);
extern float vaFastSqrt_Metropolis(float x);

extern unsigned char g_netSession[];   /* 0x1a5e50, base ELF */
#define SESSION_SEND_HANDLE 0x004
#define SESSION_NO_SEND     0x170
#define SESSION_CHANNEL     0x7D4

extern int g_playerHitReactionTag;     /* 0x240764 */
extern unsigned char g_weaponSwitchAnimTable[];  /* 0x3ba050, 0x80 per weapon */
extern unsigned char g_playerStateMarkerStore[]; /* see state_marker.c */

/* Player offsets, on top of the earlier files:
 *   +0x00a0  q  current position
 *   +0x037b  b  sound variant selector
 *   +0x0474 / +0x0478  per-slot weapon kind and id
 *   +0x1a05  b  gates the weapon-switch anim lookup
 *   +0x1a06  b  movement-space mode
 *   +0x1a08  b  suppresses it when set
 *   +0x19e6     secondary state marker (state_marker.c)
 *   +0x1dc0  q  position history ring     +0x2348/+0x234c  index and count
 *   +0x24a2  h  tweakers-detached latch
 *   +0x24bc  f  \
 *   +0x24c0  f   > accumulated feedback vector
 *   +0x24c4  f  /
 *   +0x24c9  b  roster slot / packet source id
 *   +0x24d9  b  feedback flags, high nibble triggers the colour pulse
 *   +0x24da  b  feedback OR-accumulator
 *   +0x24dc  b  feedback packet already applied this frame
 *   +0x2504  v  colour-pulse parameters
 *   +0x2524  w  the player's Moby
 *   +0x2544  b  session block index
 *   +0x2558  w  remote packet source
 *   +0x44ed / +0x44ee  b  local packet source ids
 */
#define P_POSITION        0x00A0
#define P_SOUND_VARIANT   0x037B
#define P_SLOT_KIND       0x0474
#define P_SLOT_WEAPON_ID  0x0478
#define P_SWITCH_ENABLE   0x1A05
#define P_MOVEMENT_MODE   0x1A06
#define P_SWITCH_SUPPRESS 0x1A08
#define P_MARKER_B        0x19E6
#define P_HISTORY         0x1DC0
#define P_HISTORY_INDEX   0x2348
#define P_HISTORY_COUNT   0x234C
#define P_HERO_SOUNDS     0x23F0
#define P_HERO_TIMERS     0x23F4
#define P_TWEAKER_LATCH   0x24A2
#define P_FEEDBACK_VEC    0x24BC
#define P_FEEDBACK_FLAGS  0x24D9
#define P_FEEDBACK_ACC    0x24DA
#define P_FEEDBACK_DONE   0x24DC
#define P_PULSE_PARAMS    0x2504
#define P_IS_LOCAL        0x1A14
#define P_MOBY            0x2524
#define P_SESSION_BLOCK   0x2544
#define P_REMOTE_SOURCE   0x2558
#define P_LOCAL_SRC_A     0x44ED
#define P_LOCAL_SRC_B     0x44EE

#define P_TWEAKERS        0x0760
#define P_TWEAKER_STRIDE  0xB0
#define P_TWEAKER_END     0x0840   /* +0x760 + 12 * 0xb0 -- see the note */

#define PLAYER_STATE_JUMP_ATTACK 0x14

#define HIT_PACKET_BYTES 16
#define CHANNEL_HIT_BIT  0x80
#define HIT_FLAG_A       0x40
#define HIT_FLAG_B       0x20

#define HISTORY_ENTRIES  32
#define HISTORY_TRIES    16

/* playerSendHitReactionPacketFromNetState  35 instructions
 * contract : (const unsigned char *p, const float *position, int flagA) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the two source bytes inside the remote block are named from this use
 *
 * Builds a sixteen-byte hit-reaction packet on the stack and sends it broadcast
 * (peer -1).
 *
 * The layout is three floats then three bytes: `+0x00..0x0b` the position,
 * `+0x0c` a source id from the remote block, `+0x0d` the session block index,
 * `+0x0e` a second source id with bit 6 optionally set.
 *
 * ## Everything is written whether or not it is sent
 *
 * The `SESSION_NO_SEND` test happens **after** all six stores, so a session with
 * sending disabled still pays for the packet construction. That ordering is what
 * lets the position stores sit in the branch's delay slot.
 *
 * ## Bit 6 is set by an OR into a byte already stored
 *
 * `flagA` non-zero re-reads nothing -- it ORs the register and stores again over the
 * same slot. Two stores to `+0x0e`, and the first is not dead on the other path.
 */
void playerSendHitReactionPacketFromNetState_Metropolis(const unsigned char *p,
                                                        const float *position,
                                                        int flagA)
{
    unsigned char packet[16];
    const unsigned char *remote = *(const unsigned char *const *)(p + P_REMOTE_SOURCE);

    packet[0x0D] = p[P_SESSION_BLOCK];
    packet[0x0C] = remote[0xC34];
    packet[0x0E] = remote[0xC31];
    if (flagA) {
        packet[0x0E] = (unsigned char)(remote[0xC31] | HIT_FLAG_A);
    }

    *(float *)&packet[0x00] = position[0];
    *(float *)&packet[0x04] = position[1];
    *(float *)&packet[0x08] = position[2];

    if (*(const int *)(g_netSession + SESSION_NO_SEND) != 0) {
        return;
    }
    internal_netSendAppMessage(g_netSession[SESSION_CHANNEL] | CHANNEL_HIT_BIT,
                               *(int *)(g_netSession + SESSION_SEND_HANDLE),
                               -1, g_playerHitReactionTag,
                               HIT_PACKET_BYTES, packet);
}

/* playerSendHitReactionPacketLocal  44 instructions
 * contract : (const unsigned char *p, const float *position, int flagA,
 *             int reactionIndex, int flagB) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The same packet from a local player. Three differences, all in the header bytes:
 *
 *   - the source ids come from `+0x44ee` and `+0x44ed` rather than out of the remote
 *     block
 *   - a fifth argument sets bit 5 as well as bit 6
 *   - `reactionIndex` is sign-extended from a byte, incremented, shifted left four
 *     and **ORed into `+0x0d`** -- so the session block index and the reaction share
 *     one byte, four bits each
 *
 * That last point is the interesting one. `+0x0d` is written twice: once with the
 * block index alone and again with the reaction packed into its high nibble. A
 * reader that takes the whole byte as a block index gets a plausible wrong answer
 * for any non-zero reaction.
 *
 * The `sll`/`sra` by 24 at the top is the compiler materialising a `signed char`
 * parameter, which is how we know `reactionIndex` is declared as one -- and `+1`
 * before the shift means -1 encodes as zero.
 */
void playerSendHitReactionPacketLocal_Metropolis(const unsigned char *p,
                                                 const float *position, int flagA,
                                                 signed char reactionIndex,
                                                 int flagB)
{
    unsigned char packet[16];

    packet[0x0D] = p[P_SESSION_BLOCK];
    packet[0x0C] = p[P_LOCAL_SRC_A];
    packet[0x0E] = p[P_LOCAL_SRC_B];

    if (flagA) {
        packet[0x0E] = (unsigned char)(p[P_LOCAL_SRC_B] | HIT_FLAG_A);
    }
    if (flagB) {
        packet[0x0E] |= HIT_FLAG_B;
    }
    packet[0x0D] |= (unsigned char)((reactionIndex + 1) << 4);

    *(float *)&packet[0x00] = position[0];
    *(float *)&packet[0x04] = position[1];
    *(float *)&packet[0x08] = position[2];

    if (*(const int *)(g_netSession + SESSION_NO_SEND) != 0) {
        return;
    }
    internal_netSendAppMessage(g_netSession[SESSION_CHANNEL] | CHANNEL_HIT_BIT,
                               *(int *)(g_netSession + SESSION_SEND_HANDLE),
                               -1, g_playerHitReactionTag,
                               HIT_PACKET_BYTES, packet);
}

/* playerApplyFeedbackPacket  43 instructions
 * contract : (unsigned char *p, const unsigned char *packet) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Accumulates an incoming feedback packet into the player. Local players return
 * immediately -- feedback is something done *to* remote representations.
 *
 * ## The first packet of a frame is copied, the rest are added
 *
 * `+0x24dc` latches on the first call. Before it is set, sixteen bytes are copied
 * wholesale; afterwards, the three floats are **added** and the flag byte is ORed.
 * So the frame's first packet establishes the vector and later ones accumulate onto
 * it, which is why a copy and an add live in one function rather than two.
 *
 * ## The colour pulse fires on the high nibble only
 *
 * `+0x24d9 & 0xf0`. The low nibble is set by the same packets and never triggers
 * anything here. Note the test reads `+0x24d9` as a **signed** byte (`lb`), which
 * makes no difference to the mask but does tell us how the field is declared.
 *
 * The pulse is started with the player's moby and a parameter block at `+0x2504`,
 * and only on the accumulate path -- the first packet of a frame never pulses.
 */
void playerApplyFeedbackPacket_Metropolis(unsigned char *p,
                                          const unsigned char *packet)
{
    if (p[P_IS_LOCAL] != 0) {
        return;
    }

    if (p[P_FEEDBACK_DONE] == 0) {
        p[P_FEEDBACK_DONE] = 1;
        memCopy_Metropolis(p + P_FEEDBACK_VEC, packet, 16);
        return;
    }

    p[P_FEEDBACK_ACC] |= packet[14];
    *(float *)(p + P_FEEDBACK_VEC + 0) += *(const float *)(packet + 0);
    *(float *)(p + P_FEEDBACK_VEC + 4) += *(const float *)(packet + 4);
    *(float *)(p + P_FEEDBACK_VEC + 8) += *(const float *)(packet + 8);

    if ((p[P_FEEDBACK_FLAGS] & 0xF0) != 0) {
        return;
    }
    mobyStartColorPulse_Metropolis(*(void **)(p + P_MOBY), p + P_PULSE_PARAMS);
}

/* playerRestoreValidPositionFromHistory  44 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Walks backwards through the position history until a sample resolves, up to
 * sixteen times.
 *
 * ## The ring is rewound, not just read
 *
 * Each failed attempt decrements `+0x234c` (the count) **and** rewinds `+0x2348`
 * (the write index) by one, then copies that entry into the live position. So this
 * does not merely search the history -- it discards it. After a full sixteen
 * attempts the ring is sixteen samples shorter and the player has been teleported
 * back that far.
 *
 * ## The rewind is `(index + 31) % 32`, written the long way
 *
 * `index + 31` then the signed-modulo bias, which for a non-negative index is
 * `index - 1` with a wrap at zero. The `+62` in the `movn`'s other arm is the
 * negative-input case and is dead in practice, but it is what makes this a real
 * signed `%` rather than a mask.
 *
 * ## The loop stops on success or on a count below 2
 *
 * `count < 2` breaks before the rewind, so the last sample is never consumed --
 * there is always at least one entry left. That is the only thing keeping the ring
 * from being emptied entirely.
 */
void playerRestoreValidPositionFromHistory_Metropolis(unsigned char *p)
{
    int attempt;

    for (attempt = 0; attempt < HISTORY_TRIES; attempt++) {
        int count;
        int index;

        if (playerTryResolvePositionFromHistorySample_Metropolis(p, attempt) == 1) {
            return;
        }

        count = *(int *)(p + P_HISTORY_COUNT);
        if (count < 2) {
            return;
        }
        *(int *)(p + P_HISTORY_COUNT) = count - 1;

        index = *(int *)(p + P_HISTORY_INDEX);
        *(int *)(p + P_HISTORY_INDEX) =
            (index + HISTORY_ENTRIES - 1) % HISTORY_ENTRIES;

        index = *(int *)(p + P_HISTORY_INDEX);
        *(long long *)(p + P_POSITION) =
            *(long long *)(p + index * 16 + P_HISTORY);
        *(long long *)(p + P_POSITION + 8) =
            *(long long *)(p + index * 16 + P_HISTORY + 8);
    }
}

/* playerMeasureMovementSpacePitchYaw  39 instructions
 * contract : (const unsigned char *p, const float *v, float *out) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Writes pitch into `out[0]` and **negated** yaw into `out[1]`, measured in the
 * frame of the player's moby rather than of the player.
 *
 * ## The matrix comes from the moby's euler at +0xf0, transposed
 *
 * `matrixFromEuler4x4(moby->+0xf0)` then `matrixTranspose3x3To4x4`, then the vector
 * is transformed by the transpose -- which is the inverse for a rotation. So this
 * measures the vector *relative to* the moby's facing, and the transpose is how the
 * inverse is obtained without a general matrix inversion.
 *
 * ## The pitch's horizontal length is computed inline, not by vecLength3
 *
 * `sqrt(x*x + z*z)` with the square root reached through an undecoded COP1
 * instruction (`c1 0xc0304`). Every other pitch in this codebase calls `vecLength3`,
 * which sums x and y. This one uses x and **z**, so the moby frame's up axis is not
 * the world's. Substituting `vecLength3` here would be silently wrong.
 *
 * ## The yaw is negated on store
 *
 * `atan2(z, x)` then `neg.s`. Nothing else in this file negates an angle, so the
 * sign convention of `out[1]` is this function's alone.
 */
void playerMeasureMovementSpacePitchYaw_Metropolis(const unsigned char *p,
                                                   const float *v, float *out)
{
    float local[4];
    float euler[16];
    float basis[16];
    const unsigned char *moby = *(const unsigned char *const *)(p + P_MOBY);

    local[0] = v[0];
    local[1] = v[1];
    local[2] = v[2];
    local[3] = v[3];

    matrixFromEuler4x4_Metropolis(euler, (const float *)(moby + 0xF0));
    matrixTranspose3x3To4x4_Metropolis(basis, euler);
    vecTransformByMatrix4_Metropolis(local, local, basis);

    out[0] = vaFastArcTan_Metropolis(
        local[1], vaFastSqrt_Metropolis(local[0] * local[0] + local[2] * local[2]));
    out[1] = -vaFastArcTan_Metropolis(local[0], local[2]);
}

/* playerScaleMovementSpaceXY  40 instructions
 * contract : (unsigned char *p, float *dst, const float *src, float k) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The fifth member of the movement-space family -- see movement_space.c for the
 * shared shape. This one scales X and Y and leaves Z alone.
 *
 * ## The world path scales `dst` in place and ignores `src`
 *
 * `lwc1 0($16)` reads the **destination**, not the source, on the mode-0 path. The
 * other four members copy from `src`. So calling this with distinct buffers works
 * only in transform mode; in world space it silently operates on whatever `dst`
 * already held. Every caller in this cluster passes the same pointer twice, which is
 * presumably why it was never noticed.
 */
void playerScaleMovementSpaceXY_Metropolis(unsigned char *p, float *dst,
                                           const float *src, float k)
{
    int mode = p[P_MOVEMENT_MODE];

    if (mode == 0) {
        dst[0] *= k;   /* reads dst, not src -- see the note */
        dst[1] *= k;
        return;
    }
    if (mode < 0 || mode >= 3) {
        return;
    }
    vecTransformByMatrix4_Metropolis(dst, src, (const float *)(p + 0xC0));
    dst[0] *= k;
    dst[1] *= k;
    vecTransformByMatrix4_Metropolis(dst, dst, (const float *)(p + 0x20));
}

/* playerMeasureMovementSpaceVectorLength  40 instructions
 * contract : (const unsigned char *p, const float *v) -> float
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The length of `v` in movement space. Mode 0 measures directly; modes 1 and 2 build
 * the moby-relative basis exactly as `playerMeasureMovementSpacePitchYaw` does --
 * euler at `moby->+0xf0`, transposed -- and measure the transformed vector; anything
 * else returns 0.
 *
 * Worth noting against the rest of the family: the two *measuring* functions use the
 * **moby's** basis while the four *modifying* ones use the player's `+0xc0`/`+0x20`
 * pair. Same mode byte selecting between two different notions of movement space,
 * depending on whether the result is a number or a vector.
 */
float playerMeasureMovementSpaceVectorLength_Metropolis(const unsigned char *p,
                                                        const float *v)
{
    float local[4];
    float euler[16];
    float basis[16];
    int mode = p[P_MOVEMENT_MODE];
    const unsigned char *moby;

    if (mode == 0) {
        return vecLength3_Metropolis(v);
    }
    if (mode < 0 || mode >= 3) {
        return 0.0f;
    }
    moby = *(const unsigned char *const *)(p + P_MOBY);
    matrixFromEuler4x4_Metropolis(euler, (const float *)(moby + 0xF0));
    matrixTranspose3x3To4x4_Metropolis(basis, euler);
    vecTransformByMatrix4_Metropolis(local, v, basis);
    return vecLength3_Metropolis(local);
}

/* playerResolveWeaponSwitchAnimSeq  40 instructions
 * contract : (const unsigned char *p, int request) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Looks up the animation sequence for a weapon switch, and returns 0 from five
 * different places when it cannot.
 *
 * The gates: a zero `request`, `+0x1a05` clear, `+0x1a08` set, slot 0 not holding a
 * weapon, and a weapon id of -1. Only then is the table at 0x3ba050 consulted.
 *
 * ## The upgrade bit picks between two different reads of the same table
 *
 * With the upgrade present, `table[weapon].+0x21` is read as a **signed byte**, used
 * as a second index into the same table, and that record's address is returned.
 * Without it, `table[weapon].+0x0c` is read as a halfword and returned as a value.
 *
 * So the function returns a pointer on one path and a small integer on the other,
 * from one `jr`. That is the second function in this cluster to do it --
 * `playerGetTweakerMoby` is the first -- and both are easy to miss because each
 * branch is individually coherent.
 */
int playerResolveWeaponSwitchAnimSeq_Metropolis(const unsigned char *p, int request)
{
    int weaponId;

    if (request == 0) {
        return 0;
    }
    if (p[P_SWITCH_ENABLE] == 0) {
        return 0;
    }
    if (p[P_SWITCH_SUPPRESS] != 0) {
        return 0;
    }
    if (*(const int *)(p + P_SLOT_KIND) != 2) {
        return 0;
    }
    weaponId = *(const int *)(p + P_SLOT_WEAPON_ID);
    if (weaponId == -1) {
        return 0;
    }

    if (playerHasWeaponUpgradeBit_Metropolis((unsigned char *)p, weaponId) != 0) {
        signed char alt = (signed char)g_weaponSwitchAnimTable[weaponId * 0x80 + 0x21];

        return (int)(long)(g_weaponSwitchAnimTable + alt * 0x80);
    }
    return *(const short *)(g_weaponSwitchAnimTable + weaponId * 0x80 + 0x0C);
}

/* playerWeaponEventQueueHasActiveSwitchLock  42 instructions
 * contract : (const void *queue) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * MISNOMER, and an inverted predicate on top of it. It returns 1 when the queue's
 * player is **not** in the jump-attack state, and 0 when it is. Nothing about a
 * switch lock appears anywhere in the body.
 *
 * ## It is the state-marker decoder, inlined
 *
 * The eight-byte gather from 0x3ba050-adjacent storage, the `& 7` row selection, the
 * `* 255` stride and the two XORs are `playerDecodeStateMarker` written out in full
 * rather than called. The marker read is `player + 0x19e6`, which state_marker.c
 * already names `PLAYER_MARKER_B`, and the constant compared against is 0x14 --
 * `PLAYER_STATE_JUMP_ATTACK`.
 *
 * `playerIsNotJumpAttacking` (state_marker.c) is this function's last line exactly.
 * The only thing this adds is two guards in front: a zero count at `queue->+0x36c`
 * and a zero marker byte both return 0.
 *
 * ## The key cancels, as it does everywhere in this family
 *
 * `stored[0] ^ address` recovers the key, and `stored[1] ^ key` recovers the state.
 * The address is `player + 0x19e6` itself, so the obfuscation is keyed on where the
 * field lives -- which is what makes a copied player struct decode to garbage. That
 * property was established when the scheme was first broken and holds here.
 *
 * Reproduced as a call to the existing decoder rather than as another copy of the
 * gather: the two are the same computation and duplicating it would invite them to
 * drift.
 */
int playerWeaponEventQueueHasActiveSwitchLock_Metropolis(const void *queue)
{
    const unsigned char *q = (const unsigned char *)queue;
    unsigned char *p;

    if (*(const short *)(q + 0x36C) == 0) {
        return 0;
    }
    p = *(unsigned char **)(q + 0x368);
    if (p[P_MARKER_B] == 0) {
        return 0;
    }
    return playerDecodeStateMarker_Metropolis(p + P_MARKER_B)
           != PLAYER_STATE_JUMP_ATTACK;
}

/* playerDetachPrimaryTweakers  43 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Detaches every attached tweaker's manipulator and clears its transform, once.
 *
 * ## The latch is set at the end, so a failure repeats
 *
 * `+0x24a2` is tested at the top and written at the bottom. Nothing in between can
 * fail, so the ordering is only interesting because `playerUpdateTweakers` clears the
 * same halfword before **its** sweep -- the two functions use one latch to mean
 * "detached" and "needs updating" respectively, in opposite directions.
 *
 * ## The loop bound is an address, not a count
 *
 * `while (cursor < p + 0x840)` stepping 0xb0. That is `(0x840 - 0x760) / 0xb0`, which
 * is not an integer -- 0xe0 / 0xb0 is one and a bit. So this sweeps **two** tweakers
 * where `playerUpdateTweakers` sweeps twelve, and the pointer comparison is what
 * makes the discrepancy invisible.
 *
 * Reproduced exactly. Whether the short sweep is intentional ("primary" in the name
 * suggests it might be) or a bound that was never updated when the array grew is not
 * established -- but a count-based reconstruction would have to pick one and would
 * pick wrong half the time.
 *
 * ## The per-tweaker work is three clears and a call
 *
 * Two quadwords at `+0x7a0`/`+0x7c0` relative to the tweaker and a float set to 1.0
 * at `+0x80c`, plus `mobyDetachManipulator`. The moby comes from
 * `playerGetTweakerMoby`, which -- as its own note records -- can return a pointer
 * where an index is expected; here the result is used as a pointer, which is the
 * reading that makes its fallthrough case correct.
 */
void playerDetachPrimaryTweakers_Metropolis(unsigned char *p)
{
    unsigned char *cursor;
    unsigned char *tweaker;

    if (*(short *)(p + P_TWEAKER_LATCH) != 0) {
        return;
    }

    tweaker = p + P_TWEAKERS;
    for (cursor = p; cursor < p + P_TWEAKER_END; cursor += P_TWEAKER_STRIDE) {
        void *moby;

        if (cursor[P_TWEAKERS + 1] == 0) {
            tweaker += P_TWEAKER_STRIDE;
            continue;
        }
        moby = (void *)(long)playerGetTweakerMoby_Metropolis(
            p, (const void *)(long)*(short *)(cursor + 0x802));
        if (moby == 0) {
            tweaker += P_TWEAKER_STRIDE;
            continue;
        }
        mobyDetachManipulator_Metropolis(moby, tweaker);
        *(long long *)(cursor + 0x7A0) = 0;
        *(long long *)(cursor + 0x7A8) = 0;
        *(long long *)(cursor + 0x7C0) = 0;
        *(long long *)(cursor + 0x7C8) = 0;
        *(float *)(cursor + 0x80C) = 1.0f;
        tweaker += P_TWEAKER_STRIDE;
    }

    *(short *)(p + P_TWEAKER_LATCH) = 1;
}

/* playerUpdateDelayedHeroSounds  45 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Ticks the two delayed-sound slots `playerQueueDelayedHeroSound` fills, and fires
 * whichever reaches zero.
 *
 * ## The timer helper's return value 2 means "just expired"
 *
 * `vaFastDecTimeShort` is called on each slot's `+0x04`, and only a return of exactly
 * 2 fires. Not non-zero, not >= 1 -- the equality is what distinguishes "expired this
 * tick" from "already expired" and "still running", and it is why a slot does not
 * fire twice.
 *
 * ## Sound 28 is special-cased into a different call
 *
 * A queued sound of 28 clears the slot and routes to
 * `playerPlayIndexedAnimVariantSound` with the player's `+0x37b` variant; anything
 * else goes to `vaSoundHeroPlayFunc` with the stored id. So the queue carries two
 * kinds of request in one field, distinguished by a magic value that
 * `playerPlayJumpLandSound` -- the only queuer read so far -- always passes.
 *
 * The loop runs twice with a `bgez` on 1 down to 0, and the two cursors advance
 * independently: `+0x23f6` by 8 for the payload and `+0x23f4` by 8 for the timer.
 */
void playerUpdateDelayedHeroSounds_Metropolis(unsigned char *p)
{
    unsigned char *timer = p + P_HERO_TIMERS;
    unsigned char *slot = p + P_HERO_SOUNDS + 6;
    int i;

    for (i = 1; i >= 0; i--) {
        if (vaFastDecTimeShort_Metropolis(timer) == 2) {
            short sound = *(short *)(slot - 4);

            *(short *)(slot - 6) = 0;
            if (sound == 28) {
                playerPlayIndexedAnimVariantSound_Metropolis(
                    p, p[P_SOUND_VARIANT], 1, 1, 50);
            } else {
                vaSoundHeroPlayFunc_Metropolis(p, 0, *(short *)slot);
            }
        }
        slot += 8;
        timer += 8;
    }
}
