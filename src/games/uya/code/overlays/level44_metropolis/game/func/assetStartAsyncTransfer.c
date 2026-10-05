/* shelf-compile-profile: opt_stack */
/* Subsystem: func | Shelf: assetStartAsyncTransfer */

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