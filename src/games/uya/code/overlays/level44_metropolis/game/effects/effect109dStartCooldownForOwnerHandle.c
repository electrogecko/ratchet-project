/* shelf-compile-profile: opt_stack_nosplit */
typedef unsigned char u8;
typedef struct {
    int f0;
    int f4;
} PVar;
typedef struct {
    u8 pad0[0x68];
    PVar* f68;
} Moby;
extern Moby* D_002495C0[8];
int effect109dGroupStartCooldown_Metropolis(Moby*);
int effect109dStartCooldownForOwnerHandle_Metropolis(int a0) {
    int i;
    for (i = 0; i < 8; i++) {
        Moby* m = D_002495C0[i];
        if (m != 0 && m->f68->f4 == a0) {
            return effect109dGroupStartCooldown_Metropolis(m);
        }
    }
    return 0;
}
