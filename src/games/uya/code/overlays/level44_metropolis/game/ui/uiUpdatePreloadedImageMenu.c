/* shelf-compile-profile: opt_stack */
/* Subsystem: ui | Shelf: uiUpdatePreloadedImageMenu */

#include "uya_overlay_types.h"
extern float g_uiTextWidthNormalization_Metropolis; /* 0x245db8 */
extern float vaGetTextWidthFunc_Metropolis(float,const void *,int);
extern float lerpFloat_Metropolis(float,float);
extern int uiPreloadedImageMenuTextWidgetId_Metropolis(void *,int,int);
extern int uiPreloadedImageMenuScrollTickWidgetId_Metropolis(void *,int);
extern void *uiGetPreloadedImageMenuCellString_Metropolis(void *,int,int);
extern void vaWidgetSetAlignmentFlags_Metropolis(int,int,int);
extern void vaWidgetSetScale_Metropolis(int,float,float);
extern void vaWidgetSetVisible_Metropolis(int,int);
extern void vaWidgetSetColor_Metropolis(int,unsigned int);
extern void uiBuildPreloadedImageMenuWidgets_Metropolis(void *);
extern void memFill32_Metropolis(void *,unsigned int,int);
extern void metropolisRecoveredDirectCall_004ac9f8(void *,unsigned int,unsigned int,unsigned int);
extern void uiPreloadedImageMenuNoop_Metropolis(void);
extern void uiAccumulatePreloadedImageMenuScrollDelta_Metropolis(void *);
extern void uiCommitPreloadedImageMenuScrollDelta_Metropolis(void *);
extern void uiPositionPreloadedImageMenuVisibleRows_Metropolis(void *);
extern void uiBindPreloadedImageMenuVisibleRows_Metropolis(void *);
extern void uiAdvancePausePulse_Metropolis(void);
extern void uiHandlePreloadedImageMenuNavigation_Metropolis(void *,int);
extern void vaWidgetSetPosition_Metropolis(int,float,float);
extern void vaWidgetSetText_Metropolis(int,void *);
extern void vaWidgetSetFrameContainerFlags_Metropolis(int,unsigned int,int);
extern void uiClampPreloadedImageMenuBaseRow_Metropolis(void *);
extern void uiColorPreloadedImageMenuCell_Metropolis(void *,int,int,int);
extern void soundPlayGlobalDefinition_Metropolis(int,int,void *);
extern void uiApplyPausePulseColor_Metropolis(int);
extern int uiDestroyPreloadedImageMenuWidgets_Metropolis(void *);
extern int uiPreloadedImageMenuRowContainerId_Metropolis(void *,int);
extern void vaCreateWidgetFrameContainer_Metropolis(int);
extern void vaFrameContainerSetPrimaryLocalFlag_Metropolis(int,int);
extern void vaAddFrameToContainer_Metropolis(int,int);
extern void vaCreateWidgetText_Metropolis(int,void *,unsigned int,float,float);
extern void vaWidgetSetLocalFlag40_Metropolis(int,int);
extern void vaCreateWidgetRectangle_Metropolis(int,unsigned int,int,float,float);
extern void vaSetLayerInActiveGroup_Metropolis(int,int);

/* uiUpdatePreloadedImageMenu_Metropolis 59 instructions
 * proposed: uiUpdatePreloadedImageMenu == TSV_symbol 0x4acbf8
 * contract: advance/bind/layout every call, accept navigation only while direction is zero, then publish root/aux/highlight transforms
 * confidence: high; risks: every VA widget ID and source field is unchecked; navigation changes appear after this frame's binding
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiUpdatePreloadedImageMenu_Metropolis(void *source,int padBits)
{
    unsigned char *s=(unsigned char *)source;
    uiPreloadedImageMenuNoop_Metropolis();
    uiAccumulatePreloadedImageMenuScrollDelta_Metropolis(source);
    uiCommitPreloadedImageMenuScrollDelta_Metropolis(source);
    uiPositionPreloadedImageMenuVisibleRows_Metropolis(source);
    uiBindPreloadedImageMenuVisibleRows_Metropolis(source);
    uiUpdatePreloadedImageMenuScrollTicks_Metropolis(source);
    uiAdvancePausePulse_Metropolis();
    if (*(int *)(s+0x1c)==0) uiHandlePreloadedImageMenuNavigation_Metropolis(source,padBits);
    vaWidgetSetPosition_Metropolis(0x4f00a8,*(float *)(s+0x7c),*(float *)(s+0x80));
    vaWidgetSetScale_Metropolis(0x4f00a8,*(float *)(s+0x84),*(float *)(s+0x88));
    vaWidgetSetPosition_Metropolis(0x4f00b3,*(float *)(s+0x7c),*(float *)(s+0x80));
    vaWidgetSetScale_Metropolis(0x4f00b3,*(float *)(s+0x84),*(float *)(s+0x88));
    vaWidgetSetVisible_Metropolis(0x4f00b3,s[0xa9]);
    vaWidgetSetScale_Metropolis(0x4f00af,*(float *)(s+0x60),*(float *)(s+0x64));
}

