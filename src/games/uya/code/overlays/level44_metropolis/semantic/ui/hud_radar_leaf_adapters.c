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
void uiDrawHudBracketCorners_Metropolis(int alpha,int color,float top,float bottom,float left,float right)
{ if(g_uiHudMemoryMap_Metropolis) guiDrawHudBracketCorners_Metropolis(g_uiHudMemoryMap_Metropolis+0x1fca8,alpha,color,top,bottom,left,right); }

/* uiDrawHudPromptText_Metropolis 35 instructions
 * proposed: uiDrawHudPromptText == TSV_symbol 0x469160
 * contract: when the HUD map exists, prepend its object bundle to the ten-argument prompt-layout transaction
 * confidence: high; risks: final byte argument is stack-passed and intentionally narrowed by the callee
 * matchable: NO -- mechanical retail classes: sq-lq-callee-saved-frame; evidence: `lq` and `sq` — YES for data movement, NO for the register frame
 */
void uiDrawHudPromptText_Metropolis(void *window,void *fontA,void *fontArg,int mode,int measureOnly,void *fontB,int flagB,int argA,int argB,int flagC)
{ if(g_uiHudMemoryMap_Metropolis) guiRenderHudPromptTextLayout_Metropolis(g_uiHudMemoryMap_Metropolis+0x1fca8,window,fontA,fontArg,mode,measureOnly,fontB,flagB,argA,argB,flagC); }

/* uiFormatTextWidgetString_Metropolis 18 instructions
 * proposed: uiFormatTextWidgetString == TSV_symbol 0x469590
 * contract: prepend the HUD map and reorder message/format arguments into the GUI formatter's player-first contract
 * confidence: high; risks: no result indicates a null map and all formatter bounds remain callee-owned
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiFormatTextWidgetString_Metropolis(int messageId,int arg,int maxWidth,int player)
{ if(g_uiHudMemoryMap_Metropolis) guiTextWidgetFormatString_Metropolis(g_uiHudMemoryMap_Metropolis+0x1fca8,player,messageId,arg,maxWidth); }

/* uiTryResolveRadarMobyPosition_Metropolis 18 instructions
 * proposed: uiTryResolveRadarMobyPosition == TSV_symbol 0x4a0b30
 * contract: clear both outputs and project moby[index] only for a nonnegative index, returning the validity predicate
 * confidence: high; risks: nonnegative indices are otherwise unchecked against the moby array
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int uiTryResolveRadarMobyPosition_Metropolis(int mobyIndex,float *outX,float *outY)
{ *outX=0.0f; *outY=0.0f; if(mobyIndex<0)return 0; uiRadarProjectMobyPosition_Metropolis(g_uiMobyArray_Metropolis+mobyIndex*0x100,outX,outY); return 1; }

/* uiRadarHasNearbyFriendlyTarget_Metropolis 80 instructions
 * proposed: uiRadarHasNearbyFriendlyTarget == TSV_symbol 0x4a0b78
 * contract: accept matching teams immediately, else find a target-team player within 35 units or tracked objective within 50 units
 * confidence: high; risks: objective manager/table pointers and moby indices are trusted
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int uiRadarHasNearbyFriendlyTarget_Metropolis(const void *position,int sourceTeam,int targetTeam)
{
    int i,mobyIndex; unsigned char *p,*entry;
    if(sourceTeam==targetTeam)return 1;
    for(i=0;i<8;i++) { p=g_uiPlayerPointers_Metropolis[i]; if(p && *(int *)(p+0x2548)==targetTeam && vecDistanceSquared_Metropolis(p+0xa0,position)<1225.0f)return 1; }
    for(i=0;i<8;i++) { entry=g_uiRadarObjectiveTable_Metropolis+i*4; mobyIndex=*(int *)(entry+0x60); if(mobyIndex>=0 && *(int *)(entry+0xa8)==targetTeam && vecDistanceSquared_Metropolis(g_uiMobyArray_Metropolis+mobyIndex*0x100+0x10,position)<2500.0f)return 1; }
    return 0;
}

/* uiRadarResolveTrackedObjectivePosition_Metropolis 55 instructions
 * proposed: uiRadarResolveTrackedObjectivePosition == TSV_symbol 0x4a1900
 * contract: reuse a same-team tracked objective or replace invalid/cross-team tracking with the player's default slot, then project its moby
 * confidence: high; risks: selected slots and objective moby indices are unchecked; invalid marker is exact -1
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiRadarResolveTrackedObjectivePosition_Metropolis(void *player,float *outX,float *outY)
{
    unsigned char *p=(unsigned char *)player,*net=*(unsigned char **)(p+0x2558),*entry; int slot=*(int *)(net+0xc64),mobyIndex;
    if(slot>=0) { entry=g_uiRadarObjectiveTable_Metropolis+slot*4; if(*(int *)(entry+0xa8)==*(int *)(p+0x2548)) { mobyIndex=*(int *)(entry+0x60); uiRadarProjectMobyPosition_Metropolis(g_uiMobyArray_Metropolis+mobyIndex*0x100,outX,outY); return; } }
    *(int *)(net+0xc64)=-1; slot=uiRadarSelectDefaultObjectiveSlotForPlayer_Metropolis(player); *(int *)(net+0xc60)=slot;
    mobyIndex=*(int *)(g_uiRadarObjectiveTable_Metropolis+slot*4+0x40); uiRadarProjectMobyPosition_Metropolis(g_uiMobyArray_Metropolis+mobyIndex*0x100,outX,outY);
}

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

/* uiShowPlayerStatusPickupStrip_Metropolis 113 instructions
 * proposed: uiShowPlayerStatusPickupStrip == TSV_symbol 0x49f858
 * contract: collect at most nine nonzero pickup states, center alternating icon slots, color state 2 red and other states blue, and start a 120-tick display
 * confidence: high; risks: state and player pointers/indices are unchecked and selecting the player group is not undone
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiShowPlayerStatusPickupStrip_Metropolis(const int *states,int player)
{
    unsigned int textures[9]; unsigned char red[9]; int i,count=0,start,end,pos,index,id;
    for(i=0;i<16 && count<9;i++) if(states[i]) { textures[count]=*(unsigned short *)(g_playerStatusPickupTextureTable_Metropolis+i*0x80); red[count]=(states[i]==2); ++count; }
    if(!count)return;
    uiSelectActiveGroup_Metropolis(player);
    for(i=0;i<17;i++)vaWidgetSetVisible_Metropolis(0x2001b+i,0);
    vaWidgetSetVisible_Metropolis(0x20019,count&1); vaWidgetSetVisible_Metropolis(0x2001a,(count^1)&1);
    start=9-count; end=count+7;
    for(pos=start;pos<=end;pos+=2) { index=(pos-start)>>1; id=0x2001b+pos; vaWidgetSetVisible_Metropolis(id,1); vaWidgetSetTexture_Metropolis(id,textures[index]); vaWidgetSetColor_Metropolis(id,red[index]?0x70d04040:0x706ec8ff); }
    g_playerStatusPickupTicks_Metropolis[player]=120;
}
