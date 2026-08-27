/* Type-gated widget property callbacks (Task 17, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef long long (*UiWidgetTypeCheckFn)(void *widget, int typeTag);
typedef int (*UiWidgetComputedRectFn)(void *widget, const void *context, void *rect, int includePadding);

extern int g_uiFrameContainerWidgetTypeTag_Metropolis; /* 0x245e20 */
extern int g_uiRectangleWidgetTypeTag_Metropolis;      /* 0x245e50 */
extern int g_uiFrameWidgetTypeTag_Metropolis;          /* 0x245e80 */
extern int g_uiTextWidgetTypeTag_Metropolis;           /* 0x245eb0 */
extern int g_uiTextAreaWidgetTypeTag_Metropolis;       /* 0x245ee0 */
extern int g_uiAnimWidgetTypeTag_Metropolis;           /* 0x245f10 */

extern void uiWidgetSetPackedFlag_Metropolis(void *, unsigned int, int);
extern int uiWidgetHasPackedFlag_Metropolis(void *, unsigned int);
extern void uiWidgetSetAlignmentBits_Metropolis(void *, unsigned int, unsigned int);
extern void uiWidgetGetAlignmentBits_Metropolis(void *, int *, int *);
extern void uiWidgetGetBasePosition_Metropolis(void *, float *, float *);
extern void uiWidgetSetBasePosition_Metropolis(float, void *, float);
extern void uiWidgetSetBaseSize_Metropolis(float, void *, float);
extern void uiTextAreaWidgetSetColor_Metropolis(void *, unsigned int);
extern void uiTextAreaWidgetResetScrollState_Metropolis(void *);
extern void uiTextAreaWidgetSetScrollOffset_Metropolis(void *, int, float, float);
extern void uiTextAreaWidgetSetFont_Metropolis(void *, int);
extern void uiFrameWidgetSetCornerColors_Metropolis(void *, unsigned int, unsigned int, unsigned int, unsigned int);
extern void uiFrameWidgetSetFrameId_Metropolis(void *, unsigned int);
extern int uiFrameContainerAddChildWidget_Metropolis(void *, int);
extern void uiFrameContainerReleaseChildren_Metropolis(void *);
extern unsigned int g_uiDefaultComputedRectContext_Metropolis[4]; /* 0x245de0..0x245def */

static int uiPropertyAcceptsType_Metropolis(void *widget, int typeTag)
{
    unsigned char *vtable = *(unsigned char **)((unsigned char *)widget + 8);
    UiWidgetTypeCheckFn check = *(UiWidgetTypeCheckFn *)(vtable + 0x10);
    return check(widget, typeTag) != 0;
}

static int uiSetPackedFlagProperty_Metropolis(void *widget, int tag, unsigned int mask, int enabled)
{
    if (!uiPropertyAcceptsType_Metropolis(widget, tag)) return 0;
    uiWidgetSetPackedFlag_Metropolis(widget, mask, enabled);
    return 1;
}

static int uiGetPackedFlagProperty_Metropolis(void *widget, int tag, unsigned int mask, int *out)
{
    if (!uiPropertyAcceptsType_Metropolis(widget, tag)) return 0;
    *(unsigned char *)out = (unsigned char)uiWidgetHasPackedFlag_Metropolis(widget, mask);
    return 1;
}

static int uiSetAlignmentProperty_Metropolis(void *widget, int tag, int horizontal, int vertical)
{
    if (!uiPropertyAcceptsType_Metropolis(widget, tag)) return 0;
    uiWidgetSetAlignmentBits_Metropolis(widget, horizontal, vertical);
    return 1;
}

static int uiGetAlignmentProperty_Metropolis(void *widget, int tag, int *horizontal, int *vertical)
{
    if (!uiPropertyAcceptsType_Metropolis(widget, tag)) return 0;
    uiWidgetGetAlignmentBits_Metropolis(widget, horizontal, vertical);
    return 1;
}

/* Common contract for every callback below: the widget's virtual +0x10 predicate must accept
 * the mutable class tag before any output or widget field is touched; rejection returns false.
 * confidence: high.  risks: widget/vtable/output pointers are unchecked, matching retail.
 */

