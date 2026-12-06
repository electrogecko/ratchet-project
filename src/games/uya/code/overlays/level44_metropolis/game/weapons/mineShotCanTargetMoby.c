/* shelf-compile-profile: opt_stack_nosplit */
typedef unsigned char u8;
typedef struct GuberVtbl {
    u8 pad0[0x1c];
    int (*f1c)(void*, int);
} GuberVtbl;
typedef struct {
    u8 pad0[3];
    u8 f3;
    u8 pad4[0x10];
    GuberVtbl* f14;
    u8 pad18[0x19fc];
    u8 f1a14;
} Guber;
typedef struct {
    u8 pad0[0xaa];
    short faa;
    u8 padac[0x12];
    u8 fbe;
} Moby;
Guber* vaGuberGetObjectByMoby_Metropolis(Moby*);
int mobyIsDynamicClassTag9_Metropolis(Moby*);
int mineShotCanTargetMoby_Metropolis(int a0, Moby* a1, Guber* a2) {
    short oclass;
    if (a1 == 0) {
        return 0;
    }
    if (a2 == 0) {
        a2 = vaGuberGetObjectByMoby_Metropolis(a1);
    }
    if (a2 == 0) {
        if (a0 == 0 && (a1->fbe & 8)) {
            return 1;
        }
        if (a0 == 1 && (a1->fbe & 0x10)) {
            return 1;
        }
        return 0;
    }
    if ((a2->f3 & 0xf) == 0 && a2->f1a14 == 0) {
        return 0;
    }
    if (a2->f14->f1c(a2, a0) != 0) {
        return 0;
    }
    if (mobyIsDynamicClassTag9_Metropolis(a1) != 0) {
        return 0;
    }
    oclass = a1->faa;
    if (oclass == 4220 || oclass == 4222 || oclass == 4290 || oclass == 4253) {
        if (a2->f14->f1c(a2, -1) != 0) {
            return 0;
        }
    }
    return 1;
}
