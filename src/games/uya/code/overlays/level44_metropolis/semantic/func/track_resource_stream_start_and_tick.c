/* Track resource lookup, stream-slot setup, and per-slot ticking
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void trackResolveLoadMode_Metropolis(int trackId, int *outMode); /* 0x486160 */
extern int soundFindFreeHandleSlot_Metropolis(int soundDefinition);     /* 0x4b75b0 */
extern void func_0x00194858(
    int rangeStart, int rangeEnd, int zeroA, int zeroB,
    int gainOrArg, int zeroC, int loadMode, int chainHandle,
    int stackZero, int mode,
    void (*callback)(int handle, void *slot), int *slot);
extern void trackTransitionLoadCallback_Metropolis(
    int handle, void *slot);                                            /* 0x487918 */

extern void func_0x00193e88(void);
extern void func_0x00194948(int handle);
extern void func_0x00194978(int handle);
extern void func_0x001949a8(
    int handle, void (*callback)(int, void *), void *slot);
extern void func_0x001949d8(
    int handle, void (*callback)(int, void *), void *slot);
extern void func_0x00193f70(
    int handle, void (*callback)(int, void *), void *slot);
extern void func_0x00194a08(
    int handle, void (*callback)(int, void *), void *slot);
extern int vaFastDecTimeShort_Metropolis(short *timer);                 /* 0x451ba8 */
extern void LAB_00487b30(int handle, void *slot);
extern void LAB_00487b48(int handle, void *slot);
extern void LAB_00487af0(int handle, void *slot);
extern void LAB_004878e8(int handle, void *slot);

extern unsigned char g_trackLocaleIndex_Metropolis;        /* 0x1a5a47 */
extern int g_trackDataBaseOffset_Metropolis;                /* 0x1f8584 */
extern int g_trackDataOffsets_Metropolis[];                 /* 0x1f8588 */
extern int g_trackSecondaryBaseOffset_Metropolis;           /* 0x1f1e04 */
extern unsigned char g_trackBand5000Offsets_Metropolis[];   /* 0x1f29f8 */
extern unsigned char g_trackBand4000Table_Metropolis[];     /* 0x0adb00 */
extern int g_trackLocaleBaseOffset_Metropolis;              /* 0x1f2dcc */
extern unsigned char g_trackBand1000Offsets_Metropolis[];   /* 0x1f2dd0 */
extern unsigned char g_trackBand7000Offsets_Metropolis[];   /* 0x1ec468 */
extern int g_trackLocalBaseOffset_Metropolis;               /* 0x1f9d9c */
extern unsigned char g_trackBand0000Table_Metropolis[];     /* 0x1f9da0 */

extern unsigned char g_soundHandleRecords_Metropolis[];     /* 0x1fe1a0 */
extern unsigned char g_soundRuntimeContext_Metropolis[];    /* 0x243590 */
extern unsigned short g_soundRuntimeContextHalf_Metropolis; /* 0x2435aa */

#define SLOT_HANDLE       0x00
#define SLOT_TRACK_ID     0x04
#define SLOT_GAIN         0x06
#define SLOT_ARG0         0x08
#define SLOT_STATE        0x0a
#define SLOT_CONTROL      0x0c
#define SLOT_TIMER        0x0e
#define SLOT_AUX_SHORT    0x10
#define SLOT_RETRY_COUNT  0x14
#define SLOT_SAMPLE_RATE  0x18
#define SLOT_SOUND_DEF    0x1c
#define SLOT_SOUND_INDEX  0x20
#define SLOT_TIMEOUT      0x24

typedef struct TrackQword {
    unsigned int word[4];
} TrackQword;

static unsigned int adjustedLocale(void)
{
    unsigned int locale = g_trackLocaleIndex_Metropolis;
    return locale != 0 ? locale - 1u : 0u;
}

static int loadInt(const unsigned char *base, int byteOffset)
{
    return *(const int *)(base + byteOffset);
}

/* trackResolveResource_Metropolis  151 instructions
 * contract : map a numeric track/resource ID to a start address and, for two
 *            locale-table bands only, an end address
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : seven independent address tables remain named by ID band. Negative
 *            IDs intentionally enter the `<1000` locale table. Several tables use
 *            the absolute ID in their byte formula rather than a normalized index.
 *
 * ## ONLY BANDS 0..999 AND 4000..4999 PRODUCE AN END ADDRESS
 *
 * Every other successful band writes start only and leaves the caller's initially
 * zero end untouched. Bands 1000/2000/6000/7000 use `max(locale-1,0)`, whereas the
 * paired 0/4000 bands use the current locale directly.
 */
