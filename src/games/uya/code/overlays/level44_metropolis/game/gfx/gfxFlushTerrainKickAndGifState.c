/* shelf-compile-profile: opt_stack_nosplit */
extern void *D_00240470;
void gfxClearTerrainScratchFlags_Metropolis(void *);
void gfxEmitWorldGifStatePacket_Metropolis(void);

void gfxFlushTerrainKickAndGifState_Metropolis(void) {
    gfxClearTerrainScratchFlags_Metropolis(D_00240470);
    gfxEmitWorldGifStatePacket_Metropolis();
}
