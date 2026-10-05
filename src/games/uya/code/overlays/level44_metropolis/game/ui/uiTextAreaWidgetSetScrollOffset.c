/* shelf-compile-profile: shared */

typedef struct TextAreaInner_SetScrollOffset {
    char pad[0x3C];
    float offsetX;
    float offsetY;
    char pad2[0x56 - 0x44];
    short field_56;
    char pad3;
    char field_59;
} TextAreaInner_SetScrollOffset;

typedef struct TextAreaWidget_SetScrollOffset {
    char pad[0x2C];
    TextAreaInner_SetScrollOffset *inner;
    char field_30;
    char pad4[3];
    int field_34;
} TextAreaWidget_SetScrollOffset;

void uiTextAreaWidgetSetScrollOffset_Metropolis(TextAreaWidget_SetScrollOffset *self, int reset, float offsetX, float offsetY) {
    TextAreaInner_SetScrollOffset *inner;
    self->inner->offsetX = offsetX;
    self->inner->offsetY = offsetY;
    self->inner->field_56 = 0;
    inner = self->inner;
    if (reset) {
        inner->field_59 = 0;
    } else {
        inner->field_59 = 1;
    }
    self->field_30 = 0;
    self->field_34 = 0;
}
