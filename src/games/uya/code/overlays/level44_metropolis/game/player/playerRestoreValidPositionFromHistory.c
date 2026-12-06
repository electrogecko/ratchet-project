/* shelf-compile-profile: g8_opt_stack */

typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    char pad0[0xA0];
    u128 unkA0;
    char padB0[0x1DC0 - 0xB0];
    u128 unk1DC0[32];
    char pad1FC0[0x2348 - 0x1FC0];
    int unk2348;
    int unk234C;
} Player;

int playerTryResolvePositionFromHistorySample_Metropolis(Player *, int);

void playerRestoreValidPositionFromHistory_Metropolis(Player *a0) {
    int i;
    for (i = 0; i < 16; i++) {
        if (playerTryResolvePositionFromHistorySample_Metropolis(a0, i) == 1) {
            return;
        }
        if (a0->unk234C >= 2) {
            a0->unk234C--;
            a0->unk2348 = (a0->unk2348 + 31) % 32;
        }
        a0->unkA0 = *(u128 *)((a0->unk2348 << 4) + (unsigned int)a0 + 0x1DC0);
    }
}
