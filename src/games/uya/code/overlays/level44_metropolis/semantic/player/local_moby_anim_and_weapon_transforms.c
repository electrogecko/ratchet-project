/* Local moby animation advance and weapon moby transform refresh (Task 13,
 * semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void playerClearPendingAnimFrameWindow_Metropolis(unsigned char *p);
extern void vaSoundMobyPlayFunc_Metropolis(int soundId, int flag, void *moby);
extern void soundStopHandle_Metropolis(int handle);
extern float mobyAnimGetScaledFrameTime_Metropolis(void *moby);
extern void mobyAnimTickMain_Metropolis(void *moby);
extern void mobyRefreshTransformBoundsAndGrid_Metropolis(void *moby);
extern int playerWeaponSlotHasWeaponId14Or15_Metropolis(unsigned char *p, int slot);
extern void matrixCopy3x3_Metropolis(float *dst, const float *src);
extern void matrixCopy3x3To4x4_Metropolis(float *dst, const float *src);
extern void matrixFromEuler3x3_Metropolis(float *dst, const float *euler);
extern void matrixExtractEulerLikeRotation_Metropolis(const float *m, float *out);
extern void playerBuildWeaponMobyAnimFrame_Metropolis(unsigned char *p,
                                                      const void *table,
                                                      void *dst, void *cls,
                                                      int flag, void *moby);
extern void playerRecordAndSmoothGadgetMobyRotation_Metropolis(unsigned char *p,
                                                               void *moby,
                                                               const float *pose,
                                                               int mode);
extern void mobyBuildJointWorldMatrix_Metropolis(void *moby, int joint,
                                                 float *out);
extern int playerHasWeaponUpgradeBit_Metropolis(unsigned char *p, int weaponId);
extern int playerGetEquippedWeaponSlot_Metropolis(unsigned char *p);

extern unsigned char g_weaponClasses[];  /* 0x3ba090, 128-byte entries */
extern const float g_animRateTable[];    /* 0x39d688, 100 floats per row */
extern float g_defaultAnimRate;          /* 0x2461b4 */
extern unsigned char g_soundHandles[];   /* 0x1fe160, 128 bytes per handle */
extern const void *g_weaponFrameTableA;  /* 0x39db58 */
extern const void *g_weaponFrameTableB;  /* 0x246280 */
extern const void *g_weaponFrameTableC;  /* 0x246298 */

#define P_ANIM_FLAGS    0x0618   /* bit 0 = frame advanced, bit 1 = looped */
#define P_ANIM_SCALE    0x0610
#define P_ANIM_RATE     0x0614
#define P_ANIM_CHANGED  0x061C
#define P_RATE_ROW      0x0620
#define P_RATE_COL      0x0624
#define P_QUEUE_FRAME_A 0x0630
#define P_QUEUE_FRAME_B 0x0634
#define P_QUEUE_RESET   0x0638
#define P_ANIM_TIME     0x0628
#define P_ANIM_DELTA    0x062C
#define P_MOBY          0x2524

#define P_GADGET_A      0x3D00
#define P_GADGET_B      0x4100
#define P_GADGET_C      0x4200
#define P_SLOT_BASE     0x0430   /* 80-byte slots start at p + 1072 */
#define P_POSE_BASE     0x0640   /* p + 1600 */
#define P_POSE_SRC      0x0670   /* p + 1648 */
#define P_ATTACHED      0x046A
#define P_SWAY_MODE     0x0474
#define P_WEAPON_ID     0x0478
#define P_GADGET_MTX    0x1380
#define P_GADGET_POS    0x13B0
#define P_GADGET_LATCH  0x1A0E
#define P_TRANSFORM_ON  0x24AC
#define P_CARRIED_FLAG  0x251C
#define P_VEHICLE       0x2528

