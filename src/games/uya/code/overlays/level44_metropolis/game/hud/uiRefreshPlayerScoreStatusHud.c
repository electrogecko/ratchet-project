typedef struct {
    char pad[384];
    int mode;
    char pad2[19];
    signed char goal;
} Settings;

typedef struct {
    char pad[264];
    float maximum[2], gap[6], prior[2], gap2[6], current[2];
} Bars;

typedef struct {
    int limit, start;
    char pad[16];
    struct { short score, unused; } team[8];
    char pad2[352];
    short penalty[8];
    char pad3[100];
    Bars *bars;
    int *values;
} Match;

extern Settings *D_002417C0;
extern Match D_0034F2E0;
extern char D_00243AB0[], D_00243AB8[], D_00243AC8[], D_00243AD8[], D_00243AE0[];
extern char D_00248C20[8], D_00248C28[8], D_00248C30[8], D_002B23B0[][16];
extern int D_00248C00, D_00248C04, D_00248C10, D_00248C18;
extern int *D_002412A0, D_001A5F78[];
extern void vaWidgetSetTexture_Metropolis(int, int);
extern void vaWidgetSetPosition_Metropolis(int, float, float);
extern void vaWidgetSetScale_Metropolis(int, float, float);
extern void vaWidgetSetFrameContainerFlags_Metropolis(int, int, int);
extern int func_120048(char *, char *, ...);
extern void uiUpdateScoreBarPulseColor_Metropolis(int, int);
extern void vaWidgetSetColor_Metropolis(int, int);
extern int uiGetActiveGroupIndex_Metropolis(void);
extern void vaWidgetSetText_Metropolis(int, char *);

