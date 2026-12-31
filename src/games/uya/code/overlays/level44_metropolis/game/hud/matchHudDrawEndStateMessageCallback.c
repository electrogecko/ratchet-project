typedef struct {
    char pad[424];
    int actor;
} Match;
extern Match D_001FD968;
extern char D_002465C8[];
extern int D_00248398, D_0034F4CC[], D_00242A94, D_00240480, D_00240484;
extern int *D_002412A0;
extern int D_002415F0;
extern char *vaUiMsgStringFunc_Metropolis(int);
extern char *matchHudGetEndStateActorLabelString_Metropolis(int);
extern void func_120048(char *, char *, char *);
extern void vaFontSet_Metropolis(int);
extern int fontGetTextWidthUnitScale_Metropolis(char *, int);
extern void renderDrawMessageBoxBorder_Metropolis(int, int, int, int, int, int);
extern void uiDrawHudBracketCorners_Metropolis(float, float, float, float, int, int);
extern void vaFontPrintFunc_Metropolis(float, float, unsigned long, char *, int, float, float, int, int, float, float, unsigned long);

int matchHudDrawEndStateMessageCallback_Metropolis(void)
{
    char text[64];
    unsigned color;
    int font;
    register int sign __asm__("$16");
    register int width __asm__("$3");

    if (D_00248398)
        return 0;

    color = 0x8066ccff;
    if (D_001FD968.actor != -1 && D_0034F4CC[0] != 1) {
        char *format = vaUiMsgStringFunc_Metropolis(7071);
        func_120048(text, format, matchHudGetEndStateActorLabelString_Metropolis(D_001FD968.actor));
    } else {
        func_120048(text, D_002465C8, vaUiMsgStringFunc_Metropolis(6238));
    }

    font = D_002415F0;
    if (*D_002412A0 > 1)
        vaFontSet_Metropolis(1);

    /* Bias negative widths before the shift to round toward zero. */
    width = (fontGetTextWidthUnitScale_Metropolis(text, -1) + 10);
    if (!D_00242A94) {
        int half;
        sign = (unsigned)width >> 31;
        half = (width + sign) >> 1;
        renderDrawMessageBoxBorder_Metropolis(D_00240484 / 2 - 120, D_00240484 / 2 - 100,
           D_00240480 / 2 - half, D_00240480 / 2 + half, 51, 0x331465b7);
        uiDrawHudBracketCorners_Metropolis(D_00240484 / 2 - 120, D_00240484 / 2 - 100,
           D_00240480 / 2 - half, D_00240480 / 2 + half, 51, 0x332299de);
        {
            float shadow = 2.f;
            register float scale __asm__("$f14") = 1.f;
            vaFontPrintFunc_Metropolis(D_00240480 / 2, D_00240484 / 2 - 118,
                color, text, -1, scale, scale, 1, 1, shadow, shadow, 0x80000000UL);
        }
    } else {
        int half;
        sign = (unsigned)width >> 31;
        half = (width + sign) >> 1;
        renderDrawMessageBoxBorder_Metropolis(D_00240484 / 2 - 60, D_00240484 / 2 - 40,
           D_00240480 / 2 - half, D_00240480 / 2 + half, 51, 0x331465b7);
        uiDrawHudBracketCorners_Metropolis(D_00240484 / 2 - 60, D_00240484 / 2 - 40,
           D_00240480 / 2 - half, D_00240480 / 2 + half, 51, 0x332299de);
        {
            float shadow = 2.f;
            register float scale __asm__("$f14") = 1.f;
            vaFontPrintFunc_Metropolis(D_00240480 / 2, D_00240484 / 2 - 58,
                color, text, -1, scale, scale, 1, 1, shadow, shadow, 0x80000000UL);
        }
    }

    vaFontSet_Metropolis(font);
    return 0;
}