/* playerUpdateLocalMobyAnimation  322 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Advances the player moby's animation frame, fires crossing triggers, manages the
 * looping sound handle, and reports whether a sequence transition is in progress.
 *
 * ## THIS IS WHERE `+0x61c` COMES FROM
 *
 * The last three instructions compute `p->+0x61c = (moby->+0x42 != moby->+0x43)` -- the
 * current sequence differs from the requested one. Every consumer in this cluster
 * (`playerUpdateTimedAnimationSounds`, the landing paths, the effect layers) gates on
 * that field, and it means **"a sequence transition is in progress"**, not "an animation
 * mode".
 *
 * Recorded because the name it carried until now was a guess from consumers alone.
 *
 * ## The frame rate has two sources, one of them a table
 *
 * Sequences equal -> `t += +0x610 * +0x614`. Sequences differ and `+0x620 >= 0` -> `t`
 * is *replaced* from `g_animRateTable[+0x620 * 100 + +0x624]` with `+0x624` advancing.
 * Otherwise `t += +0x614`. Three different updates to one accumulator, chosen by a
 * comparison and a sign test.
 *
 * ## Two snap windows, and the second is a fall-through branch-likely
 *
 * `[0.99, 1.01] -> 1.0` and `(-0.01, 0.01) -> 0`. The zero snap's `bc1tl` targets its own
 * fall-through, so the `sw $0` in the delay slot is the entire effect. Eighth sighting of
 * that idiom.
 *
 * ## The advance loop rescales `t` between frames
 *
 * Each iteration does `t -= 1.0`, `t /= oldRate`, loads the new rate from
 * `moby->+0x58`, then `t *= newRate`. So a frame with a different duration does not lose
 * the fractional remainder -- it is converted. Dropping the divide silently changes
 * playback speed at every rate change.
 *
 * ## Triggers fire on crossing, in sixteenths of a frame
 *
 * `from = oldFrame * 16 + (int)(oldT * 16)` and `to = newFrame * 16 + (int)(newT * 16)`;
 * a trigger at `pos` fires when `from < pos && to >= pos`. So the resolution is 1/16 of
 * a frame and a trigger exactly at `from` does not re-fire.
 *
 * ## Trigger ids 37..39 are silenced unless the oClass is 0x171c
 *
 * `movn $4, $0, oClass ^ 0x171c` -- the id is zeroed rather than the call being skipped,
 * so `vaSoundMobyPlayFunc(0, 0, moby)` still runs. A reconstruction that skips the call
 * removes a real invocation.
 *
 * ## Sequence 40 breaks the trigger scan entirely
 *
 * When current and requested are both 40, the loop exits rather than continuing -- one
 * `beql` against a register holding 40 that was loaded eight instructions earlier for
 * this single comparison.
 *
 * ## The sound handle is cleared two different ways
 *
 * If the handle's owner slot no longer points at this moby, the byte is set to 255
 * directly. If it does but the sound id has changed, `soundStopHandle` runs first. Two
 * paths to 255, and only one of them stops anything.
 */
