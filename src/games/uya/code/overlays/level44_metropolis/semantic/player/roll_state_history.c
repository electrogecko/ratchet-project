/* State history roll before a transition (Task 13, semantic reconstruction --
 * not linked). */
#include "uya_overlay_types.h"

extern unsigned char g_obfStoreA[];   /* 0x3b6fe0 -- stride 255, mod 510 */
extern unsigned char g_obfStoreC[];   /* 0x3a08a8 -- stride 193, mod 386 */
extern unsigned int g_obfClock;       /* 0x248048 */

#define P_STATE_TIMER   0x02F0
#define P_MARKER_A      0x19E4   /* primary state    -- store A */
#define P_MARKER_B      0x19E6   /* secondary state  -- store A */
#define P_PREV_A        0x19E7   /* store A */
#define P_HIST_STATE    0x19EC   /* 8 entries -- store C */
#define P_HIST_SEC      0x19F4   /* 8 entries -- store C */
#define P_HIST_TIME     0x19FC   /* 8 entries -- store C */
#define P_HIST_COUNT    0x1A04   /* store A */
#define P_PREV_B        0x1A08   /* store A */
#define P_PREV_TIME     0x1A09   /* store A */
#define P_PREV2_A       0x1A0A   /* store A */
#define P_PREV2_B       0x1A0B   /* store A */

#define HIST_MAX 8

static unsigned int decodeStep5(const unsigned char *store, int stride,
                                const unsigned char *field)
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
        buf[i] = store[((row + step) & 7) * stride + marker + 1];
    }
    key = *(unsigned int *)&buf[0]
          ^ (unsigned int)(field - (const unsigned char *)0);
    return *(unsigned int *)&buf[4] ^ key;
}

static void encodeStep5(unsigned char *store, int stride, int modulus,
                        unsigned char *field, unsigned int value)
{
    unsigned char buf[8];
    unsigned int address = (unsigned int)(field - (unsigned char *)0);
    unsigned int marker;
    unsigned int key;
    unsigned int row;
    int i;
    int step;

    if (*field == 0) {
        *field = ++store[0];
    } else {
        unsigned char old = *field;
        *field = store[1];
        store[1] = old;
    }
    marker = *field;
    key = *(unsigned int *)&store[((address * g_obfClock) % modulus) * 4];
    *(unsigned int *)&buf[0] = address ^ key;
    *(unsigned int *)&buf[4] = value ^ key;

    row = (address - marker) & 7;
    for (i = 0, step = 0; step < 40; i++, step += 5) {
        store[((row + step) & 7) * stride + marker + 1] = buf[i];
    }
}

#define decA(f)     decodeStep5(g_obfStoreA, 255, (f))
#define decC(f)     decodeStep5(g_obfStoreC, 193, (f))
#define encA(f, v)  encodeStep5(g_obfStoreA, 255, 510, (f), (v))
#define encC(f, v)  encodeStep5(g_obfStoreC, 193, 386, (f), (v))

/* playerRollStateHistoryBeforeTransition  1105 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Pushes the current state onto an eight-deep history and shifts a two-deep register,
 * so that whatever transition follows can be undone or inspected.
 *
 * ## TWO INDEPENDENT HISTORY MECHANISMS, NOT ONE
 *
 * An **eight-entry ring** at `+0x19ec` / `+0x19f4` / `+0x19fc` (state, secondary, timer),
 * shifted up by one and written at index 0 -- and a **two-deep shift register** in the
 * singleton fields:
 *
 *     +0x1a0a <- +0x19e7      (primary,   two frames back)
 *     +0x1a0b <- +0x1a08      (secondary, two frames back)
 *     +0x19e7 <- +0x19e4      (primary,   one frame back)
 *     +0x1a08 <- +0x19e6      (secondary, one frame back)
 *     +0x1a09 <- +0x2f0       (timer,     one frame back)
 *
 * The ring is the *log*; the shift register is the *undo*. `playerSnapshotNetworkState`
 * ships `+0x19e7` on the wire, and `playerCanEnterRequestedState` gates on it -- so the
 * shift register is the one that matters to other functions and the ring is local.
 *
 * ## Store C's modulus is 386, confirming the rule on the seventh store
 *
 * The ring uses `0x3a08a8`, stride 193, step 5, `(address * clock) % 386`. Every store in
 * the scheme now has an observed writer and every one obeys `2 * stride`.
 *
 * ## The count is clamped BEFORE the shift and again after
 *
 * `n = min(decode(+0x1a04), 7)` selects the shift length, and after the push the *stored*
 * count becomes `min(decode(+0x1a04) + 1, 8)` -- two different clamps against two
 * different bounds on the same field. Using one bound for both either loses the oldest
 * entry or overruns the array.
 *
 * ## The shift is a decode-and-encode per element, three arrays at once
 *
 * `hist[i+1] = hist[i]` for `i` from `n-1` down to 0, on all three arrays inside one loop
 * body -- six full gathers and six scatters per iteration, up to seven iterations. That
 * is roughly 900 of the 1105 instructions.
 *
 * ## The loop counts DOWN and the guard is `bgez`, so `n == 0` still runs once
 *
 * `$t2` starts at `n - 1`; a count of zero gives -1 and the initial `bltzl` skips the
 * loop entirely. But a count of 1 gives 0 and the body runs for index 0 -- writing
 * `hist[1] = hist[0]` before `hist[0]` is overwritten. The single-entry case is therefore
 * not a no-op.
 *
 * ## The timer goes into the history undecoded
 *
 * `+0x19fc[0]` and `+0x1a09` both take `p->+0x2f0` **directly** -- the only values in this
 * function that are not decoded from somewhere first. So the timer is plaintext going in
 * and obfuscated coming out.
 */
void playerRollStateHistoryBeforeTransition_Metropolis(unsigned char *p)
{
    unsigned int count;
    int n;
    int i;

    count = decA(p + P_HIST_COUNT);
    n = (count < HIST_MAX) ? (int)count : 7;

    for (i = n - 1; i >= 0; i--) {
        encC(p + P_HIST_STATE + i + 1,
             decC(p + P_HIST_STATE + i));
        encC(p + P_HIST_SEC + i + 1,
             decC(p + P_HIST_SEC + i));
        encC(p + P_HIST_TIME + i + 1,
             decC(p + P_HIST_TIME + i));
    }

    encC(p + P_HIST_STATE, decA(p + P_MARKER_A));
    encC(p + P_HIST_SEC, decA(p + P_MARKER_B));
    encC(p + P_HIST_TIME, (unsigned int)*(int *)(p + P_STATE_TIMER));

    encA(p + P_HIST_COUNT, decA(p + P_HIST_COUNT) + 1);
    if ((int)decA(p + P_HIST_COUNT) > HIST_MAX) {
        encA(p + P_HIST_COUNT, HIST_MAX);
    }

    encA(p + P_PREV2_A, decA(p + P_PREV_A));
    encA(p + P_PREV2_B, decA(p + P_PREV_B));
    encA(p + P_PREV_TIME, (unsigned int)*(int *)(p + P_STATE_TIMER));
    encA(p + P_PREV_A, decA(p + P_MARKER_A));
    encA(p + P_PREV_B, decA(p + P_MARKER_B));
}
