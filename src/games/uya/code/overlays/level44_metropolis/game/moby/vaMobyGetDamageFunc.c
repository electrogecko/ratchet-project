// shelf-compile-profile: g8_opt_stack_vu0_nogcse_ps2eeas

typedef unsigned char u8;
typedef struct {
    int pad[9];
    unsigned int flags;
    int reserved[4];
    u8 *owner;
    int field3c;
} DamageRecord;
extern DamageRecord D_25FC80[];

DamageRecord *vaMobyGetDamageFunc_Metropolis(u8 *obj, unsigned int mask, int keep)
{
    u8 index = obj[168];
    DamageRecord *record;

    if (index == 255)
        return 0;
    record = D_25FC80 + index;
    if (record->owner != obj)
        return 0;
    if (record->flags & mask)
        return record;

    /* Only a matching owner may lose the index on a mask miss. */
    if (!keep)
        record->owner[168] = 255;
    return 0;
}
