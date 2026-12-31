/* shelf-compile-profile: g8_opt_stack_ps2eeas */

/* Moby animation sequences and colour pulses (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void mobyAnimRefreshFramePointers_Metropolis(Moby *m);

extern void mobyGetColorRgb_Metropolis(Moby *m, unsigned int *r, unsigned int *g,
                                       unsigned int *b);


/* mobyStartColorPulse  44 instructions
 * contract : (Moby *m, void *pulse) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Starting a pulse that is already running does NOT restart it -- it **rescales the
 * remaining time** into the new duration:
 *
 *     remaining = remaining * newDuration / oldDuration
 *
 * clamped to at least 1 so a shortening pulse cannot land on zero and appear
 * finished. The clamp tests the low 16 bits as a signed short, which is why it is a
 * shift-and-compare rather than a plain test.
 *
 * Only when no pulse is running does it capture the moby's current colour into
 * +0x04..+0x06. So the captured base colour survives retriggering, which is what
 * keeps a repeatedly-pulsed moby from drifting toward its pulse colour.
 *
 * Note the byte order of the capture: red to +0x04, green to +0x05, blue to +0x06,
 * but written in the order red, blue, green. Scheduling, not meaning.
 */
void mobyStartColorPulse_Metropolis(Moby *m, void *pulse)
{
    unsigned char *q = (unsigned char *)pulse;
    short remaining = *(short *)(q + 0x00);
    unsigned short newDuration;

    if (remaining != 0 && *(short *)(q + 0x02) == 0) {
        return;
    }

    newDuration = *(unsigned short *)(q + 0x0C);
    *(short *)(q + 0x02) = 0;
    *(short *)(q + 0x00) = (short)newDuration;

    if (remaining != 0) {
        short oldDuration = *(short *)(q + 0x0E);
        int scaled = (int)((float)(short)newDuration
                           * ((float)remaining / (float)oldDuration));

        *(short *)(q + 0x00) = (short)scaled;
        if ((short)scaled <= 0) {
            *(short *)(q + 0x00) = 1;
        }
    } else {
        unsigned int r, g, b;

        mobyGetColorRgb_Metropolis(m, &r, &g, &b);
        q[0x04] = (unsigned char)r;
        q[0x05] = (unsigned char)g;
        q[0x06] = (unsigned char)b;
    }
}


extern int vaCollLineFix_Metropolis(float *from, float *to, int mask, Moby *self, int flags);

extern int vaCollHotspot_Metropolis(void);


/* Two pairs of destination arrays, selected by the second argument. */
extern void **g_mobyBoundFuncMapA;
      /* 0x26e1c0 */
extern unsigned char g_mobyBoundIndexA[];
  /* 0x26e580 */
extern void **g_mobyBoundFuncMapB;
      /* 0x270850 */
extern unsigned char g_mobyBoundIndexB[];
  /* 0x270a50 */
extern int g_mobyBoundCountA;
   /* 0x2485c0 */
extern int g_mobyBoundCountB;
   /* 0x2485c4 */
extern unsigned int g_mobyClassIndex[];