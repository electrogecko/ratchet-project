// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8

extern void playerSkinInitVariantClassData_Metropolis(void);
extern void guberObjectSetLocalHostAndCreateDeferredMasters_Metropolis(int, int);
extern void playerCreateLocalForSlot_Metropolis(int);
extern void vehicleWeaponNetEventInitPool_Metropolis(void);
extern void swingshotOrbRefreshTracking_Metropolis(void);
extern int uiRegisterHudCallbackSlot_Metropolis(int, void (*)(void), int);
extern void uiRenderMissionDefHudCallback_Metropolis(void);
extern void weaponClassApplyOverrideTableIfValid_Metropolis(void);
extern int func_003F9698(void *, void *, void *, const unsigned char *);
extern int (*D_00240770)(void *, void *, void *, const unsigned char *);

typedef struct { // 0x170
    /* 0x000 */ int pad[2];
    /* 0x008 */ int localHost;
    /* 0x00C */ char reserved[0x15D];
    /* 0x169 */ char flag;
    /* 0x16A */ char extra[2];
    /* 0x16C */ int network;
} State;

extern State D_001A5E50;
extern char D_1A5990[];
extern int *D_002412A0;

void vaEnterNetworkedGameplaySystems_Metropolis(void)
{
    int i, j;
    playerSkinInitVariantClassData_Metropolis();
    guberObjectSetLocalHostAndCreateDeferredMasters_Metropolis(D_001A5E50.localHost, D_001A5E50.network);
    for (i = 0; i < *D_002412A0; ++i) playerCreateLocalForSlot_Metropolis(i);
    for (j = 7; j >= 0; --j) D_1A5990[0xa4 + j] = 0;
    vehicleWeaponNetEventInitPool_Metropolis();
    swingshotOrbRefreshTracking_Metropolis();
    uiRegisterHudCallbackSlot_Metropolis(0, uiRenderMissionDefHudCallback_Metropolis, 0);
    D_001A5E50.flag = 0;
    weaponClassApplyOverrideTableIfValid_Metropolis();
    D_00240770 = func_003F9698;
}
