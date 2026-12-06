/* shelf-compile-profile: g8_opt_stack */
typedef unsigned char u8;

typedef struct {
    u8 pad0[0xD0];
    struct {
        u8 active;
        u8 pad[0x7F];
    } slots[52];
} SoundBank;

extern SoundBank D_001FE1A0;

int soundFindFreeHandleSlot_Metropolis(int flag) {
    int limit = 52;
    int i;

    if (!flag) {
        limit = 42;
    }
    for (i = 0; i < limit && D_001FE1A0.slots[i].active != 0; i++) {
    }
    return (i == limit) ? -1 : i;
}
