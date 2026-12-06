/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef int s32;

extern void uiTextAreaWidgetSetLocalFlag_Metropolis(u8 *w, s32 flag, s32 val);

s32 uiTextAreaWidgetSetJustifyFlags_Metropolis(u8 *w, s32 a1, s32 a2) {
    s32 f1 = 0;
    s32 f2 = 0;
    s32 ret = 1;

    if (a1 == 0) {
    } else if (a1 == 1) {
        f1 = 1;
    } else {
        ret = 0;
    }
    if (a2 == 0) {
        f2 = 1;
    } else if (a2 != 1) {
        ret = 0;
    }
    uiTextAreaWidgetSetLocalFlag_Metropolis(w, 1, f1);
    uiTextAreaWidgetSetLocalFlag_Metropolis(w, 2, f2);
    *(u8 *)(w + 0x30) = 0;
    *(s32 *)(w + 0x34) = 0;
    return ret;
}
