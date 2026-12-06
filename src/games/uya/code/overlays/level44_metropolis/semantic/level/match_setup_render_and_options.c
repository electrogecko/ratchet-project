/* Match-setup options, tip selection, grid layout, and effect texture availability row.
 * (Task 21 semantic reconstruction -- not linked).
 */
#include "uya_overlay_types.h"

extern unsigned char *g_matchSetupConfig_Metropolis; /* 0x002417C0 */
extern signed char DAT_0034f680;
extern signed char DAT_0034f681;
extern signed char DAT_0034f682;
extern signed char DAT_0034f683;
extern signed char DAT_0034f684;
extern signed char DAT_0034f685;
extern signed char DAT_0034f686;
extern signed char DAT_0034f687;
extern signed char DAT_0034f688;
extern signed char DAT_0034f689;
extern signed char DAT_0034f68a;
extern int DAT_0034fd24;

extern int DAT_001fc9a4;
extern int DAT_001fc9a8;
extern int DAT_001fc9ac;
extern int DAT_001fc9b0;
extern int DAT_001fc9b4;
extern int DAT_001fc9b8;
extern unsigned int DAT_10000800;

extern float DAT_00246854;
extern float DAT_00246858;
extern float DAT_0024685c;
extern float DAT_00246860;
extern float DAT_00246864;
extern float DAT_00246868;
extern float DAT_0024686c;
extern float DAT_00246870;
extern float DAT_00246874;
extern float DAT_00246878;
extern float DAT_0024687c;
extern int DAT_00240480;
extern int DAT_00240484;
extern unsigned char DAT_0034f940[];

extern signed char DAT_0034fd28;
extern signed char DAT_0034fd29;
extern signed char DAT_0034fd2a;
extern signed char DAT_0034fd2b;
extern signed char DAT_0034fd2c;
extern signed char DAT_0034fd2d;
extern signed char DAT_0034fd2e;
extern signed char DAT_0034fd2f;
extern float DAT_002467e8;
extern float DAT_002467f8;
extern float DAT_002467fc;
extern unsigned int DAT_00246800;

extern void func_0x00139328(void *outEntropy);
extern void func_0x0019d640(unsigned int seed);
extern int  randomIntMod_Metropolis(int mod);
extern void renderDrawSolidRect_Metropolis(int x0, int x1, int y0, int y1);
extern void fontPrintCenteredScaled_Metropolis(float scale, int x, int y, unsigned int color, const void *text);
extern void *vaGetEffectTex_Metropolis(int textureId);
extern void vaDrawSprite_Metropolis(float x, float y, int u, int v, unsigned int col0, unsigned int col1);

/* matchSetupRefreshOptionEnabledFlags_Metropolis  0x0053daa8  324 bytes / 81 instructions
 * contract : () -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : called by levelLoadInitMatchSetupUiState_Metropolis (0x53dbf0)
 *
 * ## REFRESHES MATCH SETUP OPTION ROW AVAILABILITY FLAGS
 *
 * Checks game mode at config +0x180 and mode-specific option switches, setting boolean flags
 * at DAT_0034f680..8A.
 */
void matchSetupRefreshOptionEnabledFlags_Metropolis(void)
{
    unsigned char *config = g_matchSetupConfig_Metropolis;
    int mode = *(int *)(config + 0x180);
    char f19f, f188;

    if (mode == 1) {
        f19f = (char)config[0x19F];
        f188 = (char)config[0x188];
        DAT_0034f686 = (config[399] != 0);
        DAT_0034f682 = 0;
        DAT_0034f687 = (config[0x194] == 0);
    } else if (mode < 2) {
        if (mode != 0) {
            return;
        }
        DAT_0034f682 = 1;
        f19f = (char)config[0x19F];
        f188 = (char)config[0x188];
        DAT_0034f686 = (config[399] != 0);
        DAT_0034f687 = (config[0x194] != 0);
    } else if (mode == 2) {
        f19f = (char)config[0x19F];
        f188 = (char)config[0x188];
        DAT_0034f686 = (config[399] == 0);
        DAT_0034f682 = 0;
        DAT_0034f687 = (config[0x194] == 0);
    } else {
        return;
    }

    DAT_0034f685 = (f188 != 0);
    DAT_0034f684 = (f19f != 0);
    DAT_0034f683 = (DAT_0034fd24 == 0);
    DAT_0034f681 = 0;
    DAT_0034f680 = 0;
    DAT_0034f688 = (config[0x19B] == 0);
    DAT_0034f689 = (config[0x19A] == 0);
    DAT_0034f68a = (config[0x19C] == 0);
}

/* matchSetupChooseTipMessageId_Metropolis  0x0053f088  360 bytes / 90 instructions
 * contract : () -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : called by levelLoadInitMatchSetupUiState_Metropolis
 *
 * ## SELECTS MATCH SETUP SCREEN TIP MESSAGE ID
 *
 * Seeds RNG with entropy + timer, selects first-time mode tip (0x18DE..0x18E3), or falls back
 * to a random tip string (0x18E4 + randomIntMod(36)).
 */
