/* Movement transition latches and weapon effect anim layer update (Task 13,
 * semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void memClearBlock16_Metropolis(void *dst, int bytes);
extern int playerGetWeaponEffectAnimLayerFlags_Metropolis(unsigned char *p,
                                                          int index, int seq);
extern void playerEnsureWeaponEffectAnimLayer_Metropolis(unsigned char *p,
                                                         int index, int wide,
                                                         int seq, int frame,
                                                         int blend);
extern int mobyResolveAnimSeqIdOrCurrent_Metropolis(unsigned char *p, void *moby,
                                                    int seq);
extern void mobyDetachAndClearManipulatorSlot_Metropolis(void *moby, void **slot);
extern void mobyAnimLayerStartDirect_Metropolis(void *moby, void *layer, int seq,
                                                int flag, int frame, int extra);
extern void mobyAnimLayerAdvanceAndBuildPose_Metropolis(void *moby, void *layer);
extern int playerGetAnimAimPitchOverride_Metropolis(unsigned char *p, int seq,
                                                    float *out);
extern void dampFloatTowardTarget_Metropolis(float *cur, float target, float rate);

extern unsigned char g_obfStoreA[];   /* 0x3b6fe0 */
extern unsigned char g_obfStoreB[];   /* 0x3a1200 */
extern const int g_animFrameTable[];  /* 0x246270, indexed by -(+0x620) */
extern const unsigned char g_layerSeqTable[]; /* 0x246288 */

#define P_POS_Y         0x00A8
#define P_LATCH_BLOCK   0x0370   /* 16 bytes, cleared wholesale each frame */
#define P_LATCH_KEEP_H  0x0370
#define P_LATCH_KEEP_B  0x037B
#define P_LATCH_374     0x0374
#define P_LATCH_377     0x0377
#define P_LATCH_378     0x0378
#define P_LATCH_379     0x0379
#define P_LATCH_37A     0x037A
#define P_FALL_VEL      0x0148
#define P_GROUND_A      0x02C0
#define P_GROUND_B      0x02C4
#define P_GROUND_DELTA  0x02AC
#define P_STANCE_HI     0x02D8
#define P_STANCE_LO     0x02DC
#define P_LATCH_GATE    0x02D0
#define P_SHIELD_MARK   0x031A   /* store A, stride 255, step 3, divide */
#define P_MARKER_A      0x19E4
#define P_PROBE_SUPPR   0x1A18   /* store A, stride 255, step 3, divide */
#define P_JUMP_FLAG_B   0x1A09
#define P_REWARD_MASK   0x1A40   /* store B */

#define P_EFFECT_SLOTS  0x0740   /* four layer pointers: 0,1 here; 2,3 elsewhere */
#define P_ANIM_RATE     0x0614
#define P_RATE_ROW      0x0620
#define P_LAYER_PHASE   0x0754
#define P_POSE_ARENA    0x2D00   /* p + 11520, 1024 bytes per layer */
#define P_MOBY          0x2524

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

static unsigned int decodeDiv(const unsigned char *store, int stride,
                              const unsigned char *field)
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
        buf[i] = store[((row + step) & 7) * stride + marker + 1];
    }
    key = *(unsigned int *)&buf[0]
          ^ (unsigned int)(field - (const unsigned char *)0);
    value = *(unsigned int *)&buf[4] ^ key;
    hi = value >> 16;
    return hi / (((value ^ hi) << 16) + 1);
}

#define decodeA3(f) decodeDiv(g_obfStoreA, 255, (f))
#define decodeB3(f) decodeDiv(g_obfStoreB, 209, (f))

