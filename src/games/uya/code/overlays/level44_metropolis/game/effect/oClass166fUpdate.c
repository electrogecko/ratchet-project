#include "metropolis_quadword.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    char pad[112];
    u8 *slots[5];
    int period;
    char pad1[8];
    int timer, unused;
    u8 *hit;
    int unused1, source;
    u8 *tracking[5];
    int index, group;
} State;

extern short *D_0028EAA0[];
extern int D_00248618;
extern u8 *D_002485DC;
extern u8 *D_0025BA18[];
extern u8 D_001A5E50[];
extern void effect109dUpdate_Metropolis(void);
extern void effect109dDeferredTargetSearch_Metropolis(void);
extern void effect109dCreateFromEvent_Metropolis(void);
extern void effectActorRegisterOClassCallbacks_Metropolis(int, void (*)(void), void (*)(void), void (*)(void));
extern void mobyRegisterTrackedMoby_Metropolis(u8 *, int);
extern int vaCollMobysSphereFix_Metropolis(float *, float, int, u8 *, int);
extern void oClass166fRefreshTrackedMoby_Metropolis(u8 **, u8 **);
extern int oClass166fTrackedSlotsEmpty_Metropolis(State *);
extern void vaFastDecTimeInt_Metropolis(int *);
extern int oClass166fLinkedSourceIsCurrent_Metropolis(u8 *);
extern void effect109dGroupQueueCreateChildren_Metropolis(float *, int, int, u8 **, int, int, int);

void oClass166fUpdate_Metropolis(u8 *moby)
{
    int i;
    State *p = *(State **)(moby + 104);
    Vector point;

    moby[48] = 255;
    if (!moby[32]) {
        short *node;

        for (i = 0; i < 5; i++) {
            p->slots[i] = 0;
            p->tracking[i] = 0;
            effectActorRegisterOClassCallbacks_Metropolis(4253,
                effect109dUpdate_Metropolis, effect109dDeferredTargetSearch_Metropolis,
                effect109dCreateFromEvent_Metropolis);
        }

        /* The high bit ends a group after its final member. */
        node = D_0028EAA0[p->group];
        while ((p->group & 255) != 255 && p->group <= D_00248618 && node &&
               (node[-1] >= 0 || node == D_0028EAA0[p->group])) {
            u8 *obj = D_002485DC + ((*node & 0x7fff) << 8);
            if (!obj)
                break;
            mobyRegisterTrackedMoby_Metropolis(obj, -1);
            ++node;
        }

        if (p->period <= 0)
            p->period = 30;
        if (vaCollMobysSphereFix_Metropolis((float *)(moby + 16), 3.0f, 1, 0, 0))
            p->hit = D_0025BA18[0];
        moby[32] = 1;
    }

    if (D_001A5E50[360]) {
        for (i = 0; i < 5; i++)
            oClass166fRefreshTrackedMoby_Metropolis(&p->tracking[i], &p->slots[i]);
        if (oClass166fTrackedSlotsEmpty_Metropolis(p))
            vaFastDecTimeInt_Metropolis(&p->timer);
        if (p->timer > 0 || !oClass166fLinkedSourceIsCurrent_Metropolis(moby))
            return;
        if (vaCollMobysSphereFix_Metropolis((float *)(moby + 16), 3.0f, 1, p->hit, 0))
            return;
        *(UyaQuadword *)point = *(UyaQuadword *)(moby + 16);
        effect109dGroupQueueCreateChildren_Metropolis(
            point, p->group, -1, p->slots, -1, p->source, -1);
    }
    p->timer = (int)(p->period * 60.0f);
}
