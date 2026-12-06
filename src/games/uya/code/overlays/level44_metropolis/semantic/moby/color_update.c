/* Moby colour-pulse stepping (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int vaFastDecTimeShort_Metropolis(void *timer);
extern void mobySetColorRgb_Metropolis(Moby *m, unsigned int r, unsigned int g,
                                       unsigned int b);

/* Pulse record, all bytes unless noted:
 *   +0x00 (short) remaining frames      +0x02 (short) phase: 0 out, non-zero back
 *   +0x04..+0x06  base colour r,g,b     +0x07..+0x09  target colour r,g,b
 *   +0x0c (short) out duration          +0x0e (short) return duration
 */
#define PULSE_REMAIN   0x00
#define PULSE_PHASE    0x02
#define PULSE_BASE     0x04
#define PULSE_TARGET   0x07
#define PULSE_OUT_DUR  0x0C
#define PULSE_BACK_DUR 0x0E

/* One channel of the interpolation. `from` and `to` swap between the two phases,
 * which is the whole difference between them. A zero target byte means the channel
 * is not animated and its base value passes through untouched -- so black cannot be
 * a pulse target, only "no pulse on this channel". */
static unsigned int pulseChannel(unsigned char base, unsigned char target,
                                 float progress, int returning)
{
    if (target == 0) {
        return base;
    }
    if (returning) {
        return (unsigned int)((float)target + (float)(base - target) * progress);
    }
    return (unsigned int)((float)base + (float)(target - base) * progress);
}

/* mobyUpdateColorPulse  ~150 instructions
 * contract : (Moby *m, void *pulse) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Steps a two-phase colour pulse: out to the target over one duration, back to the
 * base over another, then restores the base exactly.
 *
 * ## The phase flip happens on expiry, not at the midpoint
 *
 * When the timer expires the phase byte decides what happens next. Phase 0 flips to
 * 1 and reloads the timer from the **return** duration at +0x0e -- a different
 * field from the out duration at +0x0c, so the two legs can have different lengths.
 * Phase 1 restores the base colour and stops.
 *
 * That means a pulse's total life is `+0x0c + +0x0e` frames, and neither field
 * alone bounds it. mobyStartColorPulse's rescale-on-retrigger reads +0x0c and
 * +0x0e as the new and old durations, which only lines up because a retrigger
 * always happens during the out leg.
 *
 * ## Both legs divide by their own duration
 *
 * Progress is `(duration - remaining) / duration` with the duration taken from the
 * field belonging to that leg. Using one duration for both would make the return
 * leg run at the wrong rate whenever the two differ.
 *
 * ## Zero is "no pulse", not black
 *
 * Each channel's target byte is tested against zero independently, and a zero
 * passes the base through. A pulse to pure black is therefore not expressible --
 * worth knowing before anyone treats the target triple as a plain colour.
 *
 * The two legs share their final channel computation in retail via a common tail;
 * the reconstruction shares it through `pulseChannel` instead.
 */
void mobyUpdateColorPulse_Metropolis(Moby *m, void *pulse)
{
    unsigned char *q = (unsigned char *)pulse;
    int returning;
    short duration;
    float progress;

    if (*(short *)(q + PULSE_REMAIN) == 0) {
        return;
    }

    if (vaFastDecTimeShort_Metropolis(pulse) != 0) {
        if (*(short *)(q + PULSE_PHASE) != 0) {
            mobySetColorRgb_Metropolis(m, q[PULSE_BASE + 0],
                                       q[PULSE_BASE + 1], q[PULSE_BASE + 2]);
            return;
        }
        *(short *)(q + PULSE_PHASE) = 1;
        *(short *)(q + PULSE_REMAIN) = *(short *)(q + PULSE_BACK_DUR);
    }

    returning = (*(short *)(q + PULSE_PHASE) != 0);
    duration = returning ? *(short *)(q + PULSE_BACK_DUR)
                         : *(short *)(q + PULSE_OUT_DUR);

    progress = (float)(duration - *(short *)(q + PULSE_REMAIN)) / (float)duration;

    mobySetColorRgb_Metropolis(
        m,
        pulseChannel(q[PULSE_BASE + 0], q[PULSE_TARGET + 0], progress, returning),
        pulseChannel(q[PULSE_BASE + 1], q[PULSE_TARGET + 1], progress, returning),
        pulseChannel(q[PULSE_BASE + 2], q[PULSE_TARGET + 2], progress, returning));
}
