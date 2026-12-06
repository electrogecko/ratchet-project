/* shelf-compile-profile: g8_opt_stack */
typedef unsigned char u8;
typedef unsigned int u32;
typedef struct {
    int unk0;
    u8 pad4[0x2c];
    int unk30;
} Moby;
typedef struct {
    u32 unk0;
    int unk4;
    u8 pad8[0x48];
    int unk50;
} Event;
extern void *D_001DAC40;
Event *vaGuberEventCreate_Metropolis(void *, int, int, int);
void guberEventWriteBytes_Metropolis(Event *, void *, int);

void guberMobyQueueMasterGrant_Metropolis(Moby *a0, int a1, u8 a2, u8 a3) {
    u8 b[16];
    int id;
    Event *s0 = vaGuberEventCreate_Metropolis(D_001DAC40, 1, 0, 0);
    s0->unk50 = a1;
    id = a0->unk0;
    guberEventWriteBytes_Metropolis(s0, &id, 4);
    b[0] = a2;
    guberEventWriteBytes_Metropolis(s0, b, 1);
    b[0] = a3;
    guberEventWriteBytes_Metropolis(s0, b, 1);
    a0->unk30 = s0->unk4 + (s0->unk0 >> 13);
}
