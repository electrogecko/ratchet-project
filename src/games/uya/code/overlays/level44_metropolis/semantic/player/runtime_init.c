/* Player local runtime init (the obfuscated-marker WRITER), skin sounds, turret
 * pilot cleanup and the weapon-slot sweep (Task 13, semantic reconstruction --
 * not linked). */
#include "uya_overlay_types.h"

extern void cameraRequestProjectionScaleTransition_Metropolis(void *cam, int a,
                                                              int b, float f0,
                                                              float f1, float f2,
                                                              float f3);
extern void cameraSetPlayerModeRequest_Metropolis(void *cam, int mode);
extern void vaPlayerSetPosRotFunc_Metropolis(unsigned char *p, void *pos, void *rot,
                                             int state, int a, int b, int c, int d,
                                             int e);
extern void playerClearPendingAnimFrameWindow_Metropolis(unsigned char *p);
extern void playerSnapshotNetworkState_Metropolis(unsigned char *p);
extern void mobyGetColorRgb_Metropolis(void *moby, int *r, int *g, int *b);
extern void vaSoundMobyPlayFunc_Metropolis(int soundId, int arg, void *moby);
extern void playerUpdateWeaponSlotInputAndMobyState_Metropolis(unsigned char *p,
                                                               int slot);
extern void playerDeactivateWeaponMobySlot_Metropolis(unsigned char *p, int slot,
                                                      int arg);
extern void mobyAnimBlendToSequence_Metropolis(void *moby, int seq, int frame,
                                               int duration);

/* The obfuscated-field store. Its first two bytes are not payload:
 *   [0]  a rolling marker counter, incremented per initialised player
 *   [1]  a one-slot holding cell the new marker is swapped through
 * Payload rows start at +1 relative to a marker, so marker 0 is never issued.
 */
extern unsigned char g_obfStoreA[];   /* 0x3b6fe0 */
extern int g_obfSalt;                 /* 0x248048 */

#define OBF_MODULUS 510
#define OBF_STRIDE  255
#define OBF_STEP    5

#define P_MARKER_A      0x19E4
#define P_MARKER_B      0x19E6
#define P_MOBY          0x2524
#define P_COLOR_R       0x24DC
#define P_COLOR_G       0x24E0
#define P_COLOR_B       0x24E4
#define P_SLOT_MOBY_A   0x0450
#define P_SLOT_KIND     0x0474
#define P_SLOT_WEAPON_ID 0x0478
#define P_IS_LOCAL      0x1A14
#define P_FP_MODE       0x1310
#define SLOT_STRIDE     0x50
#define WEAPON_SLOTS    6

#define PLAYER_STATE_JUMP_ATTACK 0x14

/* playerInitializeLocalRuntimeState  108 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * **The writer for the obfuscated-field family.** Eight consumers were reconstructed
 * before this one; every one of them decodes. This is the function that encodes, and
 * it settles the two parameters no reader could reveal.
 *
 * ## Where the key comes from
 *
 *     K   = store[((address * g_obfSalt) % 510) * 4]
 *     buf[0..3] = address ^ K
 *     buf[4..7] = K
 *
 * then the eight bytes are scattered with the same row walk the readers use --
 * `((row + i*5) & 7) * 255 + marker + 1`.
 *
 * The salt at 0x248048 and the modulus 510 are invisible from the reader side,
 * because a reader recovers `K` as `buf[0] ^ address` without ever needing to know
 * how `K` was chosen. Two constants that no amount of reading decoders would have
 * produced.
 *
 * ## The initial decoded value is zero, and that is why buf[4] is the bare key
 *
 * A reader computes `key = buf[0] ^ address` then `value = buf[4] ^ key`. With
 * `buf[4] == K` and `key == K` the value is 0. So "freshly initialised" and "state 0"
 * are the same thing by construction, not by a separate zeroing.
 *
 * ## The marker is a counter, and it is swapped through a holding cell
 *
 * `store[0]` is incremented and becomes the player's marker; then the marker and
 * `store[1]` are **exchanged**. So consecutive players do not get consecutive
 * markers -- each takes the previous player's, and the counter's newest value is
 * parked for the next one. That is one instruction pair with a large consequence: the
 * marker sequence is 1, 1, 2, 3, ... rather than 1, 2, 3, ...
 *
 * Payload rows are indexed from `marker + 1`, which is why `store[0]` and `store[1]`
 * can be used as scratch without colliding with any player's data.
 *
 * ## The rest of the function is ordinary init
 *
 * Five camera floats (0.8, 0.7, 0.45), a cleared pending anim window, a vtable call
 * through `+0x14`'s `+0x34` slot with five arguments, three fields set to 1.0, a
 * network-state snapshot, and the moby's colour read back into `+0x24dc`..`+0x24e4`
 * -- the same three fields `playerApplyPendingShieldAndSetMobyColor` writes.
 */
