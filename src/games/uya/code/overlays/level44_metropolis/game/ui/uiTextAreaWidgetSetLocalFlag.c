/* shelf-compile-profile: g8_opt_stack */
#include "uya_overlay_types.h"

typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u8 pad0[72];
    u16 flags;
} UiTextAreaInner;

typedef struct {
    u8 pad0[44];
    UiTextAreaInner *inner;
    u8 unk30;
    u8 pad31[3];
    int unk34;
} UiTextAreaWidget;

void uiTextAreaWidgetSetLocalFlag_Metropolis(UiTextAreaWidget *w, int flag, int enable) {
    if (enable != 0) {
        w->inner->flags |= flag;
    } else {
        w->inner->flags &= ~flag;
    }
    w->unk30 = 0;
    w->unk34 = 0;
}