/* proposed: uiTextWidgetSetPositionProperty == TSV_symbol 0x4d8130; evidence: tag 0x245eb0, +0x10/+0x14. */
int uiTextWidgetSetPositionProperty_Metropolis(float x, void *widget, float y)
{ if (!uiPropertyAcceptsType_Metropolis(widget,g_uiTextWidgetTypeTag_Metropolis)) return 0; *(float *)((unsigned char *)widget+0x10)=x; *(float *)((unsigned char *)widget+0x14)=y; return 1; }
/* proposed: uiTextWidgetGetPositionProperty == TSV_symbol 0x4d8268; evidence: accepted widgets use base-position getter. */
int uiTextWidgetGetPositionProperty_Metropolis(void *widget, float *x, float *y)
{ if (!uiPropertyAcceptsType_Metropolis(widget,g_uiTextWidgetTypeTag_Metropolis)) return 0; uiWidgetGetBasePosition_Metropolis(widget,x,y); return 1; }
/* proposed: uiTextWidgetSetColorProperty == TSV_symbol 0x4d8528; evidence: writes color word +0x50. */
int uiTextWidgetSetColorProperty_Metropolis(void *widget, unsigned int color)
{ if (!uiPropertyAcceptsType_Metropolis(widget,g_uiTextWidgetTypeTag_Metropolis)) return 0; *(unsigned int *)((unsigned char *)widget+0x50)=color; return 1; }
/* proposed: uiTextWidgetSetPackedFlagProperty == TSV_symbol 0x4d8648; evidence: generic packed-flag setter after tag gate. */
int uiTextWidgetSetPackedFlagProperty_Metropolis(void *w,unsigned int m,int e) { return uiSetPackedFlagProperty_Metropolis(w,g_uiTextWidgetTypeTag_Metropolis,m,e); }
/* proposed: uiTextWidgetGetPackedFlagProperty == TSV_symbol 0x4d8780; evidence: writes one-byte boolean only after tag gate. */
int uiTextWidgetGetPackedFlagProperty_Metropolis(void *w,unsigned int m,int *o) { return uiGetPackedFlagProperty_Metropolis(w,g_uiTextWidgetTypeTag_Metropolis,m,o); }
/* proposed: uiTextWidgetSetAlignmentProperty == TSV_symbol 0x4d88b8; evidence: generic two-field alignment setter. */
int uiTextWidgetSetAlignmentProperty_Metropolis(void *w,int h,int v) { return uiSetAlignmentProperty_Metropolis(w,g_uiTextWidgetTypeTag_Metropolis,h,v); }
/* proposed: uiTextWidgetGetAlignmentProperty == TSV_symbol 0x4d8920; evidence: generic two-field alignment getter. */
int uiTextWidgetGetAlignmentProperty_Metropolis(void *w,int *h,int *v) { return uiGetAlignmentProperty_Metropolis(w,g_uiTextWidgetTypeTag_Metropolis,h,v); }
/* proposed: uiTextWidgetSetPaddingProperty == TSV_symbol 0x4d8a58; evidence: writes +0x20/+0x24. */
int uiTextWidgetSetPaddingProperty_Metropolis(float x,void *w,float y)
{ if (!uiPropertyAcceptsType_Metropolis(w,g_uiTextWidgetTypeTag_Metropolis)) return 0; *(float *)((unsigned char *)w+0x20)=x; *(float *)((unsigned char *)w+0x24)=y; return 1; }

/* proposed: uiTextAreaWidgetSetPositionProperty == TSV_symbol 0x4d8d90; evidence: tag 0x245ee0 then base-position setter. */
int uiTextAreaWidgetSetPositionProperty_Metropolis(float x,void *w,float y)
{ if (!uiPropertyAcceptsType_Metropolis(w,g_uiTextAreaWidgetTypeTag_Metropolis)) return 0; uiWidgetSetBasePosition_Metropolis(x,w,y); return 1; }
/* proposed: uiTextAreaWidgetGetPositionProperty == TSV_symbol 0x4d8e00; evidence: accepted widgets use base getter. */
int uiTextAreaWidgetGetPositionProperty_Metropolis(void *w,float *x,float *y)
{ if (!uiPropertyAcceptsType_Metropolis(w,g_uiTextAreaWidgetTypeTag_Metropolis)) return 0; uiWidgetGetBasePosition_Metropolis(w,x,y); return 1; }
/* proposed: uiTextAreaWidgetSetSizeProperty == TSV_symbol 0x4d9020; evidence: tag gate then base-size setter. */
int uiTextAreaWidgetSetSizeProperty_Metropolis(float x,void *w,float y)
{ if (!uiPropertyAcceptsType_Metropolis(w,g_uiTextAreaWidgetTypeTag_Metropolis)) return 0; uiWidgetSetBaseSize_Metropolis(x,w,y); return 1; }
/* proposed: uiTextAreaWidgetSetColorProperty == TSV_symbol 0x4d9090; evidence: delegates to text-area color invalidation helper. */
int uiTextAreaWidgetSetColorProperty_Metropolis(void *w,unsigned int c)
{ if (!uiPropertyAcceptsType_Metropolis(w,g_uiTextAreaWidgetTypeTag_Metropolis)) return 0; uiTextAreaWidgetSetColor_Metropolis(w,c); return 1; }
/* proposed: uiTextAreaWidgetSetPackedFlagProperty == TSV_symbol 0x4d90e8; evidence: shared flag contract. */
int uiTextAreaWidgetSetPackedFlagProperty_Metropolis(void *w,unsigned int m,int e) { return uiSetPackedFlagProperty_Metropolis(w,g_uiTextAreaWidgetTypeTag_Metropolis,m,e); }
/* proposed: uiTextAreaWidgetGetPackedFlagProperty == TSV_symbol 0x4d9150; evidence: shared flag query contract. */
int uiTextAreaWidgetGetPackedFlagProperty_Metropolis(void *w,unsigned int m,int *o) { return uiGetPackedFlagProperty_Metropolis(w,g_uiTextAreaWidgetTypeTag_Metropolis,m,o); }
/* proposed: uiTextAreaWidgetSetAlignmentProperty == TSV_symbol 0x4d91b8; evidence: shared alignment contract. */
int uiTextAreaWidgetSetAlignmentProperty_Metropolis(void *w,int h,int v) { return uiSetAlignmentProperty_Metropolis(w,g_uiTextAreaWidgetTypeTag_Metropolis,h,v); }
/* proposed: uiTextAreaWidgetGetAlignmentProperty == TSV_symbol 0x4d9220; evidence: shared alignment query contract. */
int uiTextAreaWidgetGetAlignmentProperty_Metropolis(void *w,int *h,int *v) { return uiGetAlignmentProperty_Metropolis(w,g_uiTextAreaWidgetTypeTag_Metropolis,h,v); }
/* proposed: uiTextAreaWidgetSetPaddingProperty == TSV_symbol 0x4d9288; evidence: writes +0x20/+0x24. */
int uiTextAreaWidgetSetPaddingProperty_Metropolis(float x,void *w,float y)
{ if (!uiPropertyAcceptsType_Metropolis(w,g_uiTextAreaWidgetTypeTag_Metropolis)) return 0; *(float *)((unsigned char *)w+0x20)=x; *(float *)((unsigned char *)w+0x24)=y; return 1; }

