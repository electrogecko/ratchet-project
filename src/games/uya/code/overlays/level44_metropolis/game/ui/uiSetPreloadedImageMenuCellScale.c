/* shelf-compile-profile: opt_stack */
/* Subsystem: ui | Shelf: uiSetPreloadedImageMenuCellScale */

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

/* proposed: uiSetPreloadedImageMenuCellScale == TSV_symbol 0x4ad5f8; contract: derive ID then forward both float-register scales. */
void uiSetPreloadedImageMenuCellScale_Metropolis(void *source,int column,int row,float x,float y)
{ vaWidgetSetScale_Metropolis(uiPreloadedImageMenuTextWidgetId_Metropolis(source,column,row),x,y); }

/* proposed: uiMeasurePreloadedImageMenuMessage == TSV_symbol 0x4ad638; contract: localize then delegate string measurement. */
void uiMeasurePreloadedImageMenuMessage_Metropolis(int messageId,void *scale,void *width)
{ uiMeasurePreloadedImageMenuString_Metropolis(vaUiMsgStringFunc_Metropolis(messageId),scale,width); }

