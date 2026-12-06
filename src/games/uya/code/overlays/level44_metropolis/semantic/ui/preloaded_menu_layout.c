/* Preloaded-image menu source defaults and compact layout adapters (Task 17, semantic reconstruction -- not linked). */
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

/* uiInitPreloadedImageMenuSource_Metropolis 80 instructions
 * proposed: uiInitPreloadedImageMenuSource == TSV_symbol 0x4ac240
 * contract: clear structural fields/three four-word vectors and install exact retail layout defaults
 * confidence: high; risks: source must be at least 0xb4 bytes; several tail words are intentionally untouched
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void *uiInitPreloadedImageMenuSource_Metropolis(void *source)
{
    unsigned char *s=(unsigned char *)source; int i;
    *(int *)(s+4)=0; *(int *)(s+0xc)=0; *(int *)(s+0x10)=0; *(int *)(s+0x14)=0; *(int *)(s+0x18)=0; *(int *)(s+0x1c)=0;
    for (i=0;i<4;i++) { *(int *)(s+0x20+i*4)=0; *(int *)(s+0x30+i*4)=0; *(int *)(s+0x40+i*4)=0; }
    *(int *)(s+0x50)=0; *(int *)(s+0x54)=0; *(int *)(s+0x58)=0; s[0]=0;
    *(unsigned int *)(s+0xa0)=0x3c23d70a; *(unsigned int *)(s+0xa4)=0x3bda76d9;
    *(unsigned int *)(s+0x7c)=0x3f000000; *(unsigned int *)(s+0x80)=0x3f19999a;
    *(unsigned int *)(s+0x84)=0x3f800000; *(unsigned int *)(s+0x88)=0x3ed1eb85;
    *(unsigned int *)(s+0x5c)=0x3f000000; *(unsigned int *)(s+0x60)=0x3f7d70a4;
    *(unsigned int *)(s+0x64)=0x3d3851ec; *(unsigned int *)(s+0x68)=0x3ef5c28f;
    *(unsigned int *)(s+0x6c)=0x3eb33333; *(int *)(s+0x78)=0;
    *(unsigned int *)(s+0x70)=0x3cd91687; *(unsigned int *)(s+0xa4)=0x3bda3c21;
    s[0x74]=1; s[0xa9]=0; *(int *)(s+0x78)=0;
    return source;
}

/* uiMeasurePreloadedImageMenuString_Metropolis 71 instructions
 * proposed: uiMeasurePreloadedImageMenuString == TSV_symbol 0x4ad678
 * contract: null text leaves outputs untouched; otherwise fit normalized width to .49 and map width to clamped 6..11
 * confidence: high; risks: outputs/global divisor unchecked; exact width helper ABI is external
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiMeasurePreloadedImageMenuString_Metropolis(const void *text,float *outScale,float *outWidth)
{
    float scale=1.2f,width;
    if (!text) return;
    width=vaGetTextWidthFunc_Metropolis(1.2f,text,-1)/g_uiTextWidthNormalization_Metropolis;
    if (width>0.49f) { scale=0.58800006f/width; width=0.49f; }
    width=lerpFloat_Metropolis(6.0f,width/0.49f);
    if (width>11.0f) width=11.0f; else if (width<6.0f) width=6.0f;
    *outWidth=width; *outScale=scale;
}

/* uiAlignPreloadedImageMenuColumns_Metropolis 36 instructions
 * proposed: uiAlignPreloadedImageMenuColumns == TSV_symbol 0x4aca10
 * contract: ignore three requested alignments; force column 0 to 1/3 and column 1 to 2/3 for visibleRows+2
 * confidence: high; risks: assumes at least two columns and unchecked IDs
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiAlignPreloadedImageMenuColumns_Metropolis(void *source,int left,int right,int vertical)
{ unsigned char *s=(unsigned char *)source; int i=0; (void)left;(void)right;(void)vertical; while (i<*(int *)(s+0x10)+2) { vaWidgetSetAlignmentFlags_Metropolis(uiPreloadedImageMenuTextWidgetId_Metropolis(source,0,i),1,3); vaWidgetSetAlignmentFlags_Metropolis(uiPreloadedImageMenuTextWidgetId_Metropolis(source,1,i),2,3); ++i; } }

/* uiUpdatePreloadedImageMenuScrollTicks_Metropolis 44 instructions
 * proposed: uiUpdatePreloadedImageMenuScrollTicks == TSV_symbol 0x4acb30
 * contract: x scale=max(+0x60-+0xa0,0), y scale +0xa4, visibility byte +0x74 across visibleRows+2 ticks
 * confidence: high; risks: tick count is derived from rows, not configured +0x9c count
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiUpdatePreloadedImageMenuScrollTicks_Metropolis(void *source)
{ unsigned char *s=(unsigned char *)source; float x=*(float *)(s+0x60)-*(float *)(s+0xa0); int i=0,id; if (x<0.0f)x=0.0f; while(i<*(int *)(s+0x10)+2){ id=uiPreloadedImageMenuScrollTickWidgetId_Metropolis(source,i); vaWidgetSetScale_Metropolis(id,x,*(float *)(s+0xa4)); id=uiPreloadedImageMenuScrollTickWidgetId_Metropolis(source,i); vaWidgetSetVisible_Metropolis(id,s[0x74]); ++i; } }

/* uiColorPreloadedImageMenuCell_Metropolis 60 instructions
 * proposed: uiColorPreloadedImageMenuCell == TSV_symbol 0x4ad290
 * contract: states 0..3 select colors +0x8c..+0x98; state 4 applies +0x90 once; other states no-op
 * confidence: high; risks: retail cell lookup uses `(column, sourceRow)` ordering exactly as preserved
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiColorPreloadedImageMenuCell_Metropolis(void *source,int column,int visibleRow,int sourceRow)
{
    unsigned char *s=(unsigned char *)source; int state=*(int *)((unsigned char *)uiGetPreloadedImageMenuCellString_Metropolis(source,column,sourceRow)+0x20); int id; unsigned int color;
    if (state<0||state>4) return; id=uiPreloadedImageMenuTextWidgetId_Metropolis(source,column,visibleRow);
    if (state==4) { vaWidgetSetColor_Metropolis(id,*(unsigned int *)(s+0x90)); return; }
    color=*(unsigned int *)(s+0x8c+state*4); vaWidgetSetColor_Metropolis(id,color);
}

/* uiConfigurePreloadedImageMenuSource_Metropolis 114 instructions
 * proposed: uiConfigurePreloadedImageMenuSource == TSV_symbol 0x4ac490
 * contract: strict-capacity configuration transaction, followed unconditionally by buffer/state/color reset
 * confidence: high; risks: failure still trusts the source's existing +0xb0 pointer/dimensions and may clear stale memory
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence: objdump branches only around field-copy/build/active store; memFill32 and record loops are shared by both paths
 */