/* proposed: uiFrameWidgetSetPositionProperty == TSV_symbol 0x4d9900; evidence: tag 0x245e80, +0x10/+0x14. */
int uiFrameWidgetSetPositionProperty_Metropolis(float x,void *w,float y)
{ if (!uiPropertyAcceptsType_Metropolis(w,g_uiFrameWidgetTypeTag_Metropolis)) return 0; *(float *)((unsigned char *)w+0x10)=x; *(float *)((unsigned char *)w+0x14)=y; return 1; }
/* proposed: uiFrameWidgetGetPositionProperty == TSV_symbol 0x4d9968; evidence: accepted widgets use base getter. */
int uiFrameWidgetGetPositionProperty_Metropolis(void *w,float *x,float *y)
{ if (!uiPropertyAcceptsType_Metropolis(w,g_uiFrameWidgetTypeTag_Metropolis)) return 0; uiWidgetGetBasePosition_Metropolis(w,x,y); return 1; }
/* proposed: uiFrameWidgetSetSizeProperty == TSV_symbol 0x4d99d0; evidence: writes +0x18/+0x1c. */
int uiFrameWidgetSetSizeProperty_Metropolis(float x,void *w,float y)
{ if (!uiPropertyAcceptsType_Metropolis(w,g_uiFrameWidgetTypeTag_Metropolis)) return 0; *(float *)((unsigned char *)w+0x18)=x; *(float *)((unsigned char *)w+0x1c)=y; return 1; }
/* proposed: uiFrameWidgetSetPackedFlagProperty == TSV_symbol 0x4d9b00; evidence: shared flag contract. */
int uiFrameWidgetSetPackedFlagProperty_Metropolis(void *w,unsigned int m,int e) { return uiSetPackedFlagProperty_Metropolis(w,g_uiFrameWidgetTypeTag_Metropolis,m,e); }
/* proposed: uiFrameWidgetGetPackedFlagProperty == TSV_symbol 0x4d9b68; evidence: shared flag query contract. */
int uiFrameWidgetGetPackedFlagProperty_Metropolis(void *w,unsigned int m,int *o) { return uiGetPackedFlagProperty_Metropolis(w,g_uiFrameWidgetTypeTag_Metropolis,m,o); }
/* proposed: uiFrameWidgetSetAlignmentProperty == TSV_symbol 0x4d9bd0; evidence: shared alignment contract. */
int uiFrameWidgetSetAlignmentProperty_Metropolis(void *w,int h,int v) { return uiSetAlignmentProperty_Metropolis(w,g_uiFrameWidgetTypeTag_Metropolis,h,v); }
/* proposed: uiFrameWidgetGetAlignmentProperty == TSV_symbol 0x4d9c38; evidence: shared alignment query contract. */
int uiFrameWidgetGetAlignmentProperty_Metropolis(void *w,int *h,int *v) { return uiGetAlignmentProperty_Metropolis(w,g_uiFrameWidgetTypeTag_Metropolis,h,v); }
/* proposed: uiFrameWidgetSetPaddingProperty == TSV_symbol 0x4d9ca0; evidence: writes +0x20/+0x24. */
int uiFrameWidgetSetPaddingProperty_Metropolis(float x,void *w,float y)
{ if (!uiPropertyAcceptsType_Metropolis(w,g_uiFrameWidgetTypeTag_Metropolis)) return 0; *(float *)((unsigned char *)w+0x20)=x; *(float *)((unsigned char *)w+0x24)=y; return 1; }

