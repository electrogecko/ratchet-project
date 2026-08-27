/* Local player per-frame driver (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern float vecDistanceSquared_Metropolis(const float *a, const float *b);
extern void playerRecordPackedLookHistory_Metropolis(unsigned char *p);
extern void playerNormalizeStateMovementVector_Metropolis(unsigned char *p);
extern void playerUpdateLocalMobyAnimation_Metropolis(unsigned char *p);
extern void uiShowPopupMessage_Metropolis(int id, int a, int b, void *ctx, int c,
                                          int d, int e);
extern void playerUpdatePostAnimationMovement_Metropolis(unsigned char *p);
extern void playerRefreshMovementTransitionLatches_Metropolis(unsigned char *p);
extern void playerValidateMovementCandidate_Metropolis(unsigned char *p,
                                                       float *pos, float *tilt,
                                                       void *scratch);
extern void playerDispatchNearbySwingshotOrbStateEvent_Metropolis(
    unsigned char *p);
extern void playerRefreshNearestSwingshotOrbTarget_Metropolis(unsigned char *p,
                                                              int mode);
extern void playerUpdateStateAndWeaponDispatch_Metropolis(unsigned char *p);
extern void playerPostStateDispatchNoop_Metropolis(unsigned char *p);
extern void playerUpdateDelayedHeroSounds_Metropolis(unsigned char *p);
extern void playerRefreshLateAimTweakers_Metropolis(unsigned char *p);
extern int playerCanUseControlAssist_Metropolis(unsigned char *p);
extern void playerUpdateWeaponAimTweakers_Metropolis(unsigned char *p);
extern void playerUpdateIdleWeaponSwayTweakers_Metropolis(unsigned char *p);
extern void playerUpdateAttachedMobyTargetTweakers_Metropolis(unsigned char *p);
extern void playerLateUpdateNoop_Metropolis(unsigned char *p);
extern void playerUpdateTweakers_Metropolis(unsigned char *p);
extern void playerUpdateWeaponEffectLayers_Metropolis(unsigned char *p);
extern void playerSyncLocalMobyPose_Metropolis(unsigned char *p);
extern void playerRefreshLocalMobyPoseCaches_Metropolis(unsigned char *p,
                                                        void *mobyOverride);
extern void playerUpdateLateStateFlagsAndAttachments_Metropolis(unsigned char *p);
extern void playerApplyPendingShieldAndSetMobyColor_Metropolis(unsigned char *p);
extern void playerSetAttachedMobyFlagBit0_Metropolis(unsigned char *p);
extern void playerClearAttachedMobyFlagBit0_Metropolis(unsigned char *p);
extern void playerUpdateAttachedMobyScaleKick_Metropolis(unsigned char *p);
extern void playerUpdateTimedAnimationSounds_Metropolis(unsigned char *p);
extern void playerUpdateFirstPersonModeAndAimPose_Metropolis(unsigned char *p);
extern void mobyApplyScreenEffectColor_Metropolis(void *moby);
extern void playerLocalFramePreVisualUpdateNoop_Metropolis(unsigned char *p);
extern void playerUpdateDrawnLocalMobyVisualState_Metropolis(unsigned char *p);
extern void playerSnapshotNetworkState_Metropolis(unsigned char *p);
extern int padMapMaskForControlScheme_Metropolis(int scheme, int playerIndex);
extern void *compressedPoseCopyPayload_Metropolis(void *src, void *dst);
extern void vecDecodePiScaledVector_Metropolis(const float *src, float *dst);
extern void memCopy_Metropolis(void *dst, const void *src, int bytes);
extern void netBroadcastPlayerEvent_base(unsigned int flags, void *conn, int dest,
                                         void *ctx, int bytes, const void *payload);

extern unsigned char g_obfStoreA[];   /* 0x3b6fe0 */
extern unsigned char g_netSession[];  /* 0x1a5e50 */
extern int g_matchClock;              /* 0x34f2a4 */
extern int g_stateEventTable[];       /* 0x3a18a0, 28 bytes per player */
extern void *g_frameEventContext;     /* 0x24074c */
extern int *g_playerCountPtr;         /* *(0x241298) */
extern int g_frameParity;             /* %gp_rel -28308 */
extern int g_poseTick;                /* %gp_rel -7652 */

