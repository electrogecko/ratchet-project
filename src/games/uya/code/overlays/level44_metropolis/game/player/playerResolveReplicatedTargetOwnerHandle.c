/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef unsigned int u32;
#define NULL 0

extern u8 *vaFindPlayerByHandle_Metropolis(u32);

void playerResolveReplicatedTargetOwnerHandle_Metropolis(u8 *player) {
    if (*(u8 *)(player + 0x1A14) == 0) {
        u8 *net = *(u8 **)(player + 0x2558);
        u32 handle = *(u32 *)(*(u8 **)(net + 4) + 0x50) ^ *(u32 *)0x240640;
        if (handle != 0xFFFFFFFFU) {
            u8 *other = vaFindPlayerByHandle_Metropolis(handle);
            if (other != NULL) {
                *(u32 *)(player + 0x1078) = *(u32 *)(other + 0x2524);
            }
        }
    }
}
