/* Player weapon pose-buffer construction, pending effect layers and the late
 * state update (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void vecToPackedShortsScaled_Metropolis(void *out, const void *src,
                                               float scale);
extern void metropolisRecoveredDirectCall_0046b0a0(void *moby, void *src,
                                                   void *dst, int bytes);
extern void mobyAnimLayerStartBlendFromCurrent_Metropolis(void *source, void *layer,
                                                          unsigned char a,
                                                          unsigned char b,
                                                          int duration,
                                                          int buildNow);
extern int playerHasWeaponUpgradeBit_Metropolis(const unsigned char *p, int weapon);
extern void playerSynchronizeEquippedWeaponMobies_Metropolis(unsigned char *p);
extern void playerUpdateWeaponMobyTransforms_Metropolis(unsigned char *p,
                                                        void *moby);
extern void playerUpdateActiveWeaponMobyVisualEffects_Metropolis(unsigned char *p);
extern void playerWeaponEventQueueUpdate_Metropolis(unsigned char *q);
extern void playerUpdateWeaponMobySlots_Metropolis(unsigned char *p);

extern unsigned char g_obfStoreA[];         /* 0x3b6fe0 */
extern unsigned char g_weaponTable[];       /* 0x3ba050, 0x80 per weapon */
extern void *g_weaponLayerClassTable[];     /* 0x246268 */
extern unsigned char g_netSession[];        /* 0x1a5e50 */

/* Three 8-byte fields inside 32-byte records. The three build passes below read
 * +0x00, +0x08 and +0x10 of the same table. */
extern unsigned char g_weaponPoseTable[];   /* 0x2f6cc0, 32 bytes per entry */

#define POSE_TABLE_STRIDE 32
#define POSE_FIELD_A 0x00
#define POSE_FIELD_B 0x08
#define POSE_FIELD_C 0x10

#define POSE_TERMINATOR 0x7FFF000000000000LL
#define POSE_SENTINEL_B 0x0000100010001000LL

#define P_MARKER_A       0x19E4
#define P_MARKER_B       0x19E6
#define P_SWITCH_ENABLE  0x1A05
#define P_SWITCH_PENDING 0x1A07
#define P_LAYER_MARKER   0x1A17
#define P_ATTACH_FLAG_2  0x1A10
#define P_SLOT_KIND      0x0474
#define P_SLOT_WEAPON_ID 0x0478
#define P_LAYER_SLOTS    0x0748
#define P_SWITCH_BUSY    0x0754
#define P_EVENT_QUEUE    0x1A40
#define P_SESSION_BLOCK  0x2544
#define P_MOBY           0x2524
#define P_VIS_MASK       0x0460

#define STATE_VEHICLE     0x31
#define STATE_LATE_8F     0x8F
#define STATE_SECONDARY_3 0x03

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
        buf[i] = g_obfStoreA[((row + step) & 7) * 255 + marker + 1];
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
        buf[i] = g_obfStoreA[((row + step) & 7) * 255 + marker + 1];
    }
    key = *(unsigned int *)&buf[0]
          ^ (unsigned int)(field - (const unsigned char *)0);
    value = *(unsigned int *)&buf[4] ^ key;
    hi = value >> 16;
    return hi / (((value ^ hi) << 16) + 1);
}

