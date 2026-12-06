/* shelf-compile-profile: g8_opt_stack */
typedef unsigned char u8;
typedef unsigned int u32;

struct Fam2Obj {
    u32 unk00;
    u8 pad04[0x2C];
    u8 unk30;
    u8 unk31;
    u8 pad32[0x3C - 0x32];
    u32 unk3C;
    u32 unk40;
};

struct Unk1A5E50 {
    u8 pad0[8];
    u32 unk08;
};

extern struct Fam2Obj D_337360[50];
extern struct Unk1A5E50 D_001A5E50;
extern int family2HostShouldMigrateToLocal_Metropolis(u32);
extern void family2ObjectQueueOwnerMigrationPacket_Metropolis(u32);

void family2ObjectMigrateAbandonedOwners_Metropolis(void) {
    int i;
    for (i = 0; i < 50; i++) {
        if (D_337360[i].unk31 == 1 && family2HostShouldMigrateToLocal_Metropolis(D_337360[i].unk3C) != 0) {
            D_337360[i].unk30 = 1;
            D_337360[i].unk3C = D_001A5E50.unk08;
            family2ObjectQueueOwnerMigrationPacket_Metropolis(D_337360[i].unk00);
        }
    }
}
