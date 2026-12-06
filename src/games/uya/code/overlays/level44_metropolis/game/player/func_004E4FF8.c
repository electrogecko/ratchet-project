/* shelf-compile-profile: g8_opt_stack */
typedef unsigned char u8;
typedef int u128 __attribute__((mode(TI)));
struct Player {
    u8 pad0[0xA0];
    u128 unkA0;
    u8 padB0[0x1DC0 - 0xB0];
    u128 unk1DC0;
    u8 pad1DD0[0x2348 - 0x1DD0];
    int unk2348;
    int unk234C;
};
void func_004E4FF8(struct Player *p) {
    p->unk2348 = 1;
    p->unk234C = 1;
    p->unk1DC0 = p->unkA0;
}