/* playerBuildWeaponMobyAnimFrame  137 instructions
 * contract : (void *unused, const int *indices, unsigned char *out, void *ctx,
 *             int padCount) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * **Builds a moby pose buffer**, on the player side, in the exact format the moby
 * cluster derived independently. That is the strongest cross-cluster confirmation the
 * format has had -- `moby_pose_buffer_format.md` was written entirely from
 * `mobyAnimDecodeFramePoseBuffer` and `mobyAnimBuildRetargetedPoseBuffer`, and this
 * writer fills the same six header fields with the same meanings:
 *
 *   +0x06  total size in quadwords
 *   +0x08  joint count times 8
 *   +0x0a  countA
 *   +0x0c  (joints + countA) times 8
 *   +0x0e  countB
 *
 * and 8-byte payload entries. `+0x00`, `+0x02` and `+0x04` are zeroed here, where the
 * decoder writes a rate and a copied halfword -- so those two fields are the
 * decoder's alone and a player-built buffer has no timing.
 *
 * ## Three passes over one index list, reading three fields of one table
 *
 * The table at 0x2f6cc0 has 32-byte records; the passes read `+0x00`, `+0x08` and
 * `+0x10`. Each pass walks the same `indices` array until a negative entry. So the
 * three payload runs are the same joints described three ways, not three different
 * sets -- which is what makes one count serve `+0x08` and another `+0x0c`.
 *
 * ## The first payload slot is a terminator, written before anything else
 *
 * `0x7fff000000000000` at `+0x10`, and the cursor starts at `+0x18`. So payload entry
 * zero is never a joint. The same constant pads the buffer `padCount` times after
 * pass one.
 *
 * ## Pass two stamps the index into the entry's high halfword with bit 15 set
 *
 * `index | 0x8000` into `+0x06` of each 8-byte entry. Pass three stamps the index
 * plain. So the two runs are distinguishable by that bit alone, and a reader
 * dropping it would merge them.
 *
 * ## Pass three emits only what differs from a computed value
 *
 * `vecToPackedShortsScaled(ctx->+0x18 + i*16, ..., 1.0f)` produces a packed triple;
 * the record's `+0x10` is compared against it **masked to 48 bits** and equal entries
 * are skipped. So this run is a delta list -- only joints whose table value disagrees
 * with the live transform are stored.
 *
 * ## The buffer is padded to a quadword boundary with zeros
 *
 * `cursor & 0xf` non-zero writes one zero doubleword. The quadword count at `+0x06`
 * is then `(cursor - 16 - base) >> 4`, computed **after** the padding -- so the
 * count includes the pad and excludes the leading terminator.
 */
void playerBuildWeaponMobyAnimFrame_Metropolis(void *unused, const int *indices,
                                               unsigned char *out, void *ctx,
                                               int padCount)
{
    unsigned char *cursor = out + 24;
    const int *p;
    int jointCount = 1;
    int countA = 0;
    int countB = 0;
    int index;

    (void)unused;

    *(long long *)(out + 0x10) = POSE_TERMINATOR;

    for (p = indices + 1; *p >= 0; p++) {
        *(long long *)cursor =
            *(const long long *)(g_weaponPoseTable
                                 + *p * POSE_TABLE_STRIDE + POSE_FIELD_A);
        cursor += 8;
        jointCount++;
    }

    while (padCount > 0) {
        *(long long *)cursor = POSE_TERMINATOR;
        padCount--;
        cursor += 8;
        jointCount++;
    }

    index = 1;
    for (p = indices + 1; *p >= 0; p++, index++) {
        long long value = *(const long long *)(g_weaponPoseTable
                                               + *p * POSE_TABLE_STRIDE
                                               + POSE_FIELD_B);

        if (value == POSE_SENTINEL_B) {
            continue;
        }
        *(long long *)cursor = value;
        countA++;
        *(short *)(cursor + 6) = (short)(index | 0x8000);
        cursor += 8;
    }

    index = 1;
    for (p = indices + 1; *p >= 0; p++, index++) {
        long long value = *(const long long *)(g_weaponPoseTable
                                               + *p * POSE_TABLE_STRIDE
                                               + POSE_FIELD_C);
        long long packed;

        vecToPackedShortsScaled_Metropolis(
            &packed, (char *)(*(void **)((char *)ctx + 0x18)) + index * 16, 1.0f);
        if (value == (packed & 0x0000FFFFFFFFFFFFLL)) {
            continue;
        }
        *(long long *)cursor = value;
        countB++;
        *(short *)(cursor + 6) = (short)index;
        cursor += 8;
    }

    if (((unsigned int)(cursor - (unsigned char *)0) & 0xF) != 0) {
        *(long long *)cursor = 0;
        cursor += 8;
    }

    *(short *)(out + 0x0E) = (short)countB;
    *(short *)(out + 0x0A) = (short)countA;
    *(short *)(out + 0x08) = (short)(jointCount << 3);
    *(short *)(out + 0x06) = (short)((cursor - 16 - out) >> 4);
    *(short *)(out + 0x0C) = (short)((jointCount + countA) << 3);
    *(short *)(out + 0x00) = 0;
    *(short *)(out + 0x02) = 0;
    *(short *)(out + 0x04) = 0;
}

