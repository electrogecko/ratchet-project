// shelf-compile-profile: g8_opt_stack_ps2eeas

typedef struct {
    char bars[4][26][60];
    unsigned char bar[60];
    void *arena;
    unsigned char hud[4][2896];
    unsigned char brackets[4][560];
    unsigned char extra[560];
    void *edges[4], *corners[4];
} Map;
extern unsigned char *D_00242BD0;
extern int D_0024145C;
extern char D_245848[];
extern void *guiFindWidgetAnimResource_Metropolis(void *widget, int key);
extern void guiProgressBarBehaviorInit_Metropolis(void *obj, int id, int flag, int word, void *arena);
extern void guiProgressBarBehaviorSetFillHeight_Metropolis(char *obj, int value);
extern void guiProgressBarBehaviorSetMaxValue_Metropolis(char *obj, int value);
extern void guiProgressBarBehaviorSetCurrentValue_Metropolis(void *obj, unsigned int value);
extern void guiProgressBarBehaviorSetStartVector_Metropolis(void *obj, unsigned int a, unsigned int b);
extern void guiProgressBarBehaviorSetEndVector_Metropolis(void *obj, unsigned int a, unsigned int b);
extern void guiProgressBarBehaviorSetColor_Metropolis(char *obj, unsigned int color);
extern void guiProgressBarBehaviorSetMode_Metropolis(char *obj, int mode);
extern void func_004C8A88(void *obj, void *data, void *arena);
extern void guiTextBracketWidgetCtor_Metropolis(void *obj, void *arena);

void guiMemoryMapBindHudResources_Metropolis(Map *m, void *data, void *arena)
{
    int i;
    int group;
    unsigned int j;

    for (i = 0; i < 4; i++) {
        m->edges[i] = guiFindWidgetAnimResource_Metropolis(D_00242BD0 + 28816, 12);
        m->corners[i] = guiFindWidgetAnimResource_Metropolis(D_00242BD0 + 28816, 13);
    }

    /* Scene 39 still binds the two animation tables and arena. */
    if (D_0024145C != 39) {
        for (group = 0; group < 4; group++) {
            for (j = 0; j < 26; j++) {
                char *p = m->bars[group][j];

                guiProgressBarBehaviorInit_Metropolis(p, 22, 1, (int)D_245848, arena);
                guiProgressBarBehaviorSetFillHeight_Metropolis(p, 5);
                guiProgressBarBehaviorSetMaxValue_Metropolis(p, 100);
                guiProgressBarBehaviorSetCurrentValue_Metropolis(p, 0);
                guiProgressBarBehaviorSetStartVector_Metropolis(p, 0x706ec8ff, 0x706ec8ff);
                guiProgressBarBehaviorSetEndVector_Metropolis(p, 0x80808080, 0x80808080);
                guiProgressBarBehaviorSetColor_Metropolis(p, 0x80000000u);
                guiProgressBarBehaviorSetMode_Metropolis(p, 1);
            }
            func_004C8A88(m->hud[group], data, arena);
            guiTextBracketWidgetCtor_Metropolis(m->brackets[group], arena);
        }
    }
    m->arena = arena;
}
