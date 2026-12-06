/* Match-setup loading UI state and localized text initialization
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char *g_matchSetupConfig_Metropolis;                  /* 0x2417c0 */
extern unsigned char g_matchSetupUiState_Metropolis[];                /* 0x34f680 */
extern int g_matchSetupFallbackValue_Metropolis;                      /* 0x2407b0 */
extern int g_matchSetupUseFallbackValue_Metropolis;                   /* 0x1a5fc0 */
extern int g_matchSetupRotatingSeed_Metropolis;                       /* 0x1a6454 */

extern void levelLoadSceneCore_Metropolis(int unused0, int unused1);
extern const char *vaUiMsgStringFunc_Metropolis(int messageId);
extern void func_0x001206f4(char *dst, const char *src);
extern void func_0x00120048(char *dst, const char *format, ...);
extern void matchSetupRefreshOptionEnabledFlags_Metropolis(void);
extern int matchSetupChooseTipMessageId_Metropolis(void);
extern int matchSetupIsWeaponEnabled_Metropolis(int weaponId);

enum {
    MATCH_MODE = 0x180,
    MATCH_FLAG_188 = 0x188,
    MATCH_FLAG_18F = 0x18F,
    MATCH_FLAG_194 = 0x194,
    MATCH_VALUE_196 = 0x196,
    MATCH_VALUE_197 = 0x197,
    MATCH_VALUE_198 = 0x198,
    MATCH_FLAG_19A = 0x19A,
    MATCH_FLAG_19B = 0x19B,
    MATCH_FLAG_19C = 0x19C,
    MATCH_FLAG_19F = 0x19F
};

static char *matchSetupText(int offset)
{
    return (char *)g_matchSetupUiState_Metropolis + offset;
}

static void matchSetupCopyMessage(int offset, int messageId)
{
    func_0x001206f4(matchSetupText(offset),
        vaUiMsgStringFunc_Metropolis(messageId));
}

/* levelLoadInitMatchSetupUiState  502 instructions
 * contract : () -> true; loads the scene, initializes match-setup animation state, resolves localized labels and configuration-dependent rows, refreshes enabled flags, selects a tip, and caches eight weapon states
 * confidence: high -- all 32-byte destinations/message ids, mode branches, hidden numeric format lanes, fallback-value selection, tip flow, and weapon order are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : localization copies and formats are unbounded; unsupported modes preserve stale text at +0x180/+0x1c0; several optional rows remain stale when disabled
 */
