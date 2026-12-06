/* shelf-compile-profile: opt_stack_nosplit */
typedef unsigned char u8;
typedef struct {
    int f0;
    u8 pad4[0x44c];
    int f450;
} Player;
typedef struct {
    u8 pad0[0x90];
    int f90;
} Moby;
extern Player* D_002494A0[8];
void mobyResolveOwningPlayerAndHandle_Metropolis(Moby* a0, Player** a1) {
    int i;
    for (i = 0; i < 8; i++) {
        Player* p = D_002494A0[i];
        if (p != 0 && p->f450 == (int)a0) {
            *a1 = p;
            a0->f90 = p->f0;
            return;
        }
    }
    *a1 = 0;
}
