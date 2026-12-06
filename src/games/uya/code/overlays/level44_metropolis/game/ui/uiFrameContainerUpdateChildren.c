/* shelf-compile-profile: g8_opt_stack */

typedef struct {
    float x0, y0, x1, y1;
} Rect;

typedef struct {
    char pad0[0x48];
    int unk48;
    int pad4C;
    float unk50;
    float unk54;
    float unk58;
    float unk5C;
} ContainerData;

typedef struct {
    char pad0[0x2C];
    ContainerData *unk2C;
} Widget;

void uiWidgetDispatchUpdate_Metropolis(int, Rect *);

void uiFrameContainerUpdateChildren_Metropolis(Widget *a0, Rect *a1) {
    Rect sp = *a1;
    ContainerData *d = a0->unk2C;
    float w = a1->x1 - a1->x0;
    float h = a1->y1 - a1->y0;
    int i;
    sp.x0 = w * d->unk50 + a1->x0;
    sp.y0 = h * d->unk54 + a1->y0;
    sp.x1 = w * d->unk58 + a1->x0;
    sp.y1 = h * d->unk5C + a1->y0;
    for (i = 0; i < a0->unk2C->unk48; i++) {
        uiWidgetDispatchUpdate_Metropolis(((int *)a0->unk2C)[i], a1);
    }
}
