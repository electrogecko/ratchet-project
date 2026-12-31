#include "uya_overlay_types.h"

extern void mobyAnimTickMain_Metropolis(Moby *m);
extern void mobyRefreshTransformBoundsAndGrid_Metropolis(Moby *m);

extern Moby *D_002485DC;
extern Moby *D_002485E8;
extern int D_0028EEE0[];

#define MOBY_STATE_END   0xFF
#define MOBY_STATE_DEAD  0x80
#define MOBY_MODE_SKIP_CHAIN  0x02
#define MOBY_MODE_SKIP_ANIM   0x40
#define MOBY_MODE_SKIP_BOUNDS 0x04

void mobyBuildAndDispatchActiveUpdateChain_Metropolis(void)
{
    Moby *scan;
    Moby *prev = 0;
    Moby *m;
    unsigned char state;

    D_0028EEE0[0] = 0;
    D_002485E8 = 0;

    scan = D_002485DC;
    while ((state = *((unsigned char *)scan + 0x20)) != MOBY_STATE_END) {
        if (!(state & MOBY_STATE_DEAD)
            && !(scan->modeBits & MOBY_MODE_SKIP_CHAIN)) {
            if (prev != 0) {
                prev->pChain = scan;
            } else {
                D_002485E8 = scan;
            }
            prev = scan;
        }
        scan = (Moby *)((char *)scan + 0x100);
    }

    if (prev != 0) {
        prev->pChain = 0;
    }

    m = D_002485E8;
    while (m != 0) {
        if (*(signed char *)((char *)m + 0x20) >= 0) {
            void (*update)(Moby *);

            if (!(m->modeBits & MOBY_MODE_SKIP_ANIM)) {
                mobyAnimTickMain_Metropolis(m);
            }
            update = (void (*)(Moby *))m->pUpdate;
            if (update != 0 && !(m->modeBits & MOBY_MODE_SKIP_CHAIN)) {
                update(m);
            }
            if (!(m->modeBits & MOBY_MODE_SKIP_BOUNDS)) {
                mobyRefreshTransformBoundsAndGrid_Metropolis(m);
            }
        }
        m = m->pChain;
    }
}
