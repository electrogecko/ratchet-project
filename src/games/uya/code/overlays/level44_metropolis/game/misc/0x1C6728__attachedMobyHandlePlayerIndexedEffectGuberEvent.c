// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) Vec4;
struct Moby { char pad0[0x68]; int *pvar; };
struct Event { unsigned int header; };
extern unsigned char *D_2494A0[2];
extern char *D_002485DC;
extern void guberEventReadBytes_Metropolis(struct Event *, void *, int);
extern void playerBeginMoveToPositionSequence_Metropolis(unsigned char *, Vec4 *, char *, int, float);

void attachedMobyHandlePlayerIndexedEffectGuberEvent_Metropolis(struct Moby *moby, struct Event *ev)
{
    Vec4 pos;
    int playerIdx;
    float fval;
    int flag;
    int *pv = moby->pvar;
    if ((ev->header & 0xF) < 8)
    {
        guberEventReadBytes_Metropolis(ev, &playerIdx, 4);
        guberEventReadBytes_Metropolis(ev, &pos, 0x10);
        guberEventReadBytes_Metropolis(ev, &fval, 4);
        guberEventReadBytes_Metropolis(ev, &flag, 4);
        if (D_2494A0[playerIdx] != 0)
        {
            playerBeginMoveToPositionSequence_Metropolis(D_2494A0[playerIdx], &pos, D_002485DC + (*pv << 8), 0x3C, fval);
            D_2494A0[playerIdx][0x1A15] = flag;
        }
    }
}
