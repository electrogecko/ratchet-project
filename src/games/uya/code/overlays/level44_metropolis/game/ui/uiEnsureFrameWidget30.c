/* shelf-compile-profile: g8_opt_stack */
#include "uya_overlay_types.h"

typedef struct {
    int unk0;
    int unk4;
    char pad[16];
} UiEng;

typedef struct {
    int (**vtable)();
} Grp;

typedef struct {
    int unk0;
    int unk4;
    int (**vtable)();
} Widget;

extern UiEng D_002493D0;

UiEng *uiInitEngineState_Metropolis(void);
Grp *uiGetEngineCurrentGroupHandle_Metropolis(UiEng *);
void uiSetCurrentFontLineHeight_Metropolis(int);
int uiGetCurrentFontLineHeight_Metropolis(void);
int uiGroupHasWidgetId_Metropolis(Grp *, int);
Grp *uiGetEngineGroupHandle_Metropolis(UiEng *, int);
void *cppPlacementNewReturnBlock_Metropolis(int, void *);
Widget *uiInitFrameContainerWidget_Metropolis(void *);
int uiBindWidgetIdInGroup_Metropolis(Grp *, Widget *, int);

static inline UiEng *get_eng(void) {
    if (D_002493D0.unk4 != 0) {
        return &D_002493D0;
    }
    return uiInitEngineState_Metropolis();
}

int uiEnsureFrameWidget30_Metropolis(int id) {
    int ret = 0;
    Grp *g = uiGetEngineCurrentGroupHandle_Metropolis(get_eng());
    uiSetCurrentFontLineHeight_Metropolis(0x30);
    {
        int sz = uiGetCurrentFontLineHeight_Metropolis();
        if (g != 0 && !uiGroupHasWidgetId_Metropolis(g, id)) {
            Grp *g1 = uiGetEngineGroupHandle_Metropolis(get_eng(), 1);
            void *mem = ((void *(*)(Grp *, int))g1->vtable[2])(g1, sz);
            if (mem != 0) {
                Widget *w = uiInitFrameContainerWidget_Metropolis(cppPlacementNewReturnBlock_Metropolis(0x30, mem));
                ret = uiBindWidgetIdInGroup_Metropolis(g, w, id) != 0;
                if (!ret) {
                    Grp *g2;
                    ((void (*)(Widget *, int))w->vtable[2])(w, 2);
                    g2 = uiGetEngineGroupHandle_Metropolis(get_eng(), 1);
                    ((void (*)(Grp *, void *))g2->vtable[3])(g2, mem);
                }
            }
        }
    }
    return ret;
}