void playerInitializeLocalRuntimeState_Metropolis(unsigned char *p)
{
    unsigned char *field = p + P_MARKER_A;
    unsigned char buf[8];
    unsigned int marker;
    unsigned int row;
    unsigned int key;
    int i;
    int step;
    int (*init)(unsigned char *, int, int, int, int);

    *(float *)(p + 0x01F4) = 0.45f;
    *(float *)(p + 0x01E8) = 0.8f;
    *(float *)(p + 0x01EC) = 0.7f;
    *(float *)(p + 0x01E0) = 0.8f;
    *(float *)(p + 0x01E4) = 0.7f;
    *(int *)(p + 0x18D8) = 0;

    if (*field == 0) {
        g_obfStoreA[0] = (unsigned char)(g_obfStoreA[0] + 1);
        *field = g_obfStoreA[0];
    } else {
        unsigned char held = *field;

        *field = g_obfStoreA[1];
        g_obfStoreA[1] = held;
    }

    marker = *field;
    key = *(unsigned int *)(g_obfStoreA
                            + (((unsigned int)(field - (unsigned char *)0)
                                * (unsigned int)g_obfSalt) % OBF_MODULUS) * 4);
    *(unsigned int *)&buf[0] =
        (unsigned int)(field - (unsigned char *)0) ^ key;
    *(unsigned int *)&buf[4] = key;

    row = ((unsigned int)(field - (unsigned char *)0) - marker) & 7;
    for (i = 0, step = 0; step < 40; i++, step += OBF_STEP) {
        g_obfStoreA[((row + step) & 7) * OBF_STRIDE + marker + 1] = buf[i];
    }

    *(float *)(p + 0x0614) = 1.0f;
    playerClearPendingAnimFrameWindow_Metropolis(p);

    init = *(int (**)(unsigned char *, int, int, int, int))(
        *(unsigned char **)(p + 0x14) + 0x34);
    init(p, 0, 1, 0, 1);

    *(float *)(p + 0x00F8) = 1.0f;
    *(float *)(p + 0x00F0) = 1.0f;
    *(float *)(p + 0x00F4) = 1.0f;
    p[0x1A13] = 0;

    playerSnapshotNetworkState_Metropolis(p);
    mobyGetColorRgb_Metropolis(*(void **)(p + P_MOBY),
                               (int *)(p + P_COLOR_R),
                               (int *)(p + P_COLOR_G),
                               (int *)(p + P_COLOR_B));
}

/* playerPlaySkinVariantSound  108 instructions
 * contract : (const unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Maps the player moby's oClass to a sound id and plays it. Twenty-one classes, one
 * default, and it is compiled as a **binary search** rather than a table.
 *
 * ## The oClass list is the skin-variant list, one function over
 *
 * 5851, 5916, 6347, 6348, 6349, 6351, 6876, 7419, 7421, 7422, 7687, 7756, 7769,
 * 7781, 7784, 7785, 7802, 7811 -- the same set `playerSkinInitVariantClassData`
 * copies class data into, minus a few. So the two functions are keyed on the same
 * list and neither shares a table with the other.
 *
 * ## Nine classes share sound 19, which is also the default
 *
 * So the mapping is sparse: most variants fall through to the same sound, and the
 * distinct ones are 27, 28, 29, 30, 31, 32, 33, 34, 35 and 36. A table-driven
 * reconstruction would need all twenty-one entries to express what nine comparisons
 * do.
 *
 * ## The search is a chain of `slti` pivots, not `if/else` in source order
 *
 * `< 7422`, `< 6350`, `< 5917`, `< 6877`, `< 7770`, `< 7688`, `< 7758`, `< 7786`.
 * Reproduced as a switch, which is what it was: GCC 3.2.3 emits exactly this shape
 * for a sparse `switch` it declines to make a jump table from.
 */
