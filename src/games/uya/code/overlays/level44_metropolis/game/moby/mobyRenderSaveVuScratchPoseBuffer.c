/* shelf-compile-profile: shared */
 





















extern void memFill32_Metropolis(void *dst, unsigned int value, int bytes);
extern void memCopyBlock16_Metropolis(void *dst, const void *src, int bytes);

 




 

extern unsigned char g_mobyPoseBufferBackup[0x3C0 ];    

 














void mobyRenderClearVuScratchPoseBuffer_Metropolis(void)
;

 





void mobyRenderSaveVuScratchPoseBuffer_Metropolis(void)
{
    memCopyBlock16_Metropolis(g_mobyPoseBufferBackup, ((void *)0x70003A00) ,
                              0x3C0 );
}

 









void mobyRenderRestoreVuScratchPoseBuffer_Metropolis(void)
;