/* proposed: uiRectangleWidgetSetPositionProperty == TSV_symbol 0x4da060; evidence: tag 0x245e50, +0x10/+0x14. */
int uiRectangleWidgetSetPositionProperty_Metropolis(float x,void *w,float y)
{ if (!uiPropertyAcceptsType_Metropolis(w,g_uiRectangleWidgetTypeTag_Metropolis)) return 0; *(float *)((unsigned char *)w+0x10)=x; *(float *)((unsigned char *)w+0x14)=y; return 1; }
/* proposed: uiRectangleWidgetGetPositionProperty == TSV_symbol 0x4da0c8; evidence: base getter after tag gate. */
int uiRectangleWidgetGetPositionProperty_Metropolis(void *w,float *x,float *y)
{ if (!uiPropertyAcceptsType_Metropolis(w,g_uiRectangleWidgetTypeTag_Metropolis)) return 0; uiWidgetGetBasePosition_Metropolis(w,x,y); return 1; }
/* proposed: uiRectangleWidgetSetSizeProperty == TSV_symbol 0x4da130; evidence: writes +0x18/+0x1c. */
int uiRectangleWidgetSetSizeProperty_Metropolis(float x,void *w,float y)
{ if (!uiPropertyAcceptsType_Metropolis(w,g_uiRectangleWidgetTypeTag_Metropolis)) return 0; *(float *)((unsigned char *)w+0x18)=x; *(float *)((unsigned char *)w+0x1c)=y; return 1; }
/* proposed: uiRectangleWidgetSetColorProperty == TSV_symbol 0x4da198; evidence: writes color +0x30. */
int uiRectangleWidgetSetColorProperty_Metropolis(void *w,unsigned int c)
{ if (!uiPropertyAcceptsType_Metropolis(w,g_uiRectangleWidgetTypeTag_Metropolis)) return 0; *(unsigned int *)((unsigned char *)w+0x30)=c; return 1; }
/* proposed: uiRectangleWidgetSetPackedFlagProperty == TSV_symbol 0x4da1e8; evidence: shared flag contract. */
int uiRectangleWidgetSetPackedFlagProperty_Metropolis(void *w,unsigned int m,int e) { return uiSetPackedFlagProperty_Metropolis(w,g_uiRectangleWidgetTypeTag_Metropolis,m,e); }
/* proposed: uiRectangleWidgetGetPackedFlagProperty == TSV_symbol 0x4da250; evidence: shared flag query contract. */
int uiRectangleWidgetGetPackedFlagProperty_Metropolis(void *w,unsigned int m,int *o) { return uiGetPackedFlagProperty_Metropolis(w,g_uiRectangleWidgetTypeTag_Metropolis,m,o); }
/* proposed: uiRectangleWidgetSetAlignmentProperty == TSV_symbol 0x4da2b8; evidence: shared alignment contract. */
int uiRectangleWidgetSetAlignmentProperty_Metropolis(void *w,int h,int v) { return uiSetAlignmentProperty_Metropolis(w,g_uiRectangleWidgetTypeTag_Metropolis,h,v); }
/* proposed: uiRectangleWidgetGetAlignmentProperty == TSV_symbol 0x4da320; evidence: shared alignment query contract. */
int uiRectangleWidgetGetAlignmentProperty_Metropolis(void *w,int *h,int *v) { return uiGetAlignmentProperty_Metropolis(w,g_uiRectangleWidgetTypeTag_Metropolis,h,v); }
/* proposed: uiRectangleWidgetSetPaddingProperty == TSV_symbol 0x4da388; evidence: writes +0x20/+0x24. */
int uiRectangleWidgetSetPaddingProperty_Metropolis(float x,void *w,float y)
{ if (!uiPropertyAcceptsType_Metropolis(w,g_uiRectangleWidgetTypeTag_Metropolis)) return 0; *(float *)((unsigned char *)w+0x20)=x; *(float *)((unsigned char *)w+0x24)=y; return 1; }
/* proposed: uiRectangleWidgetSetScrollOffsetProperty == TSV_symbol 0x4da4c8; evidence: writes +0x34/+0x38. */
int uiRectangleWidgetSetScrollOffsetProperty_Metropolis(float x,void *w,float y)
{ if (!uiPropertyAcceptsType_Metropolis(w,g_uiRectangleWidgetTypeTag_Metropolis)) return 0; *(float *)((unsigned char *)w+0x34)=x; *(float *)((unsigned char *)w+0x38)=y; return 1; }

/* proposed: uiAnimWidgetSetPositionProperty == TSV_symbol 0x4da530; evidence: tag 0x245f10, +0x10/+0x14. */
int uiAnimWidgetSetPositionProperty_Metropolis(float x,void *w,float y)
{ if (!uiPropertyAcceptsType_Metropolis(w,g_uiAnimWidgetTypeTag_Metropolis)) return 0; *(float *)((unsigned char *)w+0x10)=x; *(float *)((unsigned char *)w+0x14)=y; return 1; }
/* proposed: uiAnimWidgetGetPositionProperty == TSV_symbol 0x4da598; evidence: base getter after tag gate. */
int uiAnimWidgetGetPositionProperty_Metropolis(void *w,float *x,float *y)
{ if (!uiPropertyAcceptsType_Metropolis(w,g_uiAnimWidgetTypeTag_Metropolis)) return 0; uiWidgetGetBasePosition_Metropolis(w,x,y); return 1; }
/* proposed: uiAnimWidgetSetSizeProperty == TSV_symbol 0x4da600; evidence: writes +0x18/+0x1c. */
int uiAnimWidgetSetSizeProperty_Metropolis(float x,void *w,float y)
{ if (!uiPropertyAcceptsType_Metropolis(w,g_uiAnimWidgetTypeTag_Metropolis)) return 0; *(float *)((unsigned char *)w+0x18)=x; *(float *)((unsigned char *)w+0x1c)=y; return 1; }
/* proposed: uiAnimWidgetSetColorProperty == TSV_symbol 0x4da668; evidence: writes color +0x38. */
int uiAnimWidgetSetColorProperty_Metropolis(void *w,unsigned int c)
{ if (!uiPropertyAcceptsType_Metropolis(w,g_uiAnimWidgetTypeTag_Metropolis)) return 0; *(unsigned int *)((unsigned char *)w+0x38)=c; return 1; }
/* proposed: uiAnimWidgetSetPackedFlagProperty == TSV_symbol 0x4da7e8; evidence: shared flag contract. */
int uiAnimWidgetSetPackedFlagProperty_Metropolis(void *w,unsigned int m,int e) { return uiSetPackedFlagProperty_Metropolis(w,g_uiAnimWidgetTypeTag_Metropolis,m,e); }
/* proposed: uiAnimWidgetGetPackedFlagProperty == TSV_symbol 0x4da850; evidence: shared flag query contract. */
int uiAnimWidgetGetPackedFlagProperty_Metropolis(void *w,unsigned int m,int *o) { return uiGetPackedFlagProperty_Metropolis(w,g_uiAnimWidgetTypeTag_Metropolis,m,o); }
/* proposed: uiAnimWidgetSetAlignmentProperty == TSV_symbol 0x4da8b8; evidence: shared alignment contract. */
int uiAnimWidgetSetAlignmentProperty_Metropolis(void *w,int h,int v) { return uiSetAlignmentProperty_Metropolis(w,g_uiAnimWidgetTypeTag_Metropolis,h,v); }
/* proposed: uiAnimWidgetGetAlignmentProperty == TSV_symbol 0x4da920; evidence: shared alignment query contract. */
int uiAnimWidgetGetAlignmentProperty_Metropolis(void *w,int *h,int *v) { return uiGetAlignmentProperty_Metropolis(w,g_uiAnimWidgetTypeTag_Metropolis,h,v); }
/* proposed: uiAnimWidgetSetPaddingProperty == TSV_symbol 0x4da988; evidence: writes +0x20/+0x24. */
int uiAnimWidgetSetPaddingProperty_Metropolis(float x,void *w,float y)
{ if (!uiPropertyAcceptsType_Metropolis(w,g_uiAnimWidgetTypeTag_Metropolis)) return 0; *(float *)((unsigned char *)w+0x20)=x; *(float *)((unsigned char *)w+0x24)=y; return 1; }