/* playerRefreshMovementTransitionLatches  478 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Clears the sixteen-byte latch block, re-derives which latch the *previous* frame's
 * state should set, and fires up to one state transition.
 *
 * ## Clear-then-restore, not selective clearing
 *
 * `memClearBlock16(p + 0x370, 16)` wipes the whole block, and `+0x370` (halfword) and
 * `+0x37b` (byte) are read *before* the call and written back *after*. So two fields
 * survive by being saved, not by being outside the range -- and `+0x370`'s saved value
 * is also the `prev` the entire rest of the function switches on.
 *
 * ## A FULL FORTY-INSTRUCTION DECODE WHOSE RESULT IS DISCARDED
 *
 * `+0x0e8..+0x15c` gathers `+0x19e4` into the stack buffer, XORs out the key, stores
 * both words back -- and the next instruction is `addiu $2, $0, -1`. `$v1` is never
 * read. The decode is reached only when `+0x2d0` is zero, and nothing downstream depends
 * on it.
 *
 * Third and largest "computed and discarded" instance in this cluster, after the dead
 * `slti`s in `playerWhoHitMe` and the unstored address in `playerSoundTickPatternGroup`.
 * Forty instructions that must be reproduced.
 *
 * ## The latch table is keyed on the *previous* state, and two ids share a latch
 *
 * | prev | sets |
 * |---|---|
 * | 0 | `+0x374` |
 * | 8 | `+0x378` |
 * | 11 | `+0x379` |
 * | 12 | `+0x378` |
 * | 13 | `+0x37a` |
 * | 14 | `+0x374` |
 *
 * 0 and 14 share `+0x374`; 8 and 12 share `+0x378`. Each is a separate `bne`/`sb` pair,
 * so the sharing is in the destination, not the control flow.
 *
 * ## Two near-identical ground tests differing in one offset and one outcome
 *
 * Both compute `|ground - (Y + 0.25)| < 1.0 && ground - Y > 0 && +0x148 >= 0` and then
 * require `+0x19e4` to decode to 0x7d. The first reads `+0x2c0` and transitions to
 * **126** (or 118 if 126 is refused); the second reads `+0x2c4` and transitions to
 * **122** with no fallback.
 *
 * The 0.25 is added to Y and then subtracted, so the test is "the ground is within 1.0
 * of a point a quarter unit above the feet" -- not a symmetric window about Y.
 *
 * ## The 126 transition asks permission first
 *
 * `vtable+0x4c(p, 126)` gates it; a refusal falls to an *unconditional* transition to
 * 118 with different flags (0,0,0 rather than 1,0,1). So the fallback is not the same
 * call with a different id.
 */
void playerRefreshMovementTransitionLatches_Metropolis(unsigned char *p)
{
    int prev;
    unsigned char keep;
    int (*permit)(unsigned char *, int);
    int (*transition)(unsigned char *, int, int, int, int);

    prev = *(short *)(p + P_LATCH_KEEP_H);
    keep = p[P_LATCH_KEEP_B];
    memClearBlock16_Metropolis(p + P_LATCH_BLOCK, 16);
    p[P_LATCH_KEEP_B] = keep;
    *(short *)(p + P_LATCH_KEEP_H) = (short)prev;
    p[P_JUMP_FLAG_B] = 0;
    *(short *)(p + P_STANCE_HI) = 0;

    if ((unsigned char)decodeA3(p + P_PROBE_SUPPR) != 0) {
        return;
    }

    if (*(int *)(p + P_LATCH_GATE) == 0) {
        (void)decodeA5(p + P_MARKER_A);   /* computed, never read */
    }

    if (prev == -1) {
        return;
    }

    if (prev == 2 || prev == 10) {
        if ((unsigned short)decodeA3(p + P_SHIELD_MARK) == 0) {
            if (*(short *)(p + P_STANCE_LO) == 0
                || *(float *)(p + P_GROUND_DELTA) < 2.5f) {
                p[P_LATCH_377] = 1;
                if (((decodeB3(p + P_REWARD_MASK) >> 14) & 1) != 0) {
                    *(short *)(p + P_STANCE_HI) = 1;
                }
            }
        }
    }

    if (prev == 14) {
        p[P_LATCH_374] = 1;
    }
    if (prev == 0) {
        p[P_LATCH_374] = 1;
    }
    if (prev == 13) {
        p[P_LATCH_37A] = 1;
    }

    if (p[P_LATCH_37A] != 0 && decodeA5(p + P_MARKER_A) != 0x7E) {
        float y = *(float *)(p + P_POS_Y);
        float ground = *(float *)(p + P_GROUND_A);

        if (fabsf(ground - (y + 0.25f)) < 1.0f
            && ground - y > 0.0f
            && !(*(float *)(p + P_FALL_VEL) < 0.0f)
            && decodeA5(p + P_MARKER_A) == 0x7D) {

            permit = *(int (**)(unsigned char *, int))(
                *(unsigned char **)(p + 0x14) + 76);
            transition = *(int (**)(unsigned char *, int, int, int, int))(
                *(unsigned char **)(p + 0x14) + 52);

            if (permit(p, 126)) {
                transition(p, 126, 1, 0, 1);
            } else {
                transition(p, 118, 0, 0, 0);
            }
            return;
        }
    }

    if (prev == 11) {
        p[P_LATCH_379] = 1;
    }
    if (prev == 8) {
        p[P_LATCH_378] = 1;
    }
    if (prev == 12) {
        p[P_LATCH_378] = 1;
    }

    if (p[P_LATCH_379] == 0) {
        return;
    }
    if (decodeA5(p + P_MARKER_A) == 0x7A) {
        return;
    }
    if (decodeA5(p + P_MARKER_A) == 0x76) {
        return;
    }

    {
        float y = *(float *)(p + P_POS_Y);
        float ground = *(float *)(p + P_GROUND_B);

        if (!(fabsf(ground - (y + 0.25f)) < 1.0f)) {
            return;
        }
        if (!(ground - y > 0.0f)) {
            return;
        }
        if (*(float *)(p + P_FALL_VEL) < 0.0f) {
            return;
        }
        if (decodeA5(p + P_MARKER_A) != 0x7D) {
            return;
        }
    }

    transition = *(int (**)(unsigned char *, int, int, int, int))(
        *(unsigned char **)(p + 0x14) + 52);
    transition(p, 122, 1, 0, 1);
}

