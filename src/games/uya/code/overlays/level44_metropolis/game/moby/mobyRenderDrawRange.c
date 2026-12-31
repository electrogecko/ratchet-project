extern void vaVU0_addGSRegister_Metropolis(int reg, unsigned long value);
extern void func_1264E0(int arg);
extern void mobyRenderRestoreVuScratchPoseBuffer_Metropolis(void);
extern void mobyRenderSaveVuScratchPoseBuffer_Metropolis(void);
extern int mobyRenderDrawRangeCore_Metropolis(void *start, int carry, int limit, int mode);
extern int D_002485D8;

void mobyRenderDrawRange_Metropolis(void *start, int limit)
{
    vaVU0_addGSRegister_Metropolis(0x47, 0x5360B);
    func_1264E0(0);
    mobyRenderRestoreVuScratchPoseBuffer_Metropolis();

    D_002485D8 = mobyRenderDrawRangeCore_Metropolis(
        start, D_002485D8, limit, 0);

    mobyRenderSaveVuScratchPoseBuffer_Metropolis();
    D_002485D8 -= 0x10;
}