/* proposed: uiFrameContainerSetPackedFlagProperty == TSV_symbol 0x4dadf8; evidence: tag 0x245e20 and shared flag contract. */
int uiFrameContainerSetPackedFlagProperty_Metropolis(void *w,unsigned int m,int e) { return uiSetPackedFlagProperty_Metropolis(w,g_uiFrameContainerWidgetTypeTag_Metropolis,m,e); }
/* proposed: uiFrameContainerGetPackedFlagProperty == TSV_symbol 0x4dae60; evidence: shared flag query contract. */
int uiFrameContainerGetPackedFlagProperty_Metropolis(void *w,unsigned int m,int *o) { return uiGetPackedFlagProperty_Metropolis(w,g_uiFrameContainerWidgetTypeTag_Metropolis,m,o); }
/* proposed: uiFrameContainerSetAlignmentProperty == TSV_symbol 0x4daec8; evidence: shared alignment contract. */
int uiFrameContainerSetAlignmentProperty_Metropolis(void *w,int h,int v) { return uiSetAlignmentProperty_Metropolis(w,g_uiFrameContainerWidgetTypeTag_Metropolis,h,v); }
/* proposed: uiFrameContainerGetAlignmentProperty == TSV_symbol 0x4daf30; evidence: shared alignment query contract. */
int uiFrameContainerGetAlignmentProperty_Metropolis(void *w,int *h,int *v) { return uiGetAlignmentProperty_Metropolis(w,g_uiFrameContainerWidgetTypeTag_Metropolis,h,v); }
/* proposed: uiFrameContainerSetPaddingProperty == TSV_symbol 0x4daf98; evidence: writes +0x20/+0x24. */
int uiFrameContainerSetPaddingProperty_Metropolis(float x,void *w,float y)
{ if (!uiPropertyAcceptsType_Metropolis(w,g_uiFrameContainerWidgetTypeTag_Metropolis)) return 0; *(float *)((unsigned char *)w+0x20)=x; *(float *)((unsigned char *)w+0x24)=y; return 1; }
/* proposed: uiFrameContainerSetPositionProperty == TSV_symbol 0x4db000; evidence: tag gate then base-position setter. */
int uiFrameContainerSetPositionProperty_Metropolis(float x,void *w,float y)
{ if (!uiPropertyAcceptsType_Metropolis(w,g_uiFrameContainerWidgetTypeTag_Metropolis)) return 0; uiWidgetSetBasePosition_Metropolis(x,w,y); return 1; }
/* proposed: uiFrameContainerGetPositionProperty == TSV_symbol 0x4db070; evidence: base getter after tag gate. */
int uiFrameContainerGetPositionProperty_Metropolis(void *w,float *x,float *y)
{ if (!uiPropertyAcceptsType_Metropolis(w,g_uiFrameContainerWidgetTypeTag_Metropolis)) return 0; uiWidgetGetBasePosition_Metropolis(w,x,y); return 1; }
/* proposed: uiFrameContainerSetSizeProperty == TSV_symbol 0x4db0d8; evidence: tag gate then base-size setter. */
int uiFrameContainerSetSizeProperty_Metropolis(float x,void *w,float y)
{ if (!uiPropertyAcceptsType_Metropolis(w,g_uiFrameContainerWidgetTypeTag_Metropolis)) return 0; uiWidgetSetBaseSize_Metropolis(x,w,y); return 1; }

/* proposed: uiTextWidgetSetTextProperty == TSV_symbol 0x4d83a0; contract: accepted widget stores caller pointer at +0x3c. */
int uiTextWidgetSetTextProperty_Metropolis(void *w,void *text)
{ if (!uiPropertyAcceptsType_Metropolis(w,g_uiTextWidgetTypeTag_Metropolis)) return 0; *(void **)((unsigned char *)w+0x3c)=text; return 1; }
/* proposed: uiTextWidgetSetScaleProperty == TSV_symbol 0x4d84c0; contract: accepted widget writes +0x18/+0x1c. */
int uiTextWidgetSetScaleProperty_Metropolis(float x,void *w,float y)
{ if (!uiPropertyAcceptsType_Metropolis(w,g_uiTextWidgetTypeTag_Metropolis)) return 0; *(float *)((unsigned char *)w+0x18)=x; *(float *)((unsigned char *)w+0x1c)=y; return 1; }
/* proposed: uiTextWidgetSetFontProperty == TSV_symbol 0x4d8c68; contract: accepted widget writes signed font id +0x58. */
int uiTextWidgetSetFontProperty_Metropolis(void *w,int font)
{ if (!uiPropertyAcceptsType_Metropolis(w,g_uiTextWidgetTypeTag_Metropolis)) return 0; *(int *)((unsigned char *)w+0x58)=font; return 1; }

