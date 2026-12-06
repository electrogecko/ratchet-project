/* shelf-compile-profile: g8_opt_stack */
typedef unsigned char u8;

typedef struct {
    u8 pad0[0x128];
    int unk128;
    u8 pad12C[0x44];
    int unk170;
    u8 pad174[0x539];
    u8 unk6AD[0x103];
    int unk7B0[16];
} Unk1A5E50;

extern Unk1A5E50 D_1A5E50;

int playerIsActiveOrRecentlyUpdated_Metropolis(u8 *player) {
    int ret = 0;

    if (D_1A5E50.unk170 != 0) {
        return 1;
    }
    if (player != 0) {
        if (player[0x1A14] != 0) {
            ret = 1;
        } else {
            int id = **(int **)(player + 0x2558);
            u8 slot = D_1A5E50.unk6AD[id];
            if (D_1A5E50.unk128 - D_1A5E50.unk7B0[slot] < 151) {
                ret = 1;
            }
        }
    }
    return ret;
}
