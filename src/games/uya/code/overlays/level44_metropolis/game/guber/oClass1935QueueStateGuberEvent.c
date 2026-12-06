/* shelf-compile-profile: opt_stack */
#include "uya_overlay_types.h"

typedef struct {
    char pad[80];
    int unk50;
} MobyPvar;

typedef struct {
    char pad[104];
    MobyPvar *pVar;
} MobyG;

void *guberEventCreateForMoby_Metropolis(MobyG *, int, int);
void guberEventWriteBytes_Metropolis(void *, void *, int);

void oClass1935QueueStateGuberEvent_Metropolis(MobyG *moby, int a1, int a2, float f12) {
    MobyPvar *pv = moby->pVar;
    void *ev = guberEventCreateForMoby_Metropolis(moby, 0, 0);
    unsigned char b[4];
    struct {
        float f;
        int v;
        int p;
    } s;
    s.f = f12;
    guberEventWriteBytes_Metropolis(ev, &s.f, 4);
    s.v = a2;
    guberEventWriteBytes_Metropolis(ev, &s.v, 4);
    s.p = pv->unk50;
    guberEventWriteBytes_Metropolis(ev, &s.p, 4);
    *(unsigned char *)&b = a1;
    guberEventWriteBytes_Metropolis(ev, &b, 1);
}
