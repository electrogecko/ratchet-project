/* Scripted-camera request construction and its player-state gate
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Vec4 { float x, y, z, w; } Vec4;

extern void *cameraFindPlayerContextByMode_Metropolis(
    int playerIndex, short mode); /* 0x43a168 */
extern void cameraActivateContext_Metropolis(void *cameraCtx, int force); /* 0x43a4d0 */
extern void cameraVectorToSpherical_Metropolis(
    float *outSpherical, const Vec4 *from, const Vec4 *to); /* 0x43cc50, hidden $6 */
extern void memCopy_Metropolis(void *dst, const void *src, int bytes); /* 0x451da0 */
extern unsigned char *vaGetMissionDef_Metropolis(int playerIndex); /* 0x4dfbe8 */

extern unsigned char g_playerCameraBlocks[];   /* 0x24a040, stride 0x460 */
extern unsigned char *g_cameraModeTable;       /* pointer at 0x247ed0, stride 0x20 */
extern unsigned char g_playerObfuscationStore[]; /* 0x3b6fe0, stride 255 */

/* cameraRequestScriptedMode  103 instructions
 * contract : ($4=int playerIndex, $5=const Vec4 *start, $6=const Vec4 *end,
 *             $7=int behavior, $8=int durationTicks, $9=unsigned int stateWord120) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : meanings of the two hidden integer arguments are partly structural
 *
 * ## GHIDRA LOST BOTH FIFTH AND SIXTH INTEGER ARGUMENTS
 *
 * Retail always finds mode-five context, activates it with force only for behavior four, copies
 * the requested vectors to context `+0x30/+0x40` and state `+0x80/+0x90`, and also publishes
 * requested start to player block `+0x00`. `$9` is stored at state `+0x120`; `$8` is stored at
 * both `+0xe0/+0xe4` only for behaviors two and three. The context's mode-table owner byte
 * `+0x20` is cleared without null checks.
 *
 * Behavior three then deliberately replaces the context copies with the pre-request player
 * block `+0x00/+0x10` snapshots, seeds state `+0x110` from the player anchor at block `+0x190`,
 * derives spherical state `+0xfc`, and writes blend fields `+0x124=1/+0x128=0`. The scripted
 * state retains the originally requested vectors even though the context no longer does.
 */
void cameraRequestScriptedMode_Metropolis(
    int playerIndex, const Vec4 *start, const Vec4 *end, int behavior,
    int durationTicks, unsigned int stateWord120)
{
    unsigned char *context = (unsigned char *)
        cameraFindPlayerContextByMode_Metropolis(playerIndex, 5);
    unsigned char *block = g_playerCameraBlocks + playerIndex * 0x460;
    unsigned char *modeOwner = *(unsigned char **)(
        g_cameraModeTable + *(short *)(context + 0x84) * 0x20 + 0x1C);
    Vec4 oldPosition = *(Vec4 *)(block + 0x00);
    Vec4 oldSecondary = *(Vec4 *)(block + 0x10);
    unsigned char *state;

    cameraActivateContext_Metropolis(context, behavior == 4);
    state = *(unsigned char **)(context + 0x70);
    context[0x7D] = 1;
    *(Vec4 *)(context + 0x30) = *start;
    *(Vec4 *)(block + 0x00) = *start;
    *(Vec4 *)(context + 0x40) = *end;
    *(Vec4 *)(state + 0x80) = *start;
    *(Vec4 *)(state + 0x90) = *end;
    *(unsigned int *)(state + 0x120) = stateWord120;
    context[0x88] = (unsigned char)behavior;
    modeOwner[0x20] = 0;

    if (behavior != 2 && behavior != 3)
        return;

    if (behavior == 3) {
        *(float *)(state + 0x128) = 0.0f;
        *(float *)(state + 0x124) = 1.0f;
        *(Vec4 *)(context + 0x30) = oldPosition;
        *(Vec4 *)(context + 0x40) = oldSecondary;
        *(Vec4 *)(state + 0x110) = *(Vec4 *)(block + 0x190);
        cameraVectorToSpherical_Metropolis(
            (float *)(state + 0xFC), &oldPosition, (const Vec4 *)(block + 0x190));
    }

    *(int *)(state + 0xE4) = durationTicks;
    *(int *)(state + 0xE0) = durationTicks;
}

