// shelf-compile-profile: g8_opt_stack_eeas_loop6_g0

extern const char *vaUiMsgStringFunc_Metropolis(int messageId);
extern void vaWidgetSetPosition_Metropolis(int id, float x, float y);
extern int   vaCreateWidgetFrameContainer_Metropolis(int id);
extern void  vaFrameContainerSetLocalFlag_Metropolis(int id, int a, int b);
extern void  vaWidgetSetScale_Metropolis(int id, float w, float h);
extern void  vaCreateWidget3d2d_Metropolis(int id, int textId, int arg,
                                           float x, float y, float w,
                                           float h, float k);
extern void  vaCreateWidgetRectangle_Metropolis(int id, int arg, float x, float y, float w, float h, int textId);
extern void  vaCreateWidget3c_Metropolis(int id, int arg,
                                         float x, float y, float w, float h,
                                         float s0, float s1);
extern void  vaCreateWidgetDropShadowText_Metropolis(int id, const char *text,
                                                     int arg, float x, float y,
                                                     float w, float h,
                                                     float sx, float sy);
extern void  vaCreateWidgetTextArea_Metropolis(int id, const char *text,
                                               int arg, float x, float y,
                                               float w, float h, float k);
extern void  vaWidgetSetTextScale_Metropolis(int id, float s);
extern void  vaWidgetSetDropShadowOffset_Metropolis(int id, float x, float y);
extern int  vaWidgetSetFrameContainerFlags_Metropolis(int id, int a, int b);
extern void  vaTextAreaWidgetSetJustifyFlags_Metropolis(int id, int a, int b);
extern void  vaWidgetSetAlignmentFlags_Metropolis(int id, int h, int v);
extern void  vaAddFrameToContainer_Metropolis(int container, int frame);

/* Both menus use 48-byte records terminated by a zero widget ID. */
typedef struct {
    int   id;           /* +0   widget id; also the list terminator (0 ends it) */
    int   containerId;  /* +4   if nonzero, the widget is added to this container */
    int   kind;         /* +8   0..5, the switch selector; >=6 creates nothing */
    int   arg;          /* +12  passed straight through to the create call */
    float x;            /* +16 */
    float y;            /* +20 */
    float w;            /* +24 */
    float h;            /* +28 */
    int   alignFlags;   /* +32  bits 0,1 horizontal; bits 3,4 vertical */
    int   textId;       /* +36  message id, or a char* when flags&4 is clear */
    float textScale;    /* +40 */
    int   flags;        /* +44  bit0 container init, bit1 frame flag,
                         *      bit2 "textId is a message id", bit3 justify */
} UiWidgetSpec_Metropolis;

void uiBuildWidgetSpecListControls_Metropolis(UiWidgetSpec_Metropolis *list)
{
    UiWidgetSpec_Metropolis *spec;
    const char *text;
    int i;
    int hAlign = 3;   /* Alignment carries over to subsequent records. */
    int vAlign = 3;

    for (i = 0; list[i].id != 0; i++) {
        spec = &list[i];

        switch (spec->kind) {
        case 0:
            vaCreateWidgetFrameContainer_Metropolis(spec->id);
            if (spec->flags & 1) {
                vaFrameContainerSetLocalFlag_Metropolis(spec->id, 1, 1);
                vaWidgetSetPosition_Metropolis(spec->id, spec->x, spec->y);
                vaWidgetSetScale_Metropolis(spec->id, spec->w, spec->h);
            }
            break;

        case 1:
            vaCreateWidget3d2d_Metropolis(spec->id, spec->textId, spec->arg,
                                          spec->x, spec->y, spec->w, spec->h,
                                          0.0f);
            break;

        case 2:
            vaCreateWidgetRectangle_Metropolis(spec->id, spec->arg,
                                               spec->x, spec->y, spec->w, spec->h,
                                               spec->textId);
            break;

        case 3:
            vaCreateWidget3c_Metropolis(spec->id, spec->arg,
                                        spec->x, spec->y, spec->w, spec->h,
                                        spec->textScale, spec->textScale);
            break;

        case 4:
            text = (spec->flags & 4)
                 ? vaUiMsgStringFunc_Metropolis(spec->textId)
                 : (const char *)spec->textId;
            vaCreateWidgetDropShadowText_Metropolis(spec->id, text, spec->arg,
                                                    spec->x, spec->y,
                                                    spec->w, spec->h,
                                                    0.005f, 0.005f);
            break;

        case 5:
            text = (spec->flags & 4)
                 ? vaUiMsgStringFunc_Metropolis(spec->textId)
                 : (const char *)spec->textId;
            vaCreateWidgetTextArea_Metropolis(spec->id, text, spec->arg,
                                              spec->x, spec->y,
                                              spec->w, spec->h, 1.0f);
            vaWidgetSetTextScale_Metropolis(spec->id, spec->textScale);
            vaWidgetSetDropShadowOffset_Metropolis(spec->id,
                                                   spec->textScale * 0.005f,
                                                   spec->textScale * 0.005f);
            vaWidgetSetFrameContainerFlags_Metropolis(spec->id, 64, 1);
            if (spec->flags & 8)
                vaTextAreaWidgetSetJustifyFlags_Metropolis(spec->id, 1, 1);
            break;
        }

        /* Reached for every spec, including kind >= 6. */
        if (spec->alignFlags != 0) {
            if      (spec->alignFlags & 0x01) hAlign = 1;
            else if (spec->alignFlags & 0x02) hAlign = 2;
            if      (spec->alignFlags & 0x08) vAlign = 1;
            else if (spec->alignFlags & 0x10) vAlign = 2;
            vaWidgetSetAlignmentFlags_Metropolis(spec->id, hAlign, vAlign);
        }

        if (spec->flags & 2)
            vaWidgetSetFrameContainerFlags_Metropolis(spec->id, 1, 0);

        if (spec->containerId != 0)
            vaAddFrameToContainer_Metropolis(spec->containerId, spec->id);
    }
}