void trackResolveResource_Metropolis(
    int trackId, int *outStart, int *outEnd)
{
    unsigned int locale = g_trackLocaleIndex_Metropolis;
    unsigned int priorLocale = adjustedLocale();
    int offset;

    *outStart = 0;
    *outEnd = 0;

    if (trackId >= 7000) {
        offset = loadInt(
            g_trackBand7000Offsets_Metropolis,
            trackId * 4 + (int)priorLocale * 0x640);
        if (offset != 0)
            *outStart = g_trackLocaleBaseOffset_Metropolis + offset;
        return;
    }

    if (trackId >= 6000) {
        int index = trackId + (int)priorLocale - 6000;
        offset = g_trackDataOffsets_Metropolis[index];
        if (offset != 0)
            *outStart = g_trackDataBaseOffset_Metropolis + offset;
        return;
    }

    if (trackId >= 5000) {
        offset = loadInt(
            g_trackBand5000Offsets_Metropolis,
            (trackId - 5000) * 8);
        if (offset != 0)
            *outStart = g_trackSecondaryBaseOffset_Metropolis + offset;
        return;
    }

    if (trackId >= 4000) {
        int entry = trackId * 0x14c + (int)locale * 8;
        int startOffset = loadInt(g_trackBand4000Table_Metropolis, entry);
        int endOffset;

        if (startOffset == 0)
            return;
        *outStart = g_trackSecondaryBaseOffset_Metropolis + startOffset;

        endOffset = loadInt(g_trackBand4000Table_Metropolis, entry + 4);
        if (endOffset != 0)
            *outEnd = g_trackSecondaryBaseOffset_Metropolis + endOffset;
        return;
    }

    if (trackId >= 3000) {
        offset = g_trackDataOffsets_Metropolis[trackId - 3000];
        if (offset != 0)
            *outStart = g_trackDataBaseOffset_Metropolis + offset;
        return;
    }

    if (trackId >= 2000) {
        int index = trackId + (int)priorLocale - 2000;
        offset = g_trackDataOffsets_Metropolis[index];
        if (offset != 0)
            *outStart = g_trackDataBaseOffset_Metropolis + offset;
        return;
    }

    if (trackId >= 1000) {
        int index = trackId + (int)priorLocale - 1000;
        offset = loadInt(g_trackBand1000Offsets_Metropolis, index * 4);
        if (offset != 0)
            *outStart = g_trackLocaleBaseOffset_Metropolis + offset;
        return;
    }

    {
        int entry = trackId * 0x14c + (int)locale * 8;
        int startOffset = loadInt(g_trackBand0000Table_Metropolis, entry);
        int endOffset;

        if (startOffset == 0)
            return;
        *outStart = g_trackLocalBaseOffset_Metropolis + startOffset;

        endOffset = loadInt(g_trackBand0000Table_Metropolis, entry + 4);
        if (endOffset != 0)
            *outEnd = g_trackLocalBaseOffset_Metropolis + endOffset;
    }
}

/* trackStartStreamSlot_Metropolis  113 instructions
 * contract : resolve a resource, allocate and prime a sound record, initialize a
 *            caller-selected 0x28-byte slot, and submit its asynchronous load
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the sound-definition argument is both an allocator key and, when
 *            nonzero, a pointer whose +0x10 qword seeds the sound record. Retail
 *            uses aligned lq/sq and passes twelve backend arguments.
 *
 * ## GHIDRA OMITTED THE FIFTH PUBLIC SHORT AND THE BACKEND LOAD MODE
 *
 * `gain` arrives in t0, is stored at slot +6 and sound-record +0xcc, and is then
 * forwarded back in backend t0. `trackResolveLoadMode` supplies backend t2 (2 for
 * IDs below 6000, 6 otherwise). Callback/slot occupy stack16/stack24.
 */
void trackStartStreamSlot_Metropolis(
    int trackId, short arg0, int soundDefinition,
    unsigned char *slot, short gain)
{
    int rangeStart;
    int rangeEnd;
    int loadMode;
    int soundIndex;
    unsigned char *record;
    unsigned int recordFlags = 0;

    if (*(int *)(slot + SLOT_HANDLE) != 0)
        return;

    trackResolveResource_Metropolis(trackId, &rangeStart, &rangeEnd);
    trackResolveLoadMode_Metropolis(trackId, &loadMode);
    if (rangeStart == 0)
        return;

    soundIndex = soundFindFreeHandleSlot_Metropolis(soundDefinition);
    if (soundIndex == -1)
        return;

    *(int *)(slot + SLOT_RETRY_COUNT) = 10;
    *(int *)(slot + SLOT_HANDLE) = -1;
    *(int *)(slot + SLOT_SAMPLE_RATE) = 48000;
    *(short *)(slot + SLOT_STATE) = 1;
    *(int *)(slot + SLOT_TIMEOUT) = 600;
    *(short *)(slot + SLOT_TRACK_ID) = (short)trackId;
    *(short *)(slot + SLOT_ARG0) = arg0;
    *(short *)(slot + SLOT_GAIN) = gain;
    *(short *)(slot + SLOT_AUX_SHORT) = 0;
    *(int *)(slot + SLOT_SOUND_DEF) = soundDefinition;
    *(int *)(slot + SLOT_SOUND_INDEX) = soundIndex;

    record = g_soundHandleRecords_Metropolis + soundIndex * 0x80;
    *(short *)(record + 0xca) = -1;
    *(short *)(record + 0xcc) = gain;
    *(unsigned short *)(record + 0xc8) = g_soundRuntimeContextHalf_Metropolis;
    *(unsigned char **)(record + 0xc4) = g_soundRuntimeContext_Metropolis;
    *(int *)(record + 0xdc) = soundDefinition;
    *(int *)(record + 0x100) = 0;
    *(unsigned long long *)(record + 0xf0) = 0;
    *(unsigned long long *)(record + 0xf8) = 0;

    if (soundDefinition == 0) {
        recordFlags = 0x11;
        *(unsigned long long *)(record + 0xe0) = 0;
        *(unsigned long long *)(record + 0xe8) = 0;
    } else {
        *(TrackQword *)(record + 0xe0) =
            *(const TrackQword *)((const unsigned char *)soundDefinition + 0x10);
        *(float *)(record + 0xe8) += 1.0f;
    }

    *(int *)(record + 0xc0) = -1;
    *(unsigned int *)(record + 0x118) = recordFlags;
    record[0xd0] = 8;
    *(short *)(record + 0xce) = 0;
    *(int *)(record + 0xd4) = 0;

    func_0x00194858(
        rangeStart, rangeEnd, 0, 0, gain, 0, loadMode, 0,
        0, 1, trackTransitionLoadCallback_Metropolis,
        (int *)slot);
}

