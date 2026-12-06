/* shelf-compile-profile: g8_opt_stack */
typedef struct {
    char pad0[0x2544];
    unsigned char unk2544;
    char pad2545[0x44ED - 0x2545];
    unsigned char unk44ED;
    unsigned char unk44EE;
} Player;
typedef struct {
    char pad0[4];
    int unk4;
    char pad8[0x170 - 8];
    int unk170;
    char pad174[0x7D4 - 0x174];
    unsigned char unk7D4;
} NetSys;
extern NetSys D_001A5E50;
void func_14AD08(int, int, int, int, int, void *);

void playerSendHitReactionPacketLocal_Metropolis(Player *p, float *vec, int flag1, signed char val, int flag2) {
    struct {
        float x, y, z;
        unsigned char b0, b1, b2, b3;
    } pkt;
    pkt.b1 = p->unk2544;
    pkt.b0 = p->unk44ED;
    pkt.b2 = p->unk44EE;
    if (flag1 != 0) {
        pkt.b2 |= 0x40;
    }
    if (flag2 != 0) {
        pkt.b2 |= 0x20;
    }
    pkt.b1 |= (val + 1) << 4;
    pkt.x = vec[0];
    pkt.y = vec[1];
    pkt.z = vec[2];
    if (D_001A5E50.unk170 == 0) {
        func_14AD08(D_001A5E50.unk7D4 | 0x80, D_001A5E50.unk4, -1, *(int *)0x240764, 0x10, &pkt);
    }
}
