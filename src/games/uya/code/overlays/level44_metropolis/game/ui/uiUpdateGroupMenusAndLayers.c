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
extern void uiInvokeMenuExitCallback_Metropolis(void *);
extern void uiInvokeMenuEnterCallback_Metropolis(void *);
extern void uiSetMenuHandleState_Metropolis(void *, int);
extern void uiInvokeMenuUpdateCallback_Metropolis(void *);
extern int uiWidgetDispatchMeasure_Metropolis(void *, int);

void uiUpdateGroupMenusAndLayers_Metropolis(Group **group)
{
    int i, j;

    for (i = 0; i < 16; i++) {
        (*group)->current = i;
        if ((*group)->menus[i] && !uiGetMenuHandleState_Metropolis((*group)->menus[i])) {
            uiInvokeMenuExitCallback_Metropolis((*group)->menus[i]);
            (*group)->menus[i] = 0;
        }

        if ((*group)->pending[i] || (*group)->remove[i]) {
            if ((*group)->menus[i])
                goto update;
            if ((*group)->remove[i]) {
                (*group)->pending[i] = 0;
                (*group)->remove[i] = 0;
            } else {
                (*group)->menus[i] = (*group)->pending[i];
                uiInvokeMenuEnterCallback_Metropolis((*group)->menus[i]);
                uiSetMenuHandleState_Metropolis((*group)->menus[i], 1);
                (*group)->pending[i] = 0;
            }
        }

        if ((*group)->menus[i]) {
update:
            if (uiGetMenuHandleState_Metropolis((*group)->menus[i]) == 1)
                uiInvokeMenuUpdateCallback_Metropolis((*group)->menus[i]);
        }
    }

    (*group)->current = -1;
    for (j = 0; j < 35; j++) {
        register Group *g __asm__("$4") = *group;
        register int offset __asm__("$3") = j << 2;
        register char *slot __asm__("$6") = (char *)(offset + (int)g);
        register char *test __asm__("$3") = slot;

        /* Keep the test and dispatch loads separate as in the retail loop. */
        __asm__ ("" : "+r"(test), "+r"(slot), "+r"(g));
        if (*(void **)(test + 80)) {
            register Group *context __asm__("$5") = g;

            __asm__ ("" : "+r"(context) : : "memory");
            uiWidgetDispatchMeasure_Metropolis(*(void **)(slot + 80), (int)context);
        }
    }
}
