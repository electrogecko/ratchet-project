/* Camera mode-offset transition-state selection
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Vec4 { float x, y, z, w; } Vec4;

extern void cameraScaleOffsetFromAnchor_Metropolis(
    unsigned char *playerBlock, Vec4 *outOffset, int useAnchor, float scale); /* 0x42ad68 */
extern int vaFastDecTimeShort_Metropolis(short *timer); /* 0x451ba8 */

extern unsigned char g_playerCameraBlocks[]; /* 0x24a040, stride 0x460 */
extern int g_cameraModeTransitionSkip;       /* 0x247d54 */

/* cameraUpdateModeTransitionState  402 instructions
 * contract : (void *cameraCtx) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : semantic names for the two block modes and transition states are inferred
 *
 * ## A ONE-SHOT GLOBAL LATCH CANCELS THE WHOLE UPDATE
 *
 * A nonzero word at `0x247d54` is cleared and returns before even reading the current
 * transition state. Otherwise state byte `+0x144` selects a deliberately ordered transition
 * graph driven by player-block modes `+0x250/+0x254`, counter `+0x270`, and flag `+0x27a`.
 * Several tests overlap, so preserving their retail order matters: state seven with a clear
 * `+0x27a` jumps directly into the state-six setup, whereas a set flag merely rejoins the
 * ordinary state tests unless secondary mode two requests state one.
 *
 * Modes 11, 13/14, 15, and 20 seed an offset at state `+0x90` and snapshot state vector
 * `+0x70` to `+0x80`. The initial mode-11 path uniquely passes anchor flag zero; the later
 * state-three/state-seven path passes one for the same 1.0 scale. Assembly supplies scale in
 * `$f12` and the three integer lanes in `$4..$6`; Ghidra printed the arguments out of order.
 *
 * ## STATE TEN TICKS ONLY BELOW THE COUNTER THRESHOLD
 *
 * States nine and ten both switch to state one when secondary mode is two or signed short
 * `+0x270 >= 55`, also reseeding context fade fields `+0x20/+0x44` and copying the context's
 * first vector to `+0x40`. Below that threshold, state nine becomes state ten only after mode
 * 20 ends. State ten decrements auxiliary timer `+0x154`; any nonzero helper result, including
 * an already-zero timer, begins the 20-tick return to state zero.
 */
