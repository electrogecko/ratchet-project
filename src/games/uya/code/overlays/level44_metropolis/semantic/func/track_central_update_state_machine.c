/* Central track/audio and shared asynchronous-transfer update
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int randomIntRangeInclusive_Metropolis(int minimum, int maximum); /* 0x474740 */
extern void trackStartImmediate_Metropolis(
    int trackId, short arg0, short arg1);                               /* 0x4867a0 */
extern void trackQueueNextImmediate_Metropolis(
    int trackId, short arg0, short arg1);                               /* 0x486898 */
extern void trackStartLoopingSlot_Metropolis(
    int trackId, short arg0, short arg1);                               /* 0x486648 */
extern void trackStartStreamSlot_Metropolis(
    int trackId, short arg0, int soundDefinition,
    unsigned char *slot, short gain);                                  /* 0x4863e0 */
extern int vaTransitionTrackFunc_Metropolis(
    short trackId, int transitionId, short arg0, short arg1);          /* 0x486998 */
extern int vaFastDecTimeInt_Metropolis(int *timer);                    /* 0x451b78 */
extern void trackTickStreamSlot_Metropolis(unsigned char *slot);      /* 0x486c18 */
extern int soundSetHandleVolume_Metropolis(int handle, int volume);   /* 0x4b7cd8 */
extern int assetStartAsyncTransfer_Metropolis(
    void *destination, void *source, int sectorCount);                 /* 0x487640 */

extern void func_0x00193ff8(
    int handle, int operation, int value, int zeroA,
    int zeroB, int zeroC,
    void (*callback)(int handle, void *slot), int *handleSlot);
extern void func_0x00193fd8(
    int handle, int operation, int value, int zeroA, int zeroB, int zeroC);
extern void func_0x00194978(int handle);
extern int func_0x00194b28(int mode);
extern void LAB_00487af0(int handle, void *slot);

extern unsigned char g_trackRuntime_Metropolis[]; /* 0x2257e0 */
extern int g_trackRangeBase;                      /* 0x2435b8 */
extern int g_trackRangeCount;                     /* 0x2435bc */
extern float g_trackPrimaryVolume_Metropolis;     /* 0x243580 */
extern float g_trackSecondaryVolume_Metropolis;   /* 0x243584 */

extern unsigned char g_trackGuardMarker_Metropolis; /* 0x240598 */
extern unsigned char g_trackGuardStore_Metropolis[]; /* 0x241240 */
extern unsigned int vaGSFrame_Metropolis;            /* 0x258048 */

#define T16(offset) (*(short *)(g_trackRuntime_Metropolis + (offset)))
#define TU16(offset) (*(unsigned short *)(g_trackRuntime_Metropolis + (offset)))
#define T32(offset) (*(int *)(g_trackRuntime_Metropolis + (offset)))
#define TU8(offset) (*(unsigned char *)(g_trackRuntime_Metropolis + (offset)))

#define TRANSFER_STATE         0x04
#define TRANSFER_BUSY          0x06
#define UPDATE_BLOCKED         0x07
#define TRANSFER_SOURCE        0x08
#define TRANSFER_SECTOR_COUNT  0x10
#define TRANSFER_DESTINATION   0x14
#define TRANSFER_CALLBACK      0x18
#define TRANSFER_CALLBACK_ARG  0x1c

#define QUEUED_STREAM_TRACK    0x24
#define QUEUED_STREAM_SOUND    0x28
#define TRANSITION_MODE        0x2c
#define TRANSITION_ELAPSED     0x30
#define TRANSITION_TOTAL       0x34
#define TRANSITION_TIMER       0x38
#define PENDING_TRACK_ID       0x3c
#define PENDING_TRANSITION_ID  0x3e

#define PRIMARY_SLOT           0x44
#define SECONDARY_SLOT         0x6c
#define STREAM_SLOT            0x94
#define QUEUED_SLOT            0xbc

