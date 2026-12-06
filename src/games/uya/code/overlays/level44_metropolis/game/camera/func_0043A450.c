/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 pad[0x124];
    void *m124;
    u8 pad2[0x460 - 0x128];
} CamSlot;

extern u8 D_24A040[];

void func_0043A450(s32 idx)
{
    u8 *moby = (u8 *)((CamSlot *)(idx * 0x460 + D_24A040))->m124;
    if (moby != 0) {
        *(u32 *)(moby + 0x98) = *(u32 *)(*(u8 **)(moby + 0x24) + 0x10);
    }
}
