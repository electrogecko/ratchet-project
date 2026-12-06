/* shelf-compile-profile: g8_opt_stack */
typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long u64;
struct Track {
    u8 pad0[0x79A4];
    int a;
    u8 pad79A8[0x79B8 - 0x79A8];
    int b;
    u8 pad79BC[0x79E8 - 0x79BC];
    struct { int offset; int pad; } banks[8];
};
struct Snd {
    u8 pad0[0x90];
    u32 vals[16];
};
extern struct Track D_001F0B80;
extern struct Snd D_001FE1A0;
extern void func_193978(int, int, void (*)(int, u64), u64);

void func_00486038(int val, u64 out) {
    if ((int *)out != 0) *(int *)out = val;
}

void trackLoadGlobalHeader_Metropolis(void) {
    D_001FE1A0.vals[0] = 0xFFFFFFFFU;
    func_193978(D_001F0B80.b + D_001F0B80.a, 0, func_00486038, (u32)&D_001FE1A0.vals[0]);
}

void trackLoadAuxBank_Metropolis(int idx) {
    int off = D_001F0B80.banks[idx].offset;
    if (off != 0) {
        D_001FE1A0.vals[idx + 1] = 0xFFFFFFFFU;
        func_193978(off + D_001F0B80.a, 0, func_00486038, (u32)&D_001FE1A0.vals[idx + 1]);
    } else {
        D_001FE1A0.vals[idx + 1] = 0;
    }
}
