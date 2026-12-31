#include "metropolis_match_setup.h"

extern int D_001A5E50[];
extern volatile int D_002407B0;
extern const char D_002467C8[], D_002467D0[], D_002467D8[], D_002467E0[];
extern void levelLoadSceneCore_Metropolis(int scene, int flags);
extern char *vaUiMsgStringFunc_Metropolis(int id);
extern char *func_1206F4(char *dst, const char *src);
extern int func_120048(char *dst, const char *fmt, ...);
extern void matchSetupRefreshOptionEnabledFlags_Metropolis(void);
extern int matchSetupChooseTipMessageId_Metropolis(void);
extern int matchSetupIsWeaponEnabled_Metropolis(int id);

int levelLoadInitMatchSetupUiState_Metropolis(void)
{
    levelLoadSceneCore_Metropolis(0, 0);
    D_0034F680.position[1] = 0.0f;
    D_0034F680.position[0] = -4.0f;
    D_0034F680.rotation[2] = D_0034F680.position[1];
    D_0034F680.rotation[1] = D_0034F680.position[1];
    D_0034F680.rotation[0] = D_0034F680.position[1];
    D_0034F680.positionZ = 0;
    D_0034F680.timer = 15;
    D_0034F680.phase = 0;
    D_0034F680.minutes = 0;
    D_0034F680.map = D_002417C0->scene % 10;

    func_1206F4(D_0034F680.names[0], vaUiMsgStringFunc_Metropolis(2993));
    func_1206F4(D_0034F680.names[1], vaUiMsgStringFunc_Metropolis(2994));
    func_1206F4(D_0034F680.names[2], vaUiMsgStringFunc_Metropolis(218));
    func_1206F4(D_0034F680.names[3], vaUiMsgStringFunc_Metropolis(2996));
    func_1206F4(D_0034F680.names[4], vaUiMsgStringFunc_Metropolis(216));
    func_1206F4(D_0034F680.names[5], vaUiMsgStringFunc_Metropolis(212));
    func_1206F4(D_0034F680.names[6], vaUiMsgStringFunc_Metropolis(6340));
    func_1206F4(D_0034F680.names[7], vaUiMsgStringFunc_Metropolis(6341));
    func_1206F4(D_0034F680.names[8], vaUiMsgStringFunc_Metropolis(6342));
    func_1206F4(D_0034F680.names[9], vaUiMsgStringFunc_Metropolis(6343));
    func_1206F4(D_0034F680.title, vaUiMsgStringFunc_Metropolis(4461));
    func_1206F4(D_0034F680.labels[0], vaUiMsgStringFunc_Metropolis(4073));
    func_1206F4(D_0034F680.labels[1], vaUiMsgStringFunc_Metropolis(4074));
    if (D_002417C0->mode == 1)
        func_1206F4(D_0034F680.labels[2], vaUiMsgStringFunc_Metropolis(5718));
    else
        func_1206F4(D_0034F680.labels[2], vaUiMsgStringFunc_Metropolis(3922));
    func_1206F4(D_0034F680.labels[3], vaUiMsgStringFunc_Metropolis(4327));
    func_1206F4(D_0034F680.labels[4], vaUiMsgStringFunc_Metropolis(5698));
    func_1206F4(D_0034F680.labels[5], vaUiMsgStringFunc_Metropolis(5747));
    func_1206F4(D_0034F680.labels[6], vaUiMsgStringFunc_Metropolis(3895));
    func_1206F4(D_0034F680.labels[7], vaUiMsgStringFunc_Metropolis(6128));
    func_1206F4(D_0034F680.labels[8], vaUiMsgStringFunc_Metropolis(6129));
    func_1206F4(D_0034F680.labels[9], vaUiMsgStringFunc_Metropolis(6449));
    func_1206F4(D_0034F680.labels[10], vaUiMsgStringFunc_Metropolis(6130));

    switch (D_002417C0->mode) {
    case 0:
        if (!D_002417C0->flags[18])
            func_120048(D_0034F680.mode, D_002467C8, vaUiMsgStringFunc_Metropolis(4132), vaUiMsgStringFunc_Metropolis(5720));
        else
            func_120048(D_0034F680.mode, D_002467C8, vaUiMsgStringFunc_Metropolis(4132), vaUiMsgStringFunc_Metropolis(6326));
        break;
    case 1:
        if (!D_002417C0->flags[18])
            func_120048(D_0034F680.mode, D_002467C8, vaUiMsgStringFunc_Metropolis(4322), vaUiMsgStringFunc_Metropolis(5720));
        else
            func_120048(D_0034F680.mode, D_002467C8, vaUiMsgStringFunc_Metropolis(4322), vaUiMsgStringFunc_Metropolis(5721));
        if (D_002417C0->flags[20])
            func_120048(D_0034F680.limit, D_002467D0, D_002417C0->flags[20]);
        else
            func_120048(D_0034F680.limit, D_002467D8, vaUiMsgStringFunc_Metropolis(5719));
        break;
    case 2:
        func_1206F4(D_0034F680.mode, vaUiMsgStringFunc_Metropolis(4134));
        if (D_002417C0->flags[19])
            func_120048(D_0034F680.limit, D_002467D0, D_002417C0->flags[19]);
        else
            func_1206F4(D_0034F680.limit, vaUiMsgStringFunc_Metropolis(4904));
        break;
    }

    if (D_002417C0->last)
        func_120048(D_0034F680.values[0], D_002467E0, vaUiMsgStringFunc_Metropolis(5698), vaUiMsgStringFunc_Metropolis(3902));
    else
        func_120048(D_0034F680.values[0], D_002467E0, vaUiMsgStringFunc_Metropolis(5698), vaUiMsgStringFunc_Metropolis(3903));
    if (D_002417C0->flags[4])
        func_120048(D_0034F680.values[1], vaUiMsgStringFunc_Metropolis(5747));
    else
        func_120048(D_0034F680.values[1], vaUiMsgStringFunc_Metropolis(5748));
    if (D_002417C0->flags[11])
        func_120048(D_0034F680.values[2], vaUiMsgStringFunc_Metropolis(6446));
    else
        func_120048(D_0034F680.values[2], vaUiMsgStringFunc_Metropolis(6445));
    if (D_002417C0->flags[16])
        func_120048(D_0034F680.values[3], vaUiMsgStringFunc_Metropolis(6451));
    else
        func_120048(D_0034F680.values[3], vaUiMsgStringFunc_Metropolis(6452));
    if (D_002417C0->flags[23])
        func_120048(D_0034F680.values[4], vaUiMsgStringFunc_Metropolis(6129));
    if (D_002417C0->flags[22])
        func_120048(D_0034F680.values[5], vaUiMsgStringFunc_Metropolis(6449));
    if (D_002417C0->flags[24])
        func_120048(D_0034F680.values[6], vaUiMsgStringFunc_Metropolis(6447));

    D_0034F680.minutes = 0;
    if (!D_001A5E50[92])
        D_0034F680.minutes = (D_001A5E50[385] & 7) * 5;
    else
        D_0034F680.minutes = D_002407B0;
    if (D_0034F680.minutes)
        func_120048(D_0034F680.time, vaUiMsgStringFunc_Metropolis(4459), D_0034F680.minutes);
    else
        func_120048(D_0034F680.time, vaUiMsgStringFunc_Metropolis(3903));
    matchSetupRefreshOptionEnabledFlags_Metropolis();

    D_0034F680.tipId = matchSetupChooseTipMessageId_Metropolis();
    func_1206F4(D_0034F680.tip, vaUiMsgStringFunc_Metropolis(D_0034F680.tipId));
    D_0034F680.weapons[0] = matchSetupIsWeaponEnabled_Metropolis(3);
    D_0034F680.weapons[1] = matchSetupIsWeaponEnabled_Metropolis(1);
    D_0034F680.weapons[2] = matchSetupIsWeaponEnabled_Metropolis(2);
    D_0034F680.weapons[3] = matchSetupIsWeaponEnabled_Metropolis(4);
    D_0034F680.weapons[4] = matchSetupIsWeaponEnabled_Metropolis(5);
    D_0034F680.weapons[5] = matchSetupIsWeaponEnabled_Metropolis(6);
    D_0034F680.weapons[6] = matchSetupIsWeaponEnabled_Metropolis(9);
    D_0034F680.weapons[7] = matchSetupIsWeaponEnabled_Metropolis(7);
    return 1;
}
