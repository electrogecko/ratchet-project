/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef int u128 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x86];
    short unk86;
} Sub50;
typedef struct {
    u8 pad0[0x50];
    Sub50 *unk50;
} Sub2530;
typedef struct {
    u8 pad0[0x3ec];
    float unk3ec;
    u8 pad3f0[0xc];
    int unk3fc;
    u8 pad400[0x1c];
    float unk41c;
    u8 pad420[0xba0];
    u128 unkfc0;
    float unkfd0;
    float unkfd4;
    float unkfd8;
    u8 padfdc[0xa38];
    u8 unk1a14;
    u8 pad1a15[0x9a3];
    float unk23b8;
    u8 pad23bc[4];
    u128 unk23c0;
    u8 pad23d0[0x160];
    Sub2530 *unk2530;
} Player;
void playerTurnTowardIdealThrust_Metropolis(Player *, int, float, float, float);

void playerUpdateTurnTowardIdealThrust_Metropolis(Player *p) {
    if (p->unk1a14 != 0 && p->unk2530->unk50->unk86 == 0x21) {
        return;
    }
    p->unkfd0 = p->unk23b8;
    p->unkfd4 = p->unk3ec;
    p->unkfc0 = p->unk23c0;
    playerTurnTowardIdealThrust_Metropolis(p, 0, 0.09f, 0.25f, 0.37815467f);
    p->unk41c = p->unkfd8;
    p->unk3ec = p->unkfd4;
    if (p->unkfd8 == 0.0f) {
        p->unk3fc++;
    } else {
        p->unk3fc = 0;
    }
}
