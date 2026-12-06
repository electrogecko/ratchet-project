/* shelf-compile-profile: g8_opt_stack */
#include "uya_overlay_types.h"

typedef struct {
    int unk0;
    int unk4;
    char pad[16];
} UiEng;

typedef struct {
    int unk0;
    int unk4;
    int (**vtable)();
} Widget;

extern UiEng D_002493D0;
extern int D_001DA4F8;
extern char D_002F66B0[];

UiEng *uiInitEngineState_Metropolis(void);
int uiGetEngineCurrentGroupHandle_Metropolis(UiEng *);
Widget *uiFindWidgetByIdInGroup_Metropolis(int, int);
int (*uiPropertyTableFindOrInsertPositionGetHandler_Metropolis(void *, int))(Widget *, float *, float *);

static inline UiEng *get_eng(void) {
    if (D_002493D0.unk4 != 0) {
        return &D_002493D0;
    }
    return uiInitEngineState_Metropolis();
}

int vaWidgetGetSize_Metropolis(int id, float *outW, float *outH) {
    int ret = 0;
    Widget *w = uiFindWidgetByIdInGroup_Metropolis(uiGetEngineCurrentGroupHandle_Metropolis(get_eng()), id);
    if (w == 0 || ((int (*)(Widget *, int))w->vtable[4])(w, D_001DA4F8) == 0) {
        w = 0;
    }
    if (w != 0) {
        int key = ((int (*)(Widget *))w->vtable[3])(w);
        int (*fn)(Widget *, float *, float *) = uiPropertyTableFindOrInsertPositionGetHandler_Metropolis(D_002F66B0, key);
        if (fn != 0) {
            ret = fn(w, outW, outH);
        }
    }
    return ret;
}