void playerUpdateLocalMobyAnimation_Metropolis(unsigned char *p)
{
    unsigned char *moby = *(unsigned char **)(p + P_MOBY);
    unsigned char *seq;
    unsigned char *trigger;
    float oldTime;
    float time;
    float delta;
    int oldFrame;
    int sameSeq;
    int from;
    int to;
    int i;

    *(int *)(p + P_ANIM_FLAGS) &= ~3;

    oldFrame = moby[64];
    oldTime = *(float *)(moby + 68);
    sameSeq = (moby[66] == moby[67]);

    if (sameSeq) {
        *(float *)(moby + 68) =
            oldTime + *(float *)(p + P_ANIM_SCALE) * *(float *)(p + P_ANIM_RATE);
    } else if (*(int *)(p + P_RATE_ROW) >= 0) {
        *(float *)(moby + 68) =
            g_animRateTable[*(int *)(p + P_RATE_ROW) * 100
                            + *(int *)(p + P_RATE_COL)];
        *(int *)(p + P_RATE_COL) = *(int *)(p + P_RATE_COL) + 1;
    } else {
        *(float *)(moby + 68) = oldTime + *(float *)(p + P_ANIM_RATE);
    }

    if (*(float *)(moby + 68) > 0.99000001f
        && *(float *)(moby + 68) < 1.00999999f) {
        *(float *)(moby + 68) = 1.0f;
    }
    if (*(float *)(moby + 68) > -0.0099999998f
        && *(float *)(moby + 68) < 0.0099999998f) {
        *(int *)(moby + 68) = 0;
    }

    time = *(float *)(moby + 68);
    delta = time - oldTime;

    while (time >= 1.0f) {
        if (moby[66] != moby[67]) {
            moby[66] = moby[67];
            seq = *(unsigned char **)(*(unsigned char **)(moby + 36)
                                      + moby[67] * 4 + 72);
            moby[110] = seq[18];
        }
        *(int *)(p + P_RATE_ROW) = -1;
        *(int *)(p + P_ANIM_FLAGS) |= 1;

        moby[64] = moby[65];
        *(int *)(moby + 88) = *(int *)(moby + 92);
        moby[65] = moby[65] + 1;

        if (*(int *)(p + P_QUEUE_RESET) != 0) {
            *(int *)(p + P_QUEUE_RESET) = 0;
            *(float *)(p + P_ANIM_RATE) = g_defaultAnimRate;
            *(float *)(moby + 68) = 0.0f;
            moby[65] = p[P_QUEUE_FRAME_B];
            *(int *)(moby + 92) = *(int *)(
                *(unsigned char **)(*(unsigned char **)(moby + 36)
                                    + moby[67] * 4 + 72)
                + p[P_QUEUE_FRAME_B] * 4 + 28);
            playerClearPendingAnimFrameWindow_Metropolis(p);
            break;
        }

        if (*(int *)(p + P_QUEUE_FRAME_A) != -1
            && (int)moby[65] > *(int *)(p + P_QUEUE_FRAME_B)) {
            *(float *)(p + P_ANIM_RATE) = 0.33333334f;
            *(int *)(moby + 68) = 0;
            moby[65] = p[P_QUEUE_FRAME_A];
            *(int *)(moby + 92) = *(int *)(
                *(unsigned char **)(*(unsigned char **)(moby + 36)
                                    + moby[67] * 4 + 72)
                + p[P_QUEUE_FRAME_A] * 4 + 28);
        } else {
            seq = *(unsigned char **)(*(unsigned char **)(moby + 36)
                                      + moby[67] * 4 + 72);
            if (moby[65] >= seq[16]) {
                moby[65] = 0;
                *(int *)(p + P_ANIM_FLAGS) |= 2;
            }
            *(int *)(moby + 92) = *(int *)(
                *(unsigned char **)(*(unsigned char **)(moby + 36)
                                    + moby[67] * 4 + 72)
                + moby[65] * 4 + 28);
        }

        time = *(float *)(moby + 68) - 1.0f;
        time = time / *(float *)(p + P_ANIM_RATE);
        *(float *)(p + P_ANIM_RATE) = *(const float *)*(int *)(moby + 88);
        time = time * *(float *)(p + P_ANIM_RATE);
        *(float *)(moby + 68) = time;
    }

    if (sameSeq && moby[110] != 0) {
        seq = *(unsigned char **)(*(unsigned char **)(moby + 36)
                                  + moby[66] * 4 + 72);
        from = oldFrame * 16 + (int)(oldTime * 16.0f);
        to = moby[64] * 16 + (int)(time * 16.0f);
        trigger = seq + seq[16] * 4 + 28;

        for (i = 0; i < seq[18]; i++, trigger += 4) {
            int word = *(int *)trigger;
            int pos = word >> 16;
            int id;

            if (from >= pos || to < pos) {
                continue;
            }
            if (moby[66] == moby[67] && moby[66] == 40) {
                break;
            }
            id = word & 0xFFFF;
            if ((unsigned int)(id - 37) < 3
                && *(short *)(moby + 170) != 0x171C) {
                id = 0;
            }
            vaSoundMobyPlayFunc_Metropolis(id, 0, moby);
            break;
        }
    }

    if (moby[109] != 255) {
        unsigned char *slot = g_soundHandles + moby[109] * 128;

        if (*(unsigned char **)(slot + 220) != moby) {
            moby[109] = 255;
        } else if (*(short *)(slot + 202) != moby[108]) {
            soundStopHandle_Metropolis(moby[109]);
            moby[109] = 255;
        }
    } else if (moby[108] != 255) {
        vaSoundMobyPlayFunc_Metropolis(moby[108], 4, moby);
        moby[109] = (unsigned char)moby[108];
    }

    oldTime = *(float *)(p + P_ANIM_TIME);
    time = mobyAnimGetScaledFrameTime_Metropolis(moby);
    if (time >= oldTime) {
        *(float *)(p + P_ANIM_TIME) = time;
        *(float *)(p + P_ANIM_DELTA) = time - oldTime;
    } else {
        *(float *)(p + P_ANIM_DELTA) = delta;
    }

    *(int *)(p + P_ANIM_CHANGED) = (moby[66] != moby[67]);
}

