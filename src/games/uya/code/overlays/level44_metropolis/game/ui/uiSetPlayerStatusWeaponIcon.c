/* shelf-compile-profile: opt_stack */
/* Subsystem: ui | Shelf: uiSetPlayerStatusWeaponIcon */

/* Caller-pinned HUD bridges and radar/player-status leaves (Task 17, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char *g_uiHudMemoryMap_Metropolis; /* 0x242bd0 */
extern void guiDrawHudBracketCorners_Metropolis(void *,int,int,float,float,float,float);
extern void guiRenderHudPromptTextLayout_Metropolis(void *,void *,void *,void *,int,int,void *,int,int,int,int);
extern void guiTextWidgetFormatString_Metropolis(void *,int,int,int,int);
extern void uiRadarProjectMobyPosition_Metropolis(void *,float *,float *);
extern unsigned char *g_uiMobyArray_Metropolis;       /* 0x2485dc */
extern unsigned char *g_uiPlayerPointers_Metropolis[8]; /* 0x2494a0 */
extern unsigned char *g_uiRadarObjectiveTable_Metropolis; /* 0x34f4ec */
extern float vecDistanceSquared_Metropolis(const void *,const void *);
extern int uiRadarSelectDefaultObjectiveSlotForPlayer_Metropolis(void *);
extern int vaWidgetSetTexture_Metropolis(int,int);
extern int vaWidgetSetPosition_Metropolis(int,float,float);
extern int vaWidgetSetFrameContainerFlags_Metropolis(int,int,int);
extern int uiSelectActiveGroup_Metropolis(int);
extern int vaWidgetSetVisible_Metropolis(int,int);
extern int vaWidgetSetColor_Metropolis(int,unsigned int);
extern unsigned char g_playerStatusPickupTextureTable_Metropolis[]; /* 0x3ba0a2 */
extern int g_playerStatusPickupTicks_Metropolis[4]; /* 0x243820 */

/* uiDrawHudBracketCorners_Metropolis 15 instructions
 * proposed: uiDrawHudBracketCorners == TSV_symbol 0x469010
 * contract: when the HUD map exists, prepend its object bundle and forward alpha/color plus four floating box edges
 * confidence: high; risks: floating arguments survive untouched in FPU argument registers while integer arguments are shifted
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */

/* uiSetPlayerStatusWeaponIcon_Metropolis 81 instructions
 * proposed: uiSetPlayerStatusWeaponIcon == TSV_symbol 0x49f360
 * contract: assign weapon texture, apply three texture-specific badge positions, and optionally reveal each badge container
 * confidence: high; risks: false badge flags do not hide previously visible badges
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiSetPlayerStatusWeaponIcon_Metropolis(int textureId,int showLeft,int showRight)
{
    vaWidgetSetTexture_Metropolis(0x20016,textureId);
    if(textureId==0xed36) { vaWidgetSetPosition_Metropolis(0x20017,0.1f,0.866f); vaWidgetSetPosition_Metropolis(0x20018,0.1f,0.91f); }
    else if(textureId==0xed37) { vaWidgetSetPosition_Metropolis(0x20017,0.1f,0.854f); vaWidgetSetPosition_Metropolis(0x20018,0.1f,0.89f); }
    else if(textureId==0xed4b) vaWidgetSetPosition_Metropolis(0x20017,0.1f,0.854f);
    if(showLeft)vaWidgetSetFrameContainerFlags_Metropolis(0x20017,1,1);
    if(showRight)vaWidgetSetFrameContainerFlags_Metropolis(0x20018,1,1);
}