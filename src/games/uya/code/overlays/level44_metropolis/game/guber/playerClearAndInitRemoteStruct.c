/* shelf-compile-profile: opt_stack */

typedef signed char s8;
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
void memFill32_Metropolis(void *, u32, s32);
void playerInstallBaseVtable_Metropolis(void *);
extern s32 D_39E2E8;
void *playerClearAndInitRemoteStruct_Metropolis(u8 *arg0) {
    u8 *temp_a1;
    void *temp_v0;
    memFill32_Metropolis(arg0, 0U, 0x4DC0);
    playerInstallBaseVtable_Metropolis(arg0);
    temp_a1 = arg0 + 0x4760;
    temp_v0 = arg0 + 0x4300;
    *(void **)(arg0 + 0x14) = &D_39E2E8;
    *(void **)(arg0 + 0x2530) = temp_v0;
    *(void **)(arg0 + 0x2534) = temp_a1;
    *(u8 *)(temp_a1 + 0x557) = 0xFF;
    *(s32 *)(arg0 + 0x24AC) = 0;
    return temp_v0;
}
