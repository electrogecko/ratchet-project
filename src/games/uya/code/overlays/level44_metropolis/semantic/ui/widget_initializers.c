/* Concrete widget initialization and text-area local state (Task 17, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef void *(*UiAllocatorAllocFn)(void *allocator, int byteSize);

extern unsigned char vaEngine_Metropolis[];
extern void *uiInitEngineState_Metropolis(void);
extern void *uiGetEngineGroupHandle_Metropolis(void *engine, int allocatorIndex);
extern void *cppPlacementNewReturnBlock_Metropolis(int byteSize, void *block);
extern void *uiInitBaseWidget_Metropolis(void *widget);
extern void uiFrameContainerSetLocalFlag_Metropolis(void *widget, int flagMask, int enabled);
extern void uiFrameWidgetSetCornerColors_Metropolis(
    void *widget, unsigned int topLeft, unsigned int topRight,
    unsigned int bottomLeft, unsigned int bottomRight);
extern void uiFrameWidgetSetFrameId_Metropolis(void *widget, unsigned int frameId);
extern void uiTextAreaWidgetSetColor_Metropolis(void *widget, unsigned int color);
extern void uiTextAreaWidgetSetDropShadowOffset_Metropolis(void *widget, float offset);
extern void uiTextAreaWidgetSetFont_Metropolis(void *widget, int fontId);
extern void uiTextAreaWidgetSetSmallStep_Metropolis(void *widget, float step);
extern void uiTextAreaWidgetSetCurrentLine_Metropolis(void *widget, int line);
extern void uiTextAreaWidgetSetMaxLine_Metropolis(void *widget, int line);
extern void uiWidgetSetPackedFlag_Metropolis(void *widget, int flagMask, int enabled);

extern unsigned char g_uiFrameContainerWidgetVtable_Metropolis[];
extern unsigned char g_uiRectangleWidgetVtable_Metropolis[];
extern unsigned char g_uiFrameWidgetVtable_Metropolis[];
extern unsigned char g_uiTextWidgetVtable_Metropolis[];
extern unsigned char g_uiTextAreaWidgetVtable_Metropolis[];
extern unsigned char g_uiAnimWidgetVtable_Metropolis[];

static void *uiInitializerAllocator_Metropolis(void)
{
    void *engine = vaEngine_Metropolis;
    if (*(void **)(vaEngine_Metropolis + 4) == 0)
        engine = uiInitEngineState_Metropolis();
    return uiGetEngineGroupHandle_Metropolis(engine, 1);
}

static float uiFloatFromBits_Metropolis(unsigned int bits)
{
    union { unsigned int u; float f; } value;
    value.u = bits;
    return value.f;
}

/* uiTextAreaWidgetSetScrollOffset_Metropolis  15 instructions
 * proposed : uiTextAreaWidgetSetScrollOffset  == uiTextAreaWidgetSetScrollOffset_Metropolis 0x4de2c0
 * contract : ($a0 widget, $a1 resetOnUpdate, $f12 xOffset, $f13 yOffset) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : widget and auxiliary block are unchecked; offsets accept all float payloads
 * evidence : writes aux +0x3c/+0x40, clears current line +0x56, writes +0x59 to !resetOnUpdate,
 *            then invalidates widget cache words +0x34/+0x30
 */
void uiTextAreaWidgetSetScrollOffset_Metropolis(
    void *widget, int resetOnUpdate, float xOffset, float yOffset)
{
    unsigned char *aux = *(unsigned char **)((unsigned char *)widget + 0x2c);
    *(float *)(aux + 0x3c) = xOffset;
    *(float *)(aux + 0x40) = yOffset;
    *(unsigned short *)(aux + 0x56) = 0;
    aux[0x59] = resetOnUpdate ? 0 : 1;
    *(int *)((unsigned char *)widget + 0x34) = 0;
    *((unsigned char *)widget + 0x30) = 0;
}

/* uiTextAreaWidgetSetLocalFlag_Metropolis  15 instructions
 * proposed : uiTextAreaWidgetSetLocalFlag  == uiTextAreaWidgetSetLocalFlag_Metropolis 0x4de330
 * contract : (void *widget, unsigned short flagMask, int enabled) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : widget and auxiliary block are unchecked; masks are not restricted to known bits
 * evidence : OR/AND-NOT updates aux halfword +0x48 then clears widget cache +0x34/+0x30
 */
