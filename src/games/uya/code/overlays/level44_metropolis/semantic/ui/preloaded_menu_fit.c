/* Preloaded-menu column fitting (Task 17, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern float g_uiTextWidthNormalization_Metropolis;
extern int uiGetActiveGroupIndex_Metropolis(void);
extern void *vaGetPreLoadedImageBufferSource_Metropolis(int);
extern void *uiGetPreloadedImageMenuCellString_Metropolis(void *,int,int);
extern float vaGetTextWidthFunc_Metropolis(float,const void *,int);

/* uiFitPreloadedImageMenuColumns_Metropolis 216 instructions
 * proposed: uiFitPreloadedImageMenuColumns == TSV_symbol 0x4ad798
 * contract: derive one fit scale per outer index, choose the minimum, measure output widths at that scale, normalize widths and emit final scale
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks: fixed 32-entry scratch has no count guard; empty/zero-width inputs divide by zero; output indexing follows retail's surprising outer/inner count order
 * evidence: objdump uses 0x100-byte zeroed scratch as 32 pairs, obtains the active-group source on every inner iteration, and normalizes twice
 */
void uiFitPreloadedImageMenuColumns_Metropolis(
    int outerCount,int innerCount,float *outScale,float *outWidths,float availableWidth)
{
    float pairs[64];
    float minimum=1000.0f,total;
    int group=uiGetActiveGroupIndex_Metropolis();
    int outer,inner;
    if (group<0 || group>3) group=0;
    for (outer=0;outer<64;outer++) pairs[outer]=0.0f;
    for (inner=0;inner<innerCount;inner++) outWidths[inner]=0.0f;

    for (outer=0;outer<outerCount;outer++) {
        float sum=0.0f,maximum=0.0f;
        for (inner=0;inner<innerCount;inner++) {
            void *source=vaGetPreLoadedImageBufferSource_Metropolis(group);
            float width=vaGetTextWidthFunc_Metropolis(
                1.0f,uiGetPreloadedImageMenuCellString_Metropolis(source,inner,outer),-1)
                / g_uiTextWidthNormalization_Metropolis;
            sum+=width;
            if (width>maximum) maximum=width;
        }
        pairs[outer*2+1]=availableWidth/sum;
        pairs[outer*2]=maximum*pairs[outer*2+1];
    }
    for (outer=0;outer<outerCount;outer++) if (pairs[outer*2+1]<minimum) minimum=pairs[outer*2+1];
    for (outer=0;outer<outerCount;outer++) {
        float old=pairs[outer*2+1];
        pairs[outer*2+1]=minimum;
        pairs[outer*2]*=minimum/old;
    }
    for (outer=0;outer<outerCount;outer++) {
        for (inner=0;inner<innerCount;inner++) {
            void *source=vaGetPreLoadedImageBufferSource_Metropolis(group);
            float width=vaGetTextWidthFunc_Metropolis(
                pairs[outer*2+1],uiGetPreloadedImageMenuCellString_Metropolis(source,inner,outer),-1)
                / g_uiTextWidthNormalization_Metropolis;
            if (width>outWidths[outer]) outWidths[outer]=width;
        }
    }
    total=0.0f;
    for (inner=0;inner<innerCount;inner++) total+=outWidths[inner];
    for (inner=0;inner<innerCount;inner++) outWidths[inner]*=availableWidth/total;
    *outScale=minimum*(availableWidth/total);
}
