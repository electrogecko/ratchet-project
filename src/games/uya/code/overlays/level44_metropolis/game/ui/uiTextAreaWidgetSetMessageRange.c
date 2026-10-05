/* shelf-compile-profile: shared */

typedef struct TextAreaInner_SetMessageRange {
    char pad[0x14];
    int msgId;
    short start;
    short end;
    char pad2[0x38 - 0x1C];
    int flags;
} TextAreaInner_SetMessageRange;

typedef struct TextAreaWidget_SetMessageRange {
    char pad[0x2C];
    TextAreaInner_SetMessageRange *inner;
} TextAreaWidget_SetMessageRange;

void uiTextAreaWidgetSetMessageRange_Metropolis(TextAreaWidget_SetMessageRange *self, int msgId, short start, short end, int flags) {
    self->inner->start = start;
    self->inner->msgId = msgId;
    self->inner->end = end;
    self->inner->flags = flags;
}
