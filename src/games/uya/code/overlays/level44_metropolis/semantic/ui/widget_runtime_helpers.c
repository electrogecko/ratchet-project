/* Frame, container, and text-area runtime helpers (Task 17, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef long long (*UiTypeCheckFn)(void *,int);
typedef void (*UiProviderSelectFn)(void *,unsigned int);
typedef void (*UiProviderPrepareFn)(void *);

extern unsigned char vaEngine_Metropolis[];
extern int g_uiFrameWidgetTypeTag_Metropolis; /* 0x245e80 */
extern int g_uiWidgetTypeTag_Metropolis;      /* 0x245df0 */
extern void *uiInitEngineState_Metropolis(void);
extern void *uiGetEngineCurrentGroupHandle_Metropolis(void *);
extern void *uiFindWidgetByIdInGroup_Metropolis(void *,int);
extern void uiReleaseRefCountedObject_Metropolis(void *);
extern void uiRetainRefCountedObject_Metropolis(void *);
extern void vaWidgetSetFrameContainerFlags_Metropolis(int,unsigned int,int);
extern int uiFrameContainerHasLocalFlag_Metropolis(void *,unsigned int);
extern void uiWidgetAdjustRectNoop_Metropolis(void *,float *);
extern void uiSetNormalizedScissor_Metropolis(float,float,float,float);
extern void uiWidgetDispatchDraw_Metropolis(void *,void *);
extern void uiWidgetDispatchUpdate_Metropolis(void *,void *);
extern int uiWidgetDispatchMeasure_Metropolis(void *,void *);

static int uiRuntimeAccepts_Metropolis(void *w,int tag)
{
    unsigned char *v=*(unsigned char **)((unsigned char *)w+8);
    return (*(UiTypeCheckFn *)(v+0x10))(w,tag)!=0;
}

static void *uiRuntimeFindCurrentWidget_Metropolis(int id,int tag)
{
    void *engine=vaEngine_Metropolis;
    void *w;
    if (*(void **)(vaEngine_Metropolis+4)==0) engine=uiInitEngineState_Metropolis();
    w=uiFindWidgetByIdInGroup_Metropolis(uiGetEngineCurrentGroupHandle_Metropolis(engine),id);
    if (w==0 || !uiRuntimeAccepts_Metropolis(w,tag)) return 0;
    return w;
}