/* playerUpdateWeaponEffectAnimLayers  466 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the tail's per-joint fixup loop is reconstructed structurally -- the
 *            two copies differ only in registers and both are reproduced
 *
 * Advances the two primary weapon effect layers: fades and detaches dead ones, creates
 * missing ones, restarts sequences, and rebuilds each layer's pose.
 *
 * ## The layer array has FOUR entries, not two
 *
 * This function walks `p + 0x740 + i*4` for `i` in 0..1, and reads `p + 0x748 + i*4`
 * alongside -- which is entries **2 and 3** of the same array.
 * `playerBeginWeaponSwitch` and `playerUpdatePendingWeaponEffectLayers` manage 2 and 3;
 * this one manages 0 and 1 and consults the other pair.
 *
 * That reconciles the two base addresses seen in earlier batches: they are one array,
 * indexed from different halves.
 *
 * ## The frame count comes from a table or a reciprocal
 *
 * `+0x620 >= 0` takes `g_animFrameTable[+0x620 * 4]`; otherwise `(int)(1.0f / +0x614)`.
 * The same pair appears **four times** in this function, identical each time, with the
 * sign test written out in full. Sixteen instructions x4.
 *
 * ## The fade-out damp targets zero and its result is compared exactly
 *
 * `dampFloatTowardTarget(layer + 8, 0.0f, 0.1f)` and then `== 0.0f` detaches. Same exact
 * float compare as `playerUpdatePendingWeaponEffectLayers`, and the same field -- so both
 * halves of the array use the identical retirement rule.
 *
 * ## `+0x40` of the layer is filled from a two-level table
 *
 * `g_layerSeqTable[i*4]` indexes `0x26f7d0`, whose byte indexes `0x26e600` as words. Two
 * dependent loads before the store, and only when `+0x18` of the layer is still zero.
 *
 * ## The per-joint fixup writes 1 or 0 by a range test on a *different* array
 *
 * For each of two joints: `layer->+0x22+j < 23` and the bit-6 flag set writes 1 into
 * `layer->+0x06+j`; a value of 255 writes 0; anything else leaves it. The pose pointer
 * `layer->+0x38+j*4` is set to `p + 0x2d00 + i*2048 + j*1024` regardless.
 *
 * The `< 23` and `== 255` tests are on the *source* byte and the writes are to a
 * different field, so the loop is not a clamp.
 *
 * ## Two copies of the tail, differing only in register allocation
 *
 * `+0x4bc..+0x538` and `+0x678..+0x6f4` are the same eight-instruction setup and
 * seven-instruction loop. The compiler duplicated the block rather than branching to it,
 * so both must be reproduced.
 */
