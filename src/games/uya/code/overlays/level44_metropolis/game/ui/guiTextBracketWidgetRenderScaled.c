/* shelf-compile-profile: opt_stack */
typedef signed int s32;
typedef float f32;

s32 guiTextBracketWidgetRenderAltNoop_Metropolis(void *);
s32 guiTextBracketWidgetRender_Metropolis(void *);
s32 renderRefreshProjectionScalars_Metropolis(void);

struct Proj {
    char pad[0xB0];
    f32 unkB0;
};
extern struct Proj D_259980;

struct Widget {
    char pad0[4];
    f32 *unk4;
    char pad1[0x1A0];
    s32 unk1A8;
};

void guiTextBracketWidgetRenderScaled_Metropolis(struct Widget *arg0) {
    if (*arg0->unk4 != 0.0f) {
        f32 prev = D_259980.unkB0;
        D_259980.unkB0 = 0.62f;
        renderRefreshProjectionScalars_Metropolis();
        switch (arg0->unk1A8) {
        case 0:
            guiTextBracketWidgetRender_Metropolis(arg0);
            break;
        case 2:
            guiTextBracketWidgetRenderAltNoop_Metropolis(arg0);
            break;
        }
        D_259980.unkB0 = prev;
        renderRefreshProjectionScalars_Metropolis();
    }
}
