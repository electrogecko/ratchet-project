/* Pause-controls input, persistence, and binding geometry (Task 17, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int uiGetActiveGroupIndex_Metropolis(void);
extern unsigned char *vaGetMissionDef_Metropolis(int);
extern void *vaGetPreLoadedImageBufferSource_Metropolis(int);
extern int uiGetPreloadedImageMenuSelection_Metropolis(void *);
extern void soundPlayGlobalDefinition_Metropolis(int,int,void *);
extern void uiRefreshPauseControlsMissionDef_Metropolis(void);
extern void uiApplyPauseControlsSelection_Metropolis(void);
extern void uiMeasurePauseControlsBindingLabel_Metropolis(int);
extern unsigned int uiGetPauseControlsInputBits_Metropolis(void);
extern void uiAdjustPauseControlsSensitivity_Metropolis(unsigned int);
extern void *uiGetPlayerPauseOptionsMenuHandle_Metropolis(int);
extern void uiQueueHandleInActiveGroupSlot_Metropolis(void *);
extern void uiSetMissionDefGroupFlagAndClearPendingSelection_Metropolis(int,int);
extern void uiSetPlayerActiveFlag_Metropolis(int,int);
extern void uiResetMenuHandleState_Metropolis(void *);
extern int vaWidgetGetSize_Metropolis(int,void *,void *);
extern int vaWidgetGetAlignmentFlags_Metropolis(int,void *,void *);
extern int vaWidgetSetLocalFlag40_Metropolis(int,int);
extern int vaWidgetSetPosition_Metropolis(int,float,float);
extern int vaWidgetSetScale_Metropolis(int,float,float);
extern int vaWidgetSetAlignmentFlags_Metropolis(int,int,int);
extern void vaFontSet_Metropolis(int);
extern int vaGetTextWidthFunc_Metropolis(float,const char *,int);

extern int g_pauseControlsProfile_Metropolis[4];                 /* 0x248f10 */
extern unsigned char g_pauseControlsOptionTable_Metropolis[];   /* 0x3b7c98 */
extern unsigned char g_pauseControlsConfig_Metropolis[];        /* 0x1a5990 */
extern int g_pauseControlsMissionSlot_Metropolis;               /* 0x243dfc */
extern unsigned int g_pauseControlsMissionOutputs_Metropolis[]; /* 0x241278 */
extern int g_pauseControlsRepeatInitialized_Metropolis;         /* 0x248ef8 */
extern int g_pauseControlsRepeatCounters_Metropolis[4];         /* 0x248ee8 */
extern unsigned int g_pauseControlsPreviousHeld_Metropolis[4];  /* 0x243ed8 */
extern int g_pauseControlsInitialRepeatDelay_Metropolis;        /* 0x243ed4 */
extern int g_pauseControlsRepeatDelay_Metropolis;               /* 0x243ed0 */
extern unsigned int g_pauseControlsRepeatMask_Metropolis;       /* 0x243df8 */
extern int g_pauseControlsBindingWidgetIds_Metropolis[12];      /* 0x243e70 */
extern const char *g_pauseControlsBindingStrings_Metropolis[36];/* 0x2b3148 */
extern float g_pauseControlsTextWidthNormalization_Metropolis;  /* 0x245db8 */
extern float g_pauseControlsLeftX_Metropolis;                   /* 0x243e0c */
extern float g_pauseControlsRightX_Metropolis;                  /* 0x243e10 */
extern float g_pauseControlsColumnGap_Metropolis;               /* 0x243e14 */

static int pauseControlsPlayerSourceIndex(int player)
{ return (player>=0 && player<=3) ? player : 0; }

static int *pauseControlsOption(int player,int row)
{ return (int *)(g_pauseControlsOptionTable_Metropolis+player*12+row*48); }

static int *pauseControlsConfigWord(int player,int offset)
{ return (int *)(g_pauseControlsConfig_Metropolis+player*4+g_pauseControlsProfile_Metropolis[player]*16+offset); }