/* playerUpdateWeaponMobyTransforms  318 instructions
 * contract : (unsigned char *p, void *mobyOverride) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Places up to six weapon slots' two mobies each: pose, rotation, flags, and the
 * per-slot gadget matrices.
 *
 * ## Six outer slots, two inner mobies, and the inner loop repeats for only three slots
 *
 * `+0x450` and `+0x454` of each 80-byte slot. The second inner pass runs when the slot
 * index is 1, 3 or 4 -- three explicit `beq`s against a register, no range test. Every
 * other slot does one pass.
 *
 * ## A `blez` that can never fire
 *
 * `blez $30` at `+0x494` tests the *incremented* inner index, which is at least 1 by
 * construction. Four bytes that never branch. Same class of artefact as the dead `slti`s
 * in `playerWhoHitMe` -- keep it.
 *
 * ## Three frame tables and three destinations, selected by two independent conditions
 *
 * `0x39db58 -> +0x3d00`, `0x246280 -> +0x4100`, `0x246298 -> +0x4200`. The first is
 * chosen by the weapon being 6 or 12, the other two by the inner index. All three call
 * `playerBuildWeaponMobyAnimFrame` with identical shapes, and each writes its own
 * destination into **both** `moby->+0x58` and `+0x5c`.
 *
 * ## `+0x0c` gets 1800 added for exactly two sequences
 *
 * `moby->+0x42` of 64 or 65 -- an `addiu -64; sltiu 2` range test -- adds 1800.0 to the
 * weapon moby's `+0x0c`. A large constant with no companion, applied to two adjacent
 * sequence ids.
 *
 * ## The carried-flag path builds a rotation from a bare -pi/2
 *
 * When `+0x251c` is set and `+0x2528` is not, a zero quadword gets `-1.5707964` added
 * into its second word and is run through `matrixFromEuler3x3`. So the flag's transform
 * is a fixed quarter turn about one axis, assembled rather than loaded.
 *
 * ## The gadget latch needs a slot that is neither 10, 11 nor -1
 *
 * `playerGetEquippedWeaponSlot` in `[10, 12)` or `== -1` skips `+0x1a0e`. Two separate
 * tests because -1 is not adjacent to the range.
 *
 * ## Only slot 0 publishes the gadget matrix
 *
 * `+0x1380` (3x3 to 4x4) and `+0x13b0` (position quadword) are written under
 * `slotIndex == 0`. The other five slots compute the same transforms and discard them.
 */
