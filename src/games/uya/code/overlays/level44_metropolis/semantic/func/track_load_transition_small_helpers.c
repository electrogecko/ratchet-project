/* Track resource loading, queued promotion, selection, and load callbacks
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int g_trackResourceBaseOffset_Metropolis;           /* 0x1f8524 */
extern int g_trackGlobalHeaderOffset_Metropolis;           /* 0x1f8538 */
extern unsigned char g_trackAuxResourceTable_Metropolis[]; /* 0x1f8568 */
extern int g_trackLoadHandles_Metropolis[];                /* 0x1fe230 */
extern unsigned char g_trackStreamHandleRecords_Metropolis[]; /* 0x1fe260 */
extern unsigned char g_trackRuntimeState_Metropolis[];     /* 0x2257e0 */
extern int g_trackStopRequested_Metropolis;                /* 0x243588 */

extern void func_0x00193978(
    int resourceAddress, int zero,
    void (*callback)(int, void *), void *destination);
extern void metropolisRecoveredDirectCall_00486038(
    int handle, void *destination);
extern void memCopy_Metropolis(
    void *destination, const void *source, int bytes);
extern void memFill32_Metropolis(
    void *destination, unsigned int value, int bytes);
extern void func_0x00194978(int handle);
extern void trackStartStreamSlot_Metropolis(
    int transitionId, int arg1, int arg2, void *slot, int arg4);
extern void trackStartLoopingSlot_Metropolis(
    int trackId, short arg0, short arg1);

/* trackLoadGlobalHeader_Metropolis  22 instructions
 * contract : mark the global track-header load pending and start it at base+offset
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : resource offsets are unchecked and the destination remains -1 until
 *            the tiny recovered callback stores its completion handle
 *
 * ## ASYNC LOAD ARGUMENTS ARE ADDRESS, ZERO, CALLBACK 0X486038, DESTINATION
 */
void trackLoadGlobalHeader_Metropolis(void)
{
    g_trackLoadHandles_Metropolis[0] = -1;
    func_0x00193978(
        g_trackResourceBaseOffset_Metropolis +
            g_trackGlobalHeaderOffset_Metropolis,
        0, metropolisRecoveredDirectCall_00486038,
        &g_trackLoadHandles_Metropolis[0]);
}

/* trackLoadAuxBank_Metropolis  38 instructions
 * contract : clear an absent auxiliary-bank handle or mark/start its async load
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : bank index is unchecked; resource descriptors use an eight-byte stride
 *
 * ## AUX BANK N PUBLISHES INTO LOAD-HANDLE SLOT N+1
 */
void trackLoadAuxBank_Metropolis(int bankIndex)
{
    int offset = *(int *)(g_trackAuxResourceTable_Metropolis + bankIndex * 8);
    int *destination = &g_trackLoadHandles_Metropolis[bankIndex + 1];

    if (offset == 0) {
        *destination = 0;
    } else {
        *destination = -1;
        func_0x00193978(
            g_trackResourceBaseOffset_Metropolis + offset,
            0, metropolisRecoveredDirectCall_00486038, destination);
    }
}

/* trackPromoteQueuedTransitionSlot_Metropolis  40 instructions
 * contract : when the active lane is idle and queued lane is ready, move its
 *            0x28-byte record active, clear queued state, and start the handle
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : copied handle is trusted; two sentinels are rewritten after the clear
 *
 * ## GATES ARE ACTIVE +0X76 == 0, QUEUED +0X9E == 3, AND QUEUED HANDLE NONZERO
 */
int trackPromoteQueuedTransitionSlot_Metropolis(void)
{
    unsigned char *active = g_trackRuntimeState_Metropolis + 0x6C;
    unsigned char *queued = g_trackRuntimeState_Metropolis + 0x94;

    if (*(short *)(g_trackRuntimeState_Metropolis + 0x76) != 0 ||
        *(short *)(g_trackRuntimeState_Metropolis + 0x9E) != 3 ||
        *(int *)(queued + 0) == 0)
        return 0;

    memCopy_Metropolis(active, queued, 0x28);
    memFill32_Metropolis(queued, 0, 0x28);
    *(short *)(g_trackRuntimeState_Metropolis + 0x98) = -1;
    *(int *)(g_trackRuntimeState_Metropolis + 0xB4) = -1;
    func_0x00194978(*(int *)(active + 0));
    *(short *)(g_trackRuntimeState_Metropolis + 0x76) = 4;
    return 1;
}

