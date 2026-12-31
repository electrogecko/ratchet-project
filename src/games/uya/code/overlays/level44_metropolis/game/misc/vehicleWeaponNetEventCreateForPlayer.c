// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
struct NetCfg
{
    int f0, f4, f8;
    char padC[0x164];
    int f170;
};

extern struct NetCfg D_1A5E50;
extern char *mobyGetOwnerPlayer_Metropolis(void *);
extern int *vehicleChildFindByOwner_Metropolis(void *);
extern int *family2ObjectFindByMoby_Metropolis(void *);
extern int vehicleWeaponNetEventCreate_Metropolis(int, int, int, int, int, int, int, int);

int vehicleWeaponNetEventCreateForPlayer_Metropolis(char *player, int a1, int a2, void *target, int a4)
{
    int targetUid;
    char *owner;
    if (D_1A5E50.f8 < 0 || D_1A5E50.f170 != 0)
    {
        return -1;
    }
    targetUid = 0;
    owner = mobyGetOwnerPlayer_Metropolis(target);
    if (owner != 0)
    {
        targetUid = *(int *)(*(char **)(*(char **)(owner + 0x2558) + 4) + 0x38);
    }
    else
    {
        int *vc = vehicleChildFindByOwner_Metropolis(target);
        if (vc != 0)
        {
            targetUid = *vc;
        }
        else
        {
            int *f2 = family2ObjectFindByMoby_Metropolis(target);
            if (f2 != 0)
            {
                targetUid = *f2;
            }
        }
    }
    return vehicleWeaponNetEventCreate_Metropolis(*(int *)(*(char **)(*(char **)(player + 0x2558) + 4) + 0x38), targetUid, a1, 1, 0, 0, a2, a4);
}
