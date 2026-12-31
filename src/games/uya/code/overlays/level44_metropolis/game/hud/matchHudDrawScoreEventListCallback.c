typedef struct { int scorer, victim, icon, timer, duration; } Score;
typedef struct { char pad[428]; Score scores[3]; } Match;

extern Match D_0034F2E0;
extern int D_00248398, D_002415F0;
extern int *D_002412A0;
extern int D_001DACD8[16], D_001DAD18[4];
extern char (*D_002417C0)[16];
extern char D_002465B8[];
extern void vaFontSet_Metropolis(int);
extern char *vaUiMsgStringFunc_Metropolis(int);
extern void func_120048(char *, char *, char *, char *, char *);
extern int func_120884(char *);
extern void fontPrintScaled_Metropolis(float, float, long, char *, int, float);
extern int matchHudMapPseudoPlayerIdToLabelIndex_Metropolis(int);
extern void fontInvalidateGsTextureCache_Metropolis(void);
extern void vaVU0_addGSRegister_Metropolis(int, long);

int matchHudDrawScoreEventListCallback_Metropolis(void)
{
    char text[512];
    int i, font, y, step;
    float scale;

    if (D_00248398)
        return 0;

    y = 390;
    scale = 1.f;
    step = 15;
    switch (*D_002412A0) {
    case 1:
        y = 360;
        break;
    case 2:
        y = 162;
        scale = .68f;
        step = 12;
        break;
    case 3:
    case 4:
        y = 184;
        scale = .6f;
        step = 8;
        break;
    }

    font = D_002415F0;
    if (*D_002412A0 >= 2)
        vaFontSet_Metropolis(1);

    for (i = 0; i < (*D_002412A0 < 3 ? 3 : 2); i++) {
        int scorer, victim;
        if (D_0034F2E0.scores[i].duration > 0 || !D_0034F2E0.scores[i].timer)
            continue;

        victim = D_0034F2E0.scores[i].victim;
        scorer = D_0034F2E0.scores[i].scorer;
        if (victim >= 0 && scorer >= 0) {
            func_120048(text, D_002465B8,
                        D_002417C0[scorer],
                        vaUiMsgStringFunc_Metropolis(D_001DACD8[D_0034F2E0.scores[i].icon]),
                        D_002417C0[victim]);
            fontPrintScaled_Metropolis(15.f, y, (int)0x90ffffff, text,
                                       func_120884(text), scale);
            y += step;
        } else if (scorer < -1) {
            int label = matchHudMapPseudoPlayerIdToLabelIndex_Metropolis(scorer);
            register int offset __asm__("$3");

            if (label < 0)
                return 0;

            offset = label * 4;
            func_120048(text, D_002465B8,
                        vaUiMsgStringFunc_Metropolis(*(int *)((char *)D_001DAD18 + offset)),
                        vaUiMsgStringFunc_Metropolis(D_001DACD8[D_0034F2E0.scores[i].icon]),
                        D_002417C0[victim]);
            fontPrintScaled_Metropolis(15.f, y, (int)0x90ffffff, text,
                                       func_120884(text), scale);
            y += step;
        }
    }

    vaFontSet_Metropolis(font);
    fontInvalidateGsTextureCache_Metropolis();
    vaVU0_addGSRegister_Metropolis(71, 0x5340b);
    return 0;
}
