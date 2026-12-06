/* shelf-compile-profile: g8_opt_stack */
typedef struct {
    char pad0[0x10];
    int unk10;
    char pad14[0x30];
    unsigned short unk44;
} MobyClass;
typedef struct {
    char pad0[0x30];
    float unk30;
} Sub68;
typedef struct Moby {
    char pad0[0x20];
    unsigned char unk20;
    char pad21[3];
    MobyClass *unk24;
    char pad28[0xC];
    unsigned short unk34;
    char pad36[0x32];
    Sub68 *unk68;
    char pad6C[0x2C];
    int unk98;
    char pad9C[0xC];
    unsigned char unkA8;
} Moby;

void mobySetStateAndRememberPrevious_Metropolis(Moby *, int, int);
void weaponPickupDeleteLinkedHeldMoby_Metropolis(Moby *);
int weaponPickupIsOClass1af2_Metropolis(Moby *);
void weaponPickupEnsureLinkedHeldVisual_Metropolis(Moby *);

void weaponPickupDeleteOrDeactivateMoby_Metropolis(Moby *a0) {
    if (a0 != 0 && a0->unk20 != 0xFE && a0->unk20 != 0xFD) {
        Sub68 *s0 = a0->unk68;
        MobyClass *a1;
        mobySetStateAndRememberPrevious_Metropolis(a0, 1, -1);
        a1 = a0->unk24;
        a0->unk34 &= 0xFFBE;
        a0->unk34 |= (a1->unk44 & 0x1000);
        a0->unk98 = a1->unk10;
        a0->unkA8 = 0xFF;
        weaponPickupDeleteLinkedHeldMoby_Metropolis(a0);
        s0->unk30 = 1.0f;
        a0->unk34 |= 0x1000;
        if (weaponPickupIsOClass1af2_Metropolis(a0) != 0) {
            weaponPickupEnsureLinkedHeldVisual_Metropolis(a0);
        }
    }
}
