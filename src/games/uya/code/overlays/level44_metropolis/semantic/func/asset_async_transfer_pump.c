/* Asset asynchronous transfer start, pump, and service callback
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char g_assetTransferStateBlock_Metropolis[]; /* 0x2257e0 */
extern unsigned char g_assetTransferLocaleByte_Metropolis;   /* 0x241264 */
extern int g_assetImmediateBusyState_Metropolis;              /* 0x2405a8 */
extern int g_assetImmediateRecoveryState_Metropolis;          /* 0x2405ac */

extern int streamDiscReadStart_Metropolis(
    int sector, int sectorCount, void *destination,
    unsigned char *options);
extern int func_0x00194c30(void);
extern void func_0x001264e0(int selector);
extern void trackUpdateStateMachine_Metropolis(void);
extern void trackHalt_Metropolis(void);       /* 0x194760 */
extern int trackDrainStep_Metropolis(void);   /* 0x193680 */
extern void func_0x00194758(void);
extern void fastBusyWait_Metropolis(int iterations);

#define TRANSFER_STATE       0x04
#define TRANSFER_FLAG        0x06
#define TRANSFER_SECTOR      0x08
#define TRANSFER_COUNT       0x10
#define TRANSFER_DESTINATION 0x14
#define TRANSFER_CALLBACK    0x18
#define TRANSFER_CONTEXT     0x1C
#define TRANSFER_OPTIONS     0x40

/* assetStartAsyncTransfer_Metropolis  37 instructions
 * contract : when idle and count is nonzero, clear callback slots, start a disc
 *            read, publish state/source/count/destination, and return count*2048
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : transfer globals and disc-read option storage are trusted; signed
 *            sector count is shifted as raw 32-bit bits on success
 *
 * ## CALLBACK/CONTEXT ARE CLEARED BEFORE START; TRANSFER STATE IS CLAIMED AFTER SUCCESS
 */
int assetStartAsyncTransfer_Metropolis(
    void *destination, int sector, int sectorCount)
{
    unsigned char *state = g_assetTransferStateBlock_Metropolis;

    if (*(short *)(state + TRANSFER_STATE) != 0 || sectorCount == 0)
        return 0;
    *(void **)(state + TRANSFER_CALLBACK) = 0;
    *(void **)(state + TRANSFER_CONTEXT) = 0;
    if (streamDiscReadStart_Metropolis(
            sector, sectorCount, destination, state + TRANSFER_OPTIONS) == 0) {
        return 0;
    }
    *(void **)(state + TRANSFER_DESTINATION) = destination;
    *(short *)(state + TRANSFER_STATE) = 1;
    *(int *)(state + TRANSFER_SECTOR) = sector;
    *(int *)(state + TRANSFER_COUNT) = sectorCount;
    return (int)((unsigned int)sectorCount << 11);
}

/* assetRunImmediateTransferPump_Metropolis  28 instructions
 * contract : clone the four option bytes, replace byte one with the live locale,
 *            clear two bootstrap globals, start one read, halt and drain once
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : start result is deliberately ignored; retail uses lwl/lwr and swl/swr
 *            for the four-byte option snapshot
 *
 * ## THIS IS ONE START/HALT/DRAIN SEQUENCE, NOT AN UNTIL-IDLE LOOP
 */
int assetRunImmediateTransferPump_Metropolis(
    void *destination, int sector, int sectorCount)
{
    union {
        unsigned char bytes[4];
        unsigned int word;
    } options;

    options.word = *(unsigned int *)(
        g_assetTransferStateBlock_Metropolis + TRANSFER_OPTIONS);
    options.bytes[1] = g_assetTransferLocaleByte_Metropolis;
    g_assetImmediateBusyState_Metropolis = 0;
    g_assetImmediateRecoveryState_Metropolis = 0;
    (void)streamDiscReadStart_Metropolis(
        sector, sectorCount, destination, options.bytes);
    trackHalt_Metropolis();
    (void)trackDrainStep_Metropolis();
    return 1;
}

/* assetPumpTransfersUntilIdle_Metropolis  41 instructions
 * contract : service transfer/track state once, or repeat with 10000-iteration
 *            waits while requested and transfer state remains nonzero; return state
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : callbacks may mutate live state between every call and reread
 *
 * ## WAIT MODE STILL SERVICES ONCE WHEN ALREADY IDLE; RETURN IS SIGNED SHORT STATE
 */
int assetPumpTransfersUntilIdle_Metropolis(int waitForIdle)
{
    unsigned char *state = g_assetTransferStateBlock_Metropolis;

    if (waitForIdle != 0) {
        do {
            trackUpdateStateMachine_Metropolis();
            trackHalt_Metropolis();
            (void)trackDrainStep_Metropolis();
            func_0x00194758();
            if (*(short *)(state + TRANSFER_STATE) == 0)
                break;
            fastBusyWait_Metropolis(10000);
        } while (*(short *)(state + TRANSFER_STATE) != 0);
    } else {
        trackUpdateStateMachine_Metropolis();
        trackHalt_Metropolis();
        (void)trackDrainStep_Metropolis();
        func_0x00194758();
    }
    return *(short *)(state + TRANSFER_STATE);
}

/* assetAsyncTransferServiceCallback_Metropolis  35 instructions
 * contract : service event one only, advance busy state to two while polling, or
 *            finish state and invoke the stored callback(context, flagWasZero)
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : callback/context are trusted and callback may reenter transfer logic
 *
 * ## NULL CALLBACK ON COMPLETION LEAVES CONTEXT LIVE; IDLE ENTRY CLEARS BOTH
 */
void assetAsyncTransferServiceCallback_Metropolis(int eventId)
{
    unsigned char *state = g_assetTransferStateBlock_Metropolis;
    void (*callback)(void *, int);
    void *context;
    int flagWasZero;

    if (eventId != 1)
        return;
    if (*(short *)(state + TRANSFER_STATE) == 0) {
        *(void **)(state + TRANSFER_CONTEXT) = 0;
        *(void **)(state + TRANSFER_CALLBACK) = 0;
        return;
    }
    if (func_0x00194c30() != 0) {
        *(short *)(state + TRANSFER_STATE) = 2;
        return;
    }

    func_0x001264e0(0);
    flagWasZero = state[TRANSFER_FLAG] == 0;
    callback = *(void (**)(void *, int))(state + TRANSFER_CALLBACK);
    *(short *)(state + TRANSFER_STATE) = 0;
    state[TRANSFER_FLAG] = 0;
    if (callback != 0) {
        context = *(void **)(state + TRANSFER_CONTEXT);
        *(void **)(state + TRANSFER_CONTEXT) = 0;
        *(void **)(state + TRANSFER_CALLBACK) = 0;
        callback(context, flagWasZero);
    }
}