void cameraUpdateModeTransitionState_Metropolis(void *cameraCtxPtr)
{
    unsigned char *cameraCtx = (unsigned char *)cameraCtxPtr;
    int playerIndex = *(int *)(cameraCtx + 0x94);
    unsigned char *state = *(unsigned char **)(cameraCtx + 0x70);
    unsigned char *block = g_playerCameraBlocks + playerIndex * 0x460;
    unsigned char active = state[0x144];
    int currentMode;
    int secondaryMode;

    if (g_cameraModeTransitionSkip != 0) {
        g_cameraModeTransitionSkip = 0;
        return;
    }

    currentMode = *(int *)(block + 0x250);
    secondaryMode = *(int *)(block + 0x254);

    if (active == 0) {
        if (secondaryMode == 2 || secondaryMode == 30) {
            state[0x145] = active;
            *(float *)(state + 0x148) = 0.1f;
            state[0x144] = 1;
            *(short *)(state + 0x146) = 10;
            return;
        }

        if (currentMode == 15) {
            state[0x157] = 0;
            state[0x144] = 3;
            state[0x145] = active;
            *(short *)(state + 0x154) = 85;
            *(float *)(state + 0x14C) = 0.0117647061f;
            *(short *)(state + 0x146) = 30;
            *(float *)(state + 0x148) = 0.0333333351f;
            *(float *)(state + 0x150) = 3.0f;
            cameraScaleOffsetFromAnchor_Metropolis(
                block, (Vec4 *)(state + 0x90), 1, 3.0f);
            *(Vec4 *)(state + 0x80) = *(Vec4 *)(state + 0x70);
            return;
        }

        if (currentMode == 12) {
            state[0x145] = active;
            *(float *)(state + 0x148) = 0.0333333351f;
            state[0x144] = 8;
            *(short *)(state + 0x146) = 30;
            return;
        }

        if (currentMode == 11) {
            if (*(short *)(block + 0x276) != 0 &&
                *(float *)(*(unsigned char **)(block + 0x284) + 0x104) > 0.3f)
                return;

            state[0x157] = 0;
            state[0x144] = 6;
            state[0x145] = active;
            *(short *)(state + 0x154) = 35;
            *(float *)(state + 0x14C) = 0.0285714287f;
            *(short *)(state + 0x146) = 30;
            *(float *)(state + 0x148) = 0.0333333351f;
            *(float *)(state + 0x150) = 1.0f;
            cameraScaleOffsetFromAnchor_Metropolis(
                block, (Vec4 *)(state + 0x90), 0, 1.0f);
            *(Vec4 *)(state + 0x80) = *(Vec4 *)(state + 0x70);
            return;
        }

        if (currentMode == 13 || currentMode == 14) {
            state[0x157] = 0;
            state[0x144] = 5;
            state[0x145] = active;
            *(short *)(state + 0x154) = 45;
            *(float *)(state + 0x14C) = 0.0222222228f;
            *(short *)(state + 0x146) = 30;
            *(float *)(state + 0x148) = 0.0333333351f;
            *(float *)(state + 0x150) = 3.5f;
            cameraScaleOffsetFromAnchor_Metropolis(
                block, (Vec4 *)(state + 0x90), 1, 3.5f);
            *(Vec4 *)(state + 0x80) = *(Vec4 *)(state + 0x70);
            return;
        }

        if (secondaryMode == 4) {
            state[0x145] = active;
            *(float *)(state + 0x148) = 0.0333333351f;
            state[0x144] = 2;
            *(short *)(state + 0x146) = 30;
        }
        return;
    }

    if (active == 2 && (currentMode == 0x83 || currentMode == 0x29A)) {
        state[0x145] = active;
        *(float *)(state + 0x148) = 0.1f;
        state[0x144] = 1;
        *(short *)(state + 0x146) = 10;
        return;
    }

    if (active != 9 && active != 1 && currentMode == 20) {
        *(short *)(state + 0x146) = 0;
        state[0x157] = 0;
        *(short *)(state + 0x154) = 30;
        state[0x145] = active;
        state[0x144] = 9;
        *(float *)(state + 0x14C) = 0.0333333351f;
        *(float *)(state + 0x148) = 1.0f;
        *(float *)(state + 0x150) = 1.5f;
        cameraScaleOffsetFromAnchor_Metropolis(
            block, (Vec4 *)(state + 0x90), 1, 1.5f);
        *(Vec4 *)(state + 0x80) = *(Vec4 *)(state + 0x70);
        return;
    }

    if ((active == 1 || active == 2) && secondaryMode != 4 &&
        secondaryMode != 2 && secondaryMode != 30 && currentMode != 0x83) {
        state[0x144] = 0;
        *(float *)(state + 0x148) = 1.0f;
        *(short *)(state + 0x146) = 0;
        return;
    }

    if (active == 7) {
        if (block[0x27A] == 0) {
            state[0x157] = 0;
            state[0x144] = 6;
            state[0x145] = active;
            *(short *)(state + 0x154) = 35;
            *(float *)(state + 0x14C) = 0.0285714287f;
            *(short *)(state + 0x146) = 30;
            *(float *)(state + 0x148) = 0.0333333351f;
            *(float *)(state + 0x150) = 1.0f;
            cameraScaleOffsetFromAnchor_Metropolis(
                block, (Vec4 *)(state + 0x90), 1, 1.0f);
            *(Vec4 *)(state + 0x80) = *(Vec4 *)(state + 0x70);
            return;
        }
        if (secondaryMode == 2) {
            state[0x145] = active;
            *(float *)(state + 0x148) = 0.05f;
            state[0x144] = 1;
            *(short *)(state + 0x146) = 20;
            return;
        }
    }

    if (active == 4 && secondaryMode != 4) {
        state[0x145] = active;
        *(float *)(state + 0x148) = 0.05f;
        *(short *)(state + 0x146) = 20;
        state[0x144] = (secondaryMode == 2) ? 1 : 0;
        return;
    }

    if (active == 3 && currentMode == 11) {
        state[0x157] = 0;
        state[0x144] = 6;
        state[0x145] = active;
        *(short *)(state + 0x154) = 35;
        *(float *)(state + 0x14C) = 0.0285714287f;
        *(short *)(state + 0x146) = 30;
        *(float *)(state + 0x148) = 0.0333333351f;
        *(float *)(state + 0x150) = 1.0f;
        cameraScaleOffsetFromAnchor_Metropolis(
            block, (Vec4 *)(state + 0x90), 1, 1.0f);
        *(Vec4 *)(state + 0x80) = *(Vec4 *)(state + 0x70);
        return;
    }

    if (active == 5 && currentMode == 12) {
        state[0x145] = active;
        *(float *)(state + 0x148) = 0.0333333351f;
        state[0x144] = 8;
        *(short *)(state + 0x146) = 30;
        return;
    }

    if (active == 8 && currentMode != 12) {
        state[0x145] = active;
        *(float *)(state + 0x148) = 0.05f;
        *(short *)(state + 0x146) = 20;
        state[0x144] = 0;
        return;
    }

    if (active == 6 && currentMode != 11) {
        state[0x145] = active;
        *(float *)(state + 0x148) = 0.05f;
        *(short *)(state + 0x146) = 20;
        state[0x144] = 0;
        return;
    }

    if ((active == 3 || active == 5) && secondaryMode != 4) {
        state[0x145] = active;
        *(float *)(state + 0x148) = 0.05f;
        *(short *)(state + 0x146) = 20;
        state[0x144] = 0;
        return;
    }

    if ((active == 9 || active == 10) &&
        (secondaryMode == 2 || *(short *)(block + 0x270) >= 55)) {
        state[0x145] = active;
        *(float *)(state + 0x148) = 0.05f;
        state[0x144] = 1;
        *(short *)(state + 0x146) = 20;
        *(float *)(state + 0x44) = 0.0111111114f;
        *(short *)(state + 0x20) = 90;
        *(Vec4 *)(cameraCtx + 0x40) = *(Vec4 *)(cameraCtx + 0x00);
        return;
    }

    if (active == 9) {
        if (currentMode != 20) {
            state[0x145] = active;
            *(float *)(state + 0x148) = 0.0333333351f;
            state[0x144] = 10;
            *(short *)(state + 0x146) = 30;
        }
        return;
    }

    if (active == 10 &&
        vaFastDecTimeShort_Metropolis((short *)(state + 0x154)) != 0) {
        state[0x145] = state[0x144];
        *(float *)(state + 0x148) = 0.05f;
        *(short *)(state + 0x146) = 20;
        state[0x144] = 0;
    }
}