/* playerCreatePendingWeaponEffectAnimLayers  138 instructions
 * contract : (unsigned char *p, int suppress, int enable) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Creates up to two weapon effect layers when a switch is pending, and blends each
 * one in over 15 frames.
 *
 * ## Four gates, and the second argument is a *suppressor*
 *
 * `+0x1a07` set, `+0x1a05` set, `suppress` **zero**, and `enable` non-zero. The two
 * integer arguments have opposite polarity and adjacent registers, which is exactly
 * the shape that gets transposed.
 *
 * ## A weapon id of -1 or 0 both abort
 *
 * `(id + 1) < 2` unsigned -- the same two-values-in-one-comparison idiom this cluster
 * uses for weapon 14/15, here catching -1 and 0 together. So slot 0 holding weapon 0
 * is treated as holding nothing.
 *
 * ## The upgrade redirect appears a fourth time
 *
 * `table[weapon].+0x21` as a signed byte re-indexing the same table, then `+0x0e` as
 * the sequence. The three previous consumers read `+0x0c`; this one reads `+0x0e`.
 * So the record carries two sequences and the switch-anim resolver and this function
 * want different ones.
 *
 * ## The second slot is gated on an obfuscated byte the first is not
 *
 * Slot 0 is created unconditionally; slot 1 additionally requires the `+0x1a17`
 * decode (255/3/divide, low byte) to equal **2**. So the pair is not symmetric, and
 * the loop's `i == 1` test is a real branch rather than an unrolling artefact.
 *
 * ## Each created layer clears the switch-busy word and starts a blend
 *
 * `+0x754 = 0`, the layer's `+0x08 = 0`, then
 * `mobyAnimLayerStartBlendFromCurrent(moby, layer, seq, 0, 15, 1)` and the layer's
 * `+0x28` is set to 1.0. The 15 is the blend duration in frames and the trailing 1
 * asks for an immediate pose build -- the same argument
 * `semantic/moby/anim_layer.c` documents.
 */
void playerCreatePendingWeaponEffectAnimLayers_Metropolis(unsigned char *p,
                                                          int suppress, int enable)
{
    const unsigned char *entry;
    int weapon;
    int sequence;
    int i;

    if (p[P_SWITCH_PENDING] == 0 || p[P_SWITCH_ENABLE] == 0
        || suppress != 0 || enable == 0) {
        return;
    }

    weapon = -1;
    if (*(int *)(p + P_SLOT_KIND) == 2) {
        weapon = *(int *)(p + P_SLOT_WEAPON_ID);
    }
    if ((unsigned int)(weapon + 1) < 2u) {
        return;
    }

    entry = g_weaponTable + weapon * 0x80;
    if (playerHasWeaponUpgradeBit_Metropolis(p, weapon) != 0) {
        entry = g_weaponTable + (signed char)entry[0x21] * 0x80;
    }
    sequence = *(const short *)(entry + 0x0E);
    if (sequence == -1) {
        return;
    }

    for (i = 0; i < 2; i++) {
        unsigned char **holder = (unsigned char **)(p + P_LAYER_SLOTS + i * 4);
        unsigned char *layer;

        if (*holder != 0) {
            continue;
        }
        if (i == 1 && (unsigned char)decodeA3Div(p + P_LAYER_MARKER) != 2) {
            continue;
        }

        metropolisRecoveredDirectCall_0046b0a0(*(void **)(p + P_MOBY),
                                               g_weaponLayerClassTable[i],
                                               p + i * 960 + 9600, 960);
        layer = (unsigned char *)g_weaponLayerClassTable[i];
        *holder = layer;
        if (layer == 0) {
            continue;
        }

        *(int *)(p + P_SWITCH_BUSY) = 0;
        *(int *)(layer + 0x08) = 0;
        mobyAnimLayerStartBlendFromCurrent_Metropolis(
            *(void **)(p + P_MOBY), layer, (unsigned char)sequence, 0, 15, 1);
        *(float *)(layer + 0x28) = 1.0f;
    }
}

