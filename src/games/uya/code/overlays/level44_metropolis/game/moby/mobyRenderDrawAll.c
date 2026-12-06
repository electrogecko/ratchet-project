/* shelf-compile-profile: shared */
typedef int s32;

extern s32 D_001DCD48;
extern void mobyRenderBeginPass_Metropolis(void);
extern void mobyRenderClearVuScratchPoseBuffer_Metropolis(void);
extern s32 mobyRenderDrawRangeCore_Metropolis(void *, s32, s32, s32);
extern void mobyRenderFlushPass_Metropolis(void);

void mobyRenderDrawAll_Metropolis(void) {
    s32 pass;
    mobyRenderBeginPass_Metropolis();
    mobyRenderClearVuScratchPoseBuffer_Metropolis();
    pass = 1;
    if (*(s32 *)0x248614 != 0) {
        *(s32 *)0x248614 = 0;
        pass = 3;
    }
    D_001DCD48 = mobyRenderDrawRangeCore_Metropolis(*(void **)0x2485DC, D_001DCD48, -1, pass);
    mobyRenderFlushPass_Metropolis();
}
