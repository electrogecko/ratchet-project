/* shelf-compile-profile: opt_stack_nosplit */
typedef unsigned char u8;

typedef struct Moby {
    u8 pad0[0x68];
    int* unk68;
    u8 pad6c[0x3e];
    short unkaa;
    u8 padac[0x54];
} Moby;

typedef void (*NotifyFn)(Moby*, int, Moby*);

extern Moby* D_002485DC;
extern NotifyFn* mobyCallOClassHelper18_Metropolis(int, int, int);

void teamControlNotifyLinkedMobies_Metropolis(Moby* moby, int a1, int a2) {
    int* p = moby->unk68;
    int i = 7;
    do {
        int idx = *p++;
        i--;
        if (idx >= 0) {
            Moby* m = &D_002485DC[idx];
            if (a2 != 0) {
                NotifyFn* fn = mobyCallOClassHelper18_Metropolis(m->unkaa, 0x04027572, 4);
                if (fn != 0) {
                    (*fn)(m, a1, moby);
                }
            } else {
                NotifyFn* fn = mobyCallOClassHelper18_Metropolis(m->unkaa, 0x04027571, 4);
                if (fn != 0) {
                    (*fn)(m, a1, moby);
                }
            }
        }
    } while (i >= 0);
}
