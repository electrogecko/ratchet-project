/* shelf-compile-profile: g8_opt_stack */
typedef unsigned char u8;
typedef struct {
    int unk0;
    void (*unk4)(void *);
    char pad8[0x88];
} EmitterA;
typedef struct {
    char pad0[0xB8];
    int unkB8;
    int unkBC;
} SoundMgr;
typedef struct {
    u8 unk0;
    u8 pad1[0x5F];
} AmbientRec;
extern SoundMgr D_1FE1A0;
extern AmbientRec D_2B5560[12];
void soundUpdateAmbientEmitterRecord_Metropolis(AmbientRec *);

void soundUpdateAmbientEmitterRecords_Metropolis(void) {
    int i;
    for (i = 0; i < D_1FE1A0.unkB8; i++) {
        EmitterA *e = (EmitterA *)(i * 0x90 + D_1FE1A0.unkBC);
        if (e->unk4 != 0) {
            e->unk4(e);
        }
    }
    for (i = 0; i < 12; i++) {
        if (D_2B5560[i].unk0 != 0) {
            soundUpdateAmbientEmitterRecord_Metropolis(&D_2B5560[i]);
        }
    }
}