void playerUpdateWeaponMobyTransforms_Metropolis(unsigned char *p,
                                                 void *mobyOverride)
{
    unsigned char *slot;
    unsigned char *wm;
    unsigned char *entry;
    unsigned char *ref = mobyOverride ? (unsigned char *)mobyOverride
                                      : *(unsigned char **)(p + P_MOBY);
    float scratch[16];
    int poseIndex;
    int useAlt;
    int isGadget;
    int slotIndex;
    int inner;

    for (slotIndex = 0; slotIndex < 6; slotIndex++) {
        slot = p + slotIndex * 80;

        for (inner = 0; inner < 2; inner++) {
            wm = (inner == 1) ? *(unsigned char **)(slot + 1108)
                              : *(unsigned char **)(slot + 1104);
            if (wm == 0) {
                break;
            }

            *(long long *)(wm + 56) =
                *(long long *)(*(unsigned char **)(p + P_MOBY) + 56);

            poseIndex = slotIndex ? (inner + 1) : 0;

            if (slot[1130] != 0) {
                *(long long *)(slot + 1072) =
                    *(long long *)(p + P_POSE_SRC + poseIndex * 64);
                *(long long *)(slot + 1080) =
                    *(long long *)(p + P_POSE_SRC + poseIndex * 64 + 8);
                matrixExtractEulerLikeRotation_Metropolis(
                    (const float *)(p + P_POSE_BASE + poseIndex * 64),
                    (float *)(slot + 1088));
                mobyAnimTickMain_Metropolis(wm);
                mobyRefreshTransformBoundsAndGrid_Metropolis(wm);
                *(unsigned short *)(wm + 52) &= 0xFEFB;
                goto next_inner;
            }

            *(long long *)(wm + 16) =
                *(long long *)(p + P_POSE_SRC + poseIndex * 64);
            *(long long *)(wm + 24) =
                *(long long *)(p + P_POSE_SRC + poseIndex * 64 + 8);

            if (*(int *)(p + P_TRANSFORM_ON) != 0) {
                int weapon = *(int *)(slot + 1144);

                entry = g_weaponClasses + weapon * 128;
                if (playerHasWeaponUpgradeBit_Metropolis(p, weapon)) {
                    entry = g_weaponClasses + *(signed char *)(entry + 33) * 128;
                }
                if (*(signed char *)(entry + 11) != 0) {
                    mobyAnimTickMain_Metropolis(wm);
                    if (*(int *)(p + P_TRANSFORM_ON) != 0 && slotIndex == 0) {
                        playerRecordAndSmoothGadgetMobyRotation_Metropolis(
                            p, wm, (const float *)(p + P_POSE_BASE
                                                   + poseIndex * 64), 1);
                    } else {
                        matrixExtractEulerLikeRotation_Metropolis(
                            (const float *)(p + P_POSE_BASE + poseIndex * 64),
                            (float *)(wm + 240));
                    }
                    mobyRefreshTransformBoundsAndGrid_Metropolis(wm);
                    *(unsigned short *)(wm + 52) |= 6;
                    goto after_transform;
                }
            }

            isGadget = 0;
            if (slotIndex == 0) {
                int weapon = (*(int *)(p + P_SWAY_MODE) == 2)
                                 ? *(int *)(p + P_WEAPON_ID) : -1;
                isGadget = (weapon == 6 || weapon == 12);
            }

            useAlt = playerWeaponSlotHasWeaponId14Or15_Metropolis(p, slotIndex);
            *(unsigned short *)(wm + 52) |= 0x106;

            if (!isGadget) {
                if (!useAlt) {
                    mobyAnimTickMain_Metropolis(wm);
                }
                matrixCopy3x3_Metropolis(
                    (float *)(wm + 192),
                    (const float *)(p + P_POSE_BASE + poseIndex * 64));
                mobyRefreshTransformBoundsAndGrid_Metropolis(wm);

                if ((unsigned int)((*(unsigned char **)(p + P_MOBY))[66] - 64)
                    < 2) {
                    *(float *)(wm + 12) += 1800.0f;
                }
            }

            if (isGadget) {
                playerBuildWeaponMobyAnimFrame_Metropolis(
                    p, &g_weaponFrameTableA, (void *)(p + P_GADGET_A),
                    *(void **)(wm + 36), 0, ref);
                *(int *)(wm + 68) = 0;
                *(void **)(wm + 88) = (void *)(p + P_GADGET_A);
                *(void **)(wm + 92) = (void *)(p + P_GADGET_A);
                *(int *)(wm + 64) = 0;
            } else if (useAlt) {
                if (inner == 0) {
                    playerBuildWeaponMobyAnimFrame_Metropolis(
                        p, &g_weaponFrameTableB, (void *)(p + P_GADGET_B),
                        *(void **)(wm + 36), 0, ref);
                    *(void **)(wm + 88) = (void *)(p + P_GADGET_B);
                    *(void **)(wm + 92) = (void *)(p + P_GADGET_B);
                } else {
                    playerBuildWeaponMobyAnimFrame_Metropolis(
                        p, &g_weaponFrameTableC, (void *)(p + P_GADGET_C),
                        *(void **)(wm + 36), 0, ref);
                    *(void **)(wm + 88) = (void *)(p + P_GADGET_C);
                    *(void **)(wm + 92) = (void *)(p + P_GADGET_C);
                }
                *(int *)(wm + 68) = 0;
                *(int *)(wm + 64) = 0;
            }

        after_transform:
            if (*(unsigned char **)(p + P_CARRIED_FLAG) != 0) {
                unsigned char *flag = *(unsigned char **)(p + P_CARRIED_FLAG);

                if (*(int *)(p + P_VEHICLE) != 0) {
                    scratch[0] = 0.0f;
                    scratch[1] = -1.5707964f;
                    scratch[2] = 0.0f;
                    scratch[3] = 0.0f;
                    matrixFromEuler3x3_Metropolis((float *)(flag + 192), scratch);
                    *(long long *)(flag + 16) = *(long long *)(p + 0x00A0);
                    *(long long *)(flag + 24) = *(long long *)(p + 0x00A8);
                } else {
                    int weapon = (*(int *)(slot + 1140) == 2)
                                     ? *(int *)(slot + 1144) : -1;

                    if (weapon == 10) {
                        *(long long *)(flag + 16) =
                            *(long long *)(p + P_POSE_SRC + poseIndex * 64);
                        *(long long *)(flag + 24) =
                            *(long long *)(p + P_POSE_SRC + poseIndex * 64 + 8);
                        matrixCopy3x3_Metropolis(
                            (float *)(flag + 192),
                            (const float *)(p + P_POSE_BASE + poseIndex * 64));
                        *(unsigned short *)(wm + 52) |= 1;
                    } else if (weapon == 11) {
                        entry = g_weaponClasses + 10 * 128;
                        if (playerHasWeaponUpgradeBit_Metropolis(p, 10)) {
                            entry = g_weaponClasses
                                    + *(signed char *)(entry + 33) * 128;
                        }
                        mobyBuildJointWorldMatrix_Metropolis(
                            *(void **)(p + P_MOBY),
                            *(signed char *)(entry + 10), scratch);
                        *(long long *)(flag + 16) = *(long long *)&scratch[12];
                        *(long long *)(flag + 24) = *(long long *)&scratch[14];
                        matrixCopy3x3_Metropolis((float *)(flag + 192), scratch);
                    }
                }

                {
                    int equipped = playerGetEquippedWeaponSlot_Metropolis(p);

                    if ((unsigned int)(equipped - 10) >= 2 && equipped != -1) {
                        p[P_GADGET_LATCH] = 1;
                    }
                }
            }

            if (slotIndex == 0) {
                matrixCopy3x3To4x4_Metropolis((float *)(p + P_GADGET_MTX),
                                              (const float *)(wm + 192));
                *(long long *)(p + P_GADGET_POS) = *(long long *)(wm + 16);
                *(long long *)(p + P_GADGET_POS + 8) = *(long long *)(wm + 24);
            }

        next_inner:
            if (inner + 1 >= 2) {
                break;
            }
            if (slotIndex != 1 && slotIndex != 3 && slotIndex != 4) {
                break;
            }
        }
    }
}
