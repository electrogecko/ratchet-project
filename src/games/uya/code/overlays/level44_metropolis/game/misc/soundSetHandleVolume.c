/* shelf-compile-profile: shared */

typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
struct SndEntry { u8 pad[0xCC]; s16 unkCC; };
extern u8 D_1FE1A0[];
s32 soundSetHandleVolume_Metropolis(s32 handle, s32 volume) {
    if ((u32)handle < 0x34U) {
        ((struct SndEntry *)(D_1FE1A0 + (handle << 7)))->unkCC = (s16)volume;
    }
    return 1;
}