void uiRefreshPlayerScoreStatusHud_Metropolis(void)
{
    int remaining, minutes, seconds;
    int now;

    if (D_002417C0->mode == 1) {

        vaWidgetSetTexture_Metropolis(0x3000F, 0xED5B);
        vaWidgetSetPosition_Metropolis(0x30012, .83f, .08f);
        vaWidgetSetPosition_Metropolis(0x30013, .74f, .08f);
        vaWidgetSetPosition_Metropolis(0x30014, .825f, .062f);
        vaWidgetSetPosition_Metropolis(0x30015, .74f, .062f);
        vaWidgetSetScale_Metropolis(0x30012, .073f, .055f);
        vaWidgetSetScale_Metropolis(0x30013, .073f, .055f);
        vaWidgetSetScale_Metropolis(0x30014, .7f, .75f);
        vaWidgetSetScale_Metropolis(0x30015, .7f, .75f);
        vaWidgetSetFrameContainerFlags_Metropolis(0x3000C, 1, 1);
        vaWidgetSetFrameContainerFlags_Metropolis(0x30011, 1, 0);
        vaWidgetSetFrameContainerFlags_Metropolis(0x30010, 1, 0);
        vaWidgetSetFrameContainerFlags_Metropolis(0x30012, 1, 1);
        vaWidgetSetFrameContainerFlags_Metropolis(0x30013, 1, 1);
        vaWidgetSetFrameContainerFlags_Metropolis(0x30014, 1, 1);
        vaWidgetSetFrameContainerFlags_Metropolis(0x30015, 1, 1);
        vaWidgetSetFrameContainerFlags_Metropolis(0x30017, 1, 0);
        func_120048(D_00248C20, D_00243AB0,
                    ({ register int *scores __asm__("$3") = D_0034F2E0.values; scores[3]; }));
        func_120048(D_00248C28, D_00243AB0, D_0034F2E0.values[2]);
    } else if (D_002417C0->mode == 0) {
        float first, second, max;
        Bars *b;
        register float width __asm__("$f22");
        register int color __asm__("$5");
        register float height __asm__("$f21");

        vaWidgetSetTexture_Metropolis(0x3000F, 0xED33);
        /* End the texture call result lifetime before loading the bars. */
        __asm__("" : : : "$2");
        b = D_0034F2E0.bars;

        if (b->prior[0] != b->current[0]) {
            D_00248C00 = 60;
            __asm__("" : : : "memory");
        }
        if (D_0034F2E0.bars->prior[1] != D_0034F2E0.bars->current[1])
            D_00248C04 = 60;

        uiUpdateScoreBarPulseColor_Metropolis(0, 0x60FF0000);
        /* Keep width across the second pulse and load height after it. */
        width = .18f;
        color = 0x600000FF;
        __asm__("" : "+r"(color) : "f"(width) : "$4");
        uiUpdateScoreBarPulseColor_Metropolis(1, color);
        __asm__("" : : : "$f21");
        height = .02f;
        __asm__("" : : "f"(height) : "memory");

        max = D_0034F2E0.bars->maximum[1];
        second = D_0034F2E0.bars->current[1] / max;
        first = D_0034F2E0.bars->current[0] / D_0034F2E0.bars->maximum[0];
        vaWidgetSetScale_Metropolis(0x30011, second * width, height);
        vaWidgetSetScale_Metropolis(0x30010, first * width, height);
        vaWidgetSetColor_Metropolis(0x30010, D_00248C10);
        vaWidgetSetColor_Metropolis(0x30011, D_00248C18);
        vaWidgetSetFrameContainerFlags_Metropolis(0x3000C, 1, 1);
        vaWidgetSetFrameContainerFlags_Metropolis(0x30011, 1, 1);
        vaWidgetSetFrameContainerFlags_Metropolis(0x30010, 1, 1);
        vaWidgetSetFrameContainerFlags_Metropolis(0x30012, 1, 0);
        vaWidgetSetFrameContainerFlags_Metropolis(0x30013, 1, 0);
        vaWidgetSetFrameContainerFlags_Metropolis(0x30014, 1, 0);
        vaWidgetSetFrameContainerFlags_Metropolis(0x30015, 1, 0);
        vaWidgetSetFrameContainerFlags_Metropolis(0x30017, 1, 0);
    } else {
        int group, delta;

        vaWidgetSetTexture_Metropolis(0x3000F, 0xED3B);
        vaWidgetSetFrameContainerFlags_Metropolis(0x3000C, 1, 1);
        vaWidgetSetFrameContainerFlags_Metropolis(0x30011, 1, 0);
        vaWidgetSetFrameContainerFlags_Metropolis(0x30010, 1, 0);
        vaWidgetSetFrameContainerFlags_Metropolis(0x30012, 1, 0);
        vaWidgetSetFrameContainerFlags_Metropolis(0x30013, 1, 0);
        vaWidgetSetFrameContainerFlags_Metropolis(0x30014, 1, 0);
        vaWidgetSetFrameContainerFlags_Metropolis(0x30015, 1, 0);
        vaWidgetSetFrameContainerFlags_Metropolis(0x30017, 1, 1);

        group = uiGetActiveGroupIndex_Metropolis();
        delta = D_0034F2E0.team[group].score - D_0034F2E0.penalty[group];
        func_120048(D_002B23B0[group], D_00243AB8, delta, D_002417C0->goal);
        vaWidgetSetPosition_Metropolis(0x30017, .78f, .06f);
        vaWidgetSetScale_Metropolis(0x30017, .6f, .7f);
        vaWidgetSetText_Metropolis(0x30017, D_002B23B0[group]);
    }

    if (*D_002412A0 < 3)
        vaWidgetSetFrameContainerFlags_Metropolis(0x3000C, 1, 0);

    now = *D_001A5F78;
    remaining = D_0034F2E0.limit - (now - D_0034F2E0.start);
    if (remaining < 0)
        remaining = 0;
    minutes = remaining / 60000;
    seconds = remaining % 60000 / 1000;

    func_120048(D_00248C30, D_00243AC8, minutes < 10 ? D_00243AD8 : D_00243AE0, minutes,
                seconds < 10 ? D_00243AD8 : D_00243AE0, seconds);
    vaWidgetSetText_Metropolis(0x30016, D_00248C30);
    vaWidgetSetPosition_Metropolis(0x30016, .77f, .12f);
    vaWidgetSetScale_Metropolis(0x30016, .55f, .7f);

    if (*D_002412A0 >= 3) {
        if (D_0034F2E0.limit != -1)
            vaWidgetSetFrameContainerFlags_Metropolis(0x30016, 1, 1);
        else
            vaWidgetSetFrameContainerFlags_Metropolis(0x30016, 1, 0);
    } else {
        vaWidgetSetFrameContainerFlags_Metropolis(0x30016, 1, 0);
        vaWidgetSetFrameContainerFlags_Metropolis(0x30017, 1, 0);
    }
}
