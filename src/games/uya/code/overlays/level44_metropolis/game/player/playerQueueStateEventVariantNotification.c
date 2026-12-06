/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef int s32;

typedef struct {
    u8 pad[0xA4];
    u8 flags[16];
} St;

extern St D_1A5990;
extern void playerQueueStateEventNotification_Metropolis(void *, s32);
extern void playerMarkStateEventBit_Metropolis(void *, s32);

void playerQueueStateEventVariantNotification_Metropolis(u8 *player, s32 a1, s32 a2) {
    if (D_1A5990.flags[*(s32 *)(player + 0x2544)] != 0) {
        playerQueueStateEventNotification_Metropolis(player, a2);
    } else {
        playerQueueStateEventNotification_Metropolis(player, a1);
    }
    playerMarkStateEventBit_Metropolis(player, a1);
}
