/* shelf-compile-profile: g8_opt_stack_nosplit */
typedef unsigned char u8;
typedef struct {
    int unk0;
    int unk4;
    void *unk8;
} PVar;
typedef struct {
    u8 pad0[0x30];
    u8 unk30;
    u8 pad31[0x37];
    PVar *unk68;
} Moby;
typedef struct {
    int unk0;
} Anchor;
extern Anchor *D_2494A0[8];
extern Moby *D_2495C0[8];
Moby *vaMobyCreateFunc_Metropolis(int, int);
void family2ObjectNoopMaintenance_Metropolis(void);

void family2ObjectCreateLocalPlayerAnchors_Metropolis(void) {
    int i;
    for (i = 0; i < 8; i++) {
        Anchor *s0 = D_2494A0[i];
        if (s0 != 0) {
            Moby *m = vaMobyCreateFunc_Metropolis(0x173D, 0x150);
            PVar *pvar;
            D_2495C0[i] = m;
            m->unk30 = 0xFF;
            pvar = D_2495C0[i]->unk68;
            pvar->unk4 = s0->unk0;
            pvar->unk8 = s0;
            pvar->unk0 = 0;
        }
    }
    family2ObjectNoopMaintenance_Metropolis();
}
