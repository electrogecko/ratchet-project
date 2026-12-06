/* shelf-compile-profile: opt_stack */
typedef struct {
    short unk00;
    short unk02;
    float unk04;
    float unk08;
    float unk0c;
    unsigned char pad10[0xa0];
} Tweaker;

typedef struct {
    unsigned char pad0[0x800];
    Tweaker t[12];
} Player;

void playerInitTweakers_Metropolis(Player* p) {
    p->t[0].unk00 = 9;
    p->t[1].unk00 = 10;
    p->t[2].unk00 = 11;
    p->t[3].unk00 = 4;
    p->t[4].unk00 = 22;
    p->t[5].unk00 = 23;
    p->t[6].unk00 = 7;

    p->t[0].unk02 = 0;
    p->t[0].unk04 = 0.0f;
    p->t[0].unk08 = 0.0f;
    p->t[0].unk0c = 1.0f;

    p->t[1].unk02 = 0;
    p->t[1].unk04 = 0.0f;
    p->t[1].unk08 = 0.0f;
    p->t[1].unk0c = 1.0f;

    p->t[2].unk02 = 0;
    p->t[2].unk04 = 0.0f;
    p->t[2].unk08 = 0.0f;
    p->t[2].unk0c = 1.0f;

    p->t[3].unk02 = 0;
    p->t[3].unk04 = 0.0f;
    p->t[3].unk08 = 0.0f;
    p->t[3].unk0c = 1.0f;

    p->t[4].unk02 = 0;
    p->t[4].unk04 = 0.1f;
    p->t[4].unk08 = 0.3f;
    p->t[4].unk0c = 1.0f;

    p->t[5].unk02 = 0;
    p->t[5].unk04 = 0.1f;
    p->t[5].unk08 = 0.3f;
    p->t[5].unk0c = 1.0f;

    p->t[6].unk02 = 0;
    p->t[6].unk04 = 0.1f;
    p->t[6].unk08 = 0.3f;
    p->t[6].unk0c = 1.0f;

    p->t[7].unk00 = 8;
    p->t[7].unk02 = 0;
    p->t[7].unk04 = 0.1f;
    p->t[7].unk08 = 0.3f;
    p->t[7].unk0c = 1.0f;

    p->t[8].unk00 = 13;
    p->t[8].unk02 = 0;
    p->t[8].unk04 = 0.0f;
    p->t[8].unk08 = 0.0f;
    p->t[8].unk0c = 1.0f;

    p->t[9].unk00 = 12;
    p->t[9].unk02 = 0;
    p->t[9].unk04 = 0.0f;
    p->t[9].unk08 = 0.0f;
    p->t[9].unk0c = 1.0f;

    p->t[10].unk00 = 6;
    p->t[10].unk02 = 0;
    p->t[10].unk04 = 0.0f;
    p->t[10].unk08 = 0.0f;
    p->t[10].unk0c = 1.0f;

    p->t[11].unk00 = 0;
    p->t[11].unk02 = 0;
    p->t[11].unk04 = 0.0f;
    p->t[11].unk08 = 0.0f;
    p->t[11].unk0c = 1.0f;
}
