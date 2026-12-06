/* Pause-visual toggles and preloaded-menu scalar helpers (Task 17, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char g_pauseVisualSecondaryEnabled_Metropolis; /* 0x1a5995 */
extern unsigned int g_pauseVisualWidescreen_Metropolis;        /* 0x1a5998 */
extern int g_pauseVisualLeftSlider_Metropolis;                 /* 0x1a599c */
extern int g_pauseVisualRightSlider_Metropolis;                /* 0x1a59a0 */
extern int g_renderWideMode_Metropolis;                         /* 0x241520 */
extern float g_pausePulsePosition_Metropolis;                  /* 0x243d60 */
extern float g_pausePulseDirection_Metropolis;                 /* 0x243d64 */
extern int g_pausePulseLastFrame_Metropolis;                   /* 0x243d68 */
extern int vaGSFrame_Metropolis;
extern void soundPlayGlobalDefinition_Metropolis(int,int,void *);
extern void func_0x00193d50(int);
extern void gfxWaitFrameDmaMask_Metropolis(int);
extern void renderSelectDisplayBackend_Metropolis(void);
extern void renderInitGsDisplayPackets_Metropolis(int,int,int,int);
extern unsigned int vaColorLerpFunc_Metropolis(float,unsigned int,unsigned int);
extern void vaWidgetSetColor_Metropolis(int,unsigned int);
extern void vaWidgetSetScale_Metropolis(int,float,float);
extern void vaWidgetSetTextFontMode_Metropolis(int,int);
extern const char *vaUiMsgStringFunc_Metropolis(int);
extern void uiMeasurePreloadedImageMenuString_Metropolis(const char *,void *,void *);
extern int uiPreloadedImageMenuTextWidgetId_Metropolis(void *,int,int);

/* Toggle contracts: mask 0xa040 gates sound 4 and state inversion; all other bits no-op. */
/* proposed: uiTogglePauseVisualSecondaryFlag == TSV_symbol 0x4aa738; confidence high; unchecked pad bits. */
void uiTogglePauseVisualSecondaryFlag_Metropolis(unsigned int bits)
{ if (bits&0xa040) { soundPlayGlobalDefinition_Metropolis(4,0,0); g_pauseVisualSecondaryEnabled_Metropolis=!g_pauseVisualSecondaryEnabled_Metropolis; } }
/* proposed: uiTogglePauseVisualWidescreen == TSV_symbol 0x4aa600; confidence high; backend receives inverse new value. */
void uiTogglePauseVisualWidescreen_Metropolis(unsigned int bits)
{ if (bits&0xa040) { int enabled; soundPlayGlobalDefinition_Metropolis(4,0,0); enabled=!g_pauseVisualWidescreen_Metropolis; g_pauseVisualWidescreen_Metropolis=enabled; func_0x00193d50(!enabled); } }

/* proposed: uiRefreshPauseVisualPreview == TSV_symbol 0x4aa590; contract: wait/select then initialize 512x416 with width 512 or 640. */
void uiRefreshPauseVisualPreview_Metropolis(void)
{ gfxWaitFrameDmaMask_Metropolis(1); renderSelectDisplayBackend_Metropolis(); renderInitGsDisplayPackets_Metropolis(0x200,0x1a0,g_renderWideMode_Metropolis?0x280:0x200,0x1c0); }

static void uiAdjustPauseSlider_Metropolis(int *value,unsigned int bits)
{ if (bits&0x8000) { *value-=30; if (*value<0) *value=0; } else if (bits&0x2000) { int v=*value+30; *value=v<0x401?v:0x400; } soundPlayGlobalDefinition_Metropolis(3,0,0); }
/* proposed: uiAdjustPauseVisualLeftSlider == TSV_symbol 0x4aa648; contract: -30/+30 clamped 0..1024, sound always. */
void uiAdjustPauseVisualLeftSlider_Metropolis(unsigned int bits) { uiAdjustPauseSlider_Metropolis(&g_pauseVisualLeftSlider_Metropolis,bits); }
/* proposed: uiAdjustPauseVisualRightSlider == TSV_symbol 0x4aa6c0; contract: identical operation on right value. */
void uiAdjustPauseVisualRightSlider_Metropolis(unsigned int bits) { uiAdjustPauseSlider_Metropolis(&g_pauseVisualRightSlider_Metropolis,bits); }