void uiTextAreaWidgetSetLocalFlag_Metropolis(void *widget, unsigned short flagMask, int enabled)
{
    unsigned char *aux = *(unsigned char **)((unsigned char *)widget + 0x2c);
    unsigned short *flags = (unsigned short *)(aux + 0x48);
    if (enabled)
        *flags |= flagMask;
    else
        *flags &= (unsigned short)~flagMask;
    *(int *)((unsigned char *)widget + 0x34) = 0;
    *((unsigned char *)widget + 0x30) = 0;
}

/* uiTextAreaWidgetSetJustifyFlags_Metropolis  35 instructions
 * proposed : uiTextAreaWidgetSetJustifyFlags  == uiTextAreaWidgetSetJustifyFlags_Metropolis 0x4de3a8
 * contract : (void *widget, int horizontalMode, int verticalMode) -> int validity boolean
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : invalid modes still mutate both flags before returning false
 * evidence : horizontal 1 sets flag 1; vertical 0 sets flag 2, so vertical encoding is inverted;
 *            only modes 0/1 are valid and cache invalidation is repeated after both flag calls
 */
int uiTextAreaWidgetSetJustifyFlags_Metropolis(
    void *widget, int horizontalMode, int verticalMode)
{
    int horizontalEnabled = 0;
    int verticalEnabled = 0;
    int valid = 1;
    if (horizontalMode == 1)
        horizontalEnabled = 1;
    else if (horizontalMode != 0)
        valid = 0;
    if (verticalMode == 0)
        verticalEnabled = 1;
    else if (verticalMode != 1)
        valid = 0;
    uiTextAreaWidgetSetLocalFlag_Metropolis(widget, 1, horizontalEnabled);
    uiTextAreaWidgetSetLocalFlag_Metropolis(widget, 2, verticalEnabled);
    *(int *)((unsigned char *)widget + 0x34) = 0;
    *((unsigned char *)widget + 0x30) = 0;
    return valid;
}

/* uiInitFrameContainerWidget_Metropolis  55 instructions
 * proposed : uiInitFrameContainerWidget  == uiInitFrameContainerWidget_Metropolis 0x4db7a8
 * contract : (void *widget) -> same widget
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : allocator result is not null-checked before placement initialization
 * evidence : base init and vtable 0x245e28; allocator slot 1 supplies a 0x60-byte auxiliary
 *            block with sixteen zero words, sparse tail fields, unit scales, and local flag 1 clear
 */
void *uiInitFrameContainerWidget_Metropolis(void *widget)
{
    void *allocator;
    void **vtable;
    unsigned int *aux;
    int index;
    uiInitBaseWidget_Metropolis(widget);
    *(void **)((unsigned char *)widget + 8) = g_uiFrameContainerWidgetVtable_Metropolis;
    allocator = uiInitializerAllocator_Metropolis();
    if (allocator != 0) {
        vtable = *(void ***)allocator;
        aux = (unsigned int *)((UiAllocatorAllocFn)vtable[2])(allocator, 0x60);
        aux = (unsigned int *)cppPlacementNewReturnBlock_Metropolis(0x60, aux);
        for (index = 0; index < 16; ++index)
            aux[index] = 0;
        aux[0x12] = 0;
        aux[0x16] = 0x3f800000;
        *(unsigned int **)((unsigned char *)widget + 0x2c) = aux;
        aux[0x10] = 0;
        aux[0x15] = 0;
        aux[0x17] = 0x3f800000;
        aux[0x14] = 0;
        aux[0x11] = 0;
        uiFrameContainerSetLocalFlag_Metropolis(widget, 1, 0);
    }
    return widget;
}

/* uiInitRectangleWidget_Metropolis  25 instructions
 * proposed : uiInitRectangleWidget  == uiInitRectangleWidget_Metropolis 0x4dbfb0
 * contract : (void *widget) -> same widget
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : widget is unchecked
 * evidence : base init, vtable 0x245e58, color 0x80f00000, centered position 0.5/0.5,
 *            padding 0.01/0.01, and null texture/source word +0x2c
 */
void *uiInitRectangleWidget_Metropolis(void *widget)
{
    unsigned char *p = (unsigned char *)widget;
    uiInitBaseWidget_Metropolis(widget);
    *(void **)(p + 8) = g_uiRectangleWidgetVtable_Metropolis;
    *(unsigned int *)(p + 0x30) = 0x80f00000;
    *(unsigned int *)(p + 0x1c) = 0x3f000000;
    *(unsigned int *)(p + 0x38) = 0x3c23d70a;
    *(unsigned int *)(p + 0x18) = 0x3f000000;
    *(unsigned int *)(p + 0x34) = 0x3c23d70a;
    *(int *)(p + 0x2c) = 0;
    return widget;
}