/* cameraUpdateScriptedModePlayerGate  134 instructions
 * contract : (void *cameraCtx) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : player bytes `+0x1a0a/+0x24fe/+0x2500` are left structurally named
 *
 * ## MOST OF THE FUNCTION IS THE SAME OBFUSCATED STATE DECODE TWICE
 *
 * The context first receives block vector `+0x230` at `+0x30`, then the 48-byte frame at
 * block `+0x200` is copied to context `+0x00`. With gate short `+0x2a0 == 3` and progress
 * `+0x2c0 >= 0.5`, retail calls the player accessor twice. An already-set player byte `+0x1a0a`
 * forces progress to 1.0; otherwise the byte is set.
 *
 * On the normal path the gate short must be zero and the player pointer nonnull. The primary
 * state marker `+0x19e4` is decoded once for value one, then decoded from scratch again for
 * value 0x1d. Either value, or nonzero player byte `+0x24fe/+0x2500`, sets `+0x1a0a`.
 */
void cameraUpdateScriptedModePlayerGate_Metropolis(void *cameraCtxPtr)
{
    unsigned char *cameraCtx = (unsigned char *)cameraCtxPtr;
    int playerIndex = *(int *)(cameraCtx + 0x94);
    unsigned char *block = g_playerCameraBlocks + playerIndex * 0x460;
    unsigned char *player;
    unsigned char decodedBytes[8];
    const unsigned char *field;
    unsigned int decoded;
    unsigned int marker;
    unsigned int row;
    unsigned int key;
    int i;
    int step;

    *(Vec4 *)(cameraCtx + 0x30) = *(Vec4 *)(block + 0x230);
    memCopy_Metropolis(cameraCtx, block + 0x200, 0x30);

    if (*(short *)(block + 0x2A0) == 3 && *(float *)(block + 0x2C0) >= 0.5f) {
        (void)vaGetMissionDef_Metropolis(playerIndex);
        player = vaGetMissionDef_Metropolis(playerIndex);
        if (player[0x1A0A] != 0) {
            *(float *)(block + 0x2C0) = 1.0f;
            return;
        }
        player[0x1A0A] = 1;
        return;
    }

    player = vaGetMissionDef_Metropolis(playerIndex);
    if (*(short *)(block + 0x2A0) != 0 || player == 0)
        return;

    field = player + 0x19E4;
    decoded = 0;
    marker = *field;
    if (marker != 0) {
        row = ((unsigned int)(field - (const unsigned char *)0) - marker) & 7;
        for (i = 0, step = 0; step < 40; ++i, step += 5) {
            decodedBytes[i] =
                g_playerObfuscationStore[((row + step) & 7) * 255 + marker + 1];
        }
        key = *(unsigned int *)&decodedBytes[0]
            ^ (unsigned int)(field - (const unsigned char *)0);
        decoded = *(unsigned int *)&decodedBytes[4] ^ key;
    }

    if (decoded == 1) {
        player[0x1A0A] = 1;
        return;
    }

    decoded = 0;
    marker = *field;
    if (marker != 0) {
        row = ((unsigned int)(field - (const unsigned char *)0) - marker) & 7;
        for (i = 0, step = 0; step < 40; ++i, step += 5) {
            decodedBytes[i] =
                g_playerObfuscationStore[((row + step) & 7) * 255 + marker + 1];
        }
        key = *(unsigned int *)&decodedBytes[0]
            ^ (unsigned int)(field - (const unsigned char *)0);
        decoded = *(unsigned int *)&decodedBytes[4] ^ key;
    }

    if (decoded == 0x1D || player[0x24FE] != 0 || player[0x2500] != 0)
        player[0x1A0A] = 1;
}