int uiConfigurePreloadedImageMenuSource_Metropolis(void *source,const int *config)
{
    unsigned char *s=(unsigned char *)source;
    int required=config[5]*config[3]*0x24;
    int success=0,i,j;
    s[0xa8]=0; s[0xa9]=0;
    if (required<config[0]) {
        *(int *)(s+4)=0; *(int *)(s+8)=0;
        *(int *)(s+0xc)=config[3]; *(int *)(s+0x10)=config[4]; *(int *)(s+0x14)=config[5];
        *(int *)(s+0x18)=config[2]; *(int *)(s+0x1c)=0;
        for(i=0;i<4;i++) { *(int *)(s+0x20+i*4)=config[9+i]; *(int *)(s+0x30+i*4)=config[17+i]; *(int *)(s+0x40+i*4)=config[13+i]; }
        *(int *)(s+0x50)=config[7]; *(int *)(s+0x54)=config[8];
        *(int *)(s+0xac)=config[6]; *(void **)(s+0xb0)=(void *)config[1];
        uiBuildPreloadedImageMenuWidgets_Metropolis(source);
        s[0]=1; success=1;
    }
    memFill32_Metropolis(*(void **)(s+0xb0),0,required);
    for(i=0;i<*(int *)(s+0x14);i++)
        for(j=0;j<*(int *)(s+0xc);j++)
            *(int *)((unsigned char *)uiGetPreloadedImageMenuCellString_Metropolis(source,i,j)+0x20)=0;
    metropolisRecoveredDirectCall_004ac9f8(source,0x8066ccff,0x80808080,0x666690cc);
    *(float *)(s+0x58)=0.0f;
    return success;
}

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

/* uiBindPreloadedImageMenuVisibleRows_Metropolis 158 instructions
 * proposed: uiBindPreloadedImageMenuVisibleRows == TSV_symbol 0x4ad380
 * contract: for each column bind one look-behind row, visibleRows body rows, and one look-ahead row with edge visibility gates
 * confidence: high; risks: dimensions/base/cell pointers unchecked; base clamp can produce -1 for empty data
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence: objdump resets source row to +4 for every column and emits packed-flag 1 around each text/color bind
 */
