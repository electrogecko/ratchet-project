/* shelf-compile-profile: g8_opt_stack */
typedef unsigned char u8;
typedef unsigned int u32;
struct Unk1A5E50 { u8 pad0[8]; int unk08; };
extern struct Unk1A5E50 D_001A5E50;
void playerClearVehicleChildPendingState_Metropolis(u8 *player, int a1) {
    int next = a1 + 1;
    u8 *veh;
    if (next >= 8) {
        next = 0;
    }
    veh = *(u8 **)(player + 0x2528);
    if (veh != 0) {
        int st = *(int *)(player + 0x254C);
        if (st == 5 || st == 3) {
            *(u32 *)(veh + 0x2D8) = 0;
            if (D_001A5E50.unk08 == next) {
                *(u32 *)(*(u8 **)(player + 0x2528) + 0x2F8) |= 4;
                *(u32 *)(*(u8 **)(player + 0x2528) + 0x2F8) |= 2;
                *(u32 *)(*(u8 **)(player + 0x2528) + 0x2F8) &= ~0x20;
            }
        } else if (st == 6 || st == 4) {
            *(u32 *)(veh + 0x2DC) = 0;
        }
        *(u32 *)(player + 0x2528) = 0;
        *(u32 *)(player + 0x254C) = 0;
    }
}