void playerPlaySkinVariantSound_Metropolis(const unsigned char *p)
{
    const unsigned char *moby = *(const unsigned char *const *)(p + P_MOBY);
    int oClass = *(const short *)(moby + 0xAA);
    int sound;

    switch (oClass) {
    case 7756: case 7757:               sound = 33; break;
    case 7769:                          sound = 19; break;
    case 7781:                          sound = 31; break;
    case 7784:                          sound = 30; break;
    case 7785:                          sound = 27; break;
    case 7687:                          sound = 32; break;
    case 7419: case 7420:               sound = 29; break;
    case 7421: case 7802: case 6876:
    case 6347:                          sound = 19; break;
    case 7422: case 7811: case 6349:    sound = 35; break;
    case 6348:                          sound = 36; break;
    case 6351:                          sound = 34; break;
    case 5851:                          sound = 28; break;
    case 5916:                          sound = 33; break;
    default:                            sound = 19; break;
    }

    vaSoundMobyPlayFunc_Metropolis(sound, 0,
                                   *(void *const *)(p + P_MOBY));
}

/* playerTurretCleanupPilotState  107 instructions
 * contract : (Moby *turret) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Releases a turret's pilot: restores the camera, then -- if the pilot is not
 * jump-attacking -- puts them back on their feet.
 *
 * ## Two obfuscated decodes, on two different markers of the same player
 *
 * `+0x19e6` first, compared against 0x14 (`PLAYER_STATE_JUMP_ATTACK`); if it matches,
 * the pilot pointer is cleared and nothing else happens. Otherwise `+0x19e4` is
 * decoded and passed as the state to `vaPlayerSetPosRotFunc`.
 *
 * So the secondary marker is a *guard* and the primary one is the *value* -- the two
 * fields have different roles even though they share every decode parameter. That is
 * the clearest single demonstration of why they are separate fields.
 *
 * ## The camera is restored with four floats and a mode
 *
 * 1.1100 (0x3f8e1571), 0.005 (0x3ba3d70a), 0.2 (0x3e4ccccd) and 0.0 to the
 * projection transition, then mode 0. Both take the camera from `pvars->+0x1fc`,
 * which is loaded twice rather than kept.
 *
 * ## The pilot pointer is cleared on every path that reaches the end
 *
 * `pvars->+0xc0 = 0` appears twice -- once in the jump-attack branch's delay slot and
 * once after the reposition. So the turret always ends up unoccupied; only the
 * pilot's treatment differs.
 */
void playerTurretCleanupPilotState_Metropolis(Moby *turret)
{
    unsigned char *pvars = *(unsigned char **)((char *)turret + 0x68);
    unsigned char *pilot;
    unsigned char buf[8];
    unsigned char *field;
    unsigned int marker;
    unsigned int row;
    unsigned int key;
    unsigned int value;
    int i;
    int step;

    if (*(int *)(pvars + 0x1F0) == 0) {
        return;
    }
    *(int *)(pvars + 0x1F0) = 0;

    cameraRequestProjectionScaleTransition_Metropolis(
        *(void **)(pvars + 0x1FC), 0, 0, 1.11f, 0.005f, 0.2f, 0.0f);
    cameraSetPlayerModeRequest_Metropolis(*(void **)(pvars + 0x1FC), 0);

    pilot = *(unsigned char **)(pvars + 0xC0);
    if (pilot == 0) {
        return;
    }

    field = pilot + P_MARKER_B;
    value = 0;
    marker = *field;
    if (marker != 0) {
        row = ((unsigned int)(field - (unsigned char *)0) - marker) & 7;
        for (i = 0, step = 0; step < 40; i++, step += OBF_STEP) {
            buf[i] = g_obfStoreA[((row + step) & 7) * OBF_STRIDE + marker + 1];
        }
        key = *(unsigned int *)&buf[0]
              ^ (unsigned int)(field - (unsigned char *)0);
        value = *(unsigned int *)&buf[4] ^ key;
    }
    if (value == PLAYER_STATE_JUMP_ATTACK) {
        *(int *)(pvars + 0xC0) = 0;
        return;
    }

    pilot = *(unsigned char **)(pvars + 0xC0);
    field = pilot + P_MARKER_A;
    value = 0;
    marker = *field;
    if (marker != 0) {
        row = ((unsigned int)(field - (unsigned char *)0) - marker) & 7;
        for (i = 0, step = 0; step < 40; i++, step += OBF_STEP) {
            buf[i] = g_obfStoreA[((row + step) & 7) * OBF_STRIDE + marker + 1];
        }
        key = *(unsigned int *)&buf[0]
              ^ (unsigned int)(field - (unsigned char *)0);
        value = *(unsigned int *)&buf[4] ^ key;
    }

    vaPlayerSetPosRotFunc_Metropolis(*(unsigned char **)(pvars + 0xC0),
                                     pilot + 0xA0, pilot + 0xB0,
                                     (int)value, 0, 1, 0, 0, 0);
    *(int *)(pvars + 0xC0) = 0;
}

