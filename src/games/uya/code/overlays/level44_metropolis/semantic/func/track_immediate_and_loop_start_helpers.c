/* Primary track-slot immediate, looping, and chained-load starters
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void func_0x00194858(
    int rangeStart, int rangeEnd, int zeroA, int zeroB,
    int gainOrArg, int zeroC, int one, int chainHandle,
    int stackZero, int mode,
    void (*callback)(int handle, void *slot), int *slot);
extern void trackLoopLoadCallback_Metropolis(int handle, void *slot); /* 0x487998 */
extern void LAB_00487ab0(int handle, void *slot);
extern void LAB_00487a58(int handle, void *slot);

extern unsigned char g_primaryTrackSlot_Metropolis[]; /* 0x2257e0 */
extern int g_trackDataBaseOffset_Metropolis;          /* 0x1f8584 */
extern int g_trackDataOffsets_Metropolis[];           /* 0x1f8588 */

#define TRACK_HANDLE       0x44
#define TRACK_ID           0x48
#define TRACK_ARG1         0x4a
#define TRACK_ARG0         0x4c
#define TRACK_STATE        0x4e
#define TRACK_AUX_SHORT    0x54
#define TRACK_RETRY_COUNT  0x58
#define TRACK_SAMPLE_RATE  0x5c

static int *trackHandleSlot(void)
{
    return (int *)(g_primaryTrackSlot_Metropolis + TRACK_HANDLE);
}

/* trackStartLoopingSlot_Metropolis  61 instructions
 * contract : when the primary slot is idle and the track has a start offset,
 *            initialize state 1 and request a looping range load
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the backend at 0x194858 has twelve live argument lanes; Ghidra kept
 *            only its first four integers and callback. Track IDs are intentionally
 *            unchecked here, so negative/out-of-range IDs index the offset table.
 *
 * ## LOOP MODE IS STACK ARGUMENT ONE, NOT THE CALLBACK'S FIFTH ARGUMENT
 *
 * Retail passes zeros in a2/a3/t1/t3/stack0, the third public short in t0,
 * literal one in t2 and stack8, then callback and slot in stack16/stack24.
 */
void trackStartLoopingSlot_Metropolis(int trackId, short arg0, short arg1)
{
    int startOffset;

    if (*(int *)(g_primaryTrackSlot_Metropolis + TRACK_HANDLE) != 0)
        return;

    startOffset = g_trackDataOffsets_Metropolis[trackId];
    if (startOffset == 0)
        return;

    *(int *)(g_primaryTrackSlot_Metropolis + TRACK_RETRY_COUNT) = 10;
    *(int *)(g_primaryTrackSlot_Metropolis + TRACK_SAMPLE_RATE) = 48000;
    *(int *)(g_primaryTrackSlot_Metropolis + TRACK_HANDLE) = -1;
    *(short *)(g_primaryTrackSlot_Metropolis + TRACK_STATE) = 1;
    *(short *)(g_primaryTrackSlot_Metropolis + TRACK_ID) = (short)trackId;
    *(short *)(g_primaryTrackSlot_Metropolis + TRACK_AUX_SHORT) = 0;
    *(short *)(g_primaryTrackSlot_Metropolis + TRACK_ARG1) = arg1;
    *(short *)(g_primaryTrackSlot_Metropolis + TRACK_ARG0) = arg0;

    func_0x00194858(
        startOffset + g_trackDataBaseOffset_Metropolis,
        g_trackDataOffsets_Metropolis[trackId + 1] +
            g_trackDataBaseOffset_Metropolis,
        0, 0, arg1, 0, 1, 0, 0, 1,
        trackLoopLoadCallback_Metropolis, trackHandleSlot());
}

/* trackStartImmediate_Metropolis  62 instructions
 * contract : for a nonnegative track ID, start the primary slot immediately when
 *            idle and its start offset is nonzero
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : LAB_00487ab0 is a live internal callback block not represented as a
 *            standalone function in the exported boundary table.
 *
 * ## THIS IS LOOP START WITH STACK MODE ZERO AND A DIFFERENT CALLBACK
 */
