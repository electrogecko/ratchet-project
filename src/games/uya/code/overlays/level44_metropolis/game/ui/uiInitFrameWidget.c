/* shelf-compile-profile: g8_opt_stack_nosplit */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct {
    u8 pad0[0x8];
    void *unk8;
    u8 padC[0xC];
    float unk18;
    float unk1C;
    u8 pad20[0xC];
    u32 unk2C;
    u32 unk30;
    u32 unk34;
    u32 unk38;
    u32 unk3C;
    u32 unk40;
    u32 unk44;
    u8 pad48[2];
    u16 unk4A;
    u8 unk4C;
    u8 unk4D;
    u8 unk4E;
    u8 pad4F;
    u32 unk50;
} FrameWidget;
extern void *D_245E88[];
void uiInitBaseWidget_Metropolis(FrameWidget *);
void uiFrameWidgetSetCornerColors_Metropolis(FrameWidget *, u32, u32, u32, u32);
void uiFrameWidgetSetFrameId_Metropolis(FrameWidget *, int);

FrameWidget *uiInitFrameWidget_Metropolis(FrameWidget *s0) {
    uiInitBaseWidget_Metropolis(s0);
    s0->unk8 = D_245E88;
    s0->unk2C = 0;
    s0->unk30 = 0;
    s0->unk38 = 0x80808080;
    s0->unk3C = 0x80808080;
    s0->unk40 = 0x80808080;
    s0->unk44 = 0x80808080;
    uiFrameWidgetSetCornerColors_Metropolis(s0, 0x80F00000, 0x80F00000, 0x80F00000, 0x80F00000);
    s0->unk50 = 0;
    s0->unk18 = 0.5f;
    s0->unk1C = 0.5f;
    uiFrameWidgetSetFrameId_Metropolis(s0, 0);
    s0->unk4C = 10;
    s0->unk4A = 0;
    s0->unk34 = 0;
    s0->unk4E = 0;
    s0->unk4D = 0;
    return s0;
}
