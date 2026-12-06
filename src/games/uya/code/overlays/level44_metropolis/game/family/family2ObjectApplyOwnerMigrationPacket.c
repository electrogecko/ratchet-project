/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;

typedef struct {
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
} MigPkt;

typedef struct {
    u8 pad0[0x30];
    u8 unk30;
    u8 pad31[0xb];
    int unk3c;
    int unk40;
} Fam2Obj;

extern int g_family2LocalOwnerHost_Metropolis;
extern Fam2Obj* family2ObjectFindByUid_Metropolis(int);

void family2ObjectApplyOwnerMigrationPacket_Metropolis(u8* buf) {
    MigPkt* pkt = (MigPkt*)(buf + 8);
    if (pkt->unk00 == 6) {
        int owner = pkt->unk0c;
        Fam2Obj* obj = family2ObjectFindByUid_Metropolis(pkt->unk04);
        if (obj != 0) {
            if (obj->unk40 < pkt->unk08) {
                obj->unk3c = owner;
            } else if (obj->unk40 == pkt->unk08) {
                if (obj->unk3c == owner || obj->unk3c < owner) {
                    return;
                }
                obj->unk3c = owner;
            } else {
                return;
            }
            if (owner == g_family2LocalOwnerHost_Metropolis) {
                obj->unk30 = 1;
            }
            obj->unk40 = pkt->unk08;
        }
    }
}