/* uiTextAreaWidgetSetText_Metropolis 25 instructions
 * proposed: uiTextAreaWidgetSetText == TSV_symbol 0x4de1c8
 * contract: update aux +0x10; if text changes and local flag 0x20 is set, reset scrolling and invalidate
 * confidence: high; risks: widget and aux are unchecked
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence: objdump branches around reset but converges on the pointer store
 */
void uiTextAreaWidgetSetText_Metropolis(void *w,void *text)
{
    unsigned char *aux=*(unsigned char **)((unsigned char *)w+0x2c);
    if (*(void **)(aux+0x10)!=text && (*(unsigned short *)(aux+0x48)&0x20)!=0) {
        uiTextAreaWidgetResetScrollState_Metropolis(w);
        *((unsigned char *)w+0x30)=0;
        *(int *)((unsigned char *)w+0x34)=0;
        aux=*(unsigned char **)((unsigned char *)w+0x2c);
    }
    *(void **)(aux+0x10)=text;
}
/* proposed: uiTextAreaWidgetSetTextProperty == TSV_symbol 0x4d8e68; contract: type gate then text helper. */
int uiTextAreaWidgetSetTextProperty_Metropolis(void *w,void *text)
{ if (!uiPropertyAcceptsType_Metropolis(w,g_uiTextAreaWidgetTypeTag_Metropolis)) return 0; uiTextAreaWidgetSetText_Metropolis(w,text); return 1; }

/* uiTextAreaWidgetSetMessageRange_Metropolis 9 instructions
 * proposed: uiTextAreaWidgetSetMessageRange == TSV_symbol 0x4de248
 * contract: store message/range/extra into aux +0x14/+0x18/+0x1a/+0x38
 * confidence: high; risks: inputs and aux are unchecked; no cache invalidation occurs
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiTextAreaWidgetSetMessageRange_Metropolis(void *w,unsigned int message,unsigned short first,unsigned short count,unsigned int extra)
{ unsigned char *a=*(unsigned char **)((unsigned char *)w+0x2c); *(unsigned int *)(a+0x14)=message; *(unsigned short *)(a+0x18)=first; *(unsigned short *)(a+0x1a)=count; *(unsigned int *)(a+0x38)=extra; }
/* proposed: uiTextAreaWidgetSetMessageProperty == TSV_symbol 0x4d8ec0; contract: type gate then five-argument range store. */
int uiTextAreaWidgetSetMessageProperty_Metropolis(void *w,unsigned int m,unsigned short f,unsigned short n,unsigned int e)
{ if (!uiPropertyAcceptsType_Metropolis(w,g_uiTextAreaWidgetTypeTag_Metropolis)) return 0; uiTextAreaWidgetSetMessageRange_Metropolis(w,m,f,n,e); return 1; }

/* uiTextAreaWidgetSetLineSpacing_Metropolis 5 instructions
 * proposed: uiTextAreaWidgetSetLineSpacing == TSV_symbol 0x4de230; contract: aux +0x28 then invalidate +0x34/+0x30
 * confidence: high; risks: unchecked aux
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiTextAreaWidgetSetLineSpacing_Metropolis(void *w,float spacing)
{ unsigned char *a=*(unsigned char **)((unsigned char *)w+0x2c); *(float *)(a+0x28)=spacing; *(int *)((unsigned char *)w+0x34)=0; *((unsigned char *)w+0x30)=0; }
/* proposed: uiTextAreaWidgetSetLineSpacingProperty == TSV_symbol 0x4d9510; contract: type gate then invalidating helper. */
int uiTextAreaWidgetSetLineSpacingProperty_Metropolis(void *w,float spacing)
{ if (!uiPropertyAcceptsType_Metropolis(w,g_uiTextAreaWidgetTypeTag_Metropolis)) return 0; uiTextAreaWidgetSetLineSpacing_Metropolis(w,spacing); return 1; }