void uiBindPreloadedImageMenuVisibleRows_Metropolis(void *source)
{
    unsigned char *s=(unsigned char *)source;
    int column;
    uiClampPreloadedImageMenuBaseRow_Metropolis(source);
    for (column=0;column<*(int *)(s+0x14);column++) {
        int row=*(int *)(s+4),visible=0,index=row-1;
        int id;
        if (index<0) index=0;
        id=uiPreloadedImageMenuTextWidgetId_Metropolis(source,column,0);
        vaWidgetSetText_Metropolis(id,uiGetPreloadedImageMenuCellString_Metropolis(source,column,index));
        uiColorPreloadedImageMenuCell_Metropolis(source,column,0,index);
        vaWidgetSetFrameContainerFlags_Metropolis(id,1,row!=0);
        visible=1;
        while (visible<=*(int *)(s+0x10)) {
            id=uiPreloadedImageMenuTextWidgetId_Metropolis(source,column,visible);
            if (row<0 || row>=*(int *)(s+0xc)) {
                vaWidgetSetFrameContainerFlags_Metropolis(id,1,0);
            } else {
                vaWidgetSetFrameContainerFlags_Metropolis(id,1,1);
                vaWidgetSetText_Metropolis(id,uiGetPreloadedImageMenuCellString_Metropolis(source,column,row));
                uiColorPreloadedImageMenuCell_Metropolis(source,column,visible,row);
            }
            ++visible; ++row;
        }
        id=uiPreloadedImageMenuTextWidgetId_Metropolis(source,column,visible);
        if (row==*(int *)(s+0xc)) {
            vaWidgetSetFrameContainerFlags_Metropolis(id,1,0);
        } else {
            vaWidgetSetFrameContainerFlags_Metropolis(id,1,1);
            if (row>=*(int *)(s+0xc)) --row;
            vaWidgetSetText_Metropolis(id,uiGetPreloadedImageMenuCellString_Metropolis(source,column,row));
            uiColorPreloadedImageMenuCell_Metropolis(source,column,visible,row);
        }
    }
}

/* uiHandlePreloadedImageMenuNavigation_Metropolis 148 instructions
 * proposed: uiHandlePreloadedImageMenuNavigation == TSV_symbol 0x4ad000
 * contract: bit 0x1000 searches upward, else bit 0x4000 searches downward, skipping state-4 rows and starting scroll directions 2/1
 * confidence: high; risks: down has priority only when up absent; sound 3 plays for either requested direction even at an edge
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence: row selection is base+local, visibility window is adjusted before direction is stored, then highlight is positioned/pulsed unconditionally
 */
void uiHandlePreloadedImageMenuNavigation_Metropolis(void *source,int padBits)
{
    unsigned char *s=(unsigned char *)source;
    int current=*(int *)(s+4)+*(int *)(s+8),candidate,state;
    if (padBits&0x1000) {
        candidate=current;
        if (current>0) {
            do { --candidate; if (candidate<1) break; state=*(int *)((unsigned char *)uiGetPreloadedImageMenuCellString_Metropolis(source,0,candidate)+0x20); } while(state==4);
            state=*(int *)((unsigned char *)uiGetPreloadedImageMenuCellString_Metropolis(source,0,candidate)+0x20);
            if (state!=4) {
                int local=*(int *)(s+8);
                if (local+1<current-candidate) { *(int *)(s+8)=-1; *(int *)(s+4)=*(int *)(s+4)+1-((current-candidate)-local); }
                else *(int *)(s+8)=candidate-*(int *)(s+4);
            }
        }
        soundPlayGlobalDefinition_Metropolis(3,0,0);
        if (*(int *)(s+8)<0) { *(int *)(s+8)=0; if (*(int *)(s+4)-1>=0) *(int *)(s+0x1c)=2; }
    } else if (padBits&0x4000) {
        candidate=current;
        if (current<*(int *)(s+0xc)-1) {
            do { ++candidate; if (candidate>=*(int *)(s+0xc)-1) break; state=*(int *)((unsigned char *)uiGetPreloadedImageMenuCellString_Metropolis(source,0,candidate)+0x20); } while(state==4);
            state=*(int *)((unsigned char *)uiGetPreloadedImageMenuCellString_Metropolis(source,0,candidate)+0x20);
            if (state!=4) {
                int visible=*(int *)(s+0x10),local=*(int *)(s+8);
                if (visible-local<candidate-current) { *(int *)(s+8)=visible; *(int *)(s+4)=candidate-visible; }
                else *(int *)(s+8)=candidate-*(int *)(s+4);
            }
        }
        soundPlayGlobalDefinition_Metropolis(3,0,0);
        if (*(int *)(s+8)>*(int *)(s+0x10)-1) {
            *(int *)(s+8)=*(int *)(s+0x10)-1;
            if (*(int *)(s+4)+1<=*(int *)(s+0xc)-*(int *)(s+0x10)) *(int *)(s+0x1c)=1;
        }
    }
    vaWidgetSetPosition_Metropolis(0x4f00af,*(float *)(s+0x5c),*(float *)(s+0x60));
    uiApplyPausePulseColor_Metropolis(0x4f00af);
}

