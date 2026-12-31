// shelf-compile-profile: g32_opt_stack_ps2eeas_g32
// shelf-hoist-only: D_001DAC44

typedef struct {
    char pad[9560];
    int *session;
} Player;

typedef struct {
    int uid, owner;
    char pad[36];
    unsigned char active, pad1[7];
    int master;
    char pad2[12];
    int host, target, pending;
    unsigned char flags, generation, pad3[2];
} Object;

extern Object D_0033FCC8[512];
extern Player *D_002494A0[8];
extern int D_001A5E50[], D_001DAC44;
extern void vaDeleteMaster_Metropolis(Object *);
extern void guberMobyQueueMasterGrant_Metropolis(Object *, int, int, int);

void guberMobyHandlePlayerLeft_Metropolis(int slot, int id)
{
    int i, replacement = -1;

    D_001DAC44 = D_001A5E50[74];

    for (i = slot + 1; i < 8; ++i) {
        Player *player = D_002494A0[i];
        if (player && *player->session != id)
            replacement = *player->session;
    }

    /* Retail keeps the last eligible session in each scan. */
    if (replacement == -1) {
        for (i = 0; i < slot; ++i) {
            Player *player = D_002494A0[i];
            if (player && *player->session != id)
                replacement = *player->session;
        }
    }

    for (i = 0; i < 512; ++i) {
        Object *obj = &D_0033FCC8[i];

        if (!obj->active)
            continue;
        if (obj->host == id) {
            if (obj->master == D_001A5E50[2])
                vaDeleteMaster_Metropolis(obj);
            obj->owner = -1;
            obj->master = -1;
            obj->target = -1;
            obj->pending = -1;
            obj->flags = 0;
            obj->generation = 1;
            obj->host = replacement;
        } else if (obj->host == D_001A5E50[2]) {
            if (obj->pending == id) {
                guberMobyQueueMasterGrant_Metropolis(obj, obj->target, obj->generation, (unsigned char)D_001A5E50[2]);
                obj->generation++;
                obj->pending = -1;
            } else if (obj->target == id) {
                obj->owner = -1;
                obj->master = -1;
                obj->target = -1;
                obj->pending = -1;
            }
        }
    }
}