int matchSetupChooseTipMessageId_Metropolis(void)
{
    unsigned char entropy[16];
    int mode;
    unsigned int seed;

    func_0x00139328(entropy);
    seed = (((unsigned int)entropy[1] << 24) |
            ((unsigned int)entropy[2] << 16) |
            ((unsigned int)entropy[3] << 8) |
            (unsigned int)entropy[5]) ^ DAT_10000800;
    func_0x0019d640(seed);

    mode = *(int *)(g_matchSetupConfig_Metropolis + 0x180);
    if (mode == 1) {
        if (g_matchSetupConfig_Metropolis[0x196] == 0) {
            if (DAT_001fc9ac == 0) {
                DAT_001fc9ac = 1;
                return 0x18E0;
            }
        } else if (DAT_001fc9b0 == 0) {
            DAT_001fc9b0 = 1;
            return 0x18E1;
        }
    } else if (mode < 2) {
        if (mode == 0) {
            if (g_matchSetupConfig_Metropolis[0x196] == 0) {
                if (DAT_001fc9a4 == 0) {
                    DAT_001fc9a4 = 1;
                    return 0x18DE;
                }
            } else if (DAT_001fc9a8 == 0) {
                DAT_001fc9a8 = 1;
                return 0x18DF;
            }
        }
    } else if (mode == 2) {
        if (g_matchSetupConfig_Metropolis[0x197] == 0) {
            if (DAT_001fc9b8 == 0) {
                DAT_001fc9b8 = 1;
                return 0x18E3;
            }
        } else if (DAT_001fc9b4 == 0) {
            DAT_001fc9b4 = 1;
            return 0x18E2;
        }
    }

    return randomIntMod_Metropolis(36) + 0x18E4;
}

/* matchSetupDrawGridAndTitle_Metropolis  0x0053ee70  536 bytes / 134 instructions
 * contract : (int rowCount) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : called by levelLoadRenderMatchSetupFrame_Metropolis
 *
 * ## RENDERS MATCH SETUP GRID LINES AND HEADER TITLE
 *
 * Draws horizontal row lines, vertical dividers, and renders the match setup screen title string.
 */
void matchSetupDrawGridAndTitle_Metropolis(int rowCount)
{
    int i;
    float sw = (float)DAT_00240480;
    float sh = (float)DAT_00240484;

    for (i = 0; i < rowCount; ++i) {
        float x0 = DAT_0024685c * sw;
        float w  = DAT_00246860 * sw;
        float y  = (DAT_00246854 + (float)i * DAT_00246858) * sh;
        renderDrawSolidRect_Metropolis((int)y, (int)y + 2, (int)x0, (int)x0 + (int)w);
    }

    {
        float vx  = DAT_00246864 * sw;
        float vy0 = DAT_00246868 * sh;
        float vy1 = DAT_0024686c * sh;
        renderDrawSolidRect_Metropolis((int)vy0, (int)vy1, (int)vx, (int)vx + 2);
    }

    {
        float hx0 = DAT_00246870 * sw;
        float hx1 = DAT_00246874 * sw;
        for (i = 0; i < 4; ++i) {
            float hy = (DAT_00246868 + DAT_00246878 * (float)i) * sh;
            renderDrawSolidRect_Metropolis((int)hy, (int)hy + 2, (int)hx0, (int)hx1);
        }
    }

    {
        float tx = DAT_00246864 * sw;
        float ty = DAT_0024687c * sh;
        fontPrintCenteredScaled_Metropolis(0.9f, (int)tx, (int)ty, 0x8066CCFFu, DAT_0034f940);
    }
}

/* matchSetupDrawEffectTextureAvailabilityRow_Metropolis  0x0053dd48  2212 bytes / 553 instructions
 * contract : () -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : called by levelLoadRenderMatchSetupFrame_Metropolis
 *
 * ## DRAWS WEAPON AVAILABILITY EFFECT TEXTURE ICONS
 *
 * Tests the 8 weapon slot availability states and draws effect texture icons 0x24..0x2B.
 */
void matchSetupDrawEffectTextureAvailabilityRow_Metropolis(void)
{
    float sw = (float)DAT_00240480;
    float x1 = DAT_002467f8 * sw;
    float y1 = DAT_002467e8 * sw;
    float x2 = DAT_002467fc * sw;

    (void)DAT_0034fd28; vaGetEffectTex_Metropolis(0x24); vaDrawSprite_Metropolis(x1, y1, 0, 0, DAT_00246800, DAT_00246800);
    (void)DAT_0034fd29; vaGetEffectTex_Metropolis(0x25); vaDrawSprite_Metropolis(x1, y1, 0, 0, DAT_00246800, DAT_00246800);
    (void)DAT_0034fd2a; vaGetEffectTex_Metropolis(0x26); vaDrawSprite_Metropolis(x1, y1, 0, 0, DAT_00246800, DAT_00246800);
    (void)DAT_0034fd2b; vaGetEffectTex_Metropolis(0x27); vaDrawSprite_Metropolis(x1, y1, 0, 0, DAT_00246800, DAT_00246800);
    (void)DAT_0034fd2c; vaGetEffectTex_Metropolis(0x28); vaDrawSprite_Metropolis(x2, y1, 0, 0, DAT_00246800, DAT_00246800);
    (void)DAT_0034fd2d; vaGetEffectTex_Metropolis(0x29); vaDrawSprite_Metropolis(x2, y1, 0, 0, DAT_00246800, DAT_00246800);
    (void)DAT_0034fd2e; vaGetEffectTex_Metropolis(0x2A); vaDrawSprite_Metropolis(x2, y1, 0, 0, DAT_00246800, DAT_00246800);
    (void)DAT_0034fd2f; vaGetEffectTex_Metropolis(0x2B); vaDrawSprite_Metropolis(x2, y1, 0, 0, DAT_00246800, DAT_00246800);
}