/* uiPositionPreloadedImageMenuVisibleRows_Metropolis 99 instructions
 * proposed: uiPositionPreloadedImageMenuVisibleRows == TSV_symbol 0x4ace70
 * contract: position every column's visibleRows+2 text widgets from column X and scrolling row Y; column zero also positions configured ticks
 * confidence: high; risks: dimensions and configured tick count unchecked; scroll delta shifts text and ticks together
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence: text Y is `+0x50 + +0x58 - +0x54 + row*+0x54 - +0x78`; tick Y adds `(tick-1)*+0x54 + +0x70`
 */
void uiPositionPreloadedImageMenuVisibleRows_Metropolis(void *source)
{
    unsigned char *s=(unsigned char *)source;
    int column,row,tick;
    float baseY=*(float *)(s+0x50)+*(float *)(s+0x58)-*(float *)(s+0x54);
    for(column=0;column<*(int *)(s+0x14);column++) {
        for(row=0;row<*(int *)(s+0x10)+2;row++)
            vaWidgetSetPosition_Metropolis(
                uiPreloadedImageMenuTextWidgetId_Metropolis(source,column,row),
                *(float *)(s+0x20+column*4),
                baseY+*(float *)(s+0x54)*(float)row-*(float *)(s+0x78));
        if(column==0)
            for(tick=0;tick<*(int *)(s+0x9c);tick++)
                vaWidgetSetPosition_Metropolis(
                    uiPreloadedImageMenuScrollTickWidgetId_Metropolis(source,tick),
                    *(float *)(s+0x5c),
                    baseY+(float)(tick-1)**(float *)(s+0x54)+*(float *)(s+0x70));
    }
}

/* uiBuildPreloadedImageMenuWidgets_Metropolis 164 instructions
 * proposed: uiBuildPreloadedImageMenuWidgets == TSV_symbol 0x4ac768
 * contract: rebuild root/clip containers, one container per column, visibleRows+2 text widgets per column, highlight rectangle, and active layer binding
 * confidence: high; risks: all VA creation/add results ignored and IDs collide globally if multiple sources build in one active group
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence: fixed IDs 0x4f00a8/ae/af, per-column 0x4f00a9+, and text ID helper calls match objdump
 */
void uiBuildPreloadedImageMenuWidgets_Metropolis(void *source)
{
    unsigned char *s=(unsigned char *)source;
    int column,row,container,id;
    uiDestroyPreloadedImageMenuWidgets_Metropolis(source);
    vaCreateWidgetFrameContainer_Metropolis(0x4f00a8);
    vaWidgetSetScale_Metropolis(0x4f00a8,0.5f,1.0f);
    vaFrameContainerSetPrimaryLocalFlag_Metropolis(0x4f00a8,1);
    vaWidgetSetFrameContainerFlags_Metropolis(0x4f00a8,0x2000,1);
    vaCreateWidgetFrameContainer_Metropolis(0x4f00ae);
    vaAddFrameToContainer_Metropolis(0x4f00a8,0x4f00ae);
    vaWidgetSetFrameContainerFlags_Metropolis(0x4f00ae,0x2000,1);
    for(column=0;column<*(int *)(s+0x14);column++) {
        container=uiPreloadedImageMenuRowContainerId_Metropolis(source,column);
        vaCreateWidgetFrameContainer_Metropolis(container);
        vaAddFrameToContainer_Metropolis(0x4f00a8,container);
        for(row=0;row<*(int *)(s+0x10)+2;row++) {
            id=uiPreloadedImageMenuTextWidgetId_Metropolis(source,column,row);
            vaCreateWidgetText_Metropolis(id,uiGetPreloadedImageMenuCellString_Metropolis(source,column,row),0x8066ccff,*(float *)(s+0x20+column*4),*(float *)(s+0xac));
            vaWidgetSetFrameContainerFlags_Metropolis(id,0x2000,1);
            vaWidgetSetLocalFlag40_Metropolis(id,1);
            vaAddFrameToContainer_Metropolis(container,id);
        }
    }
    *(int *)(s+0x9c)=0;
    vaCreateWidgetRectangle_Metropolis(0x4f00af,0x706ec8ff,0,0.5f,1.0f);
    vaAddFrameToContainer_Metropolis(0x4f00ae,0x4f00af);
    vaWidgetSetFrameContainerFlags_Metropolis(0x4f00af,0x2000,1);
    vaSetLayerInActiveGroup_Metropolis(*(int *)(s+0x18),0x4f00a8);
}