/* uiRefreshPauseControlsMissionDef_Metropolis 71 instructions
 * proposed: uiRefreshPauseControlsMissionDef == TSV_symbol 0x4af3b0
 * contract: load the active profile from mission configuration into the pause tables and classify sensitivity into three display buckets
 * confidence: high; risks: fixed mission-state stride and all active-player/profile indices are unchecked
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiRefreshPauseControlsMissionDef_Metropolis(void)
{
    int player=uiGetActiveGroupIndex_Metropolis();
    unsigned char *mission=vaGetMissionDef_Metropolis(player);
    unsigned char *state=*(unsigned char **)(mission+0x2534);
    int profile=g_pauseControlsProfile_Metropolis[player];
    int *row0=pauseControlsOption(player,0);
    unsigned char *cfg=g_pauseControlsConfig_Metropolis+player*4+profile*16;
    int sensitivity=*(int *)(cfg+0x74);
    g_pauseControlsMissionSlot_Metropolis=(int)(state-(unsigned char *)0x225900)/0x5c0;
    *(int *)(row0+12)=*(int *)(cfg+0x14);
    *(int *)(row0+24)=*(int *)(cfg+0x44);
    *(int *)(row0+36)=sensitivity<50 ? 0 : (sensitivity<88 ? 1 : 2);
    *(int *)(row0+48)=g_pauseControlsConfig_Metropolis[g_pauseControlsMissionSlot_Metropolis+0xae];
    *(int *)(row0+60)=g_pauseControlsConfig_Metropolis[0xb6];
}

/* uiApplyPauseControlsSelection_Metropolis 167 instructions
 * proposed: uiApplyPauseControlsSelection == TSV_symbol 0x4ae600
 * contract: advance the selected option, wrap its declared range, update profile/config state, and mirror all choices into the mission-player output tables
 * confidence: high; risks: table dimensions, selection, active player, mission slot, and profile values are trusted without bounds checks
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiApplyPauseControlsSelection_Metropolis(void)
{
    int player=uiGetActiveGroupIndex_Metropolis();
    void *source=vaGetPreLoadedImageBufferSource_Metropolis(pauseControlsPlayerSourceIndex(player));
    int selection=uiGetPreloadedImageMenuSelection_Metropolis(source);
    int *row;
    unsigned char *cfg;
    unsigned char *mission;
    int missionPlayer,profile,value;
    soundPlayGlobalDefinition_Metropolis(3,0,0);
    if(selection!=3) {
        row=pauseControlsOption(player,selection);
        ++row[0];
        if(row[0]>row[2]) row[0]=row[1];
    }
    row=pauseControlsOption(player,0);
    if(row[0]==0) g_pauseControlsProfile_Metropolis[player]=0;
    else if(row[0]==1) g_pauseControlsProfile_Metropolis[player]=2;
    else if(row[0]==2) g_pauseControlsProfile_Metropolis[player]=1;
    if(selection==0) uiRefreshPauseControlsMissionDef_Metropolis();
    profile=g_pauseControlsProfile_Metropolis[player];
    cfg=g_pauseControlsConfig_Metropolis+player*4+profile*16;
    *(int *)(cfg+0x14)=pauseControlsOption(player,1)[0];
    *(int *)(cfg+0x44)=pauseControlsOption(player,2)[0];
    g_pauseControlsConfig_Metropolis[g_pauseControlsMissionSlot_Metropolis+0xae]=(unsigned char)pauseControlsOption(player,4)[0];
    g_pauseControlsConfig_Metropolis[0xb6]=(unsigned char)pauseControlsOption(player,5)[0];
    mission=vaGetMissionDef_Metropolis(player);
    missionPlayer=*(int *)(mission+0x2544);
    value=*(int *)(cfg+0x14); g_pauseControlsMissionOutputs_Metropolis[missionPlayer+profile*8]=value;
    value=*(int *)(cfg+0x44); g_pauseControlsMissionOutputs_Metropolis[missionPlayer+24+profile*8]=value;
    value=*(int *)(cfg+0x74); g_pauseControlsMissionOutputs_Metropolis[missionPlayer+48+profile*8]=value;
}

/* uiGetPauseControlsInputBits_Metropolis 68 instructions
 * proposed: uiGetPauseControlsInputBits == TSV_symbol 0x4b0400
 * contract: return edge bits normally, but emit mask-filtered held bits when an unchanged input reaches its repeat countdown
 * confidence: high; risks: repeat counter deliberately treats 255 as an expiry sentinel and active player is unchecked
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
unsigned int uiGetPauseControlsInputBits_Metropolis(void)
{
    int i,player,counter; unsigned int held,result; unsigned char *mission,*state;
    if(!g_pauseControlsRepeatInitialized_Metropolis) {
        g_pauseControlsRepeatInitialized_Metropolis=1;
        for(i=0;i<4;i++) g_pauseControlsRepeatCounters_Metropolis[i]=g_pauseControlsInitialRepeatDelay_Metropolis;
    }
    player=uiGetActiveGroupIndex_Metropolis(); mission=vaGetMissionDef_Metropolis(player); state=*(unsigned char **)(mission+0x2534);
    held=*(unsigned int *)(state+0x1c0); result=*(unsigned int *)(state+0x1c4);
    if(held==0 || held!=g_pauseControlsPreviousHeld_Metropolis[player]) g_pauseControlsRepeatCounters_Metropolis[player]=g_pauseControlsInitialRepeatDelay_Metropolis;
    else {
        counter=--g_pauseControlsRepeatCounters_Metropolis[player];
        if(counter==0 || counter==255) { g_pauseControlsRepeatCounters_Metropolis[player]=g_pauseControlsRepeatDelay_Metropolis; result=held&g_pauseControlsRepeatMask_Metropolis; }
    }
    g_pauseControlsPreviousHeld_Metropolis[player]=held;
    return result;
}

/* uiAdjustPauseControlsSensitivity_Metropolis 113 instructions
 * proposed: uiAdjustPauseControlsSensitivity == TSV_symbol 0x4b0150
 * contract: on sensitivity row 3, adjust the active profile by two within 0..100 and mirror it to the mission-player table
 * confidence: high; risks: opposing left/right bits prefer left and a boundary input still plays the navigation sound
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiAdjustPauseControlsSensitivity_Metropolis(unsigned int bits)
{
    int player=uiGetActiveGroupIndex_Metropolis(); int *value; unsigned char *mission; int missionPlayer,profile;
    void *source=vaGetPreLoadedImageBufferSource_Metropolis(pauseControlsPlayerSourceIndex(player));
    if(uiGetPreloadedImageMenuSelection_Metropolis(source)!=3) return;
    profile=g_pauseControlsProfile_Metropolis[player]; value=pauseControlsConfigWord(player,0x74);
    if(bits&0x8000) { *value-=2; if(*value<0)*value=0; soundPlayGlobalDefinition_Metropolis(3,0,0); }
    else if(bits&0x2000) { *value+=2; if(*value>100)*value=100; soundPlayGlobalDefinition_Metropolis(3,0,0); }
    mission=vaGetMissionDef_Metropolis(player); missionPlayer=*(int *)(mission+0x2544);
    g_pauseControlsMissionOutputs_Metropolis[missionPlayer+48+profile*8]=*value;
}

/* uiUpdatePauseControlsSensitivitySlider_Metropolis 58 instructions
 * proposed: uiUpdatePauseControlsSensitivitySlider == TSV_symbol 0x4b0318
 * contract: place slider widget 0x54003d across the available controls column according to sensitivity/100
 * confidence: high; risks: sensitivity is not clamped here and the queried widget height is intentionally unused
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiUpdatePauseControlsSensitivitySlider_Metropolis(void)
{
    float x=0.0f,y=0.0f; int player=uiGetActiveGroupIndex_Metropolis(); int value=*pauseControlsConfigWord(player,0x74);
    vaWidgetGetSize_Metropolis(0x54003d,&x,&y);
    x=g_pauseControlsLeftX_Metropolis+g_pauseControlsColumnGap_Metropolis+0.007f+
      ((g_pauseControlsRightX_Metropolis-(g_pauseControlsLeftX_Metropolis+g_pauseControlsColumnGap_Metropolis))-0.012f)*((float)value/100.0f);
    vaWidgetSetPosition_Metropolis(0x54003d,x,y);
}

/* uiHandlePlayerPauseControlsInput_Metropolis 56 instructions
 * proposed: uiHandlePlayerPauseControlsInput == TSV_symbol 0x4af570
 * contract: process repeat-filtered controls input, applying a choice, cancelling pause, or returning to options by retail mask priority
 * confidence: high; risks: overlapping masks deliberately prioritize apply over cancel over return
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiHandlePlayerPauseControlsInput_Metropolis(void *handle)
{
    int player=uiGetActiveGroupIndex_Metropolis(); unsigned int bits=uiGetPauseControlsInputBits_Metropolis();
    uiAdjustPauseControlsSensitivity_Metropolis(bits);
    if(bits&0xa040) uiApplyPauseControlsSelection_Metropolis();
    else if(bits&0x900) { soundPlayGlobalDefinition_Metropolis(4,0,0); uiSetMissionDefGroupFlagAndClearPendingSelection_Metropolis(player,0); uiSetPlayerActiveFlag_Metropolis(player,0); uiResetMenuHandleState_Metropolis(handle); }
    else if(bits&0x910) { soundPlayGlobalDefinition_Metropolis(4,0,0); uiQueueHandleInActiveGroupSlot_Metropolis(uiGetPlayerPauseOptionsMenuHandle_Metropolis(player)); uiResetMenuHandleState_Metropolis(handle); }
}

/* uiMeasureAllPauseControlsBindingLabels_Metropolis 29 instructions
 * proposed: uiMeasureAllPauseControlsBindingLabels == TSV_symbol 0x4afc80
 * contract: rebuild geometry for all twelve controls binding labels in fixed index order
 * confidence: high; risks: none beyond callee contracts
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiMeasureAllPauseControlsBindingLabels_Metropolis(void)
{ int i; for(i=0;i<12;i++) uiMeasurePauseControlsBindingLabel_Metropolis(i); }

/* uiMeasurePauseControlsBindingLabel_Metropolis 277 instructions
 * proposed: uiMeasurePauseControlsBindingLabel == TSV_symbol 0x4afcf8
 * contract: measure one profile-specific binding string and position its three-piece backing around the source widget alignment
 * confidence: high; risks: indices 2/3 intentionally share widget 0x540012 geometry and all table/string results are trusted
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiMeasurePauseControlsBindingLabel_Metropolis(int index)
{
    float x=0.0f,y=0.0f,w0=0.0f,h0=0.0f,w1=0.0f,h1=0.0f,textWidth;
    int hAlign=3,vAlign=3,player=uiGetActiveGroupIndex_Metropolis();
    int id=g_pauseControlsBindingWidgetIds_Metropolis[index];
    if((unsigned)(index-2)<2) {
        vaWidgetGetSize_Metropolis(0x540012,&w0,&h0); vaWidgetGetSize_Metropolis(0x540016,&w1,&h1);
        vaFontSet_Metropolis(1);
        textWidth=(float)vaGetTextWidthFunc_Metropolis(1.0f,g_pauseControlsBindingStrings_Metropolis[2*3+g_pauseControlsProfile_Metropolis[player]],-1)/g_pauseControlsTextWidthNormalization_Metropolis;
        { float other=(float)vaGetTextWidthFunc_Metropolis(1.0f,g_pauseControlsBindingStrings_Metropolis[3*3+g_pauseControlsProfile_Metropolis[player]],-1)/g_pauseControlsTextWidthNormalization_Metropolis; if(other>textWidth)textWidth=other; }
        id=0x540012; x=(w0+w1)*0.5f; y=(h0+h1)*0.5f-0.002404f; vaWidgetSetLocalFlag40_Metropolis(0x540016,0);
    } else {
        vaWidgetGetSize_Metropolis(id,&x,&y); vaWidgetGetAlignmentFlags_Metropolis(id,&hAlign,&vAlign);
        vaFontSet_Metropolis(1); textWidth=(float)vaGetTextWidthFunc_Metropolis(1.0f,g_pauseControlsBindingStrings_Metropolis[index*3+g_pauseControlsProfile_Metropolis[player]],-1)/g_pauseControlsTextWidthNormalization_Metropolis;
    }
    y-=0.002404f; w0=0.015624f+0.008f+textWidth;
    if(hAlign==1)x+=textWidth*0.5f; else if(hAlign==2)x-=textWidth*0.5f;
    if(vAlign==1)y+=(0.038464f+0.01f)*0.5f; else if(vAlign==2)y-=(0.038464f+0.01f)*0.5f;
    vaWidgetSetLocalFlag40_Metropolis(id,0);
    vaWidgetSetPosition_Metropolis(id+1,x,y); vaWidgetSetScale_Metropolis(id+1,w0,0.048464f);
    vaWidgetSetPosition_Metropolis(id+2,x,y); vaWidgetSetScale_Metropolis(id+2,w0-0.008f,0.01f);
    vaWidgetSetPosition_Metropolis(id+3,x+0.009616f,y+0.009616f); vaWidgetSetScale_Metropolis(id+3,w0,0.048464f);
    vaWidgetSetAlignmentFlags_Metropolis(id+1,3,3); vaWidgetSetAlignmentFlags_Metropolis(id+2,3,3); vaWidgetSetAlignmentFlags_Metropolis(id+3,3,3);
}
