/* shelf-compile-profile: g8_opt_stack */
typedef unsigned char u8;
struct Arg1 {
    u8 pad0[0x54C];
    u8 unk54C;
    u8 pad54D[0x557 - 0x54D];
    u8 unk557;
};
struct SoundBlockEntry {
    u8 unk00;
    u8 pad[15];
};
extern struct SoundBlockEntry g_playerSoundBlocks[][8];
int func_00438E68(int a0, struct Arg1 *a1) {
    int idx = 0;
    if (a1 != 0) {
        idx = (a1->unk54C << 2) + a1->unk557;
    }
    return g_playerSoundBlocks[idx][a0].unk00 != 0;
}