/* uiTextAreaWidgetSetDropShadowOffset_Metropolis 5 instructions
 * proposed: uiTextAreaWidgetSetDropShadowOffset == TSV_symbol 0x4de270; contract: aux +0x44 then invalidate
 * confidence: high; risks: unchecked aux
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiTextAreaWidgetSetDropShadowOffset_Metropolis(void *w,float offset)
{ unsigned char *a=*(unsigned char **)((unsigned char *)w+0x2c); *(float *)(a+0x44)=offset; *(int *)((unsigned char *)w+0x34)=0; *((unsigned char *)w+0x30)=0; }
/* proposed: uiTextAreaWidgetSetDropShadowOffsetProperty == TSV_symbol 0x4d9648; contract: type gate then invalidating helper. */
int uiTextAreaWidgetSetDropShadowOffsetProperty_Metropolis(void *w,float offset)
{ if (!uiPropertyAcceptsType_Metropolis(w,g_uiTextAreaWidgetTypeTag_Metropolis)) return 0; uiTextAreaWidgetSetDropShadowOffset_Metropolis(w,offset); return 1; }
/* proposed: uiTextAreaWidgetGetDropShadowOffsetProperty == TSV_symbol 0x4d9718; contract: accepted widget copies aux +0x44. */
int uiTextAreaWidgetGetDropShadowOffsetProperty_Metropolis(void *w,float *out)
{ if (!uiPropertyAcceptsType_Metropolis(w,g_uiTextAreaWidgetTypeTag_Metropolis)) return 0; *out=*(float *)(*(unsigned char **)((unsigned char *)w+0x2c)+0x44); return 1; }
/* proposed: uiTextAreaWidgetSetScrollOffsetProperty == TSV_symbol 0x4d93c8; contract: type gate then scroll helper with reset true. */
int uiTextAreaWidgetSetScrollOffsetProperty_Metropolis(void *w,float x,float y)
{ if (!uiPropertyAcceptsType_Metropolis(w,g_uiTextAreaWidgetTypeTag_Metropolis)) return 0; uiTextAreaWidgetSetScrollOffset_Metropolis(w,1,x,y); return 1; }
/* proposed: uiTextAreaWidgetSetAltScrollOffsetProperty == TSV_symbol 0x4d96a8; contract: retail is an exact second adapter to the same reset-true helper. */
int uiTextAreaWidgetSetAltScrollOffsetProperty_Metropolis(void *w,float x,float y)
{ if (!uiPropertyAcceptsType_Metropolis(w,g_uiTextAreaWidgetTypeTag_Metropolis)) return 0; uiTextAreaWidgetSetScrollOffset_Metropolis(w,1,x,y); return 1; }

/* uiTextAreaWidgetGetScalePair_Metropolis 8 instructions
 * proposed: uiTextAreaWidgetGetScalePair == TSV_symbol 0x4de2a0; contract: copy aux +0x2c/+0x30 and return true
 * confidence: high; risks: unchecked pointers
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int uiTextAreaWidgetGetScalePair_Metropolis(void *w,float *x,float *y)
{ unsigned char *a=*(unsigned char **)((unsigned char *)w+0x2c); *x=*(float *)(a+0x2c); *y=*(float *)(a+0x30); return 1; }
/* proposed: uiTextAreaWidgetGetScalePairProperty == TSV_symbol 0x4d9840; contract: type gate then scale-pair copy. */
int uiTextAreaWidgetGetScalePairProperty_Metropolis(void *w,float *x,float *y)
{ if (!uiPropertyAcceptsType_Metropolis(w,g_uiTextAreaWidgetTypeTag_Metropolis)) return 0; return uiTextAreaWidgetGetScalePair_Metropolis(w,x,y); }
/* proposed: uiTextAreaWidgetSetFontProperty == TSV_symbol 0x4d98a8; contract: type gate then byte-truncated font setter. */
int uiTextAreaWidgetSetFontProperty_Metropolis(void *w,int font)
{ if (!uiPropertyAcceptsType_Metropolis(w,g_uiTextAreaWidgetTypeTag_Metropolis)) return 0; uiTextAreaWidgetSetFont_Metropolis(w,(unsigned char)font); return 1; }

/* proposed: uiFrameWidgetSetColorProperty == TSV_symbol 0x4d9a38; contract: replicate one color to all four corner arguments. */
int uiFrameWidgetSetColorProperty_Metropolis(void *w,unsigned int c)
{ if (!uiPropertyAcceptsType_Metropolis(w,g_uiFrameWidgetTypeTag_Metropolis)) return 0; uiFrameWidgetSetCornerColors_Metropolis(w,c,c,c,c); return 1; }
/* proposed: uiFrameWidgetSetFrameIdProperty == TSV_symbol 0x4d9aa0; contract: set frame id then clear halfword +0x4a. */
int uiFrameWidgetSetFrameIdProperty_Metropolis(void *w,unsigned int id)
{ if (!uiPropertyAcceptsType_Metropolis(w,g_uiFrameWidgetTypeTag_Metropolis)) return 0; uiFrameWidgetSetFrameId_Metropolis(w,id); *(unsigned short *)((unsigned char *)w+0x4a)=0; return 1; }
/* proposed: uiFrameWidgetSetCornerColorsProperty == TSV_symbol 0x4d9de0; contract: forward four independent colors after gate. */
int uiFrameWidgetSetCornerColorsProperty_Metropolis(void *w,unsigned int a,unsigned int b,unsigned int c,unsigned int d)
{ if (!uiPropertyAcceptsType_Metropolis(w,g_uiFrameWidgetTypeTag_Metropolis)) return 0; uiFrameWidgetSetCornerColors_Metropolis(w,a,b,c,d); return 1; }
/* proposed: uiFrameWidgetSetTextureHandleProperty == TSV_symbol 0x4d9f38; contract: float-register handle bits stored at +0x2c. */
int uiFrameWidgetSetTextureHandleProperty_Metropolis(void *w,float handle)
{ if (!uiPropertyAcceptsType_Metropolis(w,g_uiFrameWidgetTypeTag_Metropolis)) return 0; *(float *)((unsigned char *)w+0x2c)=handle; return 1; }