/* uiFrameWidgetSetFadeTicks_Metropolis 7 instructions
 * proposed: uiFrameWidgetSetFadeTicks == TSV_symbol 0x4dd6e8
 * contract: store low byte at +0x4c, normalizing zero to one
 * confidence: high; risks: widget unchecked; values above 255 truncate at ABI boundary
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiFrameWidgetSetFadeTicks_Metropolis(void *w,unsigned char ticks)
{ *((unsigned char *)w+0x4c)=ticks ? ticks : 1; }

/* uiTextAreaWidgetGetJustifyFlags_Metropolis 11 instructions
 * proposed: uiTextAreaWidgetGetJustifyFlags == TSV_symbol 0x4de378
 * contract: horizontal is aux flag 1; vertical is inverse of aux flag 2
 * confidence: high; risks: all pointers unchecked
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiTextAreaWidgetGetJustifyFlags_Metropolis(void *w,int *horizontal,int *vertical)
{ unsigned short f=*(unsigned short *)(*(unsigned char **)((unsigned char *)w+0x2c)+0x48); *horizontal=f&1; *vertical=((f>>1)^1)&1; }

/* uiFrameContainerSetLocalFlag_Metropolis 12 instructions
 * proposed: uiFrameContainerSetLocalFlag == TSV_symbol 0x4db9b0
 * contract: byte-mask OR/AND-NOT on aux +0x4c
 * confidence: high; risks: unchecked aux and unrestricted mask
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiFrameContainerSetLocalFlag_Metropolis(void *w,unsigned char mask,int enabled)
{ unsigned char *f=*(unsigned char **)((unsigned char *)w+0x2c)+0x4c; if (enabled) *f|=mask; else *f&=(unsigned char)~mask; }

/* uiTextAreaWidgetResetScrollState_Metropolis 14 instructions
 * proposed: uiTextAreaWidgetResetScrollState == TSV_symbol 0x4de190
 * contract: clear +0x59/+0x5a/+0x40 and set current line +0x56 to +0x4c only when flag 8
 * confidence: high; risks: unchecked aux
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiTextAreaWidgetResetScrollState_Metropolis(void *w)
{
    unsigned char *a=*(unsigned char **)((unsigned char *)w+0x2c);
    a[0x59]=0;
    *(unsigned short *)(a+0x56)=(*(unsigned short *)(a+0x48)&8) ? *(unsigned short *)(a+0x4c) : 0;
    a[0x5a]=0;
    *(unsigned int *)(a+0x40)=0;
}

/* uiFrameContainerReleaseChildren_Metropolis 31 instructions
 * proposed: uiFrameContainerReleaseChildren == TSV_symbol 0x4db728
 * contract: release and null every child below dynamic count; count itself is preserved
 * confidence: high; risks: count and aux may be corrupt; callback may mutate the live aux/count
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiFrameContainerReleaseChildren_Metropolis(void *w)
{
    int i=0;
    while (i<*(int *)(*(unsigned char **)((unsigned char *)w+0x2c)+0x48)) {
        unsigned char *a=*(unsigned char **)((unsigned char *)w+0x2c);
        void **slot=(void **)(a+i*4);
        if (*slot) uiReleaseRefCountedObject_Metropolis(*slot);
        *slot=0;
        ++i;
    }
}

/* uiFrameWidgetSelectProviderFrameAndInvokeCallback_Metropolis 33 instructions
 * proposed: uiFrameWidgetSelectProviderFrameAndInvokeCallback == TSV_symbol 0x4dd660
 * contract: for nonzero frame and provider state 1/8 select frame-1, then invoke optional +0x34 callback(context); always false
 * confidence: high; risks: provider/vtables unchecked; callback return ignored
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int uiFrameWidgetSelectProviderFrameAndInvokeCallback_Metropolis(void *w,void *context)
{
    unsigned short frame=*(unsigned short *)((unsigned char *)w+0x48);
    int *provider=*(int **)((unsigned char *)w+0x50);
    void (*callback)(void *)=*(void (**)(void *))((unsigned char *)w+0x34);
    if (frame && provider && (provider[0]==1 || provider[0]==8))
        (*(UiProviderSelectFn *)(provider[1]+8))(provider,frame-1);
    if (callback) callback(context);
    return 0;
}

/* uiFrameWidgetSetFrameId_Metropolis 38 instructions
 * proposed: uiFrameWidgetSetFrameId == TSV_symbol 0x4dca08
 * contract: truncate/store changed id; nonzero ids prepare state-4 provider, then select id-1 unless flag 0x8000 defers via +0x4e=4
 * confidence: high; risks: provider vtable unchecked; IDs truncate to 16 bits but subtraction uses original input
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiFrameWidgetSetFrameId_Metropolis(void *w,unsigned int id)
{
    unsigned short *frame=(unsigned short *)((unsigned char *)w+0x48);
    int *provider;
    if (*frame==(unsigned short)id) return;
    *frame=(unsigned short)id;
    if ((id&0xffff)==0 || (provider=*(int **)((unsigned char *)w+0x50))==0) return;
    if (provider[0]==4) (*(UiProviderPrepareFn *)(provider[1]+0xc))(provider);
    if ((*(unsigned int *)((unsigned char *)w+0x0c)&0x8000)==0)
        (*(UiProviderSelectFn *)(provider[1]+8))(provider,id-1);
    else *((unsigned char *)w+0x4e)=4;
}

/* uiFrameContainerAddChildWidget_Metropolis 77 instructions
 * proposed: uiFrameContainerAddChildWidget == TSV_symbol 0x4db5f0
 * contract: resolve current-group base widget, reject duplicates/capacity 16, retain into next slot and increment count
 * confidence: high; risks: engine/group/aux internals unchecked; scan reloads live count as retail does
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int uiFrameContainerAddChildWidget_Metropolis(void *w,int childId)
{
    void *child=uiRuntimeFindCurrentWidget_Metropolis(childId,g_uiWidgetTypeTag_Metropolis);
    unsigned char *a;
    int i,count;
    if (!child) return 0;
    a=*(unsigned char **)((unsigned char *)w+0x2c);
    count=*(int *)(a+0x48);
    for (i=0;i<count;i++) if (*(void **)(a+i*4)==child) return 0;
    if (count>=16) return 0;
    if (*(void **)(a+count*4)) uiReleaseRefCountedObject_Metropolis(*(void **)(a+count*4));
    *(void **)(a+count*4)=child;
    uiRetainRefCountedObject_Metropolis(child);
    ++*(int *)(*(unsigned char **)((unsigned char *)w+0x2c)+0x48);
    return 1;
}

/* uiSetFrameWidgetDataSource_Metropolis 42 instructions
 * proposed: uiSetFrameWidgetDataSource == TSV_symbol 0x4d61b8
 * contract: find current-group frame widget and store unchecked data source at +0x50
 * confidence: high; risks: replacing a source performs no retain/release
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int uiSetFrameWidgetDataSource_Metropolis(int widgetId,void *source)
{ void *w=uiRuntimeFindCurrentWidget_Metropolis(widgetId,g_uiFrameWidgetTypeTag_Metropolis); if (!w) return 0; *(void **)((unsigned char *)w+0x50)=source; return 1; }

/* uiFrameWidgetSetFlagAndFadeTicks_Metropolis 52 instructions
 * proposed: uiFrameWidgetSetFlagAndFadeTicks == TSV_symbol 0x4d6260
 * contract: resolve frame, route flag 0x8000 through VA adapter, normalize/store fade ticks
 * confidence: high; risks: VA adapter repeats lookup and may observe changed current group
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int uiFrameWidgetSetFlagAndFadeTicks_Metropolis(int widgetId,int enabled,unsigned char ticks)
{ void *w=uiRuntimeFindCurrentWidget_Metropolis(widgetId,g_uiFrameWidgetTypeTag_Metropolis); if (!w) return 0; vaWidgetSetFrameContainerFlags_Metropolis(widgetId,0x8000,enabled); uiFrameWidgetSetFadeTicks_Metropolis(w,ticks); return 1; }

/* uiFrameContainerDrawChildren_Metropolis 57 instructions
 * proposed: uiFrameContainerDrawChildren == TSV_symbol 0x4dbc80
 * contract: compute/adjust own rect, optionally scissor, dispatch all live children, restore full scissor
 * confidence: high; risks: local flag is re-read after child callbacks and live count/aux reload each iteration
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiFrameContainerDrawChildren_Metropolis(void *w,void *drawContext)
{
    typedef void (*ComputeFn)(void *,void *,float *,int);
    float rect[4];
    unsigned char *v=*(unsigned char **)((unsigned char *)w+8);
    int i=0;
    (*(ComputeFn *)(v+0x20))(w,drawContext,rect,1);
    uiWidgetAdjustRectNoop_Metropolis(w,rect);
    if (uiFrameContainerHasLocalFlag_Metropolis(w,1)) uiSetNormalizedScissor_Metropolis(rect[0],rect[1],rect[2],rect[3]);
    while (i<*(int *)(*(unsigned char **)((unsigned char *)w+0x2c)+0x48)) {
        unsigned char *a=*(unsigned char **)((unsigned char *)w+0x2c);
        uiWidgetDispatchDraw_Metropolis(*(void **)(a+i*4),drawContext);
        ++i;
    }
    if (uiFrameContainerHasLocalFlag_Metropolis(w,1)) uiSetNormalizedScissor_Metropolis(0.0f,0.0f,1.0f,1.0f);
}

/* uiFrameContainerMeasureChildren_Metropolis 69 instructions
 * proposed: uiFrameContainerMeasureChildren == TSV_symbol 0x4dbd68
 * contract: derive normalized child rect; measure override +0x44 with it, otherwise dispatch children against original parent rect; return true
 * confidence: high; risks: all pointers/counts unchecked; child results ignored
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int uiFrameContainerMeasureChildren_Metropolis(void *w,void *parentRect)
{
    typedef int (*MeasureFn)(void *,void *);
    unsigned char *a=*(unsigned char **)((unsigned char *)w+0x2c);
    float *p=(float *)parentRect,rect[4];
    float width=p[2]-p[0],height=p[3]-p[1];
    void *override;
    int i=0;
    rect[0]=p[0]+width**(float *)(a+0x50); rect[1]=p[1]+height**(float *)(a+0x54);
    rect[2]=p[0]+width**(float *)(a+0x58); rect[3]=p[1]+height**(float *)(a+0x5c);
    override=*(void **)(a+0x44);
    if (override) {
        unsigned char *v=*(unsigned char **)((unsigned char *)override+8);
        (*(MeasureFn *)(v+0x14))(override,rect);
    } else {
        while (i<*(int *)(*(unsigned char **)((unsigned char *)w+0x2c)+0x48)) {
            a=*(unsigned char **)((unsigned char *)w+0x2c);
            uiWidgetDispatchMeasure_Metropolis(*(void **)(a+i*4),parentRect);
            ++i;
        }
    }
    return 1;
}

/* uiFrameContainerUpdateChildren_Metropolis 60 instructions
 * proposed: uiFrameContainerUpdateChildren == TSV_symbol 0x4dbe80
 * contract: dispatch update to each child while reloading aux and live count after every callback
 * confidence: high; risks: callback mutation can shorten/extend traversal
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiFrameContainerUpdateChildren_Metropolis(void *w,void *updateContext)
{
    int i=0;
    while (i<*(int *)(*(unsigned char **)((unsigned char *)w+0x2c)+0x48)) {
        unsigned char *a=*(unsigned char **)((unsigned char *)w+0x2c);
        uiWidgetDispatchUpdate_Metropolis(*(void **)(a+i*4),updateContext);
        ++i;
    }
}