#define PLAYER_BASE_LOCAL 0x2f77c0
#define PLAYER_STRIDE     17664

#define P_POSITION      0x00A0
#define P_TILT          0x00B0
#define P_MOVE_CAND     0x1540   /* p + 5440 */
#define P_GROUND_A      0x02A8
#define P_GROUND_DELTA  0x02AC
#define P_JUMP_BLOCK    0x0320
#define P_LATCH_PREV    0x0370
#define P_ANIM_BLOCK_1  0x19E2
#define P_ANIM_BLOCK_2  0x19E0
#define P_MARKER_A      0x19E4
#define P_MARKER_B      0x19E6
#define P_TARGET_MARK   0x0314   /* p + 788, store A step 3 divide */
#define P_WEAPON_ID     0x0478
#define P_ORB_VALID     0x15EE
#define P_DEATH_LATCH   0x1A13
#define P_AIM_LATCH     0x1A08
#define P_GADGET_LATCH  0x1A0E
#define P_AIM_GUARD     0x1A0B
#define P_EVENT_LATCH   0x1A0A
#define P_CARRIED_FLAG  0x251C
#define P_CAMERA_SLOT   0x24C9
#define P_TARGET_ENABLE 0x24FE
#define P_IDLE_BLOCK    0x2500
#define P_MOBY          0x2524
#define P_LINK          0x2530
#define P_PAD_BLOCK     0x2534
#define P_PLAYER_INDEX  0x2544
#define P_LAND_TIMER    0x2450
#define P_NET_RECORD    0x2558
#define P_VIEW_MOBY     0x0424
#define P_PREV_POSITION 0x2538   /* x,y,z -- written by the tail, read by the guard */
#define P_POSE_PHASE_N  0x254C
#define P_POSE_TICK     0x2550
#define P_POSE_SRC      0x430C   /* p + 17164 */
#define P_POSE_DST      0x431C   /* p + 17180 */
#define P_POSE_HDR      0x4324   /* p + 17188 */
#define P_POSE_HOLD     0x43EC   /* p + 17644 */
#define P_POSE_SEQ      0x43ED
#define P_POSE_COUNT    0x43EE
#define P_POSE_PHASE    0x43EF
#define P_LOOK_HIST     0x2378   /* p + 9080 */
#define P_LOOK_IDX      0x2398
#define P_LOOK_LEN      0x239C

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