#define SLOT_HANDLE            0x00
#define SLOT_TRACK_ID          0x04
#define SLOT_ARG1              0x06
#define SLOT_ARG0              0x08
#define SLOT_STATE             0x0a
#define SLOT_CONTROL           0x0c
#define SLOT_AUX               0x10
#define SLOT_RETRY_COUNT       0x14
#define SLOT_SAMPLE_RATE       0x18
#define SLOT_SOUND_INDEX       0x20
#define SLOT_TIMEOUT           0x24

typedef union TrackGuardBuffer {
    unsigned char byte[8];
    unsigned int word[2];
} TrackGuardBuffer;

/* The guarded value at 0x240598 is not consumed here. Retail nevertheless performs
 * a complete decode/re-key/encode round trip each frame, so tamper state and the
 * rotating marker continue to advance. */
static void refreshTrackGuardedWord(void)
{
    const unsigned int fieldAddress = 0x240598u;
    unsigned char marker = g_trackGuardMarker_Metropolis;
    TrackGuardBuffer buffer;
    unsigned int decoded;
    unsigned int row;
    int step;
    int byteIndex;

    if (marker == 0) {
        decoded = 0;
    } else {
        row = (fieldAddress - marker) & 7u;
        byteIndex = 0;
        for (step = 0; step < 40; step += 5) {
            unsigned int lane = (row + (unsigned int)step) & 7u;
            buffer.byte[byteIndex++] =
                g_trackGuardStore_Metropolis[1 + marker + lane * 4];
        }

        buffer.word[0] ^= fieldAddress;
        buffer.word[1] ^= buffer.word[0];
        {
            unsigned int high = buffer.word[1] >> 16;
            decoded = ~((buffer.word[1] ^ high) | high);
        }
    }

    if (marker == 0) {
        marker = (unsigned char)(g_trackGuardStore_Metropolis[0] + 1u);
        g_trackGuardMarker_Metropolis = marker;
        g_trackGuardStore_Metropolis[0] = marker;
    } else {
        unsigned char bodyHead = g_trackGuardStore_Metropolis[1];
        g_trackGuardStore_Metropolis[1] = marker;
        g_trackGuardMarker_Metropolis = bodyHead;
        marker = bodyHead;
    }

    {
        unsigned int inverted = ~decoded;
        unsigned int duplicated =
            (inverted & 0xffffu) | (inverted << 16);
        unsigned int keyIndex =
            (fieldAddress * vaGSFrame_Metropolis) & 7u;
        unsigned int key =
            *(unsigned int *)(g_trackGuardStore_Metropolis + keyIndex * 4);

        buffer.word[0] = fieldAddress ^ key;
        buffer.word[1] = duplicated ^ key;
    }

    row = (fieldAddress - marker) & 7u;
    byteIndex = 0;
    for (step = 0; step < 40; step += 5) {
        unsigned int lane = (row + (unsigned int)step) & 7u;
        g_trackGuardStore_Metropolis[1 + marker + lane * 4] =
            buffer.byte[byteIndex++];
    }
}

static int slotHandle(int slotOffset)
{
    return T32(slotOffset + SLOT_HANDLE);
}

static short slotState(int slotOffset)
{
    return T16(slotOffset + SLOT_STATE);
}

static unsigned short slotStateBits(int slotOffset)
{
    return TU16(slotOffset + SLOT_STATE);
}

static unsigned short slotControlBits(int slotOffset)
{
    return TU16(slotOffset + SLOT_CONTROL);
}

/* trackUpdateStateMachine_Metropolis  517 instructions
 * contract : service automatic music selection and transitions, refresh one
 *            guarded integrity word, apply live volumes, tick four track slots,
 *            and advance the shared asynchronous-transfer state
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : several backend callback blocks have no standalone boundaries. Float
 *            to integer volume conversion uses retail trunc.w.s; ordinary C has
 *            undefined behavior for NaN/out-of-range values. Signed division sites
 *            retain retail's possible zero-divide hazards.
 *
 * ## GHIDRA'S FCSR ROUND/FLOOR BRANCHES DO NOT EXIST
 *
 * Both volume conversions are unconditional `trunc.w.s`. The raw function also
 * supplies four hidden arguments to 0x193ff8 and two hidden zeros to 0x193fd8.
 * Its guarded word is decoded and immediately re-encoded even though the decoded
 * value is otherwise unused; removing that round trip breaks marker/key evolution.
 */