/* uiInitFrameWidget_Metropolis  41 instructions
 * proposed : uiInitFrameWidget  == uiInitFrameWidget_Metropolis 0x4dc960
 * contract : (void *widget) -> same widget
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : widget is unchecked; frame-id setter trusts a future provider when nonzero
 * evidence : base init/vtable 0x245e88, four default corner colors, centered 0.5 position,
 *            frame id zero, byte defaults 10/0/0/0, and null provider/state words
 */
void *uiInitFrameWidget_Metropolis(void *widget)
{
    unsigned char *p = (unsigned char *)widget;
    uiInitBaseWidget_Metropolis(widget);
    *(int *)(p + 0x2c) = 0;
    *(int *)(p + 0x30) = 0;
    *(void **)(p + 8) = g_uiFrameWidgetVtable_Metropolis;
    *(unsigned int *)(p + 0x44) = 0x80808080;
    *(unsigned int *)(p + 0x38) = 0x80808080;
    *(unsigned int *)(p + 0x3c) = 0x80808080;
    *(unsigned int *)(p + 0x40) = 0x80808080;
    uiFrameWidgetSetCornerColors_Metropolis(
        widget, 0x80f00000, 0x80f00000, 0x80f00000, 0x80f00000);
    *(int *)(p + 0x50) = 0;
    *(unsigned int *)(p + 0x1c) = 0x3f000000;
    *(unsigned int *)(p + 0x18) = 0x3f000000;
    uiFrameWidgetSetFrameId_Metropolis(widget, 0);
    p[0x4c] = 10;
    *(unsigned short *)(p + 0x4a) = 0;
    *(int *)(p + 0x34) = 0;
    p[0x4e] = 0;
    p[0x4d] = 0;
    return widget;
}

/* uiInitTextWidget_Metropolis  33 instructions
 * proposed : uiInitTextWidget  == uiInitTextWidget_Metropolis 0x4dd768
 * contract : (void *widget) -> same widget
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : widget is unchecked
 * evidence : base init/vtable 0x245eb8; default color 0x80808080, mode byte 0x10, font 2,
 *            three unit floats, and all text/resource/cache fields cleared
 */
void *uiInitTextWidget_Metropolis(void *widget)
{
    unsigned char *p = (unsigned char *)widget;
    uiInitBaseWidget_Metropolis(widget);
    *(void **)(p + 8) = g_uiTextWidgetVtable_Metropolis;
    *(unsigned int *)(p + 0x50) = 0x80808080;
    p[0x54] = 0x10;
    *(unsigned int *)(p + 0x60) = 0x3f800000;
    *(int *)(p + 0x58) = 2;
    *(int *)(p + 0x2c) = 0;
    *(int *)(p + 0x30) = 0;
    *(int *)(p + 0x38) = 0;
    *(int *)(p + 0x3c) = 0;
    *(int *)(p + 0x40) = 0;
    p[0x44] = 0;
    *(int *)(p + 0x48) = 0;
    *(unsigned int *)(p + 0x4c) = 0x3f800000;
    *(int *)(p + 0x34) = 0;
    *(unsigned int *)(p + 0x5c) = 0x3f800000;
    return widget;
}

/* uiInitTextAreaWidget_Metropolis  117 instructions
 * proposed : uiInitTextAreaWidget  == uiInitTextAreaWidget_Metropolis 0x4ddf08
 * contract : (void *widget) -> same widget
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : allocator result is not null-checked; many helpers trust the auxiliary block
 * evidence : base init/vtable 0x245ee8 and allocator-slot-1 0x5c-byte auxiliary; exact defaults
 *            include colors 0x80808080, -1 range, zero scroll, font 2, step 0.0005, and flag 0x40
 */
