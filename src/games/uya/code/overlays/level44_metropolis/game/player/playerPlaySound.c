/* shelf-compile-profile: opt_stack */
typedef unsigned int u32;
typedef int s32;

extern s32 D_39EEA0[];
extern s32 playerSoundQueuePattern_Metropolis(s32);

s32 playerPlaySound_Metropolis(s32 idx) {
    if ((u32)idx < 0x62) {
        return playerSoundQueuePattern_Metropolis(D_39EEA0[idx]);
    }
    return -1;
}