/* trackTickStreamSlot_Metropolis  131 instructions
 * contract : synchronize pause state, advance transient states, register backend
 *            callbacks, and retire an idle track slot
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : four callbacks are internal code blocks rather than function-table
 *            entries. External backend calls can mutate the slot, so retail reloads
 *            state/handle after each call; this reconstruction does the same.
 *
 * ## STATE'S HIGH BIT MIRRORS CONTROL'S HIGH BIT
 *
 * A high control bit pauses the handle, sets state bit 0x8000, decrements +0x0e,
 * and changes control to four when the timer helper returns two. Clearing control
 * resumes the handle and XOR-clears that state bit. States outside 1/8/9 and 2/3
 * replace the handle with -1 before registering three completion callbacks.
 */
void trackTickStreamSlot_Metropolis(unsigned char *slot)
{
    short state = *(short *)(slot + SLOT_STATE);
    int handle;

    if (state == 9 ||
        (handle = *(int *)(slot + SLOT_HANDLE)) == 0 ||
        handle == -1) {
        if (state == 7) {
            *(short *)(slot + SLOT_STATE) = 0;
        } else if (*(int *)(slot + SLOT_HANDLE) == 0) {
            *(short *)(slot + SLOT_STATE) = 0;
        }
        goto finish;
    }

    if (state == 5) {
        if (handle == 0) {
            *(short *)(slot + SLOT_STATE) = 0;
        } else {
            func_0x00193e88();
            *(short *)(slot + SLOT_STATE) = 6;
        }
        if (*(int *)(slot + SLOT_HANDLE) == 0)
            goto finish;
    } else if (state == 6) {
        if (handle == 0) {
            *(short *)(slot + SLOT_STATE) = 0;
            if (*(int *)(slot + SLOT_HANDLE) == 0)
                goto finish;
        }
    } else if (*(int *)(slot + SLOT_HANDLE) == 0) {
        goto finish;
    }

    if ((*(unsigned short *)(slot + SLOT_CONTROL) & 0x8000u) != 0) {
        if ((*(unsigned short *)(slot + SLOT_STATE) & 0x8000u) == 0) {
            func_0x00194948(*(int *)(slot + SLOT_HANDLE));
            *(unsigned short *)(slot + SLOT_STATE) |= 0x8000u;
        }

        if (vaFastDecTimeShort_Metropolis(
                (short *)(slot + SLOT_TIMER)) == 2) {
            *(short *)(slot + SLOT_CONTROL) = 4;
        }

        if ((*(unsigned short *)(slot + SLOT_STATE) & 0x8000u) != 0)
            goto finish;
    } else if ((*(unsigned short *)(slot + SLOT_STATE) & 0x8000u) != 0) {
        func_0x00194978(*(int *)(slot + SLOT_HANDLE));
        *(unsigned short *)(slot + SLOT_STATE) ^= 0x8000u;
    }

    state = *(short *)(slot + SLOT_STATE);
    if (state != 1 && state != 8 && state != 9) {
        unsigned short stateBits = *(unsigned short *)(slot + SLOT_STATE);

        if ((unsigned short)(stateBits - 2u) > 1u) {
            int priorHandle = *(int *)(slot + SLOT_HANDLE);
            *(int *)(slot + SLOT_HANDLE) = -1;
            func_0x001949a8(priorHandle, LAB_00487b30, slot);
            func_0x001949d8(priorHandle, LAB_00487b48, slot);
            func_0x00193f70(priorHandle, LAB_00487af0, slot);
            goto finish;
        }

        if (*(int *)(slot + SLOT_HANDLE) != -1 && state == 2) {
            func_0x00194a08(
                *(int *)(slot + SLOT_HANDLE), LAB_004878e8, slot);
        }
    }

finish:
    if (*(short *)(slot + SLOT_STATE) == 0)
        *(short *)(slot + SLOT_TRACK_ID) = -1;
}