void *uiInitTextAreaWidget_Metropolis(void *widget)
{
    unsigned char *p = (unsigned char *)widget;
    void *allocator;
    void **vtable;
    unsigned char *aux;
    uiInitBaseWidget_Metropolis(widget);
    *(int *)(p + 0x2c) = 0;
    *(void **)(p + 8) = g_uiTextAreaWidgetVtable_Metropolis;
    allocator = uiInitializerAllocator_Metropolis();
    p[0x30] = 0;
    *(int *)(p + 0x34) = 0;
    if (allocator != 0) {
        vtable = *(void ***)allocator;
        aux = (unsigned char *)((UiAllocatorAllocFn)vtable[2])(allocator, 0x5c);
        aux = (unsigned char *)cppPlacementNewReturnBlock_Metropolis(0x5c, aux);
        *(unsigned int *)(aux + 0x28) = 0x3f800000;
        aux[0x4a] = 0x10;
        *(unsigned int *)(aux + 0x38) = 0x80808080;
        *(unsigned int *)(aux + 0x34) = 0x80808080;
        *(unsigned short *)(aux + 0x1a) = 0xffff;
        *(int *)(aux + 0x00) = 0;
        *(int *)(aux + 0x04) = 0;
        *(int *)(aux + 0x3c) = 0;
        *(int *)(aux + 0x40) = 0;
        *(int *)(aux + 0x44) = 0;
        *(unsigned char **)(p + 0x2c) = aux;
        *(unsigned int *)(aux + 0x24) = 0x3f800000;
        *(int *)(aux + 0x0c) = 0;
        *(int *)(aux + 0x10) = 0;
        *(int *)(aux + 0x14) = 0;
        *(unsigned short *)(aux + 0x18) = 0;
        *(int *)(aux + 0x1c) = 0;
        aux[0x20] = 0;
        *(unsigned short *)(aux + 0x22) = 0;
        *(int *)(aux + 0x2c) = 0;
        *(int *)(aux + 0x30) = 0;
        *(int *)(aux + 0x08) = 0;
        uiTextAreaWidgetSetColor_Metropolis(widget, 0x80808080);
        uiTextAreaWidgetSetScrollOffset_Metropolis(widget, 1, 0.0f, 0.0f);
        uiTextAreaWidgetSetJustifyFlags_Metropolis(widget, 0, 0);
        uiTextAreaWidgetSetDropShadowOffset_Metropolis(
            widget, uiFloatFromBits_Metropolis(0x3d1d883c));
        uiTextAreaWidgetSetFont_Metropolis(widget, 2);
        uiTextAreaWidgetSetSmallStep_Metropolis(
            widget, uiFloatFromBits_Metropolis(0x3a03126f));
        uiTextAreaWidgetSetCurrentLine_Metropolis(widget, 0);
        uiTextAreaWidgetSetMaxLine_Metropolis(widget, 0);
        *(unsigned short *)(aux + 0x56) = 0;
        aux[0x59] = 0;
        uiTextAreaWidgetSetLocalFlag_Metropolis(widget, 4, 0);
        uiTextAreaWidgetSetLocalFlag_Metropolis(widget, 8, 0);
        uiTextAreaWidgetSetLocalFlag_Metropolis(widget, 0x10, 0);
        uiTextAreaWidgetSetLocalFlag_Metropolis(widget, 0x40, 1);
        aux[0x5a] = 0;
    }
    return widget;
}

/* uiInitAnimWidget_Metropolis  32 instructions
 * proposed : uiInitAnimWidget  == uiInitAnimWidget_Metropolis 0x4df468
 * contract : (void *widget) -> same widget
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : widget is unchecked
 * evidence : base init/vtable 0x245f18, centered 0.5 position, unit size, color 0x60f00000,
 *            null resource/frame words, then packed flag 0x100 enabled
 */
void *uiInitAnimWidget_Metropolis(void *widget)
{
    unsigned char *p = (unsigned char *)widget;
    uiInitBaseWidget_Metropolis(widget);
    *(int *)(p + 0x2c) = 0;
    *(int *)(p + 0x30) = 0;
    *(int *)(p + 0x44) = 0;
    *(int *)(p + 0x40) = 0;
    *(int *)(p + 0x34) = 0;
    *(void **)(p + 8) = g_uiAnimWidgetVtable_Metropolis;
    *(unsigned int *)(p + 0x14) = 0x3f000000;
    *(unsigned int *)(p + 0x38) = 0x60f00000;
    *(unsigned int *)(p + 0x1c) = 0x3f800000;
    *(unsigned int *)(p + 0x10) = 0x3f000000;
    *(unsigned int *)(p + 0x18) = 0x3f800000;
    uiWidgetSetPackedFlag_Metropolis(widget, 0x100, 1);
    return widget;
}
