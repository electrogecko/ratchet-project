/* Asynchronous disc-read pump (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void streamDmaPrepare_Metropolis(int selector);                       /* 0x1264e0 */
extern int streamDiscReadSync_Metropolis(int mode);                          /* 0x194b28 */
extern int streamDiscReadStart_Metropolis(
    int sector, int sectorCount, void *destination, unsigned char *options);  /* 0x194a60 */
extern int streamDiscReadGetError_Metropolis(void);                          /* 0x139048 */
extern void streamLogError_Metropolis(const char *message);                  /* 0x11e718 */

extern volatile int g_streamDiscReadPending_Metropolis;                      /* 0x2458e8 */
extern const char g_streamDiscSyncError_Metropolis[];                        /* 0x2458f0 */
extern const char g_streamDiscStartError_Metropolis[];                       /* 0x245908 */

#define DISC_READ_CURRENT_SECTOR 0x08

/* streamDiscReadPumpAsync  236 bytes / 59 instructions
 * contract : (state, destination, maxBytes) -> completed whole-sector byte count or zero
 * confidence: high -- both phases, three-byte option init, flag timing, errors, and return are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the fourth option byte is deliberate stack residue; platform interpretation is unknown
 *
 * ## START AND COMPLETION OCCUR ON DIFFERENT CALLS
 *
 * With no read pending, retail writes only option bytes `{100,0,0}`, leaving byte three untouched,
 * synchronizes mode zero, and starts `maxBytes>>11` sectors. Success merely sets the pending flag;
 * this call still returns zero. A pending call prepares selector two and polls sync mode one. A
 * nonzero poll keeps the pending flag set and returns zero.
 *
 * On sync result zero, the pending flag is cleared before querying the disc error. Error zero
 * advances current sector by the signed-shifted sector count and returns that count shifted back
 * by 11. An error logs and returns zero. Sub-sector remainder bytes are always discarded.
 */
int streamDiscReadPumpAsync_Metropolis(
    unsigned char *state, void *destination, int maxBytes)
{
    int sectors = maxBytes >> 11;

    if (g_streamDiscReadPending_Metropolis == 0) {
        unsigned char options[4];
        int started;

        options[0] = 100;
        options[1] = 0;
        options[2] = 0;
        /* options[3] is retail stack residue. */
        streamDiscReadSync_Metropolis(0);
        started = streamDiscReadStart_Metropolis(
            *(int *)(state + DISC_READ_CURRENT_SECTOR),
            sectors, destination, options);
        if (started == 0)
            streamLogError_Metropolis(g_streamDiscStartError_Metropolis);
        else
            g_streamDiscReadPending_Metropolis = 1;
        return 0;
    }

    streamDmaPrepare_Metropolis(2);
    if (streamDiscReadSync_Metropolis(1) != 0)
        return 0;

    g_streamDiscReadPending_Metropolis = 0;
    if (streamDiscReadGetError_Metropolis() != 0) {
        streamLogError_Metropolis(g_streamDiscSyncError_Metropolis);
        return 0;
    }
    *(int *)(state + DISC_READ_CURRENT_SECTOR) += sectors;
    return sectors << 11;
}