void playerUpdateWeaponEffectAnimLayers_Metropolis(unsigned char *p)
{
    void **slots = (void **)(p + P_EFFECT_SLOTS);
    unsigned char *layer;
    unsigned char *moby;
    int flags;
    int wide;
    int seq;
    int frames;
    int changed;
    int created;
    int i;
    int j;

    for (i = 0; i < 2; i++) {
        moby = *(unsigned char **)(p + P_MOBY);
        created = 0;
        flags = playerGetWeaponEffectAnimLayerFlags_Metropolis(p, i, moby[67]);
        wide = (flags & 0x40) != 0;

        layer = (unsigned char *)slots[i];
        if (layer != 0 && *(int *)(layer + 52) != 0) {
            dampFloatTowardTarget_Metropolis((float *)(layer + 8), 0.0f, 0.1f);
            if (*(float *)(layer + 8) == 0.0f) {
                mobyDetachAndClearManipulatorSlot_Metropolis(
                    *(void **)(p + P_MOBY), &slots[i]);
            }
            continue;
        }

        if (flags == 0 && slots[i] == 0) {
            continue;
        }

        created = 1;
        if ((flags & 0x20) != 0) {
            playerEnsureWeaponEffectAnimLayer_Metropolis(p, i, wide, 0, 0, 15);
            continue;
        }

        moby = *(unsigned char **)(p + P_MOBY);
        seq = mobyResolveAnimSeqIdOrCurrent_Metropolis(p, moby, moby[67]);
        frames = (*(int *)(p + P_RATE_ROW) >= 0)
                     ? g_animFrameTable[*(int *)(p + P_RATE_ROW)]
                     : (int)(1.0f / *(float *)(p + P_ANIM_RATE));
        moby = *(unsigned char **)(p + P_MOBY);
        playerEnsureWeaponEffectAnimLayer_Metropolis(p, i, wide, seq, moby[65],
                                                     frames);

        layer = (unsigned char *)slots[i];
        if (layer == 0) {
            continue;
        }
        if (layer[50] != 0) {
            continue;
        }
        *(int *)(layer + 52) = 1;
        dampFloatTowardTarget_Metropolis((float *)(layer + 8), 0.0f, 0.15f);
        if (*(float *)(layer + 8) == 0.0f) {
            mobyDetachAndClearManipulatorSlot_Metropolis(
                *(void **)(p + P_MOBY), &slots[i]);
        }

        layer = (unsigned char *)slots[i];
        if (layer == 0) {
            continue;
        }

        if (wide && *(int *)(layer + 24) == 0) {
            *(int *)(layer + 24) = *(const int *)(
                (const unsigned char *)0x26e600
                + ((const unsigned char *)0x26f7d0)[g_layerSeqTable[i * 4]] * 4);
        }

        layer = (unsigned char *)slots[i];
        if (layer == 0) {
            continue;
        }

        moby = *(unsigned char **)(p + P_MOBY);
        changed = (moby[66] != moby[67]);

        if (slots[i + 2] != 0 && *(int *)(p + P_LAYER_PHASE) != 0
            && moby[67] == 43) {
            dampFloatTowardTarget_Metropolis((float *)(layer + 8), 0.0f, 0.15f);
            *(short *)(layer + 48) = 0;
        } else if (*(int *)(layer + 52) == 0) {
            dampFloatTowardTarget_Metropolis((float *)(layer + 8), 1.0f, 0.25f);
            *(short *)(layer + 48) = 0;
        }

        {
            float pitch = 0.0f;
            int override;

            moby = *(unsigned char **)(p + P_MOBY);
            override = playerGetAnimAimPitchOverride_Metropolis(p, moby[67],
                                                                &pitch);
            if (override == 0 && layer[50] != 0 && pitch != 0.0f) {
                *(float *)(p + 3396) = pitch;
                *(float *)(p + 3636) = 0.050000001f;
                *(float *)(p + 3640) = 0.30000001f;
                *(float *)(p + 3572) = pitch;
                *(float *)(p + 3460) = 0.050000001f;
                *(float *)(p + 3464) = 0.30000001f;
            }

            if (override == 0 && layer[50] == 0 && layer[35] != 0 && created) {
                moby = *(unsigned char **)(p + P_MOBY);
                mobyAnimLayerStartDirect_Metropolis(moby, layer, 0, 0, 15, 0);
                layer[51] = 0;
                layer[50] = 1;
            }
        }

        moby = *(unsigned char **)(p + P_MOBY);
        seq = mobyResolveAnimSeqIdOrCurrent_Metropolis(p, moby, moby[67]);

        if (layer[51] == 0) {
            layer[51] = 1;
            frames = (*(int *)(p + P_RATE_ROW) >= 0)
                         ? g_animFrameTable[*(int *)(p + P_RATE_ROW)]
                         : (int)(1.0f / *(float *)(p + P_ANIM_RATE));
            moby = *(unsigned char **)(p + P_MOBY);
            mobyAnimLayerStartDirect_Metropolis(moby, layer, moby[65], 0,
                                                frames, 0);
        } else if (layer[35] != seq && changed) {
            frames = (*(int *)(p + P_RATE_ROW) >= 0)
                         ? g_animFrameTable[*(int *)(p + P_RATE_ROW)]
                         : (int)(1.0f / *(float *)(p + P_ANIM_RATE));
            moby = *(unsigned char **)(p + P_MOBY);
            mobyAnimLayerStartDirect_Metropolis(moby, layer, moby[65], 0,
                                                frames, 0);
        } else if (!changed) {
            layer[50] = 0;
            *(int *)(layer + 52) = 1;
        }

        for (j = 0; j < 2; j++) {
            *(void **)(layer + 56 + j * 4) =
                (void *)(p + P_POSE_ARENA + i * 2048 + j * 1024);
            if (layer[34 + j] < 23 && wide) {
                layer[6 + j] = 1;
            } else if (layer[34 + j] == 255) {
                layer[6 + j] = 0;
            }
        }
        mobyAnimLayerAdvanceAndBuildPose_Metropolis(
            *(void **)(p + P_MOBY), layer);
    }
}
