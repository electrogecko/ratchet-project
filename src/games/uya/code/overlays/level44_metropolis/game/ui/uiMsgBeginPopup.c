// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D7360 D_001D7364 D_001D7368 D_001D736C D_001D7370 D_001D7374 D_001D7378 D_001D737C D_001D7380 D_001D7384 D_001D7388 D_001D738C D_001D7390 D_001D7394 D_001D7398 D_001D739C D_001D73A0

typedef struct {
    int mode;
    unsigned char pad, sound;
} Config;
typedef struct {
    int open, timer, width, height, x, y, dx, dy, index, spare[9], duration;
} Popup;
typedef struct {
    char *text;
    int pad[3];
} Message;
typedef struct {
    short pad[6], width, height, other;
    unsigned short flags;
    short unused[2], a, b;
    int tail;
} Window;
extern Config D_001A5990[];
extern Popup D_003B61E0[];
extern Message *D_00248340;
extern int *D_002412A0;
extern void *D_002415CC;
extern int D_00240484;
extern int D_001D7360, D_001D7364, D_001D7368, D_001D736C;
extern int D_001D7370, D_001D7374, D_001D7378, D_001D737C;
extern int D_001D7380, D_001D7384, D_001D7388, D_001D738C;
extern int D_001D7390, D_001D7394, D_001D7398, D_001D739C;
extern int D_001D73A0[2];
extern int soundPlayGlobalDefinition_Metropolis(int, int, int);
extern void fontSetWindow_Metropolis(void *, int, int, int, int, int, int, int, int);
extern void vaFontSet_Metropolis(int);
extern void *vaGetEffectTex_Metropolis(int);
/* Preserve the two zero-extended EE register arguments. */
extern void printPopup(float, void *, unsigned long, const void *, int,
    const void *, const void *, unsigned long)
    __asm__("fontPrintWindowScaled_Metropolis");
extern int func_120884(const char *);

void uiMsgBeginPopup_Metropolis(void)
{
    Window w;
    char *text;
    int top, bottom, left, right, x, y, line;

    D_003B61E0->open = 1;
    D_003B61E0->timer = 0;
    if (D_001A5990->sound)
        soundPlayGlobalDefinition_Metropolis(0, 1, 0);

    text = D_00248340[D_003B61E0->index].text;
    top = 240;
    bottom = 480;
    left = 44;
    right = D_001D7364 + 468;
    x = D_001D7360 + 256;
    y = 360;
    line = 16;
    if (*D_002412A0 == 2) {
        top = D_001D7368;
        bottom = D_001D736C;
        left = D_001D7370;
        right = D_001D7374;
        x = D_001D7378;
        y = D_001D737C;
        line = D_001D7380;
    } else if (*D_002412A0 == 4) {
        top = D_001D7384;
        bottom = D_001D7388;
        left = D_001D738C;
        right = D_001D7390;
        x = D_001D7394;
        y = D_001D7398;
        line = D_001D739C;
    }

    fontSetWindow_Metropolis(&w, top, bottom, left, right, x, y, line, 7);
    w.flags |= 32;
    w.b = w.a = 2;
    vaFontSet_Metropolis(1);
    {
        void *tex = vaGetEffectTex_Metropolis(1);
        register void *context __asm__("$9") = D_002415CC;
        printPopup(1.0f, &w, 0x8066ccff, text, -1,
                   tex, context, 0x80000000);
    }

    D_003B61E0->width = (w.width>>1)+10;
    D_003B61E0->height = (w.height>>1)+5;
    D_003B61E0->x = x;
    D_003B61E0->y = D_001D73A0[D_001A5990->mode];
    D_003B61E0->dy = D_003B61E0->dx = 8;
    D_003B61E0->duration = 0;
    if (text)
        D_003B61E0->duration = func_120884(text)*7;

    D_003B61E0->y = D_00240484-60;
    if (D_003B61E0->y + D_003B61E0->height > D_00240484 - 12) {
        int offset = D_003B61E0->height + 12;
    
    D_003B61E0->y = D_00240484 - offset;
    }
}