/* proposed: uiAdvancePausePulse == TSV_symbol 0x4abb28; contract: once per GS frame step direction*0.05, reverse out of range, clamp. */
void uiAdvancePausePulse_Metropolis(void)
{ if (g_pausePulseLastFrame_Metropolis!=vaGSFrame_Metropolis) { g_pausePulsePosition_Metropolis+=g_pausePulseDirection_Metropolis*0.05f; if (g_pausePulsePosition_Metropolis>1.0f||g_pausePulsePosition_Metropolis<0.0f) g_pausePulseDirection_Metropolis=-g_pausePulseDirection_Metropolis; if (g_pausePulsePosition_Metropolis>1.0f) g_pausePulsePosition_Metropolis=1.0f; if (g_pausePulsePosition_Metropolis<0.0f) g_pausePulsePosition_Metropolis=0.0f; g_pausePulseLastFrame_Metropolis=vaGSFrame_Metropolis; } }
/* proposed: uiApplyPausePulseColor == TSV_symbol 0x4abae8; contract: lerp 0x20000000->0x402299de by pulse then set widget. */
void uiApplyPausePulseColor_Metropolis(int widgetId)
{ vaWidgetSetColor_Metropolis(widgetId,vaColorLerpFunc_Metropolis(g_pausePulsePosition_Metropolis,0x20000000,0x402299de)); }

/* proposed: uiSetPreloadedImageMenuCellScale == TSV_symbol 0x4ad5f8; contract: derive ID then forward both float-register scales. */
void uiSetPreloadedImageMenuCellScale_Metropolis(void *source,int column,int row,float x,float y)
{ vaWidgetSetScale_Metropolis(uiPreloadedImageMenuTextWidgetId_Metropolis(source,column,row),x,y); }
/* proposed: uiMeasurePreloadedImageMenuMessage == TSV_symbol 0x4ad638; contract: localize then delegate string measurement. */
void uiMeasurePreloadedImageMenuMessage_Metropolis(int messageId,void *scale,void *width)
{ uiMeasurePreloadedImageMenuString_Metropolis(vaUiMsgStringFunc_Metropolis(messageId),scale,width); }

/* proposed: uiCenterPreloadedImageMenuOnSelection == TSV_symbol 0x4ac418; contract: center valid selection and clamp window to row count. */
void uiCenterPreloadedImageMenuOnSelection_Metropolis(void *source,int selection)
{ unsigned char *s=(unsigned char *)source; int base,local; if (selection>=*(int *)(s+0xc)) return; local=*(int *)(s+0x10)/2-1; if (local<0) local=0; *(int *)(s+8)=local; base=selection-local; if (base+*(int *)(s+0x10)>=*(int *)(s+0xc)) base=*(int *)(s+0xc)-*(int *)(s+0x10); else if (base<0) base=0; *(int *)(s+4)=base; *(int *)(s+8)=selection-base; }
/* proposed: uiSetPreloadedImageMenuColumnVisible == TSV_symbol 0x4acaa0; contract: set font mode across visibleRows+2 IDs. */
void uiSetPreloadedImageMenuColumnVisible_Metropolis(void *source,int column,int visible)
{ unsigned char *s=(unsigned char *)source; int i=0; while (i<*(int *)(s+0x10)+2) { vaWidgetSetTextFontMode_Metropolis(uiPreloadedImageMenuTextWidgetId_Metropolis(source,column,i),visible); ++i; } }

/* proposed: uiAccumulatePreloadedImageMenuScrollDelta == TSV_symbol 0x4acce8; contract: direction 1/2 adds -/+1/208, 3/4 adds -/+1/52. */
void uiAccumulatePreloadedImageMenuScrollDelta_Metropolis(void *source)
{ unsigned char *s=(unsigned char *)source; float d=0.0f; switch (*(int *)(s+0x1c)) { case 1:d=-0.0048076925f;break; case 2:d=0.0048076925f;break; case 3:d=-0.01923077f;break; case 4:d=0.01923077f;break; } *(float *)(s+0x58)+=d; }
/* proposed: uiCommitPreloadedImageMenuScrollDelta == TSV_symbol 0x4acdb0; contract: crossing +/-threshold steps base by direction class, clears delta/direction, clamps 0..count-1. */
void uiCommitPreloadedImageMenuScrollDelta_Metropolis(void *source)
{ unsigned char *s=(unsigned char *)source; float d=*(float *)(s+0x58),threshold=*(float *)(s+0x54); int base,dir; if (d<=threshold && d>=-threshold) return; dir=*(int *)(s+0x1c); base=*(int *)(s+4)+((dir==1||dir==3)?1:-1); if (base<0) base=0; *(float *)(s+0x58)=0.0f; *(int *)(s+0x1c)=0; if (base>=*(int *)(s+0xc)) base=*(int *)(s+0xc)-1; *(int *)(s+4)=base; }
