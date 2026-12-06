/* shelf-compile-profile: g8_opt_stack */
typedef unsigned char u8;
typedef struct {
    int unk0;
    u8 pad4[0x44];
    int unk48;
} Moby;
typedef struct {
    u8 pad0[0x50];
    int unk50;
} Event;
extern void *D_001DAC40;
Event *vaGuberEventCreate_Metropolis(void *, int, int, int);
void guberEventWriteBytes_Metropolis(Event *, void *, int);

void guberMobyQueueMasterRelease_Metropolis(Moby *a0, u8 a1, u8 a2) {
    u8 b[16];
    int id;
    Event *s0 = vaGuberEventCreate_Metropolis(D_001DAC40, 2, 0, 0);
    s0->unk50 = a0->unk48;
    id = a0->unk0;
    guberEventWriteBytes_Metropolis(s0, &id, 4);
    b[0] = a1;
    guberEventWriteBytes_Metropolis(s0, b, 1);
    b[0] = a2;
    guberEventWriteBytes_Metropolis(s0, b, 1);
}
