/* shelf-compile-profile: opt_stack */

typedef struct TextAreaInner_ResetScrollState {
    char pad_00[0x10];
    char *text;              /* 0x10 */
    char pad_14[0x40 - 0x14];
    int field_40;            /* 0x40 */
    char pad_44[0x48 - 0x44];
    unsigned short field_48; /* 0x48 */
    char pad_4a[0x4c - 0x4a];
    unsigned short field_4c; /* 0x4c */
    char pad_4e[0x56 - 0x4e];
    short field_56;          /* 0x56 */
    char pad_58;             /* 0x58 */
    char field_59;           /* 0x59 */
    char field_5a;           /* 0x5a */
} TextAreaInner_ResetScrollState;

typedef struct TextAreaWidget_ResetScrollState {
    char pad_00[0x2c];
    TextAreaInner_ResetScrollState *inner; /* 0x2c */
    char field_30;                         /* 0x30 */
    char pad_31[3];
    int field_34;                          /* 0x34 */
} TextAreaWidget_ResetScrollState;

void uiTextAreaWidgetResetScrollState_Metropolis(TextAreaWidget_ResetScrollState *self);
void uiTextAreaWidgetSetText_Metropolis(TextAreaWidget_ResetScrollState *self, char *text);

void uiTextAreaWidgetResetScrollState_Metropolis(TextAreaWidget_ResetScrollState *self) {
    unsigned short val = 0;
    self->inner->field_59 = 0;
    if (self->inner->field_48 & 8) {
        val = self->inner->field_4c;
    }
    self->inner->field_56 = val;
    self->inner->field_5a = 0;
    self->inner->field_40 = 0;
}

void uiTextAreaWidgetSetText_Metropolis(TextAreaWidget_ResetScrollState *self, char *text) {
    if (self->inner->text != text) {
        if (self->inner->field_48 & 0x20) {
            uiTextAreaWidgetResetScrollState_Metropolis(self);
            self->field_30 = 0;
            self->field_34 = 0;
        }
    }
    self->inner->text = text;
}
