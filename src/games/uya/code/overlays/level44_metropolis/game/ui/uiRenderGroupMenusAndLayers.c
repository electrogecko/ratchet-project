// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8

typedef struct {
    char pad[80];
    void *layers[35];
    void *menus[16];
    void *pending[16];
    char reserved[80];
    unsigned char remove[16];
    int current;
    char tail[16408];
    int skip;
} Group;

extern int uiGetMenuHandleState_Metropolis(void *);
extern void uiInvokeMenuPreRenderCallback_Metropolis(void *);
extern void uiWidgetDispatchDraw_Metropolis(void *, void *);
extern void uiInvokeMenuPostRenderCallback_Metropolis(void *);

void uiRenderGroupMenusAndLayers_Metropolis(Group **group)
{
    register int i __asm__("$18");
    int j;

    for (i = 0; i < 16; i++) {
        (*group)->current = i;
        if ((*group)->menus[i] && uiGetMenuHandleState_Metropolis((*group)->menus[i]) == 1)
            uiInvokeMenuPreRenderCallback_Metropolis((*group)->menus[i]);
    }

    if ((*group)->skip <= 0) {
        (*group)->current = -1;
        for (j = 0; j < 35; j++) {
            register int offset __asm__("$4") = j << 2;
            register char *g __asm__("$2") = (char *)(offset + (int)*group);
            register void *layer __asm__("$3");

            __asm__ ("" : "+r"(g));
            layer = *(void **)(g + 80);
            if (layer)
                uiWidgetDispatchDraw_Metropolis(layer, *group);
        }
    } else {
        (*group)->skip--;
    }

    for (i = 0; i < 16; i++) {
        (*group)->current = i;
        if ((*group)->menus[i] && uiGetMenuHandleState_Metropolis((*group)->menus[i]) == 1)
            uiInvokeMenuPostRenderCallback_Metropolis((*group)->menus[i]);
    }

    (*group)->current = -1;
}