/* playerUpdateWeaponMobySlots  109 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The per-frame sweep over six weapon slots. Four different things can happen to a
 * slot and the branch structure keeps them strictly exclusive.
 *
 * ## Kind 2 counts up and may blend; kind 3 counts down toward deactivation
 *
 * Kind 2 increments `+0x470`, calls the big slot updater, and -- only when the moby's
 * `+0x60` bit 1 is clear, its `+0x43` is zero, and its class's `+0x0c` is at least 2
 * -- blends the moby to sequence 1 over 2 frames. Three conditions to start one
 * animation.
 *
 * Kind 3 increments `+0x46b` instead, and deactivates the slot when the moby's bit 1
 * *is* set, or the slot is 1, or the slot is 0. So the same bit means "keep going" in
 * one kind and "stop" in the other.
 *
 * ## The vtable hook runs for every slot, after the kind-specific work
 *
 * `p->+0x14`'s `+0x3c` slot with `(p, slot)`. It is outside the kind test, so a slot
 * with no moby at all still does not reach it -- the `beqz $16` at the top skips the
 * whole body.
 *
 * ## First-person mode 2 plus local plus slot 0 plus weapon 10 breaks the loop early
 *
 * Four conditions and then the sweep **stops**, leaving slots 1..5 untouched for that
 * frame. Every other path continues. That is the only early termination and it is
 * spelled as four separate branches, so it reads like four independent guards until
 * the fall-through target is traced.
 *
 * ## The 254/253 sentinels gate the moby's own callback
 *
 * Third appearance of the pair. Here they sit between the loop and a `jalr` on
 * `moby->+0x64`, so a moby mid-deletion never gets its per-slot callback.
 */
void playerUpdateWeaponMobySlots_Metropolis(unsigned char *p)
{
    int slot;

    for (slot = 0; slot < WEAPON_SLOTS; slot++) {
        unsigned char *s = p + slot * SLOT_STRIDE;
        unsigned char *moby = *(unsigned char **)(s + P_SLOT_MOBY_A);
        void (*hook)(unsigned char *, int);

        if (moby == 0) {
            continue;
        }

        if (*(int *)(s + P_SLOT_KIND) == 2) {
            *(int *)(s + 0x0470) += 1;
            playerUpdateWeaponSlotInputAndMobyState_Metropolis(p, slot);

            if ((moby[0x60] & 2) == 0 && moby[0x43] == 0
                && (*(const unsigned char *const *)(moby + 0x24))[0x0C] >= 2) {
                mobyAnimBlendToSequence_Metropolis(moby, 1, 0, 2);
            }
        } else if (*(int *)(s + P_SLOT_KIND) == 3) {
            s[0x046B] = (unsigned char)(s[0x046B] + 1);
            if ((moby[0x60] & 2) != 0 || slot == 1 || slot == 0) {
                playerDeactivateWeaponMobySlot_Metropolis(p, slot, g_obfSalt + 2);
            }
        }

        hook = *(void (**)(unsigned char *, int))(
            *(unsigned char **)(p + 0x14) + 0x3C);
        hook(p, slot);

        if (*(int *)(p + P_FP_MODE) == 2 && p[P_IS_LOCAL] != 0 && slot == 0
            && *(int *)(p + P_SLOT_WEAPON_ID) == 10) {
            if (moby != 0 && moby[0x20] != 254 && moby[0x20] != 253
                && slot != 5) {
                void (*cb)(unsigned char *) =
                    *(void (**)(unsigned char *))(moby + 0x64);

                if (cb != 0) {
                    cb(moby);
                    continue;
                }
            }
            playerUpdateWeaponSlotInputAndMobyState_Metropolis(p, slot);
            return;
        }
    }
}