void trackStartImmediate_Metropolis(int trackId, short arg0, short arg1)
{
    int startOffset;

    if (trackId < 0 ||
        *(int *)(g_primaryTrackSlot_Metropolis + TRACK_HANDLE) != 0) {
        return;
    }

    startOffset = g_trackDataOffsets_Metropolis[trackId];
    if (startOffset == 0)
        return;

    *(short *)(g_primaryTrackSlot_Metropolis + TRACK_STATE) = 1;
    *(int *)(g_primaryTrackSlot_Metropolis + TRACK_RETRY_COUNT) = 10;
    *(int *)(g_primaryTrackSlot_Metropolis + TRACK_SAMPLE_RATE) = 48000;
    *(short *)(g_primaryTrackSlot_Metropolis + TRACK_ID) = (short)trackId;
    *(int *)(g_primaryTrackSlot_Metropolis + TRACK_HANDLE) = -1;
    *(short *)(g_primaryTrackSlot_Metropolis + TRACK_AUX_SHORT) = 0;
    *(short *)(g_primaryTrackSlot_Metropolis + TRACK_ARG1) = arg1;
    *(short *)(g_primaryTrackSlot_Metropolis + TRACK_ARG0) = arg0;

    func_0x00194858(
        startOffset + g_trackDataBaseOffset_Metropolis,
        g_trackDataOffsets_Metropolis[trackId + 1] +
            g_trackDataBaseOffset_Metropolis,
        0, 0, arg1, 0, 1, 0, 0, 0,
        LAB_00487ab0, trackHandleSlot());
}

/* trackQueueNextImmediate_Metropolis  63 instructions
 * contract : while an active non-loading primary track exists, queue the preceding
 *            offset range as state 9 and chain it to the active handle
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : LAB_00487a58 is another internal callback block. Retail validates
 *            only offsets[trackId+1], not offsets[trackId], and does not reject a
 *            negative track ID.
 *
 * ## THE RANGE IS REVERSED AND THE CURRENT HANDLE SURVIVES IN T3
 *
 * Unlike both starters above, the backend receives `offset[id+1]` as rangeStart,
 * `offset[id]` as rangeEnd, stack mode 8, and the preexisting handle as its eighth
 * register argument. This is a chained transition request, not a normal load.
 */
void trackQueueNextImmediate_Metropolis(int trackId, short arg0, short arg1)
{
    int currentHandle =
        *(int *)(g_primaryTrackSlot_Metropolis + TRACK_HANDLE);
    int nextOffset;

    if (*(short *)(g_primaryTrackSlot_Metropolis + TRACK_STATE) == 9 ||
        currentHandle == 0 || currentHandle == -1) {
        return;
    }

    nextOffset = g_trackDataOffsets_Metropolis[trackId + 1];
    if (nextOffset == 0)
        return;

    *(int *)(g_primaryTrackSlot_Metropolis + TRACK_RETRY_COUNT) = 10;
    *(int *)(g_primaryTrackSlot_Metropolis + TRACK_SAMPLE_RATE) = 48000;
    *(short *)(g_primaryTrackSlot_Metropolis + TRACK_ID) = (short)trackId;
    *(short *)(g_primaryTrackSlot_Metropolis + TRACK_STATE) = 9;
    *(short *)(g_primaryTrackSlot_Metropolis + TRACK_AUX_SHORT) = 0;
    *(short *)(g_primaryTrackSlot_Metropolis + TRACK_ARG1) = arg1;
    *(short *)(g_primaryTrackSlot_Metropolis + TRACK_ARG0) = arg0;

    func_0x00194858(
        nextOffset + g_trackDataBaseOffset_Metropolis,
        g_trackDataOffsets_Metropolis[trackId] +
            g_trackDataBaseOffset_Metropolis,
        0, 0, arg1, 0, 1, currentHandle, 0, 8,
        LAB_00487a58, trackHandleSlot());
}