/* playerUpdateLateStateFlagsAndAttachments  145 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The tail of the per-frame player update: three obfuscated state gates, a flag
 * fixup, and four subsystem calls.
 *
 * ## Two states abort and a third is required, across three separate decodes
 *
 * `+0x19e4` of 0x31 (`PLAYER_STATE_VEHICLE`) returns; 0x8f returns; then `+0x19e6`
 * must be 3. So the function runs only outside vehicles and one other state, and only
 * with a specific secondary state -- and each test is its own forty-instruction
 * gather of a field the previous test already read.
 *
 * ## `+0x1a10` is written on both sides of the last gate
 *
 * 1 when the secondary state is 3, 0 otherwise, through a branch-likely delay slot.
 * So the flag always reflects the gate's outcome even on the path that then returns
 * -- it is a published result, not an internal condition.
 *
 * ## Bit 3 of the per-slot mask is set or cleared by the session variant byte
 *
 * With a non-zero variant the bit is set; with zero it is cleared, but **only if it
 * was already set** -- an `andi` test guards the clear. Setting is unconditional.
 * So the two directions are not symmetric and a plain `if/else` on the variant would
 * write the field on frames the original leaves alone.
 *
 * A weapon id of 10 skips the whole flag fixup.
 *
 * ## The four tail calls are ordered, and one is conditional
 *
 * Weapon-moby transforms, then -- only if the player moby's `+0x31` is non-zero --
 * the visual effects pass, then the weapon event queue at `+0x1a40`, then the slot
 * sweep. The visual pass is the only one gated, on the same visibility byte
 * `playerUpdateOClass18abAttachedVisibility` writes.
 */
void playerUpdateLateStateFlagsAndAttachments_Metropolis(unsigned char *p)
{
    unsigned char *moby;

    if (decodeA5(p + P_MARKER_A) == STATE_VEHICLE) {
        return;
    }
    if (decodeA5(p + P_MARKER_A) == STATE_LATE_8F) {
        return;
    }
    if (decodeA5(p + P_MARKER_B) != STATE_SECONDARY_3) {
        p[P_ATTACH_FLAG_2] = 0;
        return;
    }
    p[P_ATTACH_FLAG_2] = 1;

    playerSynchronizeEquippedWeaponMobies_Metropolis(p);

    if (*(int *)(p + P_SLOT_WEAPON_ID) != 10) {
        const unsigned char *variant =
            g_netSession + 0x5990 + *(int *)(p + P_SESSION_BLOCK);

        if (variant[0xA4] != 0) {
            *(int *)(p + P_VIS_MASK) |= 8;
        } else if (*(int *)(p + P_VIS_MASK) & 8) {
            *(int *)(p + P_VIS_MASK) &= ~8;
        }
    }

    playerUpdateWeaponMobyTransforms_Metropolis(p, *(void **)(p + P_MOBY));

    moby = *(unsigned char **)(p + P_MOBY);
    if (moby[0x31] != 0) {
        playerUpdateActiveWeaponMobyVisualEffects_Metropolis(p);
    }

    playerWeaponEventQueueUpdate_Metropolis(p + P_EVENT_QUEUE);
    playerUpdateWeaponMobySlots_Metropolis(p);
}