void trackUpdateStateMachine_Metropolis(void)
{
    int primaryHandle;
    short savedTransferState;

    if (TU8(UPDATE_BLOCKED) != 0)
        return;

    /* Automatic immediate start or random next-track chaining. */
    if ((slotControlBits(PRIMARY_SLOT) & 0x8000u) == 0 &&
        (slotStateBits(PRIMARY_SLOT) & 0x8000u) == 0) {
        int queueRandom = 0;
        primaryHandle = slotHandle(PRIMARY_SLOT);

        if (primaryHandle == 0) {
            if ((TU16(PRIMARY_SLOT + SLOT_ARG0) & 1u) != 0 &&
                T16(PENDING_TRACK_ID) == -1) {
                trackStartImmediate_Metropolis(
                    T16(PRIMARY_SLOT + SLOT_TRACK_ID),
                    T16(PRIMARY_SLOT + SLOT_ARG0),
                    T16(PRIMARY_SLOT + SLOT_ARG1));
            } else if ((TU16(PRIMARY_SLOT + SLOT_ARG0) & 1u) != 0 &&
                       T32(PRIMARY_SLOT + SLOT_SAMPLE_RATE) < 3000 &&
                       T32(PRIMARY_SLOT + SLOT_RETRY_COUNT) < 2) {
                queueRandom = 1;
            }
        } else if (primaryHandle != -1 &&
                   slotState(PRIMARY_SLOT) == 8) {
            queueRandom = 1;
        } else if ((TU16(PRIMARY_SLOT + SLOT_ARG0) & 1u) != 0 &&
                   T32(PRIMARY_SLOT + SLOT_SAMPLE_RATE) < 3000 &&
                   T32(PRIMARY_SLOT + SLOT_RETRY_COUNT) < 2) {
            queueRandom = 1;
        }

        if (queueRandom) {
            int pick = randomIntRangeInclusive_Metropolis(
                1, g_trackRangeCount - 2);
            int baseTwice = g_trackRangeBase * 2;
            int next =
                (T16(PRIMARY_SLOT + SLOT_TRACK_ID) - baseTwice + pick * 2) %
                    (g_trackRangeCount * 2) +
                baseTwice;
            trackQueueNextImmediate_Metropolis(
                next,
                T16(PRIMARY_SLOT + SLOT_ARG0),
                T16(PRIMARY_SLOT + SLOT_ARG1));
        }
    }

    if (vaFastDecTimeInt_Metropolis(
            (int *)(g_trackRuntime_Metropolis + TRANSITION_TIMER)) != 0 &&
        T16(PENDING_TRACK_ID) != -1 && T16(TRANSITION_MODE) == 0) {
        if (T16(PRIMARY_SLOT + SLOT_TRACK_ID) == T16(PENDING_TRACK_ID)) {
            T16(PENDING_TRACK_ID) = -1;
        } else if (T16(PENDING_TRANSITION_ID) == -1) {
            if ((slotStateBits(PRIMARY_SLOT) & 0x8000u) == 0) {
                T16(TRANSITION_MODE) = 6;
                T32(QUEUED_SLOT + SLOT_SAMPLE_RATE) = 15;
                T32(TRANSITION_TOTAL) = 15;
            } else {
                T16(PRIMARY_SLOT + SLOT_STATE) = 5;
                T16(TRANSITION_MODE) = 3;
            }
            T32(TRANSITION_TIMER) = 300;
        } else if (vaTransitionTrackFunc_Metropolis(
                       T16(PENDING_TRACK_ID), T16(PENDING_TRANSITION_ID),
                       T16(PRIMARY_SLOT + SLOT_ARG0),
                       T16(PRIMARY_SLOT + SLOT_ARG1)) != 0) {
            T32(TRANSITION_TIMER) = 420;
        }
    }

    if (T32(QUEUED_STREAM_TRACK) >= 0) {
        if (slotHandle(STREAM_SLOT) == 0) {
            trackStartStreamSlot_Metropolis(
                T32(QUEUED_STREAM_TRACK), 0, T32(QUEUED_STREAM_SOUND),
                g_trackRuntime_Metropolis + STREAM_SLOT, 0x400);
            T32(QUEUED_STREAM_SOUND) = 0;
            T32(QUEUED_STREAM_TRACK) = -1;
        } else if ((unsigned short)(slotStateBits(STREAM_SLOT) - 6u) >= 2u) {
            T16(STREAM_SLOT + SLOT_STATE) = 5;
        }
    }

    primaryHandle = slotHandle(PRIMARY_SLOT);
    if (slotState(PRIMARY_SLOT) != 9 && primaryHandle != -1 &&
        (slotControlBits(PRIMARY_SLOT) & 0x8000u) == 0 &&
        (slotStateBits(PRIMARY_SLOT) & 0x8000u) == 0 &&
        (T16(PENDING_TRANSITION_ID) == -1 ||
         ((slotControlBits(QUEUED_SLOT) & 0x8000u) == 0 &&
          (slotStateBits(QUEUED_SLOT) & 0x8000u) == 0))) {
        switch ((short)(T16(TRANSITION_MODE) - 2)) {
        case 0: {
            int volume =
                T16(PRIMARY_SLOT + SLOT_ARG1) *
                (T32(TRANSITION_TOTAL) -
                 (T32(TRANSITION_ELAPSED) -
                  T32(QUEUED_SLOT + SLOT_SAMPLE_RATE))) /
                T32(TRANSITION_TOTAL);
            int canAdjust = 0;

            if (volume > 0) {
                if (slotState(QUEUED_SLOT) == 4) {
                    canAdjust = T16(QUEUED_SLOT + SLOT_AUX) != 0 ||
                                slotHandle(QUEUED_SLOT) != 0;
                } else {
                    canAdjust = slotHandle(QUEUED_SLOT) != 0;
                }
            }

            if (!canAdjust || slotHandle(PRIMARY_SLOT) == 0) {
                T16(TRANSITION_MODE) = 3;
                T16(PRIMARY_SLOT + SLOT_STATE) = 5;
            } else if (slotState(PRIMARY_SLOT) != 9) {
                int handle = slotHandle(PRIMARY_SLOT);
                T32(PRIMARY_SLOT + SLOT_HANDLE) = -1;
                func_0x00193ff8(
                    handle, 5, volume, 0, 0, 0,
                    LAB_00487af0,
                    (int *)(g_trackRuntime_Metropolis + PRIMARY_SLOT));
            }
            break;
        }

        case 1:
            if (slotState(PRIMARY_SLOT) == 0 &&
                (T16(QUEUED_SLOT + SLOT_AUX) != 0 ||
                 slotHandle(QUEUED_SLOT) == 0)) {
                trackStartLoopingSlot_Metropolis(
                    T16(PENDING_TRACK_ID),
                    T16(PRIMARY_SLOT + SLOT_ARG0),
                    T16(PRIMARY_SLOT + SLOT_ARG1));
                T16(TRANSITION_MODE) = 4;
                T16(PENDING_TRACK_ID) = -1;
            }
            break;

        case 2:
            if (slotState(PRIMARY_SLOT) == 3 &&
                (T32(QUEUED_SLOT + SLOT_SAMPLE_RATE) < T32(TRANSITION_TOTAL) ||
                 slotState(QUEUED_SLOT) != 4 ||
                 (T16(QUEUED_SLOT + SLOT_AUX) == 0 &&
                  slotHandle(QUEUED_SLOT) == 0))) {
                func_0x00194978(slotHandle(PRIMARY_SLOT));
                T16(TRANSITION_MODE) = 5;
                T16(PRIMARY_SLOT + SLOT_STATE) = 8;
            }
            break;

        case 3:
            if (slotState(QUEUED_SLOT) != 4 ||
                T16(QUEUED_SLOT + SLOT_AUX) == 0) {
                T16(TRANSITION_MODE) = 0;
            }
            break;

        case 4: {
            int volume =
                T16(PRIMARY_SLOT + SLOT_ARG1) *
                T32(QUEUED_SLOT + SLOT_SAMPLE_RATE) /
                T32(TRANSITION_TOTAL);
            int handle = slotHandle(PRIMARY_SLOT);
            T32(PRIMARY_SLOT + SLOT_HANDLE) = -1;
            func_0x00193ff8(
                handle, 5, volume, 0, 0, 0,
                LAB_00487af0,
                (int *)(g_trackRuntime_Metropolis + PRIMARY_SLOT));
            if (vaFastDecTimeInt_Metropolis(
                    (int *)(g_trackRuntime_Metropolis +
                            QUEUED_SLOT + SLOT_SAMPLE_RATE)) != 0) {
                T16(PRIMARY_SLOT + SLOT_STATE) = 5;
                T16(TRANSITION_MODE) = 3;
            }
            break;
        }
        }
    }

    refreshTrackGuardedWord();

    {
        int primaryVolume = (int)(g_trackPrimaryVolume_Metropolis * 1024.0f);
        if (slotState(PRIMARY_SLOT) == 4 && slotHandle(PRIMARY_SLOT) != -1) {
            func_0x00193fd8(
                slotHandle(PRIMARY_SLOT), 1, primaryVolume, 0, 0, 0);
        }
    }

    {
        int secondaryVolume = (int)(g_trackSecondaryVolume_Metropolis * 1024.0f);
        if (slotState(SECONDARY_SLOT) == 4 &&
            slotHandle(SECONDARY_SLOT) != -1 &&
            T32(SECONDARY_SLOT + SLOT_SOUND_INDEX) != -1) {
            soundSetHandleVolume_Metropolis(
                T32(SECONDARY_SLOT + SLOT_SOUND_INDEX), secondaryVolume);
        }
    }

    trackTickStreamSlot_Metropolis(g_trackRuntime_Metropolis + PRIMARY_SLOT);
    trackTickStreamSlot_Metropolis(g_trackRuntime_Metropolis + QUEUED_SLOT);
    trackTickStreamSlot_Metropolis(g_trackRuntime_Metropolis + SECONDARY_SLOT);
    trackTickStreamSlot_Metropolis(g_trackRuntime_Metropolis + STREAM_SLOT);

    savedTransferState = T16(TRANSFER_STATE);
    if (slotState(STREAM_SLOT) == 2 &&
        T32(STREAM_SLOT + SLOT_TIMEOUT) < 0) {
        if ((unsigned short)(slotStateBits(SECONDARY_SLOT) - 6u) >= 2u)
            T16(SECONDARY_SLOT + SLOT_STATE) = 5;
        T16(STREAM_SLOT + SLOT_STATE) = 5;
    } else {
        --T32(STREAM_SLOT + SLOT_TIMEOUT);
    }

    if (TU8(TRANSFER_BUSY) == 0) {
        T16(TRANSFER_STATE) = savedTransferState;
        if (T16(TRANSFER_STATE) == 2) {
            T16(TRANSFER_STATE) = 0;
            assetStartAsyncTransfer_Metropolis(
                (void *)T32(TRANSFER_DESTINATION),
                (void *)T32(TRANSFER_SOURCE),
                T32(TRANSFER_SECTOR_COUNT));
            if (T16(TRANSFER_STATE) == 0)
                T16(TRANSFER_STATE) = savedTransferState;
        }
    } else if (func_0x00194b28(1) == 0) {
        void (*callback)(unsigned int, int) =
            (void (*)(unsigned int, int))T32(TRANSFER_CALLBACK);
        unsigned int callbackArg = (unsigned int)T32(TRANSFER_CALLBACK_ARG);

        T16(TRANSFER_STATE) = 0;
        TU8(TRANSFER_BUSY) = 0;
        if (callback != 0) {
            T32(TRANSFER_CALLBACK_ARG) = 0;
            T32(TRANSFER_CALLBACK) = 0;
            callback(callbackArg, 0);
        }
    }
}