/* proposed: uiAnimWidgetSetFrameTextureProperty == TSV_symbol 0x4da6b8; contract: frame id +0x40, provider +0x44. */
int uiAnimWidgetSetFrameTextureProperty_Metropolis(void *w,void *provider,int frame)
{ if (!uiPropertyAcceptsType_Metropolis(w,g_uiAnimWidgetTypeTag_Metropolis)) return 0; *(int *)((unsigned char *)w+0x40)=frame; *(void **)((unsigned char *)w+0x44)=provider; return 1; }
/* proposed: uiAnimWidgetSetTextureHandleProperty == TSV_symbol 0x4da9f0; contract: float-register handle bits stored at +0x3c. */
int uiAnimWidgetSetTextureHandleProperty_Metropolis(void *w,float handle)
{ if (!uiPropertyAcceptsType_Metropolis(w,g_uiAnimWidgetTypeTag_Metropolis)) return 0; *(float *)((unsigned char *)w+0x3c)=handle; return 1; }

/* uiFrameContainerSetNormalizedChildRect_Metropolis 9 instructions
 * proposed: uiFrameContainerSetNormalizedChildRect == TSV_symbol 0x4dbc58
 * contract: store left/top/right/bottom at aux +0x50/+0x54/+0x58/+0x5c
 * confidence: high; risks: unchecked aux and unconstrained floats
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiFrameContainerSetNormalizedChildRect_Metropolis(void *w,float left,float top,float right,float bottom)
{ unsigned char *a=*(unsigned char **)((unsigned char *)w+0x2c); *(float *)(a+0x50)=left; *(float *)(a+0x54)=top; *(float *)(a+0x58)=right; *(float *)(a+0x5c)=bottom; }
/* proposed: uiFrameContainerSetNormalizedChildRectProperty == TSV_symbol 0x4dab20; contract: type gate then four-float store. */
int uiFrameContainerSetNormalizedChildRectProperty_Metropolis(void *w,float l,float t,float r,float b)
{ if (!uiPropertyAcceptsType_Metropolis(w,g_uiFrameContainerWidgetTypeTag_Metropolis)) return 0; uiFrameContainerSetNormalizedChildRect_Metropolis(w,l,t,r,b); return 1; }
/* proposed: uiFrameContainerAddChildWidgetProperty == TSV_symbol 0x4dac80; contract: type rejection false, otherwise return helper result. */
int uiFrameContainerAddChildWidgetProperty_Metropolis(void *w,int child)
{ if (!uiPropertyAcceptsType_Metropolis(w,g_uiFrameContainerWidgetTypeTag_Metropolis)) return 0; return uiFrameContainerAddChildWidget_Metropolis(w,child); }
/* proposed: uiFrameContainerReleaseChildrenProperty == TSV_symbol 0x4dacd8; contract: accepted widget releases children and returns true. */
int uiFrameContainerReleaseChildrenProperty_Metropolis(void *w)
{ if (!uiPropertyAcceptsType_Metropolis(w,g_uiFrameContainerWidgetTypeTag_Metropolis)) return 0; uiFrameContainerReleaseChildren_Metropolis(w); return 1; }

static int uiGetComputedRectProperty_Metropolis(
    void *w,int tag,float *left,float *top,float *right,float *bottom)
{
    float rect[4];
    unsigned char *vtable;
    UiWidgetComputedRectFn compute;
    if (!uiPropertyAcceptsType_Metropolis(w,tag)) return 0;
    vtable=*(unsigned char **)((unsigned char *)w+8);
    compute=*(UiWidgetComputedRectFn *)(vtable+0x20);
    compute(w,g_uiDefaultComputedRectContext_Metropolis,rect,1);
    *left=rect[0]; *top=rect[1]; *right=rect[2]; *bottom=rect[3];
    return 1;
}

/* Computed-rectangle contract: after the class gate, vtable +0x20 receives the immutable
 * 16-byte context at 0x245de0, a stack rectangle, and include-padding=true; all four raw float
 * results are copied to unchecked outputs. confidence: high; evidence: identical objdump bodies.
 */
/* proposed: uiTextWidgetGetComputedRectProperty == TSV_symbol 0x4d8ac0. */
int uiTextWidgetGetComputedRectProperty_Metropolis(void *w,float *l,float *t,float *r,float *b)
{ return uiGetComputedRectProperty_Metropolis(w,g_uiTextWidgetTypeTag_Metropolis,l,t,r,b); }
/* proposed: uiTextAreaWidgetGetComputedRectProperty == TSV_symbol 0x4d92f0. */
int uiTextAreaWidgetGetComputedRectProperty_Metropolis(void *w,float *l,float *t,float *r,float *b)
{ return uiGetComputedRectProperty_Metropolis(w,g_uiTextAreaWidgetTypeTag_Metropolis,l,t,r,b); }
/* proposed: uiFrameWidgetGetComputedRectProperty == TSV_symbol 0x4d9d08. */
int uiFrameWidgetGetComputedRectProperty_Metropolis(void *w,float *l,float *t,float *r,float *b)
{ return uiGetComputedRectProperty_Metropolis(w,g_uiFrameWidgetTypeTag_Metropolis,l,t,r,b); }
/* proposed: uiRectangleWidgetGetComputedRectProperty == TSV_symbol 0x4da3f0. */
int uiRectangleWidgetGetComputedRectProperty_Metropolis(void *w,float *l,float *t,float *r,float *b)
{ return uiGetComputedRectProperty_Metropolis(w,g_uiRectangleWidgetTypeTag_Metropolis,l,t,r,b); }
/* proposed: uiAnimWidgetGetComputedRectProperty == TSV_symbol 0x4daa48. */
int uiAnimWidgetGetComputedRectProperty_Metropolis(void *w,float *l,float *t,float *r,float *b)
{ return uiGetComputedRectProperty_Metropolis(w,g_uiAnimWidgetTypeTag_Metropolis,l,t,r,b); }
