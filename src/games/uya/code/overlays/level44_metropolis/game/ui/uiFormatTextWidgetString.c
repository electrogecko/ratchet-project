/* shelf-compile-profile: g8_opt_stack_ps2eeas */

/* Caller-pinned HUD bridges and radar/player-status leaves (Task 17, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char *g_uiHudMemoryMap_Metropolis;
 /* 0x242bd0 */
extern void guiDrawHudBracketCorners_Metropolis(void *,int,int,float,float,float,float);

extern void guiRenderHudPromptTextLayout_Metropolis(void *,void *,void *,void *,int,int,void *,int,int,int,int);

extern void guiTextWidgetFormatString_Metropolis(void *,int,int,int,int);

extern void uiRadarProjectMobyPosition_Metropolis(void *,float *,float *);

extern unsigned char *g_uiMobyArray_Metropolis;
       /* 0x2485dc */
extern unsigned char *g_uiPlayerPointers_Metropolis[8];
 /* 0x2494a0 */
extern unsigned char *g_uiRadarObjectiveTable_Metropolis;
 /* 0x34f4ec */
extern float vecDistanceSquared_Metropolis(const void *,const void *);

extern int uiRadarSelectDefaultObjectiveSlotForPlayer_Metropolis(void *);

extern int vaWidgetSetTexture_Metropolis(int,int);

extern int vaWidgetSetPosition_Metropolis(int,float,float);

extern int vaWidgetSetFrameContainerFlags_Metropolis(int,int,int);

extern int uiSelectActiveGroup_Metropolis(int);

extern int vaWidgetSetVisible_Metropolis(int,int);

extern int vaWidgetSetColor_Metropolis(int,unsigned int);

extern unsigned char g_playerStatusPickupTextureTable_Metropolis[];
 /* 0x3ba0a2 */
extern int g_playerStatusPickupTicks_Metropolis[4];


/* uiFormatTextWidgetString_Metropolis 18 instructions
 * proposed: uiFormatTextWidgetString == TSV_symbol 0x469590
 * contract: prepend the HUD map and reorder message/format arguments into the GUI formatter's player-first contract
 * confidence: high; risks: no result indicates a null map and all formatter bounds remain callee-owned
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiFormatTextWidgetString_Metropolis(int messageId,int arg,int maxWidth,int player)
{ if(g_uiHudMemoryMap_Metropolis) guiTextWidgetFormatString_Metropolis(g_uiHudMemoryMap_Metropolis+0x1fca8,player,messageId,arg,maxWidth); }