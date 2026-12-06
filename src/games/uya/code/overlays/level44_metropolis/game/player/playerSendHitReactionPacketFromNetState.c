/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef int s32;
typedef float f32;

typedef struct {
    f32 x, y, z;
    u8 uC;
    u8 uD;
    u8 uE;
    u8 pad;
} HitPkt;

extern u8 D_1A5E50[];
extern void func_14AD08(s32, s32, s32, s32, s32, HitPkt *);

void playerSendHitReactionPacketFromNetState_Metropolis(u8 *player, f32 *pos, s32 flag) {
    HitPkt pkt;
    u8 *net = *(u8 **)(player + 0x2558);
    u8 b;
    u8 *g;
    pkt.uD = *(u8 *)(player + 0x2544);
    pkt.uC = *(u8 *)(net + 0xC34);
    b = *(u8 *)(net + 0xC31);
    pkt.uE = b;
    if (flag != 0) {
        pkt.uE = b | 0x40;
    }
    g = D_1A5E50;
    pkt.x = pos[0];
    pkt.y = pos[1];
    pkt.z = pos[2];
    if (*(s32 *)(g + 0x170) == 0) {
        func_14AD08(*(u8 *)(g + 0x7D4) | 0x80, *(s32 *)(g + 4), -1, *(s32 *)0x240764, 0x10, &pkt);
    }
}