int levelLoadInitMatchSetupUiState_Metropolis(void)
{
    unsigned char *config;
    int mode;
    int value;

    levelLoadSceneCore_Metropolis(0, 0);
    config = g_matchSetupConfig_Metropolis;

    *(int *)(g_matchSetupUiState_Metropolis + 0x24) = 0;
    *(int *)(g_matchSetupUiState_Metropolis + 0x10) = 15;
    *(float *)(g_matchSetupUiState_Metropolis + 0x20) = -4.0f;
    *(int *)(g_matchSetupUiState_Metropolis + 0x30) = 0;
    *(int *)(g_matchSetupUiState_Metropolis + 0x38) = 0;
    *(int *)(g_matchSetupUiState_Metropolis + 0x34) = 0;
    *(int *)(g_matchSetupUiState_Metropolis + 0x28) = 0;
    *(int *)(g_matchSetupUiState_Metropolis + 0x14) = 0;
    *(int *)(g_matchSetupUiState_Metropolis + 0x6A4) = 0;
    *(int *)(g_matchSetupUiState_Metropolis + 0x0C) =
        *(short *)(config + 0x17C) % 10;

    matchSetupCopyMessage(0x040, 0x0BB1);
    matchSetupCopyMessage(0x060, 0x0BB2);
    matchSetupCopyMessage(0x080, 0x00DA);
    matchSetupCopyMessage(0x0A0, 0x0BB4);
    matchSetupCopyMessage(0x0C0, 0x00D8);
    matchSetupCopyMessage(0x0E0, 0x00D4);
    matchSetupCopyMessage(0x100, 0x18C4);
    matchSetupCopyMessage(0x120, 0x18C5);
    matchSetupCopyMessage(0x140, 0x18C6);
    matchSetupCopyMessage(0x160, 0x18C7);
    matchSetupCopyMessage(0x2C0, 0x116D);
    matchSetupCopyMessage(0x2E0, 0x0FE9);
    matchSetupCopyMessage(0x300, 0x0FEA);
    matchSetupCopyMessage(0x320,
        *(int *)(config + MATCH_MODE) == 1 ? 0x1656 : 0x0F52);
    matchSetupCopyMessage(0x340, 0x10E7);
    matchSetupCopyMessage(0x360, 0x1642);
    matchSetupCopyMessage(0x380, 0x1673);
    matchSetupCopyMessage(0x3A0, 0x0F37);
    matchSetupCopyMessage(0x3C0, 0x17F0);
    matchSetupCopyMessage(0x3E0, 0x17F1);
    matchSetupCopyMessage(0x400, 0x1931);
    matchSetupCopyMessage(0x420, 0x17F2);

    mode = *(int *)(config + MATCH_MODE);
    if (mode == 1) {
        func_0x00120048(matchSetupText(0x180), "%s (%s)",
            vaUiMsgStringFunc_Metropolis(0x10E2),
            vaUiMsgStringFunc_Metropolis(
                config[MATCH_VALUE_196] == 0 ? 0x1658 : 0x1659));
        if (config[MATCH_VALUE_198] == 0) {
            func_0x00120048(matchSetupText(0x1C0), "%s",
                vaUiMsgStringFunc_Metropolis(0x1657));
        } else {
            /* a2 still holds the tested byte at the shared assembly target. */
            func_0x00120048(matchSetupText(0x1C0), "%02d",
                config[MATCH_VALUE_198]);
        }
    } else if (mode == 0) {
        func_0x00120048(matchSetupText(0x180), "%s (%s)",
            vaUiMsgStringFunc_Metropolis(0x1024),
            vaUiMsgStringFunc_Metropolis(
                config[MATCH_VALUE_196] == 0 ? 0x1658 : 0x18B6));
        /* Retail does not initialize the +0x1c0 row in this mode. */
    } else if (mode == 2) {
        matchSetupCopyMessage(0x180, 0x1026);
        if (config[MATCH_VALUE_197] != 0) {
            func_0x00120048(matchSetupText(0x1C0), "%02d",
                config[MATCH_VALUE_197]);
        } else {
            matchSetupCopyMessage(0x1C0, 0x1328);
        }
    }
    /* Other mode values deliberately preserve both rows. */

    func_0x00120048(matchSetupText(0x1E0), "%s %s",
        vaUiMsgStringFunc_Metropolis(0x1642),
        vaUiMsgStringFunc_Metropolis(
            config[MATCH_FLAG_19F] == 0 ? 0x0F3F : 0x0F3E));
    func_0x00120048(matchSetupText(0x200), "%s",
        vaUiMsgStringFunc_Metropolis(
            config[MATCH_FLAG_188] == 0 ? 0x1674 : 0x1673));
    func_0x00120048(matchSetupText(0x220), "%s",
        vaUiMsgStringFunc_Metropolis(
            config[MATCH_FLAG_18F] == 0 ? 0x192D : 0x192E));
    func_0x00120048(matchSetupText(0x240), "%s",
        vaUiMsgStringFunc_Metropolis(
            config[MATCH_FLAG_194] == 0 ? 0x1934 : 0x1933));

    /* These destinations are only written when their feature is present. */
    if (config[MATCH_FLAG_19B] != 0)
        func_0x00120048(matchSetupText(0x260), "%s",
            vaUiMsgStringFunc_Metropolis(0x17F1));
    if (config[MATCH_FLAG_19A] != 0)
        func_0x00120048(matchSetupText(0x280), "%s",
            vaUiMsgStringFunc_Metropolis(0x1931));
    if (config[MATCH_FLAG_19C] != 0)
        func_0x00120048(matchSetupText(0x2A0), "%s",
            vaUiMsgStringFunc_Metropolis(0x192F));

    if (g_matchSetupUseFallbackValue_Metropolis == 0)
        value = (g_matchSetupRotatingSeed_Metropolis & 7) * 5;
    else
        value = g_matchSetupFallbackValue_Metropolis;
    *(int *)(g_matchSetupUiState_Metropolis + 0x6A4) = value;
    if (value == 0) {
        func_0x00120048(matchSetupText(0x1A0), "%s",
            vaUiMsgStringFunc_Metropolis(0x0F3F));
    } else {
        func_0x00120048(matchSetupText(0x1A0),
            vaUiMsgStringFunc_Metropolis(0x116B), value);
    }

    matchSetupRefreshOptionEnabledFlags_Metropolis();
    *(int *)(g_matchSetupUiState_Metropolis + 0x6A0) =
        matchSetupChooseTipMessageId_Metropolis();
    matchSetupCopyMessage(0x5A0,
        *(int *)(g_matchSetupUiState_Metropolis + 0x6A0));

    g_matchSetupUiState_Metropolis[0x6A8] =
        (unsigned char)matchSetupIsWeaponEnabled_Metropolis(3);
    g_matchSetupUiState_Metropolis[0x6A9] =
        (unsigned char)matchSetupIsWeaponEnabled_Metropolis(1);
    g_matchSetupUiState_Metropolis[0x6AA] =
        (unsigned char)matchSetupIsWeaponEnabled_Metropolis(2);
    g_matchSetupUiState_Metropolis[0x6AB] =
        (unsigned char)matchSetupIsWeaponEnabled_Metropolis(4);
    g_matchSetupUiState_Metropolis[0x6AC] =
        (unsigned char)matchSetupIsWeaponEnabled_Metropolis(5);
    g_matchSetupUiState_Metropolis[0x6AD] =
        (unsigned char)matchSetupIsWeaponEnabled_Metropolis(6);
    g_matchSetupUiState_Metropolis[0x6AE] =
        (unsigned char)matchSetupIsWeaponEnabled_Metropolis(9);
    g_matchSetupUiState_Metropolis[0x6AF] =
        (unsigned char)matchSetupIsWeaponEnabled_Metropolis(7);
    return 1;
}