/* playerUpdateLocalFrame  1164 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the pose-packet bit assembly at the tail is reconstructed from the
 *            `dli`/`dsll`/`and`/`or` sequence; the field boundaries are exact but the
 *            names are inferred from the widths
 *
 * The local player's per-frame driver. Roughly thirty subsystem calls in a fixed order,
 * gated by state decodes, followed by a compressed pose packet.
 *
 * ## THIS IS THE CALL ORDER THE WHOLE CLUSTER HANGS OFF
 *
 * Every function reconstructed in batches 1-55 that is called per frame appears here, in
 * this sequence:
 *
 *   look history, movement normalise, moby animation, post-animation movement,
 *   transition latches, movement candidate, orb dispatch, orb target,
 *   state/weapon dispatch, delayed sounds, late aim tweakers, aim tweakers,
 *   idle sway, attached-moby target, tweakers, weapon effect layers,
 *   local moby pose, pose caches, late state flags, shield/colour,
 *   attached-moby flag, scale kick, timed animation sounds, first-person pose,
 *   screen effect, drawn visual state, network snapshot.
 *
 * That ordering is the thing to preserve: several of the pairs found earlier only make
 * sense in it (the history roll before the idle blend, the pose caches after the pose
 * sync, the snapshot last).
 *
 * ## The teleport guard is a squared distance against 100.0
 *
 * `vecDistanceSquared(scratch, +0xa0) > 100.0` copies `+0x2538..` over `+0xa0` -- so a
 * position that moved more than 10 units in a frame is replaced wholesale, before any
 * subsystem runs.
 *
 * The source is `+0x2538`/`+0x253c`/`+0x2540`, written by this function's own tail. An
 * earlier pass read the base as `+0x253c`, one component late; corrected in batch 105.
 *
 * ## CORRECTION (batch 105): THE TAIL IS NOT A PLAYER SEARCH
 *
 * This file previously ended with a loop over the player table guarded by `*(0x241298)`.
 * **No such loop exists.** The real tail at `0x524370`-`0x524404` is:
 *
 *   - a `+0x19e6 == 0x90` test that copies a class word into the view moby's `+0x98`;
 *   - a counter at `+0x2550` incremented and compared against **121**, which on overflow
 *     drives a four-way state machine on `+0x254c` (1,4 -> 3; 3 -> 5; 2 -> 6; else 0);
 *   - the position at `+0xa0` copied into `+0x2538`, in the order x, z, y.
 *
 * The fabricated loop has been replaced. `0x241298` is not a player count -- it is the
 * view-camera index, confirmed by fourteen call sites that use it to index
 * `vaGAME_CAMERA_Metropolis` and to compare against a player's `+0x24c9` camera slot.
 *
 * ## A three-condition timeout raises a popup and forces state 2
 *
 * `session[368] == 0`, `pad->+0x12c >= 2`, `pad->+0x128 - 3000 > pad->+0x7d0`, and
 * `g_matchClock > 0 && g_matchClock + 25000 < pad->+0x128`. Then `pad->+0x1cc = 1`,
 * `+0x320 = 2`, two words of `g_stateEventTable[index]` are set to 5 and 2, and
 * `uiShowPopupMessage(6354, ...)` runs.
 *
 * Four independent clock comparisons for one popup, and the 3000/25000 constants are on
 * different fields.
 *
 * ## The orb refresh is gated by `+0x370 == -1` AND two float tests
 *
 * `+0x370` (the latch block's saved previous state) being -1 selects a 2.5 threshold;
 * otherwise 10.0. Then `+0x2a8 != 0` and `+0x2ac > threshold` and `+0x19e6 != 0x14` and
 * `+0x19e4 != 0x83` and weapon != 11 -- five gates before one call.
 *
 * ## `%gp_rel -28308 & 7 == +0x2544` -- another round-robin
 *
 * The whole tweaker block (aim, sway, attached-moby target, tweakers, effect layers,
 * pose sync, pose caches, late flags, shield) runs on **one frame in eight per player**,
 * same shape as `playerUpdateAttachedMobyTargetTweakers`'s internal scan (batch 45) but
 * at a coarser level. A player's visual state is therefore refreshed at 7.5 Hz.
 *
 * ## The pose packet is a 64-bit header assembled by masking
 *
 * Six `dli`/`dsll`/`ori` sequences build 48-bit masks (there is no 64-bit immediate), and
 * fields are cleared and OR'd in at bits 57, 59, 43 and 60. `+0x43ef` counts down from 5;
 * at zero the look vector is decoded, four bytes are copied, and the counter resets.
 *
 * ## The history rotate appears here too, verbatim
 *
 * The same `lq 384 -> sq 400`, `w356 -> w352`, `lq 368 -> sq 384`, `w364 - 245`,
 * `w364 = -1` sequence as `playerApplyReplicatedGuberState` (batch 29) -- including its
 * redundant duplicate store. Two copies of one idiom in two functions.
 */