/* trackSetPendingSelection_Metropolis  28 instructions
 * contract : normalize a requested track id and install it immediately only
 *            while both active gates are idle, otherwise queue id plus arg0
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : second normalization condition tests arg0 but masks trackId again;
 *            all destinations truncate to signed 16 bits
 *
 * ## ARG0 != -1 REDUNDANTLY MASKS TRACK ID; IT DOES NOT MASK ARG0
 */
void trackSetPendingSelection_Metropolis(int trackId, int arg0)
{
    short currentTrack = *(short *)(g_trackRuntimeState_Metropolis + 0x48);
    short pendingTrack = *(short *)(g_trackRuntimeState_Metropolis + 0x3C);

    if (currentTrack == trackId && pendingTrack == -1)
        return;
    if (trackId != -1)
        trackId &= 0xFF;
    if (arg0 != -1)
        trackId &= 0xFF;

    if (*(short *)(g_trackRuntimeState_Metropolis + 0x4E) == 0 &&
        *(short *)(g_trackRuntimeState_Metropolis + 0xC6) == 0) {
        *(short *)(g_trackRuntimeState_Metropolis + 0x48) = (short)trackId;
        return;
    }
    *(short *)(g_trackRuntimeState_Metropolis + 0x3E) = (short)arg0;
    *(short *)(g_trackRuntimeState_Metropolis + 0x3C) = (short)trackId;
}

/* trackTransitionLoadCallback_Metropolis  32 instructions
 * contract : publish a transition load handle, mirror indexed handles, start the
 *            queued stream on zero, or advance loading state one to two
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : slot index +0x20 has no upper bound; zero-handle start restores a
 *            fifth short argument that Ghidra omitted
 *
 * ## START-STREAM ABI IS +98, +9C, +B0, QUEUED +94, THEN T0=+9A
 */
void trackTransitionLoadCallback_Metropolis(int handle, void *slot)
{
    unsigned char *record = (unsigned char *)slot;

    if (record == 0)
        return;
    *(int *)(record + 0) = handle;
    if (*(int *)(record + 0x20) >= 0) {
        *(int *)(g_trackStreamHandleRecords_Metropolis +
            *(int *)(record + 0x20) * 0x80) = handle;
    }

    if (handle == 0) {
        trackStartStreamSlot_Metropolis(
            *(short *)(g_trackRuntimeState_Metropolis + 0x98),
            *(short *)(g_trackRuntimeState_Metropolis + 0x9C),
            *(int *)(g_trackRuntimeState_Metropolis + 0xB0),
            g_trackRuntimeState_Metropolis + 0x94,
            *(short *)(g_trackRuntimeState_Metropolis + 0x9A));
    } else if (*(short *)(record + 0x0A) == 1) {
        *(short *)(record + 0x0A) = 2;
    }
}

/* trackLoopLoadCallback_Metropolis  28 instructions
 * contract : publish a loop load handle, start the selected loop on zero unless
 *            stop was requested, or advance loading state one to two
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : callback slot is trusted after its null check
 *
 * ## ZERO HANDLE PLUS STOP REQUEST CLEARS SLOT STATE INSTEAD OF STARTING THE LOOP
 */
void trackLoopLoadCallback_Metropolis(int handle, void *slot)
{
    unsigned char *record = (unsigned char *)slot;

    if (record == 0)
        return;
    *(int *)(record + 0) = handle;
    if (handle == 0) {
        if (g_trackStopRequested_Metropolis == 0) {
            trackStartLoopingSlot_Metropolis(
                *(short *)(g_trackRuntimeState_Metropolis + 0x48),
                *(short *)(g_trackRuntimeState_Metropolis + 0x4C),
                *(short *)(g_trackRuntimeState_Metropolis + 0x4A));
        } else {
            *(short *)(record + 0x0A) = 0;
        }
    } else if (*(short *)(record + 0x0A) == 1) {
        *(short *)(record + 0x0A) = 2;
    }
}
