typedef unsigned char u8;
typedef struct Moby Moby;
typedef struct Player Player;
struct Moby {
    u8 pad[32], state, pad1[3];
    u8 *model;
    u8 pad2[27], sequence, pad3[28], flags, pad4[3];
    void (*update)(Moby *);
};

typedef struct {
    Moby *moby;
    u8 pad[23], age, pad1[4];
    int ticks, type, weapon;
    u8 pad2[36];
} Slot;

struct Player {
    u8 pad[20];
    void (**methods)(Player *, int);
    u8 pad1[1080];
    Slot slots[6];
    u8 pad2[3296];
    int mode;
    u8 pad3[1792], active;
};

extern int D_00248048;
extern void playerUpdateWeaponSlotInputAndMobyState_Metropolis(Player *, int);
extern void mobyAnimBlendToSequence_Metropolis(Moby *, int, int, int);
extern void playerDeactivateWeaponMobySlot_Metropolis(Player *, int, int);

void playerUpdateWeaponMobySlots_Metropolis(Player *player)
{
    int i;

    for (i = 0; i < 6; ++i) {
        /* Keep slot fields at fixed offsets from the indexed base. */
        Player *base = (Player *)(i * sizeof(Slot) + (unsigned int)player);
        Moby *moby = base->slots[0].moby;

        if (moby) {
            switch (base->slots[0].type) {
            case 2:
                base->slots[0].ticks++;
                playerUpdateWeaponSlotInputAndMobyState_Metropolis(player, i);
                if ((moby->flags & 2) && !moby->sequence && moby->model[12] > 1)
                    mobyAnimBlendToSequence_Metropolis(moby, 1, 0, 2);
                break;
            case 3:
                base->slots[0].age++;
                if ((moby->flags & 2) || i == 1 || i == 0)
                    playerDeactivateWeaponMobySlot_Metropolis(player, i, D_00248048 + 2);
                break;
            }

            player->methods[15](player, i);
            if (player->mode == 2 && player->active && i == 0 && player->slots[0].weapon != 10)
                continue;
            if (moby && moby->state != 254 && moby->state != 253 && i != 5 && moby->update)
                moby->update(moby);
        } else {
            playerUpdateWeaponSlotInputAndMobyState_Metropolis(player, i);
        }
    }
}
