/* shelf-compile-profile: opt_stack_nosplit */
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

void *uiRefCountedConstruct_Metropolis(void *);
void uiWidgetSetAlignmentBits_Metropolis(void *, s32, s32);
void uiWidgetSetBasePosition_Metropolis(void *, f32, f32);
void uiWidgetSetBaseSize_Metropolis(void *, f32, f32);
void uiWidgetSetPackedFlag_Metropolis(void *, s32, s32);
extern s32 D_245DF8;

struct Widget {
    s32 u0;
    s32 u4;
    void *unk8;
    s32 uC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    f32 unk20;
    f32 unk24;
    u32 unk28;
};

struct Widget *uiInitBaseWidget_Metropolis(struct Widget *arg0) {
    uiRefCountedConstruct_Metropolis(arg0);
    arg0->unk8 = &D_245DF8;
    arg0->unk10 = 0;
    arg0->unk14 = 0;
    arg0->unk18 = 0;
    arg0->unk1C = 0;
    arg0->unk20 = 0.0f;
    arg0->unk24 = 0.0f;
    arg0->unk28 = 0x80808080;
    uiWidgetSetPackedFlag_Metropolis(arg0, 1, 1);
    uiWidgetSetPackedFlag_Metropolis(arg0, 2, 0);
    uiWidgetSetPackedFlag_Metropolis(arg0, 4, 1);
    uiWidgetSetPackedFlag_Metropolis(arg0, 8, 1);
    uiWidgetSetPackedFlag_Metropolis(arg0, 0x20, 0);
    uiWidgetSetPackedFlag_Metropolis(arg0, 0x10, 0);
    uiWidgetSetPackedFlag_Metropolis(arg0, 0x40, 0);
    uiWidgetSetPackedFlag_Metropolis(arg0, 0x80, 0);
    uiWidgetSetPackedFlag_Metropolis(arg0, 0x100, 0);
    uiWidgetSetAlignmentBits_Metropolis(arg0, 3, 3);
    uiWidgetSetBasePosition_Metropolis(arg0, 0.5f, 0.5f);
    uiWidgetSetBaseSize_Metropolis(arg0, 1.0f, 1.0f);
    arg0->unk28 = 0x40000000;
    arg0->unk20 = 0.005f;
    arg0->unk24 = 0.005f;
    return arg0;
}