void playerUpdateLocalFrame_Metropolis(unsigned char *p)
{
    unsigned char *pad;
    unsigned char *record;
    float scratch[4];
    float threshold;
    int refreshOrb;
    int i;

    scratch[0] = *(float *)(p + P_PREV_POSITION + 0);
    scratch[1] = *(float *)(p + P_PREV_POSITION + 4);
    scratch[2] = *(float *)(p + P_PREV_POSITION + 8);
    if (vecDistanceSquared_Metropolis(scratch, (const float *)(p + P_POSITION))
        > 100.0f) {
        *(long long *)(p + P_POSITION) = *(long long *)&scratch[0];
        *(long long *)(p + P_POSITION + 8) = *(long long *)&scratch[2];
    }

    playerRecordPackedLookHistory_Metropolis(p);
    playerNormalizeStateMovementVector_Metropolis(p);
    *(short *)(p + P_ANIM_BLOCK_1) = 0;
    *(short *)(p + P_ANIM_BLOCK_2) = 0;
    playerUpdateLocalMobyAnimation_Metropolis(p);

    pad = *(unsigned char **)(p + P_PAD_BLOCK);
    if (*(int *)(g_netSession + 368) == 0
        && *(int *)(pad + 300) >= 2
        && *(int *)(pad + 2000) < *(int *)(pad + 296) - 3000
        && g_matchClock > 0
        && g_matchClock + 25000 < *(int *)(pad + 296)) {

        *(int *)(pad + 460) = 1;
        *(short *)(p + P_JUMP_BLOCK) = 2;
        g_stateEventTable[*(int *)(p + P_PLAYER_INDEX) * 7] = 5;
        g_stateEventTable[*(int *)(p + P_PLAYER_INDEX) * 7 + 2] = 2;
        uiShowPopupMessage_Metropolis(6354, 2, 0, 0, 2, 5, 2);
    }

    (*(void (**)(unsigned char *))(*(unsigned char **)(p + 0x14) + 40))(p);
    playerUpdatePostAnimationMovement_Metropolis(p);
    playerRefreshMovementTransitionLatches_Metropolis(p);
    playerValidateMovementCandidate_Metropolis(p, (float *)(p + P_POSITION),
                                               (float *)(p + P_TILT),
                                               (void *)(p + P_MOVE_CAND));
    playerDispatchNearbySwingshotOrbStateEvent_Metropolis(p);

    threshold = (*(short *)(p + P_LATCH_PREV) == -1) ? 10.0f : 2.5f;
    refreshOrb = 1;
    if (*(float *)(p + P_GROUND_A) == 0.0f) {
        refreshOrb = 0;
    } else if (!(*(float *)(p + P_GROUND_DELTA) > threshold)) {
        refreshOrb = 0;
    } else if (decodeA5(p + P_MARKER_B) == 0x14) {
        refreshOrb = 0;
    } else if (decodeA5(p + P_MARKER_A) == 0x83) {
        refreshOrb = 0;
    }

    if (*(int *)(p + P_WEAPON_ID) != 11 && refreshOrb) {
        playerRefreshNearestSwingshotOrbTarget_Metropolis(p, refreshOrb);
    }

    if (*(int *)(p + P_WEAPON_ID) != 11 && refreshOrb
        && p[P_GADGET_LATCH] != 0
        && *(void **)(p + P_CARRIED_FLAG) != 0
        && p[P_AIM_GUARD] == 0
        && p[P_ORB_VALID] != 0) {
        p[P_DEATH_LATCH] = 1;
    }

    playerUpdateStateAndWeaponDispatch_Metropolis(p);
    playerPostStateDispatchNoop_Metropolis(p);
    playerUpdateDelayedHeroSounds_Metropolis(p);
    playerRefreshLateAimTweakers_Metropolis(p);

    if (p[P_AIM_LATCH] == 0 && !playerCanUseControlAssist_Metropolis(p)
        && decodeA5(p + P_MARKER_A) != 1
        && decodeA5(p + P_MARKER_A) != 0x1D
        && (g_frameParity & 7) == *(int *)(p + P_PLAYER_INDEX)) {

        playerUpdateWeaponAimTweakers_Metropolis(p);
        playerUpdateIdleWeaponSwayTweakers_Metropolis(p);
        playerUpdateAttachedMobyTargetTweakers_Metropolis(p);
        playerLateUpdateNoop_Metropolis(p);
        playerUpdateTweakers_Metropolis(p);
        playerUpdateWeaponEffectLayers_Metropolis(p);
        playerSyncLocalMobyPose_Metropolis(p);
        playerRefreshLocalMobyPoseCaches_Metropolis(p, 0);
        playerUpdateLateStateFlagsAndAttachments_Metropolis(p);
        playerApplyPendingShieldAndSetMobyColor_Metropolis(p);
    }

    {
        int assist = playerCanUseControlAssist_Metropolis(p);
        int want = 0;

        if (p[P_EVENT_LATCH] == 0) {
            if (assist == 2) {
                want = (decodeA5(p + P_MARKER_B) == 0x14);
            } else if (assist == 1) {
                want = (decodeA5(p + P_MARKER_A) == 1
                        || decodeA5(p + P_MARKER_A) == 0x1D
                        || p[P_TARGET_ENABLE] != 0
                        || p[P_IDLE_BLOCK] != 0);
            } else {
                want = ((unsigned short)decodeA3Div(p + P_TARGET_MARK) != 0);
            }
        }
        if (want) {
            playerSetAttachedMobyFlagBit0_Metropolis(p);
        } else {
            playerClearAttachedMobyFlagBit0_Metropolis(p);
        }
    }

    playerUpdateAttachedMobyScaleKick_Metropolis(p);
    playerUpdateTimedAnimationSounds_Metropolis(p);
    playerUpdateFirstPersonModeAndAimPose_Metropolis(p);
    mobyApplyScreenEffectColor_Metropolis(*(void **)(p + P_MOBY));
    playerLocalFramePreVisualUpdateNoop_Metropolis(p);
    playerUpdateDrawnLocalMobyVisualState_Metropolis(p);

    if (playerCanUseControlAssist_Metropolis(p)) {
        if (*(int *)(p + P_LAND_TIMER) != 4
            && *(int *)(p + P_LAND_TIMER) != 81) {
            *(int *)(p + P_LAND_TIMER) = 32;
        }
    } else if (*(int *)(p + P_LAND_TIMER) == 32) {
        *(int *)(p + P_LAND_TIMER) = 0;
    }

    playerSnapshotNetworkState_Metropolis(p);

    if (*(int *)(p + P_PLAYER_INDEX) == 0) {
        if (p[P_POSE_HOLD] < 5
            && (*(int *)(*(unsigned char **)(p + P_PAD_BLOCK) + 416)
                & padMapMaskForControlScheme_Metropolis(64, 0))) {
            if (p[P_POSE_HOLD] != 0) {
                p[P_POSE_HOLD] = p[P_POSE_HOLD] + 1;
            }
        } else if (p[P_POSE_HOLD] != 0) {
            p[P_POSE_HOLD] = p[P_POSE_HOLD] + 1;
        } else {
            unsigned char packet[64];
            long long header;
            void *cursor;
            int len;

            g_poseTick = (g_poseTick < 601) ? g_poseTick + 1 : 0;

            cursor = compressedPoseCopyPayload_Metropolis(p + P_POSE_SRC,
                                                          packet + 24);
            if (cursor != 0) {
                header = *(long long *)&packet[16];
                header &= 0xFDFFFFFFFFFFFFFFLL;
                header |= (long long)(p[P_CAMERA_SLOT] & 1) << 57;
                header &= 0xF3FFFFFFFFFFFFFFLL;

                if (decodeA5(p + P_MARKER_A) == 0x31) {
                    unsigned char *link = *(unsigned char **)(p + P_LINK);

                    if (link == 0 || link[635] == 0
                        || decodeA5(p + P_MARKER_A) != 0x31) {
                        header = (header & 0xF3FFFFFFFFFFFFFFLL)
                                 | 0x0400000000000000LL;
                        memCopy_Metropolis(packet, p + P_POSE_DST, 8);
                    }
                } else {
                    int idx = *(int *)(p + P_LOOK_IDX);
                    int len2 = *(int *)(p + P_LOOK_LEN);

                    for (i = 0; i < 4; i++) {
                        int slot = idx - 4 + i + 8;
                        int wrapped = slot - ((slot + 15) >> 3) * 8;

                        if (len2 - 1 < wrapped) {
                            wrapped = 0;
                        }
                        *(int *)&packet[32 + i * 4] =
                            *(int *)(p + P_LOOK_HIST + wrapped * 4);
                    }
                }

                *(short *)&packet[48] =
                    (short)(int)(*(float *)(p + P_POSITION) * 64.0f + 0.5f);
                *(short *)&packet[50] =
                    (short)(int)(*(float *)(p + P_POSITION + 4) * 64.0f + 0.5f);
                *(short *)&packet[52] =
                    (short)(int)(*(float *)(p + P_POSITION + 8) * 64.0f + 0.5f);

                p[P_POSE_PHASE] = p[P_POSE_PHASE] - 1;
                if (p[P_POSE_PHASE] == 0) {
                    p[P_POSE_PHASE] = 5;
                    vecDecodePiScaledVector_Metropolis(
                        (const float *)(p + P_TILT), &scratch[0]);
                    memCopy_Metropolis(packet + 24 + (int)(long)cursor,
                                       &scratch[0], 4);
                    header |= 0x0000800000000000LL;
                } else {
                    header &= 0xFEFFFFFFFFFFFFFFLL;
                }

                packet[54] = p[P_POSE_SEQ];
                p[P_POSE_SEQ] = p[P_POSE_SEQ] + 1;
                p[P_POSE_COUNT] = 0;
                header = (header & 0x0FFFFFFFFFFFFFFFLL)
                         | ((long long)(*(unsigned int *)(p + P_POSE_HDR) & 0xFF)
                            << 60);
                *(long long *)&packet[16] = header;

                if (*(int *)(g_netSession + 368) == 0) {
                    netBroadcastPlayerEvent_base(
                        g_netSession[2004] | 0x80,
                        *(void **)(g_netSession + 4), -1, g_frameEventContext,
                        (int)(long)cursor + 24, packet);
                }
                p[P_POSE_COUNT] = p[P_POSE_COUNT] + 1;
            }
        }
    }

    record = *(unsigned char **)(*(unsigned char **)(p + P_NET_RECORD) + 4);
    if (*(int *)(record + 364) >= 0
        && *(int *)(g_netSession + 296) >= *(int *)(record + 364)) {
        *(long long *)(record + 400) = *(long long *)(record + 384);
        *(long long *)(record + 408) = *(long long *)(record + 392);
        *(int *)(record + 352) = *(int *)(record + 356);
        *(long long *)(record + 384) = *(long long *)(record + 368);
        *(long long *)(record + 392) = *(long long *)(record + 376);
        *(int *)(record + 356) = *(int *)(record + 364) - 245;
        *(int *)(record + 364) = -1;
    }

    /* CORRECTED (batch 105): the tail is a counter-driven state machine and a position
     * save, not a player search. See the note at the head of this file. */
    if (decodeA5(p + P_MARKER_B) != 0x90) {
        unsigned char *viewMoby = *(unsigned char **)(p + P_VIEW_MOBY);
        unsigned char *cls = *(unsigned char **)(viewMoby + 0x24);

        *(int *)(viewMoby + 0x98) = *(int *)(cls + 0x10);
    }

    *(int *)(p + P_POSE_TICK) = *(int *)(p + P_POSE_TICK) + 1;
    if (!(*(int *)(p + P_POSE_TICK) < 121)) {
        int phase = *(int *)(p + P_POSE_PHASE_N);

        if (phase == 1 || phase == 4) {
            *(int *)(p + P_POSE_PHASE_N) = 3;
        } else if (phase == 3) {
            *(int *)(p + P_POSE_PHASE_N) = 5;
        } else if (phase == 2) {
            *(int *)(p + P_POSE_PHASE_N) = 6;
        } else {
            *(int *)(p + P_POSE_PHASE_N) = 0;
        }
    }

    *(float *)(p + P_PREV_POSITION + 0) = *(float *)(p + P_POSITION + 0);
    *(float *)(p + P_PREV_POSITION + 8) = *(float *)(p + P_POSITION + 8);
    *(float *)(p + P_PREV_POSITION + 4) = *(float *)(p + P_POSITION + 4);
}
